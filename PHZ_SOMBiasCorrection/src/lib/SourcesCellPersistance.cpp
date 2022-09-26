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
 * @file src/lib/SourcesCellPersistance.cpp
 * @date 06/07/17
 * @author fdubath
 */

#include "PHZ_SOMBiasCorrection/SourcesCellPersistance.h"

#include "AlexandriaKernel/memory_tools.h"
#include "ElementsKernel/Exception.h"
#include "Table/AsciiWriter.h"
#include "Table/FitsWriter.h"
#include "Table/Row.h"
#include "Table/Table.h"
#include "Table/TableWriter.h"

namespace Euclid {
namespace PHZ_SOMBiasCorrection {

void SourcesCellPersistance::WriteToFile(
    const std::vector<SourceCatalog::Source::id_type>& sources_id,
    const std::vector<std::pair<unsigned int, unsigned int>>& sources_cell,
    const std::vector<double>& sources_dist, std::string path) {
  if (sources_id.size() != sources_cell.size()) {
    throw Elements::Exception(
        "sources_id and sources_cell vectors must have the same number of "
        "elements.");
  }

  // get the writer based on the extention
  std::unique_ptr<Table::TableWriter> writer{};
  if (path.find(".fits") != std::string::npos ||
      path.find(".FITS") != std::string::npos) {
    writer = make_unique<Table::FitsWriter>(path, true);
  } else {
    writer = make_unique<Table::AsciiWriter>(path);
  }

  // build the columns list
  std::vector<Euclid::Table::ColumnInfo::info_type> info_list{
      Euclid::Table::ColumnInfo::info_type("OBJECT_ID", typeid(long)),
      Euclid::Table::ColumnInfo::info_type("BIAS_MAP_ID", typeid(int)),
      Euclid::Table::ColumnInfo::info_type("BMU_DISTANCE", typeid(double))};

  std::shared_ptr<Euclid::Table::ColumnInfo> column_info{
      new Euclid::Table::ColumnInfo{info_list}};

  // build the row list
  std::vector<Table::Row> row_list{};
  for (unsigned int i = 0; i < sources_id.size(); ++i) {
    std::vector<Euclid::Table::Row::cell_type> values{
        sources_id[i],
        int(sources_cell[i].first * 10000 + sources_cell[i].second),
        sources_dist[i]};
    Euclid::Table::Row row{values, column_info};
    row_list.push_back(row);
  }

  // write the data
  if (row_list.empty()) {
    Table::Table out_table{column_info};
    writer->addData(out_table);

  } else {
    Table::Table out_table{row_list};
    writer->addData(out_table);
  }
}

}  // namespace PHZ_SOMBiasCorrection
}  // namespace Euclid
