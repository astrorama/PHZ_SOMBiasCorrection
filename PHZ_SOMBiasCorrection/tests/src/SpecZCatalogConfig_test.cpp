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
 * @file tests/src/SpecZCatalogConfig_test.cpp
 * @date 26/06/2020
 * @author dubathf
 */

#include <boost/test/unit_test.hpp>
#include <memory>
#include <string>
#include <vector>
#include "ElementsKernel/Exception.h"
#include "Table/AsciiWriter.h"
#include "Table/FitsWriter.h"

#include "ElementsKernel/Temporary.h"
#include <chrono>
#include "Configuration/ConfigManager.h"
#include "Configuration/Utils.h"
namespace fs = boost::filesystem;


#include "PHZ_SOMBiasCorrection/SpecZCatalogConfig.h"

using namespace Euclid::Table;
using namespace Euclid::PHZ_SOMBiasCorrection;
namespace po = boost::program_options;



struct ConfigManager_fixture {

  long timestamp = Euclid::Configuration::getUniqueManagerId();

  Euclid::Configuration::ConfigManager& config_manager =
                      Euclid::Configuration::ConfigManager::getInstance(timestamp);
};
//-----------------------------------------------------------------------------

BOOST_AUTO_TEST_SUITE (SpecZCatalogConfig_test)

//-----------------------------------------------------------------------------

BOOST_FIXTURE_TEST_CASE(getProgramOptions_test, ConfigManager_fixture) {
  // Given
   config_manager.registerConfiguration<SpecZCatalogConfig>();

   // When
   auto options = config_manager.closeRegistration();

   // Then
  BOOST_CHECK_NO_THROW(options.find("spec_z_column", false));
  BOOST_CHECK_NO_THROW(options.find("spec_z_err_column", false));



}

BOOST_FIXTURE_TEST_CASE(per_init_test, ConfigManager_fixture) {
  // Given
   config_manager.registerConfiguration<SpecZCatalogConfig>();

   // When
   auto options = config_manager.closeRegistration();
   std::map<std::string, po::variable_value> options_map {};
   // Then
  BOOST_CHECK_THROW(config_manager.initialize(options_map),Elements::Exception);

  std::string z_column{"Z"};
  options_map["spec_z_column"].value() = boost::any(z_column);
  BOOST_CHECK_THROW(config_manager.initialize(options_map),Elements::Exception);

  options_map["spec_z_err_column"].value() = boost::any(z_column);
  // Exception from initialization
  BOOST_CHECK_THROW(config_manager.initialize(options_map),std::out_of_range);

}


BOOST_FIXTURE_TEST_CASE(init_test, ConfigManager_fixture) {
  // Given
   config_manager.registerConfiguration<SpecZCatalogConfig>();

   // When
   auto options = config_manager.closeRegistration();
   std::map<std::string, po::variable_value> options_map {};


  std::string z_column{"Z"};
  std::string z_E_column{"ZE"};
  std::string id_column{"OBJECT_ID"};

  std::string format{"FITS"};

  std::vector<ColumnInfo::info_type> info_list {
      ColumnInfo::info_type {"OBJECT_ID", typeid(std::int64_t)},
      ColumnInfo::info_type {"Z", typeid(std::int64_t)},
      ColumnInfo::info_type {"ZE", typeid(std::int64_t)}
    };
    auto column_info = std::make_shared<ColumnInfo>(std::move(info_list));

    std::vector<Row> row_list {
      {{std::int64_t{10}, std::int64_t{20}, std::int64_t{30}}, column_info},
      {{std::int64_t{11}, std::int64_t{21}, std::int64_t{31}}, column_info},
      {{std::int64_t{12}, std::int64_t{22}, std::int64_t{32}}, column_info}
    };


  auto table = Table {std::move(row_list)};

  Elements::TempDir temp_dir{};
  std::string fits_filename {"catalog.fits"};
  fs::path absolute_filename = temp_dir.path() / fits_filename;

  std::string file = absolute_filename.string();

  FitsWriter(file).setHduName("Test").addData(table);

  options_map["spec_z_column"].value() = boost::any(z_column);
  options_map["spec_z_err_column"].value() = boost::any(z_E_column);
  options_map["input-catalog-file"].value() = boost::any(file);
  options_map["input-catalog-format"].value() = boost::any(format);
  options_map["source-id-column-name"].value() = boost::any(id_column);

  static const std::string INPUT_CATALOG_FILE {"input-catalog-file"};
  static const std::string INPUT_CATALOG_FORMAT {"input-catalog-format"};
  static const std::string SOURCE_ID_COLUMN_NAME {"source-id-column-name"};

  // Then

  config_manager.initialize(options_map);


}

BOOST_FIXTURE_TEST_CASE(init_missing_column_test, ConfigManager_fixture) {
  // Given
   config_manager.registerConfiguration<SpecZCatalogConfig>();

   // When
   auto options = config_manager.closeRegistration();
   std::map<std::string, po::variable_value> options_map {};


  std::string z_column{"Z"};
  std::string z_E_column{"ZE"};
  std::string id_column{"OBJECT_ID"};

  std::string format{"FITS"};

  std::vector<ColumnInfo::info_type> info_list {
      ColumnInfo::info_type {"OBJECT_ID", typeid(std::int64_t)},
      ColumnInfo::info_type {"ZZ", typeid(std::int64_t)},
      ColumnInfo::info_type {"ZE", typeid(std::int64_t)}
    };
    auto column_info = std::make_shared<ColumnInfo>(std::move(info_list));

    std::vector<Row> row_list {
      {{std::int64_t{10}, std::int64_t{20}, std::int64_t{30}}, column_info},
      {{std::int64_t{11}, std::int64_t{21}, std::int64_t{31}}, column_info},
      {{std::int64_t{12}, std::int64_t{22}, std::int64_t{32}}, column_info}
    };


  auto table = Table {std::move(row_list)};

  Elements::TempDir temp_dir;
  std::string fits_filename {"catalog.fits"};
  fs::path absolute_filename = temp_dir.path() / fits_filename;

  std::string file = absolute_filename.string();

  FitsWriter(file).setHduName("Test").addData(table);

  options_map["spec_z_column"].value() = boost::any(z_column);
  options_map["spec_z_err_column"].value() = boost::any(z_E_column);
  options_map["input-catalog-file"].value() = boost::any(file);
  options_map["input-catalog-format"].value() = boost::any(format);
  options_map["source-id-column-name"].value() = boost::any(id_column);

  static const std::string INPUT_CATALOG_FILE {"input-catalog-file"};
  static const std::string INPUT_CATALOG_FORMAT {"input-catalog-format"};
  static const std::string SOURCE_ID_COLUMN_NAME {"source-id-column-name"};

  // Then
  BOOST_CHECK_THROW(config_manager.initialize(options_map), Elements::Exception);

}







BOOST_AUTO_TEST_SUITE_END ()


