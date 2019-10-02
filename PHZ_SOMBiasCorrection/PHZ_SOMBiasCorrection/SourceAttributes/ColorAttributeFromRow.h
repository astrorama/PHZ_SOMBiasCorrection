
#ifndef COLORATTRIBUTEFROMROW_H_
#define COLORATTRIBUTEFROMROW_H_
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

class  ColorAttributeFromRow : public SourceCatalog::AttributeFromRow {
public:

  ColorAttributeFromRow(std::shared_ptr<Euclid::Table::ColumnInfo> column_info_ptr,
      const std::vector<std::pair<std::string,std::pair< std::pair<std::string, std::string>,  std::pair<std::string, std::string>>>>& filter_name_mapping,
      std::string missing_error_key, double default_error_value);

  virtual ~ColorAttributeFromRow();

  std::unique_ptr<SourceCatalog::Attribute> createAttribute(const Euclid::Table::Row& row) override;

private:
  double combineError(double err_1, double err_2);

  std::pair<double, double> getColorAndError(double flux_1, double err_1, double flux_2, double err_2);

  /*
   * Map the correspondence between the filterName and the indexes used in the Table columns
   */
  std::map<std::string, std::pair<std::pair<size_t, int>,std::pair<size_t, int>>> m_table_index_map;



  /*
   * Pointer to the shared color name vector
   */
  std::shared_ptr<std::vector<std::string>> m_color_name_vector_ptr;
  std::string m_missing_error_key;
  double m_default_error_value;


};

} // namespace PHZ_SOMBiasCorrection
} // end of namespace Euclid

#endif // COLORATTRIBUTEFROMROW_H_
