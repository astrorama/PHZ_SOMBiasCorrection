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

#include "Configuration/Utils.h"
#include "Configuration/ConfigManager.h"
#include "Configuration/CatalogConfig.h"
#include "PHZ_SOMBiasCorrection/ProjectCatalogConfig.h"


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

#include "SourceCatalog/SourceAttributes/TableRowAttribute.h"
#include "SourceCatalog/Attribute.h"
#include "SourceCatalog/Catalog.h"
#include "SourceCatalog/CatalogFromTable.h"
#include "SourceCatalog/SourceAttributes/Pdf.h"
#include "PHZ_SOMBiasCorrection/SourceAttributes/Color.h"
#include "PHZ_SOMBiasCorrection/SourceAttributes/ColorAttributeFromRow.h"
#include "PHZ_SOMBiasCorrection/serializeSOMPdf.h"
#include "PHZ_SOMBiasCorrection/ColorCatalogConfig.h"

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

static long config_manager_id = Euclid::Configuration::getUniqueManagerId();



static constexpr int min_size = 3;
static constexpr int max_size = 30;

template <int ND>
void project(Euclid::Configuration::ConfigManager& config_manager,
             std::map<std::string, variable_value>& /*args*/) {

  logger.info("Reading the input catalog");
  auto catalog = config_manager.getConfiguration<Euclid::Configuration::CatalogConfig>().readAsCatalog();

  auto input_som =  config_manager.getConfiguration<Euclid::PHZ_SOMBiasCorrection::ProjectCatalogConfig>().getInputSOMFileName();
  logger.info("Reading the SOM from :" + input_som);
  std::ifstream bin_file_stream(input_som, std::ios::binary);
  logger.info("Opening the file");
  auto som = Euclid::SOM::somBinaryImport<ND>(bin_file_stream);

  logger.info("Computing to which cell the sources belong to:");
  std::vector<std::pair<unsigned int, unsigned int>> cell_atribution;
  std::vector<Euclid::SourceCatalog::Source::id_type> source_ids;
  auto source_weight_functor = Euclid::PHZ_SOMBiasCorrection::SourceWeightFunctor<std::array<double, ND>>();
  auto source_error_functor = Euclid::PHZ_SOMBiasCorrection::SourceErrorFunctor<std::array<double, ND>>();

  for (auto& source : catalog) {
    auto bmu_result = som.findBMU(source,
                                  source_weight_functor,
                                  source_error_functor);
    cell_atribution.push_back(std::make_pair(std::get<0>(bmu_result), std::get<1>(bmu_result)));
    source_ids.push_back(source.getId());
  }

  auto output_cell_som = config_manager.getConfiguration<Euclid::PHZ_SOMBiasCorrection::ProjectCatalogConfig>().getOutputCatalogName();
  logger.info("Writing cell attribution to :" + output_cell_som);
  Euclid::PHZ_SOMBiasCorrection::SourcesCellPersistance::WriteToFile(source_ids, cell_atribution, output_cell_som);


  auto flag_col_name = config_manager.getConfiguration<Euclid::PHZ_SOMBiasCorrection::ProjectCatalogConfig>().getFlagColumnName();
  if (flag_col_name.size() != 0) {
    logger.info("A flag column is defined: filter the data");
    std::vector<Euclid::SourceCatalog::Source> source_vector;

    for (auto& source : catalog) {
      auto flag_cell = source.getAttribute<Euclid::SourceCatalog::TableRowAttribute>()->getRow()[flag_col_name];
      int flag_value = boost::apply_visitor(Euclid::Table::CastVisitor<int>{}, flag_cell);
      if (flag_value != 0) {
        source_vector.push_back(source);
      }
    }

    catalog = Euclid::SourceCatalog::Catalog{source_vector};
  }

  logger.info("Stack the PDF into the cells:");
  auto pdf_size = catalog.begin()->getAttribute<Euclid::SourceCatalog::Pdf<double>>()->getPdf("PDZ").size();
  auto projected_grid = Euclid::SOM::SOMProjector::project<std::vector<double>>(som,
                                                           catalog.begin(),
                                                           catalog.end(),
                                                           source_weight_functor,
                                                           source_error_functor,
                                                           Euclid::PHZ_SOMBiasCorrection::adder,
                                                           std::vector<double>(pdf_size, 0.));

  auto output_pdf_cell = config_manager.getConfiguration<Euclid::PHZ_SOMBiasCorrection::ProjectCatalogConfig>().getOutputCellPDZName();
  logger.info("Save the stacked pdf to :" + output_pdf_cell);
  Euclid::PHZ_SOMBiasCorrection::pdfGridFitsExport(output_pdf_cell, projected_grid);
}

template <int N>
void populateMap(std::map<int, std::function<void(Euclid::Configuration::ConfigManager&, std::map<std::string, variable_value>&)>>& map) {
  map[N] = project<N>;
  populateMap<N-1>(map);
}

template<>
void populateMap<min_size>(std::map<int, std::function<void(Euclid::Configuration::ConfigManager&, std::map<std::string, variable_value>&)>>&) {}


class ProjectCatalog : public Elements::Program {

public:

  options_description defineSpecificProgramOptions() override {
    auto& config_manager = Euclid::Configuration::ConfigManager::getInstance(config_manager_id);
    config_manager.registerConfiguration<Euclid::PHZ_SOMBiasCorrection::ProjectCatalogConfig>();
    return config_manager.closeRegistration();
  }

  Elements::ExitCode mainMethod(std::map<std::string, variable_value>& args) override {
    auto& config_manager = Euclid::Configuration::ConfigManager::getInstance(config_manager_id);
    config_manager.initialize(args);

    size_t  color_number = config_manager.getConfiguration<Euclid::PHZ_SOMBiasCorrection::ColorCatalogConfig>().getColorNumber();
    if (color_number < min_size || color_number > max_size) {
         throw Elements::Exception() << "The number of colors (" << color_number
                                     << ") is not compatible with the expected number (["
                                     << min_size <<";"<< max_size << ")";
    }

    std::map<int, std::function<void(Euclid::Configuration::ConfigManager&, std::map<std::string, variable_value>&)>> func_map {};
    populateMap<max_size>(func_map);

    func_map.at(color_number)(config_manager, args);

    logger.info("#");
    logger.info("# Exiting mainMethod()");
    logger.info("#");

    return Elements::ExitCode::OK;
  }

};

MAIN_FOR(ProjectCatalog)



