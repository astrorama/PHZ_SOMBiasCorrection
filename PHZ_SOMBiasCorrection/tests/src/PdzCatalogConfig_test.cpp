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
 * @file tests/src/PdzCatalogConfig_test.cpp
 * @date 07/11/17
 * @author nikoapos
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

#include "PHZ_SOMBiasCorrection/PdzCatalogConfig.h"


using namespace Euclid::Table;
using namespace Euclid::PHZ_SOMBiasCorrection;
namespace po = boost::program_options;



struct ConfigManager_fixture {

  long timestamp = Euclid::Configuration::getUniqueManagerId();

  Euclid::Configuration::ConfigManager& config_manager =
                      Euclid::Configuration::ConfigManager::getInstance(timestamp);
};

//-----------------------------------------------------------------------------

BOOST_AUTO_TEST_SUITE (PdzCatalogConfig_test)

BOOST_FIXTURE_TEST_CASE(initialize_test, ConfigManager_fixture) {
  config_manager.registerConfiguration<PdzCatalogConfig>();
  auto options = config_manager.closeRegistration();
  std::string id_column{"ID"};
  std::string pdf_col{"PDF"};
  std::string format{"FITS"};

  std::vector<ColumnInfo::info_type> info_list {
      ColumnInfo::info_type {id_column, typeid(std::int64_t)},
      ColumnInfo::info_type {pdf_col, typeid(std::vector<double>)}
    };
    auto column_info = std::make_shared<ColumnInfo>(std::move(info_list));

    std::vector<double> pdf{20.0, 30.0, 40.0, 2.0, 3.0};
    std::vector<Row> row_list {
      {{std::int64_t{10}, pdf}, column_info}
    };
  auto table = Table {std::move(row_list)};
  Elements::TempDir temp_dir;
  std::string fits_filename {"catalog.fits"};
  fs::path absolute_filename = temp_dir.path() / fits_filename;
  std::string file = absolute_filename.string();
  FitsWriter(file).setHduName("Test").addData(table);
  std::map<std::string, po::variable_value> options_map {};


  options_map["pdz_column"].value() = boost::any(pdf_col);

  options_map["input-catalog-file"].value() = boost::any(file);
  options_map["input-catalog-format"].value() = boost::any(format);
  options_map["source-id-column-name"].value() = boost::any(id_column);

  BOOST_CHECK_NO_THROW(config_manager.initialize(options_map));

}

BOOST_FIXTURE_TEST_CASE(pre_initialize_missing_arg_test, ConfigManager_fixture) {
  config_manager.registerConfiguration<PdzCatalogConfig>();
  auto options = config_manager.closeRegistration();
  std::string id_column{"ID"};
  std::string pdf_col{"PDF"};
  std::string format{"FITS"};

  std::vector<ColumnInfo::info_type> info_list {
      ColumnInfo::info_type {id_column, typeid(std::int64_t)},
      ColumnInfo::info_type {pdf_col, typeid(std::vector<double>)}
    };
    auto column_info = std::make_shared<ColumnInfo>(std::move(info_list));

    std::vector<double> pdf{20.0, 30.0, 40.0, 2.0, 3.0};
       std::vector<Row> row_list {
         {{std::int64_t{10}, pdf}, column_info}
       };
  auto table = Table {std::move(row_list)};
  Elements::TempDir temp_dir;
  std::string fits_filename {"catalog.fits"};
  fs::path absolute_filename = temp_dir.path() / fits_filename;
  std::string file = absolute_filename.string();
  FitsWriter(file).setHduName("Test").addData(table);
  std::map<std::string, po::variable_value> options_map {};

  options_map["input-catalog-file"].value() = boost::any(file);
  options_map["input-catalog-format"].value() = boost::any(format);
  options_map["source-id-column-name"].value() = boost::any(id_column);

  BOOST_CHECK_THROW(config_manager.initialize(options_map), Elements::Exception);
}

BOOST_FIXTURE_TEST_CASE(initialize_missing_col_test, ConfigManager_fixture) {
  config_manager.registerConfiguration<PdzCatalogConfig>();
  auto options = config_manager.closeRegistration();
  std::string id_column{"ID"};
  std::string pdf_col{"PDF"};
  std::string format{"FITS"};

  std::vector<ColumnInfo::info_type> info_list {
      ColumnInfo::info_type {id_column, typeid(std::int64_t)},
      ColumnInfo::info_type {"PDF_OTHER", typeid(std::vector<double>)}
    };
    auto column_info = std::make_shared<ColumnInfo>(std::move(info_list));

    std::vector<double> pdf{20.0, 30.0, 40.0, 2.0, 3.0};
       std::vector<Row> row_list {
         {{std::int64_t{10}, pdf}, column_info}
       };
  auto table = Table {std::move(row_list)};
  Elements::TempDir temp_dir;
  std::string fits_filename {"catalog.fits"};
  fs::path absolute_filename = temp_dir.path() / fits_filename;
  std::string file = absolute_filename.string();
  FitsWriter(file).setHduName("Test").addData(table);
  std::map<std::string, po::variable_value> options_map {};


  options_map["pdz_column"].value() = boost::any(pdf_col);

  options_map["input-catalog-file"].value() = boost::any(file);
  options_map["input-catalog-format"].value() = boost::any(format);
  options_map["source-id-column-name"].value() = boost::any(id_column);

  BOOST_CHECK_THROW(config_manager.initialize(options_map), Elements::Exception);
}

//-----------------------------------------------------------------------------


BOOST_FIXTURE_TEST_CASE(getProgramOptions_test, ConfigManager_fixture) {
  // Given
   config_manager.registerConfiguration<PdzCatalogConfig>();

   // When
   auto options = config_manager.closeRegistration();

   // Then

  BOOST_CHECK_NO_THROW(options.find("pdz_column", false));



}

//-----------------------------------------------------------------------------

BOOST_AUTO_TEST_SUITE_END ()
