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
 * @file tests/src/CatalogReader_test.cpp
 * @date 06/07/17
 * @author fdubath
 */

#include <boost/test/unit_test.hpp>
#include <vector>
#include <string>
#include "PHZ_SOMBiasCorrection/CatalogReader.h"
#include "ElementsKernel/Exception.h"
#include "AlexandriaKernel/memory_tools.h"
#include "Table/TableWriter.h"
#include "Table/AsciiWriter.h"
#include "Table/FitsWriter.h"
#include "Table/Table.h"
#include "Table/Row.h"
#include "ElementsKernel/Temporary.h"

namespace Euclid{
namespace PHZ_SOMBiasCorrection {

//-----------------------------------------------------------------------------

BOOST_AUTO_TEST_SUITE (CatalogReader_test)

//-----------------------------------------------------------------------------

BOOST_AUTO_TEST_CASE( throw_test ) {

    // Check if same lenght
    std::vector<std::string> ms_1{"M1","M2"};
    std::vector<std::string> es_1{"E1","E2","E3"};
    BOOST_CHECK_THROW(CatalogReader("Id",ms_1,es_1,"z"),Elements::Exception);
    
    CatalogReader reader{"Id",{"M1","M2"},{"E1","E2"},"z"};
    BOOST_CHECK_THROW(reader.getColorNumber() ,Elements::Exception);
    BOOST_CHECK_THROW(reader.getSourcesId() ,Elements::Exception);
    BOOST_CHECK_THROW(reader.getSourcesColors() ,Elements::Exception);
    BOOST_CHECK_THROW(reader.getSourcesZ() ,Elements::Exception);   
}

BOOST_AUTO_TEST_CASE( nominal_test ) {
     auto temp_dir = Elements::TempDir();
     std::unique_ptr<Table::TableWriter> writer = make_unique<Table::FitsWriter>(temp_dir.path().string()+ "/test_cat.fits", true);
    
     // build the columns list
     std::vector<Euclid::Table::ColumnInfo::info_type> info_list {
            Euclid::Table::ColumnInfo::info_type("ID", typeid(long)),
            Euclid::Table::ColumnInfo::info_type("Z", typeid(double)),
            Euclid::Table::ColumnInfo::info_type("M1", typeid(double)),
            Euclid::Table::ColumnInfo::info_type("M2", typeid(double)),
            Euclid::Table::ColumnInfo::info_type("M3", typeid(double)),
            Euclid::Table::ColumnInfo::info_type("E1", typeid(double)),
            Euclid::Table::ColumnInfo::info_type("E2", typeid(double)),
            Euclid::Table::ColumnInfo::info_type("E3", typeid(double))};
     std::shared_ptr<Euclid::Table::ColumnInfo> column_info {new Euclid::Table::ColumnInfo {info_list}};
     
     // build the row list
     std::vector<Table::Row> row_list {};
     std::vector<Euclid::Table::Row::cell_type> values;
     values.push_back(long(1));
     values.push_back(double(0.2));
     values.push_back(double(21.));
     values.push_back(double(22.));
     values.push_back(double(24.));
     values.push_back(double(1.));
     values.push_back(double(2.));
     values.push_back(double(3.));
     row_list.push_back(Euclid::Table::Row{values, column_info});
     
     std::vector<Euclid::Table::Row::cell_type> values_2;
     values_2.push_back(long(2));
     values_2.push_back(double(0.5));
     values_2.push_back(double(-99.));
     values_2.push_back(double(-99.));
     values_2.push_back(double(21.));
     values_2.push_back(double(1.));
     values_2.push_back(double(2.));
     values_2.push_back(double(3.));
     row_list.push_back(Euclid::Table::Row{values_2, column_info});
     
     std::vector<Euclid::Table::Row::cell_type> values_3;
     values_3.push_back(long(3));
     values_3.push_back(double(0.7));
     values_3.push_back(double(21.));
     values_3.push_back(double(99.));
     values_3.push_back(double(99.));
     values_3.push_back(double(1.));
     values_3.push_back(double(2.));
     values_3.push_back(double(3.));
     row_list.push_back(Euclid::Table::Row{values_3, column_info});
     
     std::vector<Euclid::Table::Row::cell_type> values_4;
     values_4.push_back(long(4));
     values_4.push_back(double(0.9));
     values_4.push_back(double(-99));
     values_4.push_back(double(99.));
     values_4.push_back(double(21.));
     values_4.push_back(double(1.));
     values_4.push_back(double(2.));
     values_4.push_back(double(3.));
     row_list.push_back(Euclid::Table::Row{values_4, column_info});
     
     // write the data
     Table::Table out_table {row_list};
     writer->addData(out_table);
     
     // catalog created now read it!
     CatalogReader reader{"ID",{"M1","M2","M3"},{"E1","E2","E3"},"Z"};
     reader.readCatalogAndComputeColors(temp_dir.path().string()+ "/test_cat.fits");
     
     BOOST_CHECK_EQUAL(reader.getColorNumber(), 2);
     
     auto id_list = reader.getSourcesId();
     BOOST_CHECK_EQUAL(id_list.size(), 4);
     BOOST_CHECK_EQUAL(id_list[0], 1);
     BOOST_CHECK_EQUAL(id_list[1], 2);
     BOOST_CHECK_EQUAL(id_list[2], 3);
     BOOST_CHECK_EQUAL(id_list[3], 4);
     
     auto z_list = reader.getSourcesZ();
     BOOST_CHECK_EQUAL(z_list.size(), 4);
     BOOST_CHECK_CLOSE(z_list[0], 0.2, 0.001);
     BOOST_CHECK_CLOSE(z_list[1], 0.5, 0.001);
     BOOST_CHECK_CLOSE(z_list[2], 0.7, 0.001);
     BOOST_CHECK_CLOSE(z_list[3], 0.9, 0.001);
     
     //Check the colors
     auto color_list = reader.getSourcesColors();
     BOOST_CHECK_EQUAL(color_list.size(), 4);
     BOOST_CHECK_EQUAL(color_list[0].size(), 2);

     //Check the errors
     auto error_list = reader.getSourcesErrors();
     BOOST_CHECK_EQUAL(error_list.size(), 4);
     BOOST_CHECK_EQUAL(error_list[0].size(), 2);

     //case 1 diff of the mag error given by square root of sum of squared error
     BOOST_CHECK_CLOSE(color_list[0][0], -1., 0.001);
     BOOST_CHECK_CLOSE(error_list[0][0], 2.236068, 0.001);
     BOOST_CHECK_CLOSE(color_list[0][1], -2., 0.001);
     BOOST_CHECK_CLOSE(error_list[0][1], 3.6055513, 0.001);
     //case 2 One or both have no measurement
     BOOST_CHECK_CLOSE(color_list[1][0], -99., 0.001);
     BOOST_CHECK_CLOSE(error_list[1][0], -99., 0.001);
     BOOST_CHECK_CLOSE(color_list[1][1], -99., 0.001);
     BOOST_CHECK_CLOSE(error_list[1][1], -99., 0.001);
     BOOST_CHECK_CLOSE(color_list[3][0], -99., 0.001);
     BOOST_CHECK_CLOSE(error_list[3][0], -99., 0.001);
     //case 3 mag_1 is a limit, the color is a lower limit
     BOOST_CHECK_CLOSE(color_list[3][1], -19., 0.001);
     BOOST_CHECK_CLOSE(error_list[3][1], -99., 0.001);
     // Case 4:  mag_2 is a limit, the color is a upper limit
     BOOST_CHECK_CLOSE(color_list[2][0], 19., 0.001);
     BOOST_CHECK_CLOSE(error_list[2][0], 99., 0.001);
     // Case 5: Both limits
     BOOST_CHECK_CLOSE(color_list[2][1], -99., 0.001);
     BOOST_CHECK_CLOSE(error_list[2][1], -99., 0.001);
}


//-----------------------------------------------------------------------------

BOOST_AUTO_TEST_SUITE_END ()

} /* namespace SOM */
}
