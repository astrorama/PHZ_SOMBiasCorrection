
#ifndef _PHZ_SOM_BIAS_CORRECTION_MERGESOMPDZCONFIG_H
#define _PHZ_SOM_BIAS_CORRECTION_MERGESOMPDZCONFIG_H

#include <vector>
#include <string>
#include <boost/filesystem.hpp>
#include "Configuration/Configuration.h"

namespace Euclid {
namespace PHZ_SOMBiasCorrection {


class MergeSomPdzConfig : public Configuration::Configuration {

public:

  /// Constructs a new ProjectCatalogConfig object
  MergeSomPdzConfig(long manager_id);

  /// Destructor
  virtual ~MergeSomPdzConfig() = default;

  /**
   * @brief
   * Returns the program options defined by the MergeSomPdzConfig
   *
   * @details
   * These options are:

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


  std::string getInputSOMPDZName1() const;
  std::string getInputSOMPDZName2() const;
  std::string getOutputSOMPDZName() const;



private:

  std::string m_input_1_file = "";
  std::string m_input_2_file = "";
  std::string m_output_file = "";


}; /* End of MergeSomPdzConfig class */

} /* namespace PHZ_SOMBiasCorrection */
} /* namespace Euclid */


#endif
