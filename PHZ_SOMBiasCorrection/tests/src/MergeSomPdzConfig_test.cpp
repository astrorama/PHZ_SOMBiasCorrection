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
 * @file tests/src/MergeSomPdzConfig_test.cpp
 * @date 26/06/2020
 * @author dubathf
 */

#include "PHZ_SOMBiasCorrection/MergeSomPdzConfig.h"

#include <boost/test/unit_test.hpp>
#include <chrono>
#include <fstream>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "Configuration/ConfigManager.h"
#include "Configuration/Utils.h"
#include "ElementsKernel/Exception.h"
#include "ElementsKernel/Temporary.h"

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
  config_manager.registerConfiguration<MergeSomPdzConfig>();

  // When
  auto options = config_manager.closeRegistration();

  // Then
  BOOST_CHECK_NO_THROW(options.find("input-som-pdz-file-list", false));
  BOOST_CHECK_NO_THROW(options.find("output-som-pdz", false));
}

//-----------------------------------------------------------------------------

BOOST_FIXTURE_TEST_CASE(initialize_access_not_initialized_test,
                        ConfigManager_fixture) {
  // Given
  config_manager.registerConfiguration<MergeSomPdzConfig>();
  // When
  auto options = config_manager.closeRegistration();
  // Then
  BOOST_CHECK_THROW(config_manager.getConfiguration<MergeSomPdzConfig>()
                        .getInputSOMPDZfiles(),
                    Elements::Exception);
  BOOST_CHECK_THROW(config_manager.getConfiguration<MergeSomPdzConfig>()
                        .getOutputSOMPDZName(),
                    Elements::Exception);
}

//-----------------------------------------------------------------------
BOOST_FIXTURE_TEST_CASE(read_json_test, ConfigManager_fixture) {
  std::string json = "{\"Name_1\", \"Name_2\"}";

  Elements::TempDir temp_dir{};
  std::string filename{"list.json"};
  std::string absolute_filename = temp_dir.path().string() + "/" + filename;
  std::ofstream myfile;
  myfile.open(absolute_filename);
  myfile << json;
  myfile.close();

  auto elems = MergeSomPdzConfig::readJson(absolute_filename);
  BOOST_CHECK(elems.size() == 2);
  BOOST_CHECK(elems[0] == "Name_1");
  BOOST_CHECK(elems[1] == "Name_2");
}

//-----------------------------------------------------------------------
BOOST_FIXTURE_TEST_CASE(initialize_test, ConfigManager_fixture) {
  std::string json = "{\"Name_1\", \"Name_2\"}";

  std::string out{"out.file"};
  Elements::TempDir temp_dir{};
  std::string filename{"list.json"};
  std::string absolute_filename = temp_dir.path().string() + "/" + filename;
  std::ofstream myfile;
  myfile.open(absolute_filename);
  myfile << json;
  myfile.close();

  config_manager.registerConfiguration<MergeSomPdzConfig>();
  auto options = config_manager.closeRegistration();

  std::map<std::string, po::variable_value> options_map{};
  options_map["input-som-pdz-file-list"].value() =
      boost::any(absolute_filename);
  options_map["output-som-pdz"].value() = boost::any(out);

  BOOST_CHECK_NO_THROW(config_manager.initialize(options_map));

  BOOST_CHECK(config_manager.getConfiguration<MergeSomPdzConfig>()
                  .getInputSOMPDZfiles()
                  .size() == 2);
  BOOST_CHECK(config_manager.getConfiguration<MergeSomPdzConfig>()
                  .getInputSOMPDZfiles()[0] == "Name_1");
  BOOST_CHECK(config_manager.getConfiguration<MergeSomPdzConfig>()
                  .getInputSOMPDZfiles()[1] == "Name_2");
  BOOST_CHECK(config_manager.getConfiguration<MergeSomPdzConfig>()
                  .getOutputSOMPDZName() == out);
}

//-----------------------------------------------------------------------
BOOST_FIXTURE_TEST_CASE(initialize_no_out_test, ConfigManager_fixture) {
  std::string json = "{\"Name_1\", \"Name_2\"}";

  std::string out{""};
  Elements::TempDir temp_dir{};
  std::string filename{"list.json"};
  std::string absolute_filename = temp_dir.path().string() + "/" + filename;
  std::ofstream myfile;
  myfile.open(absolute_filename);
  myfile << json;
  myfile.close();

  config_manager.registerConfiguration<MergeSomPdzConfig>();
  auto options = config_manager.closeRegistration();

  std::map<std::string, po::variable_value> options_map{};
  options_map["input-som-pdz-file-list"].value() =
      boost::any(absolute_filename);
  options_map["output-som-pdz"].value() = boost::any(out);

  BOOST_CHECK_THROW(config_manager.initialize(options_map),
                    Elements::Exception);
}

//-----------------------------------------------------------------------
BOOST_FIXTURE_TEST_CASE(initialize_no_json_test, ConfigManager_fixture) {
  std::string out{"out.file"};
  std::string absolute_filename{""};

  config_manager.registerConfiguration<MergeSomPdzConfig>();
  auto options = config_manager.closeRegistration();

  std::map<std::string, po::variable_value> options_map{};
  options_map["input-som-pdz-file-list"].value() =
      boost::any(absolute_filename);
  options_map["output-som-pdz"].value() = boost::any(out);

  BOOST_CHECK_THROW(config_manager.initialize(options_map),
                    Elements::Exception);
}

//-----------------------------------------------------------------------
BOOST_FIXTURE_TEST_CASE(initialize_not_enough_test, ConfigManager_fixture) {
  std::string json = "{\"Name_1\"}";

  std::string out{"out.file"};
  Elements::TempDir temp_dir{};
  std::string filename{"list.json"};
  std::string absolute_filename = temp_dir.path().string() + "/" + filename;
  std::ofstream myfile;
  myfile.open(absolute_filename);
  myfile << json;
  myfile.close();

  config_manager.registerConfiguration<MergeSomPdzConfig>();
  auto options = config_manager.closeRegistration();

  std::map<std::string, po::variable_value> options_map{};
  options_map["output-som-pdz"].value() = boost::any(out);

  BOOST_CHECK_THROW(config_manager.initialize(options_map),
                    Elements::Exception);
}

BOOST_AUTO_TEST_SUITE_END()
