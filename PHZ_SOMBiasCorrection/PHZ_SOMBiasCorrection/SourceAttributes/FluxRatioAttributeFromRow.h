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

#ifndef ATTRIBUT_FLUXRATIO_ATTRIBUTEFROMROW_H_
#define ATTRIBUT_FLUXRATIO_ATTRIBUTEFROMROW_H_
#include <map>
#include <utility>
#include <string>
#include <memory>


#include "ElementsKernel/Export.h"

#include "SourceCatalog/AttributeFromRow.h"
#include "SourceCatalog/Catalog.h"
#include "Table/Table.h"

namespace Euclid {
namespace PHZ_SOMBiasCorrection {

class  FluxErrorAttributeFromRow : public SourceCatalog::AttributeFromRow {
public:

	FluxErrorAttributeFromRow(std::shared_ptr<Euclid::Table::ColumnInfo> column_info_ptr,
      const std::vector<std::pair<std::string,std::pair< std::pair<std::string, std::string>,  std::pair<std::string, std::string>>>>& filter_name_mapping,
      std::string missing_error_key, double default_error_value);

  virtual ~FluxErrorAttributeFromRow();

  std::unique_ptr<SourceCatalog::Attribute> createAttribute(const Euclid::Table::Row& row) override;

private:
  double combineError(double err_1, double err_2);

  std::pair<double, double> getRatioAndError(double flux_1, double err_1, double flux_2, double err_2);

  /*
   * Map the correspondence between the filterName and the indexes used in the Table columns
   */
  std::map<std::string, std::pair<std::pair<size_t, int>,std::pair<size_t, int>>> m_table_index_map;



  /*
   * Pointer to the shared Flux Ratio name vector
   */
  std::shared_ptr<std::vector<std::string>> m_ratio_name_vector_ptr;
  std::string m_missing_error_key;
  double m_default_error_value;


};

} // namespace PHZ_SOMBiasCorrection
} // end of namespace Euclid

#endif // ATTRIBUT_FLUXRATIO_ATTRIBUTEFROMROW_H_
