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
 * @file tests/src/SourcesCellPersistance_test.cpp
 * @date 06/07/17
 * @author fdubath
 */

#include "PHZ_SOMBiasCorrection/SourcesCellPersistance.h"

#include <boost/test/unit_test.hpp>
#include <string>

#include "AlexandriaKernel/memory_tools.h"
#include "ElementsKernel/Exception.h"
#include "ElementsKernel/Temporary.h"
#include "Table/CastVisitor.h"
#include "Table/FitsReader.h"
#include "Table/Row.h"
#include "Table/Table.h"
#include "Table/TableReader.h"

namespace Euclid {
namespace PHZ_SOMBiasCorrection {

//-----------------------------------------------------------------------------

BOOST_AUTO_TEST_SUITE(SourcesCellPersistance_test)

//-----------------------------------------------------------------------------

BOOST_AUTO_TEST_CASE(inconsistant_throw_test) {
  std::vector<SourceCatalog::Source::id_type> sources_id{1, 2, 3, 4};
  std::vector<std::pair<unsigned int, unsigned int>> sources_cell{
      std::make_pair(1, 1), std::make_pair(1, 2)};
  std::vector<double> sources_dist{1.1, 2.2, 3.3, 4.4};

  BOOST_CHECK_THROW(SourcesCellPersistance::WriteToFile(
                        sources_id, sources_cell, sources_dist, "test.fits"),
                    Elements::Exception);
}

BOOST_AUTO_TEST_CASE(nominal_test) {
  std::vector<SourceCatalog::Source::id_type> sources_id{1, 2};
  std::vector<std::pair<unsigned int, unsigned int>> sources_cell{
      std::make_pair(1, 2), std::make_pair(3, 4)};
  std::vector<double> sources_dist{1.1, 2.2};

  BOOST_CHECK(true);
  auto temp_dir = Elements::TempDir();
  std::string out_cat = temp_dir.path().string() + "/test_output_cat.fits";
  SourcesCellPersistance::WriteToFile(sources_id, sources_cell, sources_dist,
                                      out_cat);
  std::string out_ascii_cat =
      temp_dir.path().string() + "/test_output_cat.ascii";
  SourcesCellPersistance::WriteToFile(sources_id, sources_cell, sources_dist,
                                      out_ascii_cat);

  // get the reader based on the extention
  std::unique_ptr<Table::TableReader> reader =
      make_unique<Table::FitsReader>(out_cat, true);

  auto table = reader->read();

  // Column number
  BOOST_CHECK_EQUAL(table.getColumnInfo()->size(), 3);
  int i = 0;
  for (auto& row : table) {
    BOOST_CHECK_EQUAL(
        boost::get<int64_t>(sources_id[i]),
        boost::apply_visitor(Table::CastVisitor<long>{}, row["OBJECT_ID"]));
    long left = sources_cell[i].first * 10000 + sources_cell[i].second;
    long right =
        boost::apply_visitor(Table::CastVisitor<long>{}, row["BIAS_MAP_ID"]);
    BOOST_CHECK_MESSAGE(left == right, "expected:" + std::to_string(left) +
                                           " actual:" + std::to_string(right));
    BOOST_CHECK_EQUAL(left, right);
    BOOST_CHECK_CLOSE(
        sources_dist[i],
        boost::apply_visitor(Table::CastVisitor<double>{}, row["BMU_DISTANCE"]),
        0.01);
    ++i;
  }
}

//-----------------------------------------------------------------------------

BOOST_AUTO_TEST_SUITE_END()

}  // namespace PHZ_SOMBiasCorrection
}  // namespace Euclid
