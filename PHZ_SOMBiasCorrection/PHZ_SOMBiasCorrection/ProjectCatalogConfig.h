
#ifndef _PHZ_SOM_BIAS_CORRECTION_PROJECTCATALOGCONFIG_H
#define _PHZ_SOM_BIAS_CORRECTION_PROJECTCATALOGCONFIG_H

#include <vector>
#include <string>
#include <boost/filesystem.hpp>
#include "Configuration/Configuration.h"

namespace Euclid {
namespace PHZ_SOMBiasCorrection {


class ProjectCatalogConfig : public Configuration::Configuration {

public:

  /// Constructs a new ProjectCatalogConfig object
  ProjectCatalogConfig(long manager_id);

  /// Destructor
  virtual ~ProjectCatalogConfig() = default;

  /**
   * @brief
   * Returns the program options defined by the ColorCatalogConfig
   *
   * @details
   * These options are:

   */
  std::map<std::string, OptionDescriptionList> getProgramOptions() override;


  void preInitialize(const UserValues& args) override;
  /**
   * @brief
   * Adds the ColorAttributeFromRow handler to the CatalogConfig
   *
   * @param args
   *    The user parameters
   */
  void initialize(const UserValues& args) override;


  std::string getOutputCatalogName() const;
  std::string getOutputCellPDZName() const;
  std::string getInputSOMFileName() const;
  std::string getFlagColumnName() const;



private:

  std::string m_input_som_file = "";
  std::string m_output_catalog_name = "";
  std::string m_output_cell_pdz_name = "";
  std::string m_flag_column_name = "";


}; /* End of ProjectCatalogConfig class */

} /* namespace PHZ_SOMBiasCorrection */
} /* namespace Euclid */


#endif
