
#include <typeindex>
#include <cmath>
#include "ElementsKernel/Real.h"
#include "PHZ_SOMBiasCorrection/SourceAttributes/ColorAttributeFromRow.h"
#include "PHZ_SOMBiasCorrection/SourceAttributes/Color.h"

#include "SourceCatalog/PhotometryParsingException.h"


#include "ElementsKernel/Exception.h"
#include "ElementsKernel/Real.h"
#include "Table/CastVisitor.h"


using namespace std;

namespace Euclid {
namespace PHZ_SOMBiasCorrection {

ColorAttributeFromRow::ColorAttributeFromRow(
    std::shared_ptr<Euclid::Table::ColumnInfo> column_info_ptr,
    const std::vector<std::pair<std::string,std::pair< std::pair<std::string, std::string>,  std::pair<std::string, std::string>>>>& filter_name_mapping){

  unique_ptr<size_t> flux_column_index_ptr;
  unique_ptr<size_t> error_column_index_ptr;
  m_color_name_vector_ptr = shared_ptr<vector<string>>{new vector<string>{} };

  for (auto color_map : filter_name_mapping){
    flux_column_index_ptr = column_info_ptr->find(color_map.second.first.first);
    error_column_index_ptr = column_info_ptr->find(color_map.second.first.second);
    if (flux_column_index_ptr == nullptr) {
        throw Elements::Exception() << "Column info does not have the flux column "
                                    << color_map.second.first.first;
    }
    if (error_column_index_ptr == nullptr) {
        throw Elements::Exception() << "Column info does not have the flux error column "
                                    << color_map.second.first.second;
    }
    auto first_index_set = make_pair(*(flux_column_index_ptr), *(error_column_index_ptr));

    flux_column_index_ptr = column_info_ptr->find(color_map.second.second.first);
    error_column_index_ptr = column_info_ptr->find(color_map.second.second.second);
    if (flux_column_index_ptr == nullptr) {
        throw Elements::Exception() << "Column info does not have the flux column "
                                    << color_map.second.second.first;
    }
    if (error_column_index_ptr == nullptr) {
        throw Elements::Exception() << "Column info does not have the flux error column "
                                    << color_map.second.second.second;
    }
    auto secon_index_set = make_pair(*(flux_column_index_ptr), *(error_column_index_ptr));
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
    Euclid::Table::Row::cell_type error_1_cell = row[color_info.second.first.second];
    Euclid::Table::Row::cell_type flux_2_cell = row[color_info.second.second.first];
    Euclid::Table::Row::cell_type error_2_cell = row[color_info.second.second.second];

    double flux_1 = boost::apply_visitor(Table::CastVisitor<double>{}, flux_1_cell);
    double error_1 = boost::apply_visitor(Table::CastVisitor<double>{}, error_1_cell);
    double flux_2 = boost::apply_visitor(Table::CastVisitor<double>{}, flux_2_cell);
    double error_2 = boost::apply_visitor(Table::CastVisitor<double>{}, error_2_cell);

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

