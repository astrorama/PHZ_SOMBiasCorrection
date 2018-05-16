
#ifndef _PHZ_SOM_BIAS_CORRECTION_COMPUTESOMMEANSPECZCONFIG_H
#define _PHZ_SOM_BIAS_CORRECTION_COMPUTESOMMEANSPECZCONFIG_H

#include <vector>
#include <string>
#include <boost/filesystem.hpp>
#include "Configuration/Configuration.h"

namespace Euclid {
namespace PHZ_SOMBiasCorrection {


class ComputeSomMeanSpecZConfig : public Configuration::Configuration {

public:

  /// Constructs a new ProjectCatalogConfig object
  ComputeSomMeanSpecZConfig(long manager_id);

  /// Destructor
  virtual ~ComputeSomMeanSpecZConfig() = default;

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


  std::string getOutputSpecZCatalogName() const;
  std::string getInputSOMFileName() const;



private:

  std::string m_input_som_file = "";
  std::string m_output_spec_z_catalog_name = "";


}; /* End of ComputeSomMeanSpecZConfig class */

} /* namespace PHZ_SOMBiasCorrection */
} /* namespace Euclid */


#endif
