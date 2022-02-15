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

#include <typeindex>
#include <cmath>
#include "ElementsKernel/Real.h"
#include "PHZ_SOMBiasCorrection/SourceAttributes/ColorAttributeFromRow.h"
#include "PHZ_SOMBiasCorrection/SourceAttributes/Color.h"

#include "SourceCatalog/PhotometryParsingException.h"


#include "ElementsKernel/Exception.h"
#include "ElementsKernel/Real.h"
#include "Table/CastVisitor.h"
#include "ElementsKernel/Logging.h"


using namespace std;

namespace Euclid {
namespace PHZ_SOMBiasCorrection {


static Elements::Logging logger = Elements::Logging::getLogger("ColorAttributeFromRow");

ColorAttributeFromRow::ColorAttributeFromRow(
    std::shared_ptr<Euclid::Table::ColumnInfo> column_info_ptr,
    const std::vector<std::pair<std::string,std::pair< std::pair<std::string, std::string>,  std::pair<std::string, std::string>>>>& filter_name_mapping,
    std::string missing_error_key, double default_error_value){

  unique_ptr<size_t> flux_column_index_ptr;
  unique_ptr<size_t> error_column_index_ptr;
  m_color_name_vector_ptr = shared_ptr<vector<string>>{new vector<string>{} };
  m_missing_error_key = missing_error_key;
  m_default_error_value = default_error_value;

  for (auto color_map : filter_name_mapping){
    flux_column_index_ptr = column_info_ptr->find(color_map.second.first.first);
    if (flux_column_index_ptr == nullptr) {
           throw Elements::Exception() << "Column info does not have the flux column "
                                       << color_map.second.first.first;
    }

    int error_1_index = -1;
    if (color_map.second.first.second != missing_error_key) {
        error_column_index_ptr = column_info_ptr->find(color_map.second.first.second);
        if (error_column_index_ptr == nullptr) {
                throw Elements::Exception() << "Column info does not have the error column "
                                            << color_map.second.first.second;
        }
        error_1_index = *(error_column_index_ptr);
    } else {
      logger.info()<<"Using default error ("<<default_error_value<<") for flux "<<color_map.second.first.first;
    }

    auto first_index_set = make_pair(*(flux_column_index_ptr), error_1_index);


    flux_column_index_ptr = column_info_ptr->find(color_map.second.second.first);
    if (flux_column_index_ptr == nullptr) {
            throw Elements::Exception() << "Column info does not have the flux column "
                                        << color_map.second.second.first;
    }

    int error_2_index = -1;
    if (color_map.second.second.second != missing_error_key) {
      error_column_index_ptr = column_info_ptr->find(color_map.second.second.second);
      if (error_column_index_ptr == nullptr) {
           throw Elements::Exception() << "Column info does not have the flux error column "
                                       << color_map.second.second.second;
       }
        error_2_index = *(error_column_index_ptr);
    } else {
      logger.info()<<"Using default error ("<<default_error_value<<") for flux "<<color_map.second.second.first;
    }

    auto secon_index_set = make_pair(*(flux_column_index_ptr), error_2_index);

    m_table_index_map[color_map.first]= make_pair(first_index_set, secon_index_set);
    // fill the shared pointer to the filter name vector
    m_color_name_vector_ptr->push_back(color_map.first);
  }
}

ColorAttributeFromRow::~ColorAttributeFromRow() {}

double ColorAttributeFromRow::combineError(double err_1, double err_2){
      return std::sqrt(err_1*err_1+err_2*err_2);
  }

std::pair<double, double> ColorAttributeFromRow::getColorAndError(double flux_1, double err_1, double flux_2, double err_2){


  if (flux_1<=0){
    flux_1=err_1;
  }

  if (flux_2<=0){
     flux_2=err_2;
  }

  double color = std::log10(flux_1/flux_2);
  double error =(err_1/flux_1+err_2/flux_2)/std::log(10.);

  return std::make_pair(color,error);
}

unique_ptr<SourceCatalog::Attribute> ColorAttributeFromRow::createAttribute(
    const Euclid::Table::Row& row) {

  vector<ColorErrorPair> color_vector {};


  for (auto& color_info : m_table_index_map) {
    Euclid::Table::Row::cell_type flux_1_cell = row[color_info.second.first.first];
    double flux_1 = boost::apply_visitor(Table::CastVisitor<double>{}, flux_1_cell);

    double error_1 = m_default_error_value;
    if (color_info.second.first.second != -1) {
      Euclid::Table::Row::cell_type error_1_cell = row[color_info.second.first.second];
      error_1 = boost::apply_visitor(Table::CastVisitor<double>{}, error_1_cell);
    }

    Euclid::Table::Row::cell_type flux_2_cell = row[color_info.second.second.first];
    double flux_2 = boost::apply_visitor(Table::CastVisitor<double>{}, flux_2_cell);

    double error_2 = m_default_error_value;
    if (color_info.second.second.second != -1) {
        Euclid::Table::Row::cell_type error_2_cell = row[color_info.second.second.second];
        error_2 = boost::apply_visitor(Table::CastVisitor<double>{}, error_2_cell);
    }

    if (std::isinf(flux_1) ){
      throw SourceCatalog::PhotometryParsingException(
                               "Infinite flux encountered when parsing the Colors",
                               flux_1,
                               error_1);
    }
    if (std::isinf(flux_2) ){
      throw SourceCatalog::PhotometryParsingException(
                                   "Infinite flux encountered when parsing the Colors",
                                   flux_2,
                                   error_2);
    }

    if (std::isnan(flux_1) ){
      throw SourceCatalog::PhotometryParsingException(
                    "NAN flux encountered when parsing the color",
                    flux_1,
                    error_1);
    }
    if (std::isnan(flux_2) ){
      throw SourceCatalog::PhotometryParsingException(
                        "NAN flux encountered when parsing the color",
                        flux_2,
                        error_2);
    }


      auto combined = getColorAndError(flux_1, error_1, flux_2, error_2);
      color_vector.push_back(PHZ_SOMBiasCorrection::ColorErrorPair{combined.first, combined.second});

  }//Eof for

  unique_ptr<SourceCatalog::Attribute> color_ptr { new Color{m_color_name_vector_ptr, color_vector } };

  return move(color_ptr);
}

} // namespace PHZ_SOMBiasCorrection
} // end of namespace Euclid

