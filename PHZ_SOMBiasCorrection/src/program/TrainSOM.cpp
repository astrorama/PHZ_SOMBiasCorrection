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
#include <fstream>

#include <boost/program_options.hpp>
#include "ElementsKernel/ProgramHeaders.h"
#include "ElementsKernel/Exception.h"

#include "Configuration/Utils.h"
#include "Configuration/ConfigManager.h"
#include "Configuration/CatalogConfig.h"
#include "PHZ_SOMBiasCorrection/SOMTrainingConfig.h"
#include "PHZ_SOMBiasCorrection/ColorCatalogConfig.h"

#include "PHZ_SOMBiasCorrection/AdditionalFunc.h"
#include "SOM/SOM.h"
#include "SOM/InitFunc.h"
#include "SOM/NeighborhoodFunc.h"
#include "SOM/LearningRestraintFunc.h"
#include "SOM/SamplingPolicy.h"
#include "SOM/SOMTrainer.h"
#include "SOM/serialize.h"

#include "SourceCatalog/Catalog.h"

#include <utility>


namespace po = boost::program_options;

using boost::program_options::options_description;
using boost::program_options::variable_value;
using boost::program_options::value;


static Elements::Logging logger = Elements::Logging::getLogger("TrainSOM");
static long config_manager_id = Euclid::Configuration::getUniqueManagerId();


static constexpr int min_size = 3;
static constexpr int max_size = 30;

template <int ND>
void trainSom(Euclid::Configuration::ConfigManager& config_manager, std::map<std::string, variable_value>&) {
  auto catalog = config_manager.getConfiguration<Euclid::Configuration::CatalogConfig>().readAsCatalog();

  logger.info("Creating the SOM");
  auto x_grid_side = config_manager.getConfiguration<Euclid::PHZ_SOMBiasCorrection::SOMTrainingConfig>().getXDim();
  auto y_grid_side = config_manager.getConfiguration<Euclid::PHZ_SOMBiasCorrection::SOMTrainingConfig>().getYDim();
  Euclid::SOM::SOM<ND> som {x_grid_side, y_grid_side, Euclid::SOM::InitFunc::uniformRandom(0, 1)};

  logger.info("Training the map");
  auto nb_iteration = config_manager.getConfiguration<Euclid::PHZ_SOMBiasCorrection::SOMTrainingConfig>().getIterationNumber();
  Euclid::SOM::SOMTrainer trainer{Euclid::SOM::NeighborhoodFunc::kohonen(x_grid_side, y_grid_side,3),
                                  Euclid::PHZ_SOMBiasCorrection::powerDecay(0.5)};
  auto source_weight_functor = Euclid::PHZ_SOMBiasCorrection::SourceWeightFunctor<std::array<double, ND>>();
  trainer.train(som,
               nb_iteration,
               catalog.begin(),
               catalog.end(),
               source_weight_functor,
               Euclid::SOM::SamplingPolicy::bootstrapFactory(catalog.begin()));


  auto output_som_file = config_manager.getConfiguration<Euclid::PHZ_SOMBiasCorrection::SOMTrainingConfig>().getOutputFileName();
  logger.info("Saving SOM to file :" + output_som_file);
  std::ofstream output(output_som_file, std::ios::binary);
  Euclid::SOM::somBinaryExport(output, som);
}

template <int N>
void populateMap(std::map<int, std::function<void(Euclid::Configuration::ConfigManager&, std::map<std::string, variable_value>&)>>& map) {
  map[N] = trainSom<N>;
  populateMap<N-1>(map);
}

template<>
void populateMap<min_size>(std::map<int, std::function<void(Euclid::Configuration::ConfigManager&, std::map<std::string, variable_value>&)>>&) {}



class TrainSOM : public Elements::Program {

public:

  options_description defineSpecificProgramOptions() override {
    auto& config_manager = Euclid::Configuration::ConfigManager::getInstance(config_manager_id);
    config_manager.registerConfiguration<Euclid::PHZ_SOMBiasCorrection::SOMTrainingConfig>();
    return config_manager.closeRegistration();
  }

  Elements::ExitCode mainMethod(std::map<std::string, variable_value>& args) override {
    Elements::Logging logger = Elements::Logging::getLogger("TrainSOM");

    auto& config_manager = Euclid::Configuration::ConfigManager::getInstance(config_manager_id);
    config_manager.initialize(args);

    size_t  color_number = config_manager.getConfiguration<Euclid::PHZ_SOMBiasCorrection::ColorCatalogConfig>().getColorNumber();
    try {
        if (color_number < min_size || color_number > max_size) {
           throw Elements::Exception() << "The number of colors (" << color_number
                                       << ") is not compatible with the expected number (["
                                       << min_size <<";"<< max_size << ")";
        }

        std::map<int, std::function<void(Euclid::Configuration::ConfigManager&, std::map<std::string, variable_value>&)>> func_map {};
  
        populateMap<max_size>(func_map);

        func_map.at(color_number)(config_manager, args);
    } catch (const Elements::Exception& e) {
        logger.error()<<e.what();
    }
    logger.info("#");
    logger.info("# Exiting mainMethod()");
    logger.info("#");

    return Elements::ExitCode::OK;
  }

};

MAIN_FOR(TrainSOM)



