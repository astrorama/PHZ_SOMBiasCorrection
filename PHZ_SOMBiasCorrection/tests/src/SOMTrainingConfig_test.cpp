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
 * @file tests/src/SOMTrainingConfig_test.cpp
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



#include "PHZ_SOMBiasCorrection/SOMTrainingConfig.h"

using namespace Euclid::Table;
using namespace Euclid::PHZ_SOMBiasCorrection;
namespace po = boost::program_options;



struct ConfigManager_fixture {

  long timestamp = Euclid::Configuration::getUniqueManagerId();

  Euclid::Configuration::ConfigManager& config_manager =
                      Euclid::Configuration::ConfigManager::getInstance(timestamp);
};
//-----------------------------------------------------------------------------

BOOST_AUTO_TEST_SUITE (SOMTrainingConfig_test)

//-----------------------------------------------------------------------------

BOOST_FIXTURE_TEST_CASE(getProgramOptions_test, ConfigManager_fixture) {
  // Given
   config_manager.registerConfiguration<SOMTrainingConfig>();

   // When
   auto options = config_manager.closeRegistration();

   // Then
  BOOST_CHECK_NO_THROW(options.find("output-trained-SOM", false));
  BOOST_CHECK_NO_THROW(options.find("som-grid-size-x", false));
  BOOST_CHECK_NO_THROW(options.find("som-grid-size-y", false));
  BOOST_CHECK_NO_THROW(options.find("training-iteration-nb", false));

}


BOOST_FIXTURE_TEST_CASE(init_test, ConfigManager_fixture) {
  config_manager.registerConfiguration<SOMTrainingConfig>();
   auto options = config_manager.closeRegistration();

   std::string f1_column{"F1"};
   std::string f2_column{"F2"};
   std::string f3_column{"F3"};
   std::string E1_column{"FE1"};
   std::string E2_column{"FE2"};
   std::string id_column{"ID"};

   std::string format{"FITS"};

   std::vector<ColumnInfo::info_type> info_list {
       ColumnInfo::info_type {id_column, typeid(std::int64_t)},
       ColumnInfo::info_type {f1_column, typeid(double)},
       ColumnInfo::info_type {f2_column, typeid(double)},
       ColumnInfo::info_type {f3_column, typeid(double)},
       ColumnInfo::info_type {E1_column, typeid(double)},
       ColumnInfo::info_type {E2_column, typeid(double)}
     };
     auto column_info = std::make_shared<ColumnInfo>(std::move(info_list));

     std::vector<Row> row_list {
       {{std::int64_t{10}, 20.0, 30.0, 40.0, 2.0, 3.0}, column_info}
     };
   auto table = Table {std::move(row_list)};
   Elements::TempDir temp_dir{};
   std::string fits_filename {"catalog.fits"};
   fs::path absolute_filename = temp_dir.path() / fits_filename;
   std::string file = absolute_filename.string();
   FitsWriter(file).setHduName("Test").addData(table);
   double default_err = 1.0;
   std::vector<std::string> colors {};
   std::string c1 = "c1,"+f1_column+","+E1_column+","+f2_column+","+E2_column;
   std::string c2 = "c2,"+f2_column+","+f3_column;

   colors.push_back(c1);
   colors.push_back(c2);


   std::map<std::string, po::variable_value> options_map {};

   options_map["color-definition"].value() = boost::any(colors);
   options_map["default-error"].value() = boost::any(default_err);

   options_map["input-catalog-file"].value() = boost::any(file);
   options_map["input-catalog-format"].value() = boost::any(format);
   options_map["source-id-column-name"].value() = boost::any(id_column);
   // When

   int x=10;
   int y=10;
   int iter=10;
   std::string out{"out.txt"};

   options_map["output-trained-SOM"].value() = boost::any(out);
   options_map["som-grid-size-x"].value() = boost::any(x);
   options_map["som-grid-size-y"].value() = boost::any(y);
   options_map["training-iteration-nb"].value() = boost::any(iter);
   // Then

   BOOST_CHECK_NO_THROW(config_manager.initialize(options_map));

   BOOST_CHECK(config_manager.getConfiguration<SOMTrainingConfig>().getXDim() == x);
   BOOST_CHECK(config_manager.getConfiguration<SOMTrainingConfig>().getYDim() == y);
   BOOST_CHECK(config_manager.getConfiguration<SOMTrainingConfig>().getIterationNumber() == iter);
   BOOST_CHECK(config_manager.getConfiguration<SOMTrainingConfig>().getOutputFileName() == out);
}


BOOST_FIXTURE_TEST_CASE(init_test_missing_x, ConfigManager_fixture) {

     std::string f1_column{"F1"};
     std::string f2_column{"F2"};
     std::string f3_column{"F3"};
     std::string E1_column{"FE1"};
     std::string E2_column{"FE2"};
     std::string id_column{"ID"};

     std::string format{"FITS"};

     std::vector<ColumnInfo::info_type> info_list {
         ColumnInfo::info_type {id_column, typeid(std::int64_t)},
         ColumnInfo::info_type {f1_column, typeid(double)},
         ColumnInfo::info_type {f2_column, typeid(double)},
         ColumnInfo::info_type {f3_column, typeid(double)},
         ColumnInfo::info_type {E1_column, typeid(double)},
         ColumnInfo::info_type {E2_column, typeid(double)}
       };
       auto column_info = std::make_shared<ColumnInfo>(std::move(info_list));

       std::vector<Row> row_list {
         {{std::int64_t{10}, 20.0, 30.0, 40.0, 2.0, 3.0}, column_info}
       };
     auto table = Table {std::move(row_list)};
     Elements::TempDir temp_dir;
     std::string fits_filename {"catalog.fits"};
     fs::path absolute_filename = temp_dir.path() / fits_filename;
     std::string file = absolute_filename.string();
     FitsWriter(file).setHduName("Test").addData(table);
     double default_err = 1.0;
     std::vector<std::string> colors {};
     std::string c1 = "c1,"+f1_column+","+E1_column+","+f2_column+","+E2_column;
     std::string c2 = "c2,"+f2_column+","+f3_column;

     colors.push_back(c1);
     colors.push_back(c2);



     // When

     int x=10;
     int y=10;
     int iter=10;
     std::string out{"out.txt"};

      long timestamp = Euclid::Configuration::getUniqueManagerId();
      auto& loc_config_manager = Euclid::Configuration::ConfigManager::getInstance(timestamp);
      loc_config_manager.registerConfiguration<SOMTrainingConfig>();
      loc_config_manager.closeRegistration();

      std::map<std::string, po::variable_value> options_map {};

      options_map["color-definition"].value() = boost::any(colors);
      options_map["default-error"].value() = boost::any(default_err);

      options_map["input-catalog-file"].value() = boost::any(file);
      options_map["input-catalog-format"].value() = boost::any(format);
      options_map["source-id-column-name"].value() = boost::any(id_column);
      options_map["output-trained-SOM"].value() = boost::any(out);
      // options_map["som-grid-size-x"].value() = boost::any(x);
      options_map["som-grid-size-y"].value() = boost::any(y);
      options_map["training-iteration-nb"].value() = boost::any(iter);
      // Then
     BOOST_CHECK_THROW(loc_config_manager.initialize(options_map),Elements::Exception);

      timestamp = Euclid::Configuration::getUniqueManagerId();
      auto& loc_config_manager_2 = Euclid::Configuration::ConfigManager::getInstance(timestamp);
      loc_config_manager_2.registerConfiguration<SOMTrainingConfig>();
      loc_config_manager_2.closeRegistration();

      options_map = std::map<std::string, po::variable_value>{};

      options_map["color-definition"].value() = boost::any(colors);
      options_map["default-error"].value() = boost::any(default_err);

      options_map["input-catalog-file"].value() = boost::any(file);
      options_map["input-catalog-format"].value() = boost::any(format);
      options_map["source-id-column-name"].value() = boost::any(id_column);
      options_map["output-trained-SOM"].value() = boost::any(out);
      options_map["som-grid-size-x"].value() = boost::any(x);
      //options_map["som-grid-size-y"].value() = boost::any(y);
      options_map["training-iteration-nb"].value() = boost::any(iter);
      // Then
      BOOST_CHECK_THROW(loc_config_manager_2.initialize(options_map),Elements::Exception);

      timestamp = Euclid::Configuration::getUniqueManagerId();
      auto& loc_config_manager_3 = Euclid::Configuration::ConfigManager::getInstance(timestamp);
      loc_config_manager_3.registerConfiguration<SOMTrainingConfig>();
      loc_config_manager_3.closeRegistration();
      options_map = std::map<std::string, po::variable_value>{};


      options_map["color-definition"].value() = boost::any(colors);
      options_map["default-error"].value() = boost::any(default_err);

      options_map["input-catalog-file"].value() = boost::any(file);
      options_map["input-catalog-format"].value() = boost::any(format);
      options_map["source-id-column-name"].value() = boost::any(id_column);
      options_map["output-trained-SOM"].value() = boost::any(out);
      options_map["som-grid-size-x"].value() = boost::any(x);
      options_map["som-grid-size-y"].value() = boost::any(y);
     // options_map["training-iteration-nb"].value() = boost::any(iter);
      // Then
      BOOST_CHECK_THROW(loc_config_manager_3.initialize(options_map),Elements::Exception);


}




//-----------------------------------------------------------------------------

BOOST_FIXTURE_TEST_CASE(initialize_access_not_initialized_test, ConfigManager_fixture) {
  // Given
  config_manager.registerConfiguration<SOMTrainingConfig>();
  // When
  auto options = config_manager.closeRegistration();
  // Then
  BOOST_CHECK_THROW(config_manager.getConfiguration<SOMTrainingConfig>().getXDim(), Elements::Exception);
  BOOST_CHECK_THROW(config_manager.getConfiguration<SOMTrainingConfig>().getYDim(), Elements::Exception);
  BOOST_CHECK_THROW(config_manager.getConfiguration<SOMTrainingConfig>().getIterationNumber(), Elements::Exception);
  BOOST_CHECK_THROW(config_manager.getConfiguration<SOMTrainingConfig>().getOutputFileName(), Elements::Exception);

}







BOOST_AUTO_TEST_SUITE_END ()


