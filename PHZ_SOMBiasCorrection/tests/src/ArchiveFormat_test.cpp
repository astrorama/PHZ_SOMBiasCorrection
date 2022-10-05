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
 * @file tests/src/ArchiveFormat_test.cpp
 * @date 05/10/2022
 * @author dubathf
 */

#include "PHZ_SOMBiasCorrection/ArchiveFormat.h"

#include <boost/test/unit_test.hpp>
#include <fstream>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "ElementsKernel/Exception.h"

using namespace Euclid::PHZ_SOMBiasCorrection;

//-----------------------------------------------------------------------------

BOOST_AUTO_TEST_SUITE(AdditionalFunc_test)

//-----------------------------------------------------------------------------

BOOST_AUTO_TEST_CASE(guessSOMFormatName_test) {
  // Given non existing path => guess on the name
  std::string path_fits{"/path/file.fits"};

  // When
  auto result = guessSOMFormat(path_fits);

  // Then
  BOOST_CHECK(result == SOMFormat::FITS);

  // Given non existing path => guess on the name
  std::string path_txt{"/path/file.txt"};

  // When
  result = guessSOMFormat(path_txt);

  // Then
  BOOST_CHECK(result == SOMFormat::TEXT);

  // Given non existing path => guess on the name
  std::string path_text{"/path/file.text"};

  // When
  result = guessSOMFormat(path_text);

  // Then
  BOOST_CHECK(result == SOMFormat::TEXT);

  // Given non existing path => guess on the name
  std::string path_bin{"/path/file.bin"};

  // When
  result = guessSOMFormat(path_bin);

  // Then
  BOOST_CHECK(result == SOMFormat::BINARY);
}

BOOST_AUTO_TEST_CASE(guessSOMFormatFile_test) {
  // Given
  std::ofstream ofs("test");
  ofs << "SIMPLE  =                    T / file does conform to FITS standard  "
         "           BITPIX  =                  -64 / number of bits per data "
         "pixel                  NAXIS   =                    3 / number of "
         "data axes                            NAXIS1  =                   75 "
         "/ length of data axis 1                          NAXIS2  =           "
         "       150 / length of data axis 2                          NAXIS3  "
         "=                    8 / length of data axis 3                       "
         "   EXTEND  =                    T / FITS dataset may contain "
         "extensions            COMMENT   FITS (Flexible Image Transport "
         "System) format is defined in 'AstronomyCOMMENT   and Astrophysics', "
         "volume 376, page 359; bibcode: 2001A&A...376..359H ";
  ofs.close();

  // When
  auto result = guessSOMFormat("test");

  // Then
  BOOST_CHECK(result == SOMFormat::FITS);

  // Given
  std::ofstream ofs2("test");
  ofs2 << "22 serialization::archive";
  ofs2.close();

  // When
  result = guessSOMFormat("test");

  // Then
  BOOST_CHECK(result == SOMFormat::TEXT);

  // Given
  std::ofstream ofs3("test");
  ofs3 << "serialization::archiN6Euclid3SOM8Distance2L2KW�";
  ofs3.close();

  // When
  result = guessSOMFormat("test");

  // Then
  BOOST_CHECK(result == SOMFormat::BINARY);
}

BOOST_AUTO_TEST_CASE(operator_test) {
  // Given
  std::ofstream ofs("test.txt");
  SOMFormat format = SOMFormat::FITS;

  // When
  ofs << format;
  ofs.close();

  // Then
  std::string myText;
  std::ifstream MyReadFile("test.txt");
  std::getline(MyReadFile, myText);
  MyReadFile.close();
  BOOST_CHECK_EQUAL(myText, "FITS");

  // Given
  std::ofstream ofs2("test.txt");
  format = SOMFormat::TEXT;

  // When
  ofs2 << format;
  ofs2.close();

  // Then

  std::ifstream MyReadFile2("test.txt");
  std::getline(MyReadFile2, myText);
  MyReadFile2.close();
  BOOST_CHECK_EQUAL(myText, "TEXT");

  // Given
  std::ofstream ofs3("test.txt");
  format = SOMFormat::BINARY;

  // When
  ofs3 << format;
  ofs3.close();

  // Then
  std::ifstream MyReadFile3("test.txt");
  std::getline(MyReadFile3, myText);
  MyReadFile3.close();
  BOOST_CHECK_EQUAL(myText, "BINARY");

  // Given
  std::ofstream ofs4("test.txt");
  format = SOMFormat::UNKNOWN;

  // When
  ofs4 << format;
  ofs4.close();

  // Then
  std::ifstream MyReadFile4("test.txt");
  std::getline(MyReadFile4, myText);
  MyReadFile4.close();
  BOOST_CHECK_EQUAL(myText, "UNKNOWN");
}

BOOST_AUTO_TEST_SUITE_END()
