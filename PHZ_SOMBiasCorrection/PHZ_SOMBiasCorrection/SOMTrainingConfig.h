
#ifndef _PHZ_SOM_BIAS_CORRECTION_SOMTRAININGCONFIG_H
#define _PHZ_SOM_BIAS_CORRECTION_SOMTRAININGCONFIG_H

#include <vector>
#include <string>
#include <boost/filesystem.hpp>
#include "Configuration/Configuration.h"

namespace Euclid {
namespace PHZ_SOMBiasCorrection {


class SOMTrainingConfig : public Configuration::Configuration {

public:

  /// Constructs a new ColorCatalogConfig object
  SOMTrainingConfig(long manager_id);

  /// Destructor
  virtual ~SOMTrainingConfig() = default;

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

  unsigned int getXDim() const;
  unsigned int getYDim() const;
  unsigned int getIterationNumber() const;
  std::string getOutputFileName() const;



private:
  unsigned int m_x_dim = 0;
  unsigned int m_y_dim = 0;
  unsigned int m_iteration_number = 0;
  std::string m_output_som_file = "";


}; /* End of SOMTrainingConfig class */

} /* namespace PHZ_SOMBiasCorrection */
} /* namespace Euclid */


#endif
