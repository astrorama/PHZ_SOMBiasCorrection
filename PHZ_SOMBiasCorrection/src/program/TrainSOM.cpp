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
 * @file src/program/TrainSOM.cpp
 * @date 07/05/17
 * @author fdubath
 */

#include <map>
#include <string>
#include <vector>
#include <cmath>
#include <fstream>

#include <boost/program_options.hpp>
#include "ElementsKernel/ProgramHeaders.h"

#include "PHZ_SOMBiasCorrection/AdditionalFunc.h"
#include "SOM/SOM.h"
#include "SOM/InitFunc.h"
#include "SOM/NeighborhoodFunc.h"
#include "SOM/LearningRestraintFunc.h"
#include "SOM/SamplingPolicy.h"
#include "SOM/SOMTrainer.h"
#include "SOM/serialize.h"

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


static Elements::Logging logger = Elements::Logging::getLogger("TrainSOM");







class TrainSOM : public Elements::Program {

public:

  options_description defineSpecificProgramOptions() override {

    options_description options {};
    options.add_options()("input-catalog", value<std::string>(), "Input catalog (ASCII file unless extension is .fits)");
    options.add_options()("output-trainded-SOM", value<std::string>(), "Output SOM file (output ASCII file unless the extension is .fits)");

    options.add_options()("map-grid-size-x", value<int>()->default_value(75), "Size of the map grid in x (default=75)");
    options.add_options()("map-grid-size-y", value<int>()->default_value(150), "Size of the map grid in y (default=150)");
    options.add_options()("training-iteration-nb", value<int>()->default_value(200000), "Number of iteration for the training (default=200000)");

    options.add_options()("input-id-column", value<std::string>()->default_value("ID"), "Input catalog Id column name (default 'ID')");
    options.add_options()("input-flux-columns", value<std::vector<std::string>>(), "Input catalog flux columns name, Colors are computed by taking difference between the seccessive mag");
    options.add_options()("input-flux-error-columns", value<std::vector<std::string>>(), "Input catalog flux error columns name, to be provided in the same order as the mag");

    return options;
  }

  Elements::ExitCode mainMethod(std::map<std::string, variable_value>& args) override {

    Elements::Logging logger = Elements::Logging::getLogger("TrainSOM");

    logger.info("#");
    logger.info("# Entering mainMethod()");
    logger.info("#");

    unsigned int x_grid_side = args["map-grid-size-x"].as<int>(); // x dimension of map
    unsigned int y_grid_side = args["map-grid-size-y"].as<int>(); // y dimension of map
    int nb_iteration = args["training-iteration-nb"].as<int>();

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


    logger.info("Creating the SOM");
    Euclid::SOM::SOM<7> som {x_grid_side, y_grid_side, Euclid::SOM::InitFunc::uniformRandom(0, 1)};

    logger.info("Training the map");

    Euclid::SOM::SOMTrainer trainer { Euclid::SOM::NeighborhoodFunc::kohonen(x_grid_side, y_grid_side,3), Euclid::PHZ_SOMBiasCorrection::powerDecay(0.5)};


    trainer.train(som,
                  nb_iteration,
                  catalog.begin(),
                  catalog.end(),
                  Euclid::PHZ_SOMBiasCorrection::source_weight_func,
                  Euclid::SOM::SamplingPolicy::bootstrapFactory(catalog.begin()));


    auto output_som_file =  args["output-trainded-SOM"].as<std::string>();
    logger.info("Save the SOM to :" + output_som_file);

    {
      std::ofstream output( output_som_file, std::ios::binary );
      Euclid::SOM::somBinaryExport(output, som);
    }

    logger.info("#");
    logger.info("# Exiting mainMethod()");
    logger.info("#");

    return Elements::ExitCode::OK;
  }

};

MAIN_FOR(TrainSOM)



