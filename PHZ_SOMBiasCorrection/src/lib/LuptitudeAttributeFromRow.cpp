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

#include "PHZ_SOMBiasCorrection/SourceAttributes/LuptitudeAttributeFromRow.h"

#include <cmath>
#include <math.h>
#include <typeindex>

#include "ElementsKernel/Exception.h"
#include "ElementsKernel/Logging.h"
#include "ElementsKernel/Real.h"
#include "PHZ_SOMBiasCorrection/SourceAttributes/Feature.h"
#include "SourceCatalog/PhotometryParsingException.h"
#include "Table/CastVisitor.h"

using namespace std;

namespace Euclid {
namespace PHZ_SOMBiasCorrection {

static Elements::Logging logger = Elements::Logging::getLogger("LuptitudeAttributeFromRow");

LuptitudeAttributeFromRow::LuptitudeAttributeFromRow(
    std::shared_ptr<Euclid::Table::ColumnInfo> column_info_ptr,
    const std::vector<std::pair<std::string,std::pair< std::pair<std::string, std::string>, double>>>& luptitude_mapping,
    std::string missing_error_key, double default_error_value) {
  unique_ptr<size_t> flux_column_index_ptr;
  unique_ptr<size_t> error_column_index_ptr;
  m_luptitude_name_vector_ptr = shared_ptr<vector<string>>{new vector<string>{}};
  m_missing_error_key     = missing_error_key;
  m_default_error_value   = default_error_value;

  for (auto luptitude_map : luptitude_mapping) {
    flux_column_index_ptr = column_info_ptr->find(luptitude_map.second.first.first);
    if (flux_column_index_ptr == nullptr) {
      throw Elements::Exception() << "Column info does not have the flux column " << luptitude_map.second.first.first;
    }

    int error_1_index = -1;
    if (luptitude_map.second.first.second != missing_error_key) {
      error_column_index_ptr = column_info_ptr->find(luptitude_map.second.first.second);
      if (error_column_index_ptr == nullptr) {
        throw Elements::Exception() << "Column info does not have the error column " << luptitude_map.second.first.second;
      }
      error_1_index = *(error_column_index_ptr);
    } else {
      logger.info() << "Using default error (" << default_error_value << ") for flux " << luptitude_map.second.first.first;
    }

    auto first_index_set = make_pair(*(flux_column_index_ptr), error_1_index);

  
    m_table_index_map[luptitude_map.first] = make_pair(first_index_set, luptitude_map.second.second);
    // fill the shared pointer to the filter name vector
    m_luptitude_name_vector_ptr->push_back(luptitude_map.first);
  }
}

LuptitudeAttributeFromRow::~LuptitudeAttributeFromRow() {}



std::pair<double, double> LuptitudeAttributeFromRow::getLuptitudeAndError(double flux_1, double err_1, double b) {
  double zero_point = 3.631E9; // AB mag for flux in uJy
  double a = 1.0857362; // Pogson ratio = 2.5*log10(e)
  
  double luptitude = -a*(std::asinh(flux_1/(zero_point*2.0*b))+log(b));
  double error = a*err_1/(2*zero_point*b*sqrt(flux_1*flux_1/(4*zero_point*zero_point*b*b)+1));

  return std::make_pair(luptitude, error);
}



unique_ptr<SourceCatalog::Attribute> LuptitudeAttributeFromRow::createAttribute(const Euclid::Table::Row& row) {
  vector<FeatureErrorPair> luptitude_vector{};

  for (auto& luptitude_info : m_table_index_map) {
    Euclid::Table::Row::cell_type flux_1_cell = row[luptitude_info.second.first.first];
    double                        flux_1      = boost::apply_visitor(Table::CastVisitor<double>{}, flux_1_cell);

    double error_1 = m_default_error_value;
    if (luptitude_info.second.first.second != -1) {
      Euclid::Table::Row::cell_type error_1_cell = row[luptitude_info.second.first.second];
      error_1                                    = boost::apply_visitor(Table::CastVisitor<double>{}, error_1_cell);
    }


    if (std::isinf(flux_1)) {
      throw SourceCatalog::PhotometryParsingException("Infinite flux encountered when parsing the Flux Ratio", flux_1,
                                                      error_1);
    }

    if (std::isnan(flux_1)) {
      throw SourceCatalog::PhotometryParsingException("NAN flux encountered when parsing the Flux Ratio", flux_1, error_1);
    }
   
    double b = luptitude_info.second.second;

    auto combined = getLuptitudeAndError(flux_1, error_1, b);
    luptitude_vector.push_back(PHZ_SOMBiasCorrection::FeatureErrorPair{combined.first, combined.second});

  }  // Eof for

  unique_ptr<SourceCatalog::Attribute> lupt_ptr{new Feature{m_luptitude_name_vector_ptr, luptitude_vector}};

  return lupt_ptr;
}

}  // namespace PHZ_SOMBiasCorrection
}  // end of namespace Euclid
