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
 * @file src/program/ComputeSomMeanSpecZ.cpp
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
#include "PHZ_SOMBiasCorrection/ComputeSomMeanSpecZConfig.h"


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
#include "SourceCatalog/SourceAttributes/Pdf.h"
#include "PHZ_SOMBiasCorrection/SourceAttributes/Color.h"
#include "PHZ_SOMBiasCorrection/SourceAttributes/ColorAttributeFromRow.h"
#include "PHZ_SOMBiasCorrection/ColorCatalogConfig.h"
#include "PHZ_SOMBiasCorrection/serializeSOMPdf.h"
#include "PHZ_SOMBiasCorrection/ArchiveFormat.h"

#include "Table/TableReader.h"
#include "Table/AsciiReader.h"
#include "Table/FitsReader.h"
#include "Table/CastVisitor.h"
#include <utility>

namespace po = boost::program_options;

using boost::program_options::options_description;
using boost::program_options::variable_value;
using boost::program_options::value;

/**
 * @brief logger to report to the user
 */
static Elements::Logging logger = Elements::Logging::getLogger("ComputeSomMeanSpecZ");

/**
 * @brief unique Id of the config manager to be used by the executable
 */
static long config_manager_id = Euclid::Configuration::getUniqueManagerId();

/**
 * @brief minimal number of colors for the SOM
 */
static constexpr int min_size = 3;

/**
 * @brief maximal number of colors for the SOM
 */
static constexpr int max_size = 30;

/**
 * @brief COmpute the MeanSpecZ
 *
 * @details
 *   - Load the SOM model,
 *   - Read the input catalog
 *   - Project input sources into SOM's cells
 *   - store Spec Z into the corresponding sources in the cells
 *   - compute the mean specZ per cell
 *   - output the results
 */
template <int ND>
void compute(Euclid::Configuration::ConfigManager& config_manager, std::map<std::string, variable_value>&) {
    auto input_som =  config_manager.getConfiguration<Euclid::PHZ_SOMBiasCorrection::ComputeSomMeanSpecZConfig>().getInputSOMFileName();
    auto format = Euclid::PHZ_SOMBiasCorrection::guessSOMFormat(input_som);
    logger.info("Reading the SOM from :" + input_som);
    auto som = Euclid::PHZ_SOMBiasCorrection::somImport<ND>(input_som);

    logger.info("Reading the input catalog");
    auto catalog = config_manager.getConfiguration<Euclid::Configuration::CatalogConfig>().readAsCatalog();

    logger.info("Computing to which cell the sources belong to:");
    std::vector<std::pair<unsigned int, unsigned int>> cell_atribution;
    auto source_weight_functor = Euclid::PHZ_SOMBiasCorrection::SourceWeightFunctor<std::array<double, ND>>();
    auto source_error_functor = Euclid::PHZ_SOMBiasCorrection::SourceErrorFunctor<std::array<double, ND>>();
    std::vector<Euclid::SourceCatalog::Source::id_type> source_ids;
    for (auto& source : catalog){
      auto bmu_result = som.findBMU(source,
                                    source_weight_functor,
                                    source_error_functor);
      cell_atribution.push_back(std::make_pair(std::get<0>(bmu_result),std::get<1>(bmu_result)));
      source_ids.push_back(source.getId());
    }

    logger.info("Compute the mean spec Z into the cells:");
    auto projected_grid = Euclid::SOM::SOMProjector::project<std::pair<double,double>>(som,
                                                             catalog.begin(),
                                                             catalog.end(),
                                                             source_weight_functor,
                                                             source_error_functor,
                                                             Euclid::PHZ_SOMBiasCorrection::specZAdder,
                                                             std::make_pair(0., 0.));

    auto output_name = config_manager.getConfiguration<Euclid::PHZ_SOMBiasCorrection::ComputeSomMeanSpecZConfig>().getOutputSpecZCatalogName();
    logger.info("Save the  mean spec Z to :" + output_name);
    Euclid::PHZ_SOMBiasCorrection::specZGridFitsExport(output_name, projected_grid);


}

template <int N>
void populateMap(std::map<int, std::function<void(Euclid::Configuration::ConfigManager&, std::map<std::string, variable_value>&)>>& map) {
  map[N] = compute<N>;
  populateMap<N-1>(map);
}

template<>
void populateMap<min_size>(std::map<int, std::function<void(Euclid::Configuration::ConfigManager&, std::map<std::string, variable_value>&)>>&) {}


class ComputeSomMeanSpecZ : public Elements::Program {

public:

  options_description defineSpecificProgramOptions() override {
    auto& config_manager = Euclid::Configuration::ConfigManager::getInstance(config_manager_id);
    config_manager.registerConfiguration<Euclid::PHZ_SOMBiasCorrection::ComputeSomMeanSpecZConfig>();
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

MAIN_FOR(ComputeSomMeanSpecZ)



