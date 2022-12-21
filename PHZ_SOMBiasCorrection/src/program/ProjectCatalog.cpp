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

#include <boost/program_options.hpp>
#include <fstream>
#include <map>
#include <string>
#include <utility>

#include "Configuration/CatalogConfig.h"
#include "Configuration/ConfigManager.h"
#include "Configuration/Utils.h"
#include "ElementsKernel/ProgramHeaders.h"
#include "PHZ_SOMBiasCorrection/AdditionalFunc.h"
#include "PHZ_SOMBiasCorrection/ArchiveFormat.h"
#include "PHZ_SOMBiasCorrection/FeatureCatalogConfig.h"
#include "PHZ_SOMBiasCorrection/ProjectCatalogConfig.h"
#include "PHZ_SOMBiasCorrection/SourceAttributes/Feature.h"
#include "PHZ_SOMBiasCorrection/SourceAttributes/ColorAttributeFromRow.h"
#include "PHZ_SOMBiasCorrection/SourcesCellPersistance.h"
#include "PHZ_SOMBiasCorrection/serializeSOMPdf.h"
#include "SOM/InitFunc.h"
#include "SOM/LearningRestraintFunc.h"
#include "SOM/NeighborhoodFunc.h"
#include "SOM/SOM.h"
#include "SOM/SOMProjector.h"
#include "SOM/SamplingPolicy.h"
#include "SOM/serialize.h"
#include "SourceCatalog/Attribute.h"
#include "SourceCatalog/AttributeFromRow.h"
#include "SourceCatalog/Catalog.h"
#include "SourceCatalog/CatalogFromTable.h"
#include "SourceCatalog/SourceAttributes/Pdf.h"
#include "SourceCatalog/SourceAttributes/TableRowAttribute.h"
#include "Table/AsciiReader.h"
#include "Table/CastVisitor.h"
#include "Table/FitsReader.h"
#include "Table/Row.h"
#include "Table/Table.h"
#include "Table/TableReader.h"

namespace po = boost::program_options;

using boost::program_options::options_description;
using boost::program_options::value;
using boost::program_options::variable_value;

static Elements::Logging logger =
    Elements::Logging::getLogger("ProjectCatalog");

static long config_manager_id = Euclid::Configuration::getUniqueManagerId();

static constexpr int min_size = 3;
static constexpr int max_size = 30;
static constexpr std::size_t chunk_size = 100000;

void project(Euclid::Configuration::ConfigManager& config_manager,
             std::map<std::string, variable_value>& /*args*/) {
  size_t feature_number =
      config_manager
          .getConfiguration<Euclid::PHZ_SOMBiasCorrection::FeatureCatalogConfig>()
          .getFeatureNumber();

  logger.info("Reading the input catalog");
  auto& catalog_config =
      config_manager.getConfiguration<Euclid::Configuration::CatalogConfig>();
  auto table_reader = catalog_config.getTableReader();
  auto catalog_converter = catalog_config.getTableToCatalogConverter();

  auto input_som =
      config_manager
          .getConfiguration<
              Euclid::PHZ_SOMBiasCorrection::ProjectCatalogConfig>()
          .getInputSOMFileName();
  logger.info("Reading the SOM from :" + input_som);
  logger.info("Opening the file");
  auto som = Euclid::PHZ_SOMBiasCorrection::somImport(input_som);
  if (som.getDimensions() != feature_number) {
    throw Elements::Exception()
        << "The number of feature " << feature_number
        << " is not compatible with the SOM dimension " << som.getDimensions();
  }

  logger.info("Computing to which cell the sources belong to:");
  std::vector<std::pair<unsigned int, unsigned int>> cell_atribution;
  std::vector<double> cell_distance;
  std::vector<Euclid::SourceCatalog::Source::id_type> source_ids;
  auto source_weight_functor =
      Euclid::PHZ_SOMBiasCorrection::SourceWeightFunctor();
  auto source_error_functor =
      Euclid::PHZ_SOMBiasCorrection::SourceErrorFunctor();

  std::size_t total = table_reader->rowsLeft(), done = 0;
  cell_atribution.reserve(total);
  cell_distance.reserve(total);
  source_ids.reserve(total);

  while (table_reader->hasMoreRows()) {
    auto read_next = std::min(chunk_size, table_reader->rowsLeft());
    auto catalog = catalog_converter(table_reader->read(read_next));
    for (auto& source : catalog) {
      auto bmu_result =
          som.findBMU(source, source_weight_functor, source_error_functor);
      cell_atribution.emplace_back(
          std::make_pair(std::get<0>(bmu_result), std::get<1>(bmu_result)));
      cell_distance.emplace_back(std::get<2>(bmu_result));
      source_ids.emplace_back(source.getId());
    }
    done += read_next;
    logger.info() << "Done " << done << " / " << total;
  }

  auto output_cell_som =
      config_manager
          .getConfiguration<
              Euclid::PHZ_SOMBiasCorrection::ProjectCatalogConfig>()
          .getOutputCatalogName();
  logger.info("Writing cell attribution to :" + output_cell_som);
  Euclid::PHZ_SOMBiasCorrection::SourcesCellPersistance::WriteToFile(
      source_ids, cell_atribution, cell_distance, output_cell_som);
}

class ProjectCatalog : public Elements::Program {
 public:
  options_description defineSpecificProgramOptions() override {
    auto& config_manager =
        Euclid::Configuration::ConfigManager::getInstance(config_manager_id);
    config_manager.registerConfiguration<
        Euclid::PHZ_SOMBiasCorrection::ProjectCatalogConfig>();
    return config_manager.closeRegistration();
  }

  Elements::ExitCode mainMethod(
      std::map<std::string, variable_value>& args) override {
    auto& config_manager =
        Euclid::Configuration::ConfigManager::getInstance(config_manager_id);
    config_manager.initialize(args);

    size_t feature_number =
        config_manager
            .getConfiguration<
                Euclid::PHZ_SOMBiasCorrection::FeatureCatalogConfig>()
            .getFeatureNumber();
    if (feature_number < min_size || feature_number > max_size) {
      throw Elements::Exception()
          << "The number of feature (" << feature_number
          << ") is not compatible with the expected number ([" << min_size
          << ";" << max_size << ")";
    }

    try {
      project(config_manager, args);
    } catch (const CCfits::FitsException& e) {
      logger.error() << e.message();
      return Elements::ExitCode::NOT_OK;
    }

    logger.info("#");
    logger.info("# Exiting mainMethod()");
    logger.info("#");

    return Elements::ExitCode::OK;
  }
};

MAIN_FOR(ProjectCatalog)
