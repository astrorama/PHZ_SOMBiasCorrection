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

/**
 * @file PHZ_SOMBiasCorrection/ComputeSomMeanSpecZConfig.h
 * @date 07/06/17
 * @author fdubath
 */

#ifndef _PHZ_SOM_BIAS_CORRECTION_COMPUTESOMMEANSPECZCONFIG_H
#define _PHZ_SOM_BIAS_CORRECTION_COMPUTESOMMEANSPECZCONFIG_H

#include <vector>
#include <string>
#include <boost/filesystem.hpp>
#include "Configuration/Configuration.h"

namespace Euclid {
namespace PHZ_SOMBiasCorrection {

/**
 * @class ComputeSomMeanSpecZConfig
 *
 * @brief
 * Configuration class for the ComputeSomMeanSpecZ executable
 */
class ComputeSomMeanSpecZConfig : public Configuration::Configuration {

public:

  /**
   * @brief
   * Construct a new ComputeSomMeanSpecZConfig
   *
   @param manager_id
   *    The id of the Config Manager the new object has to be assigned at
   */
  ComputeSomMeanSpecZConfig(long manager_id);

  /// Destructor
  virtual ~ComputeSomMeanSpecZConfig() = default;

  /**
   * @brief
   * Returns the program options defined by the FeatureCatalogConfig
   *
   */
  std::map<std::string, OptionDescriptionList> getProgramOptions() override;

  /**
   * @brief
   * Perform the checks and initialize the internal variable from the input params
   *
   * @param args
   *    The user parameters
   */
  void initialize(const UserValues& args) override;


  /**
   * @brief
   * Get the Name of the Output Catalog defined in the configuration inputs
   *
   * @return
   *    The Output Catalog Name
   */
  std::string getOutputSpecZCatalogName() const;

  /**
   * @brief
   * Get the Name of the file containing the SOM as defined in the configuration inputs
   *
   * @return
   *    The Name of the file containing the SOM
   */
  std::string getInputSOMFileName() const;



private:

  std::string m_input_som_file = "";
  std::string m_output_spec_z_catalog_name = "";


}; /* End of ComputeSomMeanSpecZConfig class */

} /* namespace PHZ_SOMBiasCorrection */
} /* namespace Euclid */


#endif
