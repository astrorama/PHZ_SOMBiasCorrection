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

#ifndef _PHZ_SOM_BIAS_CORRECTION_SERIALIZESOMPDF_H
#define _PHZ_SOM_BIAS_CORRECTION_SERIALIZESOMPDF_H

#include <iostream>
#include <string>
#include <CCfits/CCfits>
#include "ElementsKernel/Exception.h"
#include "SOM/SOMProjector.h"
#include "SOM/ImplTools.h"
#include "PHZ_SOMBiasCorrection/serializeSOMPdf.h"
#include "Table/TableWriter.h"
#include "Table/AsciiWriter.h"
#include "Table/FitsWriter.h"
#include "Table/FitsReader.h"
#include "Table/Table.h"
#include "Table/Row.h"
#include "ElementsKernel/Logging.h"
#include "AlexandriaKernel/memory_tools.h" // make_unique

namespace Euclid {
namespace PHZ_SOMBiasCorrection {

static Elements::Logging logger_ser = Elements::Logging::getLogger("serializeSOMPdf");

void pdfGridFitsExport(const std::string& filename, const SOM::SOMProjector::ProjectGrid<std::vector<double>>& grid) {


  // get the writer based on the extention
     std::unique_ptr<Table::TableWriter> writer {};
     if (filename.find(".fits") != std::string::npos || filename.find(".FITS") != std::string::npos){
         writer = Euclid::make_unique<Table::FitsWriter>(filename);
         static_cast<Table::FitsWriter *>(writer.get())->setFormat(Table::FitsWriter::Format::BINARY);
         static_cast<Table::FitsWriter *>(writer.get())->setHduName("BinaryTable");
         logger_ser.info("FITS file selected");
     } else {
         writer = Euclid::make_unique<Table::AsciiWriter>(filename);
     }

  // build the columns list
    std::vector<Euclid::Table::ColumnInfo::info_type> info_list {
             Euclid::Table::ColumnInfo::info_type("BIAS_ID", typeid(int)),
             Euclid::Table::ColumnInfo::info_type("CO_ADDED_PDZ", typeid(std::vector<float>))
    };

    std::shared_ptr<Euclid::Table::ColumnInfo> column_info {new Euclid::Table::ColumnInfo {info_list}};




    // build the row list
    std::vector<Table::Row> row_list {};
    for(auto iter=grid.begin(); iter!=grid.end(); ++iter) {
        int id = iter.axisValue<0>()*10000+iter.axisValue<1>();
        // Copy the PDZ in a float vector, because we want to store float results
        std::vector<Euclid::Table::Row::cell_type>  values {
          int(id),
          std::vector<float>{iter->begin(), iter->end()}
        };
        Euclid::Table::Row row {values, column_info};
        row_list.push_back(row);
    }

    std::size_t x = grid.getAxis<0>().size();
    std::size_t y = grid.getAxis<1>().size();
    std::size_t pdf_size = grid.begin()->size();

    writer->addComment("X_AXIS_SIZE : " + std::to_string(x));
    writer->addComment("Y_AXIS_SIZE : " + std::to_string(y));
    writer->addComment("PDF_SIZE : " + std::to_string(pdf_size));

	logger_ser.info("X_AXIS_SIZE : " + std::to_string(x));
	logger_ser.info("Y_AXIS_SIZE : " + std::to_string(y));
	logger_ser.info("PDF_SIZE : " + std::to_string(pdf_size));
	logger_ser.info("Row number : " + std::to_string(row_list.size()));

    // write the data
    Table::Table out_table {row_list};
    writer->addData(out_table);


}

std::pair<long,long> splitBiasId(long bias_id){
   long x = bias_id/10000;
   long y = bias_id % 10000;
   return std::make_pair(x,y);
}


SOM::SOMProjector::ProjectGrid<std::vector<double>> pdfGridFitsImport(const std::string& filename) {

  auto reader = Table::FitsReader(filename);
  auto table = reader.read();
  long x=0;
  long y=0;
  for (auto& row : table){
    long bias_id = boost::get<int>(row["BIAS_ID"]);
    auto coo = splitBiasId(bias_id);
    if (coo.first>x){
      x=coo.first;
    }
    if (coo.second>y){
      y=coo.second;
    }
  }
  ++x;
  ++y;

  std::size_t pdf_size = boost::get<std::vector<double>>((*table.begin())["CO_ADDED_PDZ"]).size();

  // Copy the data in a SOM object
  SOM::SOMProjector::ProjectGrid<std::vector<double>> result {SOM::ImplTools::indexAxis("X", x), SOM::ImplTools::indexAxis("Y", y)};

  auto init_cell = std::vector<double>(pdf_size,0.);
  for (auto& cell : result) {
     cell = init_cell;
  }

  for (auto& row : table){
     long bias_id = boost::get<int>(row["BIAS_ID"]);
     auto coo = splitBiasId(bias_id);
     auto& w_arr = result(coo.first,coo.second);
     for (std::size_t w_i = 0; w_i < pdf_size; ++w_i) {
       w_arr[w_i] = boost::get<std::vector<double>>(row["CO_ADDED_PDZ"])[w_i];
     }
  }


  return std::move(result);

}


void specZGridFitsExport(const std::string& filename, const SOM::SOMProjector::ProjectGrid<std::pair<double,double>>& grid) {


  // get the writer based on the extention
     std::unique_ptr<Table::TableWriter> writer {};
     if (filename.find(".fits") != std::string::npos || filename.find(".FITS") != std::string::npos){
         writer = Euclid::make_unique<Table::FitsWriter>(filename, true);
     } else {
         writer = Euclid::make_unique<Table::AsciiWriter>(filename);
     }

  // build the columns list
    std::vector<Euclid::Table::ColumnInfo::info_type> info_list {
             Euclid::Table::ColumnInfo::info_type("BIAS_ID", typeid(int)),
             Euclid::Table::ColumnInfo::info_type("SPEC_Z", typeid(double))
    };

    std::shared_ptr<Euclid::Table::ColumnInfo> column_info {new Euclid::Table::ColumnInfo {info_list}};




    // build the row list
    std::vector<Table::Row> row_list {};
    for(auto iter=grid.begin(); iter!=grid.end(); ++iter) {
        int id = iter.axisValue<0>()*10000+iter.axisValue<1>();

        auto pair = *iter;
        double mean_z = -99;
        if (pair.second>0){
          mean_z=pair.first/pair.second;
        }
        std::vector<Euclid::Table::Row::cell_type>  values {
          int(id),
          double(mean_z)
        };
        Euclid::Table::Row row {values, column_info};
        row_list.push_back(row);
    }

    std::size_t x = grid.getAxis<0>().size();
    std::size_t y = grid.getAxis<1>().size();

    writer->addComment("X_AXIS_SIZE : " + std::to_string(x));
    writer->addComment("Y_AXIS_SIZE : " + std::to_string(y));

    // write the data
    Table::Table out_table {row_list};
    writer->addData(out_table);


}



}
}

#endif /* _PHZ_SOM_BIAS_CORRECTION_SERIALIZESOMPDF_H */

