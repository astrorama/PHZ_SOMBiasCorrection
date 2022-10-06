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
 * @file tests/src/serializeSOMPdf_test.cpp
 * @date 14/06/2018
 * @author dubathf
 */

#include "PHZ_SOMBiasCorrection/serializeSOMPdf.h"

#include <boost/test/unit_test.hpp>
#include <fstream>
#include <iostream>

#include "ElementsKernel/Temporary.h"
#include "SOM/SOMProjector.h"
#include "Table/FitsReader.h"

using namespace Euclid::PHZ_SOMBiasCorrection;

namespace fs = boost::filesystem;

typedef Euclid::GridContainer::GridAxis<size_t> SizeTAxis;

//-----------------------------------------------------------------------------

BOOST_AUTO_TEST_SUITE(PdzCatalogConfig_test)

//-----------------------------------------------------------------------------

BOOST_AUTO_TEST_CASE(splitBiasId_test) {
  auto res1 = splitBiasId(210033);
  BOOST_CHECK_EQUAL(res1.first, 21);
  BOOST_CHECK_EQUAL(res1.second, 33);
  res1 = splitBiasId(0);
  BOOST_CHECK_EQUAL(res1.first, 0);
  BOOST_CHECK_EQUAL(res1.second, 0);
}

//-----------------------------------------------------------------------------

BOOST_AUTO_TEST_CASE(pdfGridFitsExport_test) {
  // Given
  SizeTAxis axisX{"X", {0, 1, 2}};
  SizeTAxis axisY{"Y", {0, 1}};
  Euclid::SOM::SOMProjector::ProjectGrid<std::vector<double>> grid{axisX,
                                                                   axisY};
  double value = 1.0;
  for (auto& cell : grid) {
    cell = {value, value + 0.5, value + 1.0};
    value += 1.0;
  }

  Elements::TempDir temp_dir;
  std::string fits_filename{"catalog.fits"};
  fs::path absolute_filename = temp_dir.path() / fits_filename;

  // When

  pdfGridFitsExport(absolute_filename.string(), grid);

  // Then
  Euclid::Table::FitsReader reader{absolute_filename.string()};
  auto& column_info = reader.getInfo();
  BOOST_CHECK_EQUAL(column_info.size(), 2);
  BOOST_CHECK_EQUAL(column_info.getDescription(0).name, "BIAS_ID");
  BOOST_CHECK(column_info.getDescription(0).type == typeid(int));
  BOOST_CHECK_EQUAL(column_info.getDescription(1).name, "CO_ADDED_PDZ");
  BOOST_CHECK(column_info.getDescription(1).type == typeid(std::vector<float>));
  BOOST_CHECK_EQUAL(column_info.getDescription(1).size, 3);

  auto table = reader.read();
  BOOST_CHECK_EQUAL(boost::get<int>(table[0][0]), 0);
  BOOST_CHECK_EQUAL(boost::get<std::vector<float>>(table[0][1]).size(), 3);
  BOOST_CHECK_CLOSE(boost::get<std::vector<float>>(table[0][1])[0], 1.0, 0.001);
  BOOST_CHECK_CLOSE(boost::get<std::vector<float>>(table[0][1])[1], 1.5, 0.001);
  BOOST_CHECK_CLOSE(boost::get<std::vector<float>>(table[0][1])[2], 2.0, 0.001);

  BOOST_CHECK_EQUAL(boost::get<int>(table[2][0]), 20000);
  BOOST_CHECK_EQUAL(boost::get<std::vector<float>>(table[2][1]).size(), 3);
  BOOST_CHECK_CLOSE(boost::get<std::vector<float>>(table[2][1])[0], 3.0, 0.001);
  BOOST_CHECK_CLOSE(boost::get<std::vector<float>>(table[2][1])[1], 3.5, 0.001);
  BOOST_CHECK_CLOSE(boost::get<std::vector<float>>(table[2][1])[2], 4.0, 0.001);

  BOOST_CHECK_EQUAL(boost::get<int>(table[3][0]), 1);
  BOOST_CHECK_EQUAL(boost::get<std::vector<float>>(table[3][1]).size(), 3);
  BOOST_CHECK_CLOSE(boost::get<std::vector<float>>(table[3][1])[0], 4.0, 0.001);
  BOOST_CHECK_CLOSE(boost::get<std::vector<float>>(table[3][1])[1], 4.5, 0.001);
  BOOST_CHECK_CLOSE(boost::get<std::vector<float>>(table[3][1])[2], 5.0, 0.001);
}

BOOST_AUTO_TEST_CASE(pdfGridFitsImport_test) {
  // Given
  SizeTAxis axisX{"X", {0, 1, 2}};
  SizeTAxis axisY{"Y", {0, 1}};
  Euclid::SOM::SOMProjector::ProjectGrid<std::vector<double>> grid{axisX,
                                                                   axisY};
  double value = 1.0;
  for (auto& cell : grid) {
    cell = {value, value + 0.5, value + 1.0};
    value += 1.0;
  }

  Elements::TempDir temp_dir;
  std::string fits_filename{"catalog.fits"};
  fs::path absolute_filename = temp_dir.path() / fits_filename;

  pdfGridFitsExport(absolute_filename.string(), grid);

  // When
  auto read = pdfGridFitsImport(absolute_filename.string());

  // Then
  BOOST_CHECK_EQUAL(read.size(), 6);
  BOOST_CHECK_EQUAL(std::get<0>(read.getAxesTuple()).size(), 3);
  BOOST_CHECK_EQUAL(std::get<1>(read.getAxesTuple()).size(), 2);
  BOOST_CHECK_EQUAL(read(0, 0).size(), 3);
  BOOST_CHECK_CLOSE(read(0, 0)[0], 1.0, 0.001);
  BOOST_CHECK_CLOSE(read(0, 0)[1], 1.5, 0.001);
  BOOST_CHECK_CLOSE(read(0, 0)[2], 2.0, 0.001);

  BOOST_CHECK_EQUAL(read(2, 0).size(), 3);
  BOOST_CHECK_CLOSE(read(2, 0)[0], 3.0, 0.001);
  BOOST_CHECK_CLOSE(read(2, 0)[1], 3.5, 0.001);
  BOOST_CHECK_CLOSE(read(2, 0)[2], 4.0, 0.001);

  BOOST_CHECK_EQUAL(read(0, 1).size(), 3);
  BOOST_CHECK_CLOSE(read(0, 1)[0], 4.0, 0.001);
  BOOST_CHECK_CLOSE(read(0, 1)[1], 4.5, 0.001);
  BOOST_CHECK_CLOSE(read(0, 1)[2], 5.0, 0.001);
}
BOOST_AUTO_TEST_SUITE_END()
