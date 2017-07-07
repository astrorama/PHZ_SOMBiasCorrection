/*
 * Copyright (C) 2012-2020 Euclid Science Ground Segment
 *
 * This library is free software; you can redistribute it and/or modify it under
 * the terms of the GNU Lesser General Public License as published by the Free
 * Software Foundation; either version 3.0 of the License, or (at your option)
 * any later version.
 *
 * This library is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
 * FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more
 * details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this library; if not, write to the Free Software Foundation, Inc.,
 * 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA
 */

/**
 * @file src/program/ProjectCatalog.cpp
 * @date 07/06/17
 * @author fdubath
 */

#include <map>
#include <string>
#include <fstream>

#include <boost/program_options.hpp>
#include "ElementsKernel/ProgramHeaders.h"

#include "PHZ_SOMBiasCorrection/AdditionalFunc.h"
#include "PHZ_SOMBiasCorrection/SourcesCellPersistance.h"

#include "SOM/SOM.h"
#include "SOM/InitFunc.h"
#include "SOM/NeighborhoodFunc.h"
#include "SOM/LearningRestraintFunc.h"
#include "SOM/SamplingPolicy.h"
#include "SOM/serialize.h"
#include "SOM/SOMProjector.h"
#include "Table/Table.h"
#include "Table/Row.h"


#include "SourceCatalog/AttributeFromRow.h"
#include "SourceCatalog/Attribute.h"
#include "SourceCatalog/CatalogFromTable.h"
#include "PHZ_SOMBiasCorrection/SourceAttributes/Color.h"
#include "PHZ_SOMBiasCorrection/SourceAttributes/ColorAttributeFromRow.h"

#include "Table/TableReader.h"
#include "Table/AsciiReader.h"
#include "Table/FitsReader.h"
#include "Table/CastVisitor.h"
#include <utility>




namespace po = boost::program_options;

using boost::program_options::options_description;
using boost::program_options::variable_value;
using boost::program_options::value;


static Elements::Logging logger = Elements::Logging::getLogger("ProjectCatalog");

class ProjectCatalog : public Elements::Program {

public:

  options_description defineSpecificProgramOptions() override {

    options_description options {};

    options.add_options()("input-trained-SOM", value<std::string>(), "Input trained SOM file (bin file)");
    options.add_options()("input-catalog", value<std::string>(), "Input catalog (ASCII file unless extension is .fits)");
    options.add_options()("output-cell-catalog", value<std::string>(), "Output catalog containing the cell atribution (output ASCII file unless the extension is .fits)");
    options.add_options()("output-SOM-stats", value<std::string>(), "Output co-added pdf for the SOM cells (fits file)");

    options.add_options()("input-id-column", value<std::string>()->default_value("ID"), "Input catalog Id column name (default 'ID')");
    options.add_options()("input-pdf-column", value<std::string>()->default_value("Z-1D-PDF"), "Input catalog z-PDF column name (default 'Z-1D-PDF')");
    options.add_options()("input-flux-columns", value<std::vector<std::string>>(), "Input catalog flux columns name, Colors are computed by taking difference between the seccessive mag");
    options.add_options()("input-flux-error-columns", value<std::vector<std::string>>(), "Input catalog flux error columns name, to be provided in the same order as the mag");

    return options;
  }




  Elements::ExitCode mainMethod(std::map<std::string, variable_value>& args) override {

    Elements::Logging logger = Elements::Logging::getLogger("ProjectCatalog");

    logger.info("#");
    logger.info("# Entering mainMethod()");
    logger.info("#");


    auto input_cat =  args["input-catalog"].as<std::string>();
      logger.info("Reading the catalog :" + input_cat);
      std::string id_column =  args["input-id-column"].as<std::string>();
      std::vector<std::string> flux_columns = args["input-flux-columns"].as<std::vector<std::string>>();
      std::vector<std::string> err_columns = args["input-flux-error-columns"].as<std::vector<std::string>>();


      std::vector<std::pair<std::string,std::pair< std::pair<std::string, std::string>,  std::pair<std::string, std::string>>>> color_mapping;
      for (unsigned int i=0; i<flux_columns.size()-1;++i){
        auto pair_1 = std::make_pair(flux_columns[i],err_columns[i]);
        auto pair_2 = std::make_pair(flux_columns[i+1],err_columns[i+1]);
        std::string name = flux_columns[i]+"/"+flux_columns[i+1];
        auto map = std::make_pair(name, std::make_pair(pair_1,pair_2));
        color_mapping.push_back(map);
      }

      // get the reader based on the extention
      std::unique_ptr<Euclid::Table::TableReader> reader {};
      if (input_cat.find(".fits") != std::string::npos || input_cat.find(".FITS") != std::string::npos){
          reader = Euclid::make_unique<Euclid::Table::FitsReader>(input_cat, true);
      } else {
          reader = Euclid::make_unique<Euclid::Table::AsciiReader>(input_cat);
      }
      auto table = reader->read();

      logger.info("create the colorAft_ptr ");
      // get the source catalog
      std::unique_ptr<Euclid::SourceCatalog::AttributeFromRow> colorAft_ptr {
        new Euclid::PHZ_SOMBiasCorrection::ColorAttributeFromRow {table.getColumnInfo(), color_mapping} };

      logger.info("create the attribute_from_table_vector ");
      std::vector<std::shared_ptr<Euclid::SourceCatalog::AttributeFromRow>> attribute_from_table_vector;

      attribute_from_table_vector.push_back( std::move(colorAft_ptr) );

      logger.info("Create catalog from Table ");
      Euclid::SourceCatalog::CatalogFromTable cft {table.getColumnInfo(), id_column, std::move(attribute_from_table_vector)};
      logger.info("Translate the Table ");
      Euclid::SourceCatalog::Catalog catalog = cft.createCatalog(table);

    auto input_som =  args["input-trained-SOM"].as<std::string>();
    logger.info("Reading the SOM from :" + input_som);
    std::ifstream bin_file_stream( input_som, std::ios::binary );
    auto som = Euclid::SOM::somBinaryImport<7>(bin_file_stream);

    logger.info("Computing to which cell the sources belong to:");


    std::vector<std::pair<unsigned int, unsigned int>> cell_atribution;
    std::vector<long> source_ids;
    for (auto& source : catalog){
      auto bmu_result = som.findBMU(source,
                                    Euclid::PHZ_SOMBiasCorrection::source_weight_func,
                                    Euclid::PHZ_SOMBiasCorrection::source_error_func);
      cell_atribution.push_back(std::make_pair(std::get<0>(bmu_result),std::get<1>(bmu_result)));
      source_ids.push_back(source.getId());
    }

    auto output_cell_som =  args["output-cell-catalog"].as<std::string>();
    logger.info("Writing cell attribution to :" + output_cell_som);
    Euclid::PHZ_SOMBiasCorrection::SourcesCellPersistance::WriteToFile(source_ids, cell_atribution, output_cell_som);


    logger.info("Stack the PDF into the cells:");
    //TODO once we have the pdfs




    logger.info("#");
    logger.info("# Exiting mainMethod()");
    logger.info("#");

    return Elements::ExitCode::OK;
  }

};

MAIN_FOR(ProjectCatalog)



