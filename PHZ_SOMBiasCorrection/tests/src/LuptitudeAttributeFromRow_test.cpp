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
 * @file tests/src/LuptitudeAttributeFromRow_test.cpp
 * @date 2024/05/01
 * @author dubathf
 */

#include "PHZ_SOMBiasCorrection/SourceAttributes/LuptitudeAttributeFromRow.h"

#include <cstdint>  // for std::int64_t

#include <boost/test/unit_test.hpp>
#include <memory>
#include <string>
#include <vector>

#include "ElementsKernel/Exception.h"
#include "ElementsKernel/Temporary.h"
#include "PHZ_SOMBiasCorrection/SourceAttributes/Feature.h"
#include "Table/AsciiWriter.h"
#include "Table/FitsWriter.h"

using namespace Euclid::PHZ_SOMBiasCorrection;
namespace fs = boost::filesystem;
typedef std::vector<
    std::pair<std::string, std::pair<std::pair<std::string, std::string>,
                                     double>>>
    FilterMapping;

struct SourceAttributes_fixture {
  std::string f1_column{"F1"};
  std::string f2_column{"F2"};
  std::string f3_column{"F3"};
  std::string E1_column{"FE1"};
  std::string E2_column{"FE2"};
  std::string id_column{"ID"};

  std::string format{"FITS"};

  std::vector<Euclid::Table::ColumnInfo::info_type> info_list{
      Euclid::Table::ColumnInfo::info_type{id_column, typeid(std::int64_t)},
      Euclid::Table::ColumnInfo::info_type{f1_column, typeid(double)},
      Euclid::Table::ColumnInfo::info_type{f2_column, typeid(double)},
      Euclid::Table::ColumnInfo::info_type{f3_column, typeid(double)},
      Euclid::Table::ColumnInfo::info_type{E1_column, typeid(double)},
      Euclid::Table::ColumnInfo::info_type{E2_column, typeid(double)}};
  std::string luptitude_1 = "Luptitude_1";
  std::string missing = "MISSING";
  double default_error = 10.0;
};

//-----------------------------------------------------------------------------

BOOST_AUTO_TEST_SUITE(LuptitudeAttributeFromRow_test)

//-----------------------------------------------------------------------------

BOOST_FIXTURE_TEST_CASE(constructor_nominal_test, SourceAttributes_fixture) {
  // Given
  auto column_info =
      std::make_shared<Euclid::Table::ColumnInfo>(std::move(info_list));
  auto flux_error_pair_1 = std::make_pair(f1_column, E1_column);
  auto lupt_col = std::make_pair(flux_error_pair_1, 1e-9);
  FilterMapping filter_name_mapping{std::make_pair(luptitude_1, lupt_col)};

  // Then
  BOOST_CHECK_NO_THROW(LuptitudeAttributeFromRow(column_info, filter_name_mapping,
                                             missing, default_error));
}

BOOST_FIXTURE_TEST_CASE(constructor_nominal_default_error_test,
                        SourceAttributes_fixture) {
  // Given
  auto column_info =
      std::make_shared<Euclid::Table::ColumnInfo>(std::move(info_list));
  auto flux_error_pair_1 = std::make_pair(f1_column, missing);
  auto lupt_col = std::make_pair(flux_error_pair_1, 1e-9);
  FilterMapping filter_name_mapping{std::make_pair(luptitude_1, lupt_col)};

  // Then
  BOOST_CHECK_NO_THROW(LuptitudeAttributeFromRow(column_info, filter_name_mapping,
                                             missing, default_error));
}

BOOST_FIXTURE_TEST_CASE(constructor_missing_f1_test, SourceAttributes_fixture) {
  // Given
  auto column_info =
      std::make_shared<Euclid::Table::ColumnInfo>(std::move(info_list));
  auto flux_error_pair_1 = std::make_pair("F1_other", E1_column);
  auto lupt_col = std::make_pair(flux_error_pair_1, 1e-9);
  FilterMapping filter_name_mapping{std::make_pair(luptitude_1, lupt_col)};

  // Then
  BOOST_CHECK_THROW(LuptitudeAttributeFromRow(column_info, filter_name_mapping,
                                          missing, default_error),
                    Elements::Exception);
}

BOOST_FIXTURE_TEST_CASE(constructor_missing_E1_test, SourceAttributes_fixture) {
  // Given
  auto column_info =
      std::make_shared<Euclid::Table::ColumnInfo>(std::move(info_list));
  auto flux_error_pair_1 = std::make_pair(f1_column, "E1_other");
  auto flux_error_pair_2 = std::make_pair(f2_column, E2_column);
  auto lupt_col = std::make_pair(flux_error_pair_1,  1e-9);
  FilterMapping filter_name_mapping{std::make_pair(luptitude_1, lupt_col)};

  // Then
  BOOST_CHECK_THROW(LuptitudeAttributeFromRow(column_info, filter_name_mapping,
                                          missing, default_error),
                    Elements::Exception);
}

BOOST_FIXTURE_TEST_CASE(createAttribute_nominal_test,
                        SourceAttributes_fixture) {
  // Given
  auto column_info =
      std::make_shared<Euclid::Table::ColumnInfo>(std::move(info_list));
  auto flux_error_pair_1 = std::make_pair(f1_column, E1_column);
  auto lupt_col = std::make_pair(flux_error_pair_1, 1e-9);
  FilterMapping filter_name_mapping{std::make_pair(luptitude_1, lupt_col)};

  auto afr = LuptitudeAttributeFromRow(column_info, filter_name_mapping, missing,
                                   default_error);

  Euclid::Table::Row row{{std::int64_t{10}, 20.0, 30.0, 40.0, 2.0, 3.0},
                         column_info};

  // When
  auto attribute_ptr = afr.createAttribute(row);

  // Then
  auto luptitude = dynamic_cast<Feature*>(attribute_ptr.get());
  auto pair = luptitude->find(luptitude_1);
  BOOST_CHECK_CLOSE(pair->feature, 20.61335418932972, 0.001);  // lupt = -a*(np.arcsinh(f/(zp*2.0*b))+np.log(b)) ,b=1e-9, f=20.0, e=2.0
  BOOST_CHECK_CLOSE(pair->error, 0.10205434275134596, 0.001);   //detaLupt = a*e/(2*zp*b*np.sqrt((f/(2*zp*b))**2+1))
}

BOOST_FIXTURE_TEST_CASE(createAttribute_default_error_test,
                        SourceAttributes_fixture) {
  // Given
  auto column_info =
      std::make_shared<Euclid::Table::ColumnInfo>(std::move(info_list));
  auto flux_error_pair_1 = std::make_pair(f1_column, missing);
  auto lupt_col = std::make_pair(flux_error_pair_1,  1e-9);
  FilterMapping filter_name_mapping{std::make_pair(luptitude_1, lupt_col)};

  auto afr = LuptitudeAttributeFromRow(column_info, filter_name_mapping, missing,
                                   default_error);

  Euclid::Table::Row row{{std::int64_t{10}, 20.0, 30.0, 40.0, 2.0, 3.0},
                         column_info};

  // When
  auto attribute_ptr = afr.createAttribute(row);

  // Then
  auto luptitude = dynamic_cast<Feature*>(attribute_ptr.get());
  auto pair = luptitude->find(luptitude_1);
  BOOST_CHECK_CLOSE(pair->feature, 20.61335418932972, 0.001);  
  BOOST_CHECK_CLOSE(pair->error, 0.5102717137567298, 0.001);  
}

BOOST_FIXTURE_TEST_CASE(createAttribute_negative_flux_test,
                        SourceAttributes_fixture) {
  // Given
  auto column_info =
      std::make_shared<Euclid::Table::ColumnInfo>(std::move(info_list));
  auto flux_error_pair_1 = std::make_pair(f1_column, E1_column);
  auto lupt_col = std::make_pair(flux_error_pair_1, 1e-9);
  FilterMapping filter_name_mapping{std::make_pair(luptitude_1, lupt_col)};

  auto afr = LuptitudeAttributeFromRow(column_info, filter_name_mapping, missing,
                                   default_error);

  Euclid::Table::Row row{{std::int64_t{10}, -20.0, -30.0, 40.0, 2.0, 4.0},
                         column_info};

  // When
  auto attribute_ptr = afr.createAttribute(row);

  // Then
  auto luptitude = dynamic_cast<Feature*>(attribute_ptr.get());
  auto pair = luptitude->find(luptitude_1);
  BOOST_CHECK_CLOSE(pair->feature, 24.38664561346231, 0.001);  
  BOOST_CHECK_CLOSE(pair->error, 0.10205434275134596, 0.001); 
}

BOOST_FIXTURE_TEST_CASE(createAttribute_inf_nan_test,
                        SourceAttributes_fixture) {
  // Given
  auto column_info =
      std::make_shared<Euclid::Table::ColumnInfo>(std::move(info_list));
  auto flux_error_pair_1 = std::make_pair(f1_column, E1_column);
  auto lupt_col = std::make_pair(flux_error_pair_1, 1e-9);
  FilterMapping filter_name_mapping{std::make_pair(luptitude_1, lupt_col)};

  auto afr = LuptitudeAttributeFromRow(column_info, filter_name_mapping, missing, default_error);

  // When
  Euclid::Table::Row row{
      {std::int64_t{10}, std::numeric_limits<double>::infinity(), 30.0, 40.0,
       2.0, 3.0},
      column_info};
  // THEN
  BOOST_CHECK_THROW(afr.createAttribute(row), Elements::Exception);
  
  // When
  row = Euclid::Table::Row{
      {std::int64_t{10}, std::nan(""), 30.0, 40.0, 2.0, 3.0}, column_info};
  // THEN
  BOOST_CHECK_THROW(afr.createAttribute(row), Elements::Exception);

}

BOOST_AUTO_TEST_SUITE_END()
