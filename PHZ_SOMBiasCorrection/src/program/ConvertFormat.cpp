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

#include <fstream>
#include <map>
#include <string>

#include "ElementsKernel/ProgramHeaders.h"
#include <boost/program_options.hpp>

#include "Configuration/CatalogConfig.h"
#include "Configuration/ConfigManager.h"
#include "Configuration/Utils.h"
#include "PHZ_SOMBiasCorrection/ConvertFormatConfig.h"

#include "PHZ_SOMBiasCorrection/ArchiveFormat.h"
#include "SOM/InitFunc.h"
#include "SOM/LearningRestraintFunc.h"
#include "SOM/NeighborhoodFunc.h"
#include "SOM/SOM.h"
#include "SOM/SOMProjector.h"
#include "SOM/SamplingPolicy.h"
#include "SOM/serialize.h"
#include "Table/Row.h"
#include "Table/Table.h"

namespace po = boost::program_options;

using boost::program_options::options_description;
using boost::program_options::value;
using boost::program_options::variable_value;

static Elements::Logging logger = Elements::Logging::getLogger("ConvertFormat");

static long config_manager_id = Euclid::Configuration::getUniqueManagerId();


void convert(std::string input_path, std::string output_path) {
  auto som = Euclid::PHZ_SOMBiasCorrection::somImport(input_path);
  logger.info("Reading the SOM from :" + input_path);
  logger.info("Writing the SOM to :" + output_path);
  Euclid::PHZ_SOMBiasCorrection::somExport(output_path, som);
}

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

    auto input_som  = config_manager.getConfiguration<Euclid::PHZ_SOMBiasCorrection::ConvertFormatConfig>().getInputSOMFileName();
    auto output_som = config_manager.getConfiguration<Euclid::PHZ_SOMBiasCorrection::ConvertFormatConfig>().getOutputSOMFileName();

    convert(input_som, output_som);
    return Elements::ExitCode::OK;
  }
};

MAIN_FOR(ConvertFormat)
