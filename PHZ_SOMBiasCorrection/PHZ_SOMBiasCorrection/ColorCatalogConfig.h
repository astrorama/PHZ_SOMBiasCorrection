
#ifndef _PHZ_SOM_BIAS_CORRECTION_COLORCATALOGCONFIG_H
#define _PHZ_SOM_BIAS_CORRECTION_COLORCATALOGCONFIG_H

#include <vector>
#include <string>
#include <boost/filesystem.hpp>
#include "Configuration/Configuration.h"

namespace Euclid {
namespace PHZ_SOMBiasCorrection {


class ColorCatalogConfig : public Configuration::Configuration {

public:

  /// Constructs a new ColorCatalogConfig object
  ColorCatalogConfig(long manager_id);

  /// Destructor
  virtual ~ColorCatalogConfig() = default;

  /**
   * @brief
   * Returns the program options defined by the ColorCatalogConfig
   *
   * @details
   * These options are:
   * - color-definition   : must follow <colorName>,<flux_1>,<error_1>,<flux_2>,<error_2>
   */
  std::map<std::string, OptionDescriptionList> getProgramOptions() override;

  /**
   * @brief
   * Adds the ColorAttributeFromRow handler to the CatalogConfig
   *
   * @param args
   *    The user parameters
   */
  void initialize(const UserValues& args) override;
  
  size_t getColorNumber();


private:
    
    size_t m_color_number;

}; /* End of ColorCatalogConfig class */

} /* namespace PHZ_SOMBiasCorrection */
} /* namespace Euclid */


#endif
