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
#include "PHZ_SOMBiasCorrection/ConvertFormatConfig.h"



namespace po = boost::program_options;
namespace fs = boost::filesystem;

namespace Euclid {
namespace PHZ_SOMBiasCorrection {

static Elements::Logging logger = Elements::Logging::getLogger("ConvertFormatConfig");


static const std::string INPUT_TRAINED_SOM {"input-trained-SOM"};
static const std::string OUTPUT_TRAINED_SOM {"output-trained-SOM"};


ConvertFormatConfig::ConvertFormatConfig(long manager_id) : Configuration(manager_id) {
  auto& manager = Euclid::Configuration::ConfigManager::getInstance(manager_id);
}

auto ConvertFormatConfig::getProgramOptions() -> std::map<std::string, OptionDescriptionList> {
  return {{"Convert SOM format options", {
      {INPUT_TRAINED_SOM.c_str(), po::value<std::string>()->default_value(std::string{}, ""),
          "Input SOM file"},
      {OUTPUT_TRAINED_SOM.c_str(), po::value<std::string>()->default_value(std::string{}, ""),
          "Output SOM file"}
    }}};
}


void ConvertFormatConfig::initialize(const UserValues& args) {
  if ( args.find(INPUT_TRAINED_SOM) != args.end() ) {
    m_input_som_file = args.at(INPUT_TRAINED_SOM).as<std::string>();
  }

  if (m_input_som_file.size()==0){
    throw Elements::Exception() << "missing value for argument "<<INPUT_TRAINED_SOM;
  }

  if ( args.find(OUTPUT_TRAINED_SOM) != args.end() ) {
	  m_output_som_file = args.at(OUTPUT_TRAINED_SOM).as<std::string>();
  }

  if (m_output_som_file.size()==0){
    throw Elements::Exception() << "missing value for argument "<<OUTPUT_TRAINED_SOM;
  }

}


std::string ConvertFormatConfig::getInputSOMFileName() const{
  if (getCurrentState() < State::INITIALIZED) {
      throw Elements::Exception() << "getInputSOMFileName() call to uninitialized ConvertFormatConfig";
  }
  return  m_input_som_file;
}

std::string ConvertFormatConfig::getOutputSOMFileName() const{
  if (getCurrentState() < State::INITIALIZED) {
      throw Elements::Exception() << "getOutputSOMFileName() call to uninitialized ConvertFormatConfig";
  }
  return  m_output_som_file;
}


} // Configuration namespace
} // Euclid namespace



