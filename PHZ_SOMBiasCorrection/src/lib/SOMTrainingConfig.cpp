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

#include <boost/algorithm/string.hpp>
#include <map>
#include <string>
#include <vector>
#include "ElementsKernel/Logging.h"
#include "Configuration/CatalogConfig.h"
#include "PHZ_SOMBiasCorrection/SOMTrainingConfig.h"
#include "PHZ_SOMBiasCorrection/FeatureCatalogConfig.h"


namespace po = boost::program_options;
namespace fs = boost::filesystem;

namespace Euclid {
namespace PHZ_SOMBiasCorrection {

static Elements::Logging logger = Elements::Logging::getLogger("SOMTrainingConfig");


static const std::string OUTPUT_TRAINED_SOM {"output-trained-SOM"};
static const std::string SOM_GRID_SIZE_X {"som-grid-size-x"};
static const std::string SOM_GRID_SIZE_Y {"som-grid-size-y"};
static const std::string TRAINING_ITERATION_NUMBER {"training-iteration-nb"};

SOMTrainingConfig::SOMTrainingConfig(long manager_id) : Configuration(manager_id) {
  auto& manager = Euclid::Configuration::ConfigManager::getInstance(manager_id);
  manager.registerConfiguration<FeatureCatalogConfig>();
  manager.registerDependency<Euclid::Configuration::CatalogConfig, SOMTrainingConfig >();
}

auto SOMTrainingConfig::getProgramOptions() -> std::map<std::string, OptionDescriptionList> {
  return {{"Training SOM options", {
      {OUTPUT_TRAINED_SOM.c_str(), po::value<std::string>()->default_value(std::string{}, ""),
          "Output SOM file"},
      {SOM_GRID_SIZE_X.c_str(), po::value<int>()->default_value(75),
          "Size of the map grid in x (default=75)"},
      {SOM_GRID_SIZE_Y.c_str(), po::value<int>()->default_value(150),
          "Size of the map grid in y (default=150)"},
      {TRAINING_ITERATION_NUMBER.c_str(), po::value<int>()->default_value(200000),
          "Number of iteration for the training (default=200000)"}
    }}};
}

void SOMTrainingConfig::initialize(const UserValues& args) {

  if ( args.find(OUTPUT_TRAINED_SOM) != args.end() ) {
    m_output_som_file = args.at(OUTPUT_TRAINED_SOM).as<std::string>();
  }
  if (m_output_som_file.size()==0){
    throw Elements::Exception() << "missing value for argument "<<OUTPUT_TRAINED_SOM;
  }

  if ( args.find(SOM_GRID_SIZE_X) != args.end() ) {
    m_x_dim = args.at(SOM_GRID_SIZE_X).as<int>();
  }
  if (m_x_dim==0){
    throw Elements::Exception() << "missing value for argument "<<SOM_GRID_SIZE_X;
  }

  if ( args.find(SOM_GRID_SIZE_Y) != args.end() ) {
    m_y_dim = args.at(SOM_GRID_SIZE_Y).as<int>();
  }
  if (m_y_dim==0){
   throw Elements::Exception() << "missing value for argument "<<SOM_GRID_SIZE_Y;
  }

  if ( args.find(TRAINING_ITERATION_NUMBER) != args.end() ) {
    m_iteration_number = args.at(TRAINING_ITERATION_NUMBER).as<int>();
  }
  if (m_iteration_number==0){
   throw Elements::Exception() << "missing value for argument "<<TRAINING_ITERATION_NUMBER;
  }
}


unsigned int SOMTrainingConfig::getXDim() const{
  if (getCurrentState() < State::INITIALIZED) {
      throw Elements::Exception() << "getXDim() call to uninitialized SOMTrainingConfig";
  }
  return m_x_dim;
}
unsigned int SOMTrainingConfig::getYDim() const{
  if (getCurrentState() < State::INITIALIZED) {
      throw Elements::Exception() << "getYDim() call to uninitialized SOMTrainingConfig";
  }
  return m_y_dim;
}
unsigned int SOMTrainingConfig::getIterationNumber() const{
  if (getCurrentState() < State::INITIALIZED) {
      throw Elements::Exception() << "getIterationNumber() call to uninitialized SOMTrainingConfig";
  }
  return m_iteration_number;
}
std::string SOMTrainingConfig::getOutputFileName() const{
  if (getCurrentState() < State::INITIALIZED) {
      throw Elements::Exception() << "getOutputFileName() call to uninitialized SOMTrainingConfig";
  }
  return m_output_som_file;
}


} // Configuration namespace
} // Euclid namespace



