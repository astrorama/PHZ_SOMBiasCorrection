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
 * @file tests/src/ProjectCatalogConfig_test.cpp
 * @date 26/06/2020
 * @author dubathf
 */

#include <boost/test/unit_test.hpp>
#include <memory>
#include <string>
#include <vector>
#include "ElementsKernel/Exception.h"

#include <chrono>
#include "Configuration/ConfigManager.h"
#include "Configuration/Utils.h"


#include "PHZ_SOMBiasCorrection/ProjectCatalogConfig.h"

using namespace Euclid::PHZ_SOMBiasCorrection;
namespace po = boost::program_options;



struct ConfigManager_fixture {

  long timestamp = Euclid::Configuration::getUniqueManagerId();

  Euclid::Configuration::ConfigManager& config_manager =
                      Euclid::Configuration::ConfigManager::getInstance(timestamp);
};
//-----------------------------------------------------------------------------

BOOST_AUTO_TEST_SUITE (ColorCatalogConfig_test)

//-----------------------------------------------------------------------------

BOOST_FIXTURE_TEST_CASE(getProgramOptions_test, ConfigManager_fixture) {
  // Given
   config_manager.registerConfiguration<ProjectCatalogConfig>();

   // When
   auto options = config_manager.closeRegistration();

   // Then


  BOOST_CHECK_NO_THROW(options.find("input-trained-SOM", false));
  BOOST_CHECK_NO_THROW(options.find("output-cell-catalog", false));
  BOOST_CHECK_NO_THROW(options.find("color-definition", false));
  BOOST_CHECK_NO_THROW(options.find("default-error", false));



}

//-----------------------------------------------------------------------------

BOOST_FIXTURE_TEST_CASE(initialize_access_not_initialized_test, ConfigManager_fixture) {
  // Given
  config_manager.registerConfiguration<ProjectCatalogConfig>();
  // When
  auto options = config_manager.closeRegistration();
  // Then
  BOOST_CHECK_THROW(config_manager.getConfiguration<ProjectCatalogConfig>().getInputSOMFileName(), Elements::Exception);
  BOOST_CHECK_THROW(config_manager.getConfiguration<ProjectCatalogConfig>().getOutputCatalogName(), Elements::Exception);

}

/*
BOOST_FIXTURE_TEST_CASE(initialize_missing__test, ConfigManager_fixture) {
  // Given
  config_manager.registerConfiguration<ColorCatalogConfig>();
  auto options = config_manager.closeRegistration();

  // When
  std::map<std::string, po::variable_value> options_map {};

  //options_map["color-definition"].value() = boost::any("Name, Flux1, Flux2,");
  // Then
  BOOST_CHECK_THROW(config_manager.initialize(options_map), Elements::Exception);


}*/





BOOST_AUTO_TEST_SUITE_END ()


