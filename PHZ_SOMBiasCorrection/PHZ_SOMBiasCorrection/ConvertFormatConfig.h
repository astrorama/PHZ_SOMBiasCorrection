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
 * @file PHZ_SOMBiasCorrection/ConvertFormatConfig.h
 * @date 19/11/2021
 * @author fdubath
 */

#ifndef _PHZ_SOM_BIAS_CORRECTION_CONVERTFORMAT_CONFIG_H
#define _PHZ_SOM_BIAS_CORRECTION_CONVERTFORMAT_CONFIG_H

#include <vector>
#include <string>
#include <boost/filesystem.hpp>
#include "Configuration/Configuration.h"

namespace Euclid {
namespace PHZ_SOMBiasCorrection {

/**
 * @class ConvertFormatConfig
 *
 * @brief
 * Configuration class for the ConvertFormat executable
 */
class ConvertFormatConfig : public Configuration::Configuration {

public:

  /**
   * @brief
   * Construct a new ConvertFormatConfig
   *
   @param manager_id
   *    The id of the Config Manager the new object has to be assigned at
   */
	ConvertFormatConfig(long manager_id);

  /// Destructor
  virtual ~ConvertFormatConfig() = default;

  /**
   * @brief
   * Returns the program options defined by the ConvertFormat
   *
   * @details
   * These options are:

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
  std::string getOutputSOMFileName() const;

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
  std::string m_output_som_file = "";


}; /* End of ConvertFormatConfig class */

} /* namespace PHZ_SOMBiasCorrection */
} /* namespace Euclid */


#endif
