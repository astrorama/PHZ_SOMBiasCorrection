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
 * @file tests/src/ConvertFormatConfig_test.cpp
 * @date 05/10/2022
 * @author dubathf
 */

#include <boost/test/unit_test.hpp>
#include <chrono>
#include <memory>
#include <string>
#include <vector>

#include "Configuration/ConfigManager.h"
#include "Configuration/Utils.h"
#include "ElementsKernel/Exception.h"
#include "ElementsKernel/Temporary.h"
#include "Table/AsciiWriter.h"
#include "Table/FitsWriter.h"
namespace fs = boost::filesystem;

#include "PHZ_SOMBiasCorrection/ConvertFormatConfig.h"

using namespace Euclid::Table;
using namespace Euclid::PHZ_SOMBiasCorrection;
namespace po = boost::program_options;

struct ConfigManager_fixture {
  long timestamp = Euclid::Configuration::getUniqueManagerId();

  Euclid::Configuration::ConfigManager& config_manager =
      Euclid::Configuration::ConfigManager::getInstance(timestamp);
};
//-----------------------------------------------------------------------------

BOOST_AUTO_TEST_SUITE(FeatureCatalogConfig_test)

//-----------------------------------------------------------------------------

BOOST_FIXTURE_TEST_CASE(getProgramOptions_test, ConfigManager_fixture) {
  // Given
  config_manager.registerConfiguration<ConvertFormatConfig>();

  // When
  auto options = config_manager.closeRegistration();

  // Then

  BOOST_CHECK_NO_THROW(options.find("input-trained-SOM", false));
  BOOST_CHECK_NO_THROW(options.find("output-trained-SOM", false));
}

//-----------------------------------------------------------------------------

BOOST_FIXTURE_TEST_CASE(initialize_access_not_initialized_test,
                        ConfigManager_fixture) {
  // Given
  config_manager.registerConfiguration<ConvertFormatConfig>();
  // When
  auto options = config_manager.closeRegistration();
  // Then
  BOOST_CHECK_THROW(config_manager.getConfiguration<ConvertFormatConfig>()
                        .getInputSOMFileName(),
                    Elements::Exception);
  BOOST_CHECK_THROW(config_manager.getConfiguration<ConvertFormatConfig>()
                        .getOutputSOMFileName(),
                    Elements::Exception);
}

BOOST_FIXTURE_TEST_CASE(initialize_test, ConfigManager_fixture) {
  // Given
  config_manager.registerConfiguration<ConvertFormatConfig>();
  auto options = config_manager.closeRegistration();

  std::string inputSom{"inputSOM.dat"};
  std::string outputSom{"outputSom.fits"};

  std::map<std::string, po::variable_value> options_map{};

  options_map["input-trained-SOM"].value() = boost::any(inputSom);
  options_map["output-trained-SOM"].value() = boost::any(outputSom);

  // When
  config_manager.initialize(options_map);

  // Then
  BOOST_CHECK(config_manager.getConfiguration<ConvertFormatConfig>()
                  .getInputSOMFileName() == inputSom);
  BOOST_CHECK(config_manager.getConfiguration<ConvertFormatConfig>()
                  .getOutputSOMFileName() == outputSom);
}

BOOST_FIXTURE_TEST_CASE(initialize_no_som_test, ConfigManager_fixture) {
  // Given
  config_manager.registerConfiguration<ConvertFormatConfig>();
  auto options = config_manager.closeRegistration();

  std::string outputSom{"outputSom.fits"};

  std::map<std::string, po::variable_value> options_map{};

  options_map["output-trained-SOM"].value() = boost::any(outputSom);

  // Then
  BOOST_CHECK_THROW(config_manager.initialize(options_map),
                    Elements::Exception);
}

BOOST_FIXTURE_TEST_CASE(initialize_no_out_test, ConfigManager_fixture) {
  // Given
  config_manager.registerConfiguration<ConvertFormatConfig>();
  auto options = config_manager.closeRegistration();

  std::string inputSom{"inputSOM.dat"};

  std::map<std::string, po::variable_value> options_map{};

  options_map["input-trained-SOM"].value() = boost::any(inputSom);

  // Then
  BOOST_CHECK_THROW(config_manager.initialize(options_map),
                    Elements::Exception);
}

BOOST_AUTO_TEST_SUITE_END()
