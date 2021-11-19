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
 * @file src/program/ConvertFormat.cpp
 * @date 19/11/2021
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
#include "PHZ_SOMBiasCorrection/ConvertFormatConfig.h"

#include "SOM/SOM.h"
#include "SOM/InitFunc.h"
#include "SOM/NeighborhoodFunc.h"
#include "SOM/LearningRestraintFunc.h"
#include "SOM/SamplingPolicy.h"
#include "SOM/serialize.h"
#include "SOM/SOMProjector.h"
#include "Table/Table.h"
#include "Table/Row.h"
#include "PHZ_SOMBiasCorrection/ArchiveFormat.h"


namespace po = boost::program_options;

using boost::program_options::options_description;
using boost::program_options::variable_value;
using boost::program_options::value;


static Elements::Logging logger = Elements::Logging::getLogger("ConvertFormat");

static long config_manager_id = Euclid::Configuration::getUniqueManagerId();


static constexpr int min_size = 3;
static constexpr int max_size = 30;


template <int ND>
void convert(std::string input_path, std::string output_path) {
	auto som = Euclid::PHZ_SOMBiasCorrection::somImport<ND>(input_path);
	logger.info("Reading the SOM from :" + input_path);
    logger.info("Writing the SOM to :" + output_path);
    Euclid::PHZ_SOMBiasCorrection::somExport(output_path, som);
}


template <int N>
void populateMap(std::map<int, std::function<void(std::string, std::string)>>& map) {
  map[N] = convert<N>;
  populateMap<N-1>(map);
}

template<>
void populateMap<min_size>(std::map<int, std::function<void(std::string, std::string)>>&) {}


class ConvertFormat : public Elements::Program {

public:

  options_description defineSpecificProgramOptions() override {
    auto& config_manager = Euclid::Configuration::ConfigManager::getInstance(config_manager_id);
    config_manager.registerConfiguration<Euclid::PHZ_SOMBiasCorrection::ConvertFormatConfig>();
    return config_manager.closeRegistration();
  }

  Elements::ExitCode mainMethod(std::map<std::string, variable_value>& args) override {
    auto& config_manager = Euclid::Configuration::ConfigManager::getInstance(config_manager_id);
    config_manager.initialize(args);

    auto input_som =  config_manager.getConfiguration<Euclid::PHZ_SOMBiasCorrection::ConvertFormatConfig>().getInputSOMFileName();
    auto output_som =  config_manager.getConfiguration<Euclid::PHZ_SOMBiasCorrection::ConvertFormatConfig>().getOutputSOMFileName();

    std::map<int, std::function<void(std::string, std::string)>> func_map {};
    populateMap<max_size>(func_map);

    for (int nb_color=min_size; nb_color<=max_size; ++nb_color){
    	try {
		    func_map.at(nb_color)(input_som, output_som);
    	    return Elements::ExitCode::OK;
    	} catch(...) {}
    }

    logger.error("Not a compatible number of color!");
    return Elements::ExitCode::NOT_OK;
  }

};

MAIN_FOR(ConvertFormat)



