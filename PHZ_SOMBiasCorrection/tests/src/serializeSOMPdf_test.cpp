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

#include <boost/test/unit_test.hpp>

#include "PHZ_SOMBiasCorrection/serializeSOMPdf.h"

using namespace Euclid::PHZ_SOMBiasCorrection;

//-----------------------------------------------------------------------------

BOOST_AUTO_TEST_SUITE (PdzCatalogConfig_test)

//-----------------------------------------------------------------------------

BOOST_AUTO_TEST_CASE( splitBiasId_test ) {
  auto res1 = splitBiasId(210033);
  BOOST_CHECK_EQUAL( res1.first, 21);
  BOOST_CHECK_EQUAL( res1.second, 33);
  res1 = splitBiasId(0);
  BOOST_CHECK_EQUAL( res1.first, 0);
  BOOST_CHECK_EQUAL( res1.second, 0);

}

//-----------------------------------------------------------------------------

BOOST_AUTO_TEST_SUITE_END ()


