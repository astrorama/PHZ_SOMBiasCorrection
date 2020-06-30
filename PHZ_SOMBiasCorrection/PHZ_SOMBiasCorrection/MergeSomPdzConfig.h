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
 * @file PHZ_SOMBiasCorrection/MergeSomPdzConfig.h
 * @date 07/06/17
 * @author fdubath
 */

#ifndef _PHZ_SOM_BIAS_CORRECTION_MERGESOMPDZCONFIG_H
#define _PHZ_SOM_BIAS_CORRECTION_MERGESOMPDZCONFIG_H

#include <vector>
#include <string>
#include <boost/filesystem.hpp>
#include "Configuration/Configuration.h"

namespace Euclid {
namespace PHZ_SOMBiasCorrection {

/**
 * @class MergeSomPdzConfig
 *
 * @brief
 * Configuration class for the MergeSomPdz executable
 */
class MergeSomPdzConfig : public Configuration::Configuration {

public:

  /**
   * @brief
   * Construct a new MergeSomPdzConfig
   *
   @param manager_id
   *    The id of the Config Manager the new object has to be assigned at
   */
  MergeSomPdzConfig(long manager_id);

  /// Destructor
  virtual ~MergeSomPdzConfig() = default;

  /**
   * @brief
   * Returns the program options defined by the MergeSomPdzConfig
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
   *Helper methods for extracting a list of file from a json file
   *
   * @param json_path
   *    the path to the json file containing the list of files to be treated
   *
   * @return
   *    a vector of string containing the files names listed into the json
   */
  static std::vector<std::string> readJson(std::string json_path);

  /**
  * @brief
  * Get the list of files containing the PDZ
  *
  *  @return
  *    a vector of string containing the files names
  */
  std::vector<std::string> getInputSOMPDZfiles() const;

  /**
  * @brief
  * Get the file name where to store the merge
  *
  *  @return
  *    the file name where to store the merge
  */
  std::string getOutputSOMPDZName() const;



private:

  std::vector<std::string> m_input_files;
  std::string m_output_file = "";


}; /* End of MergeSomPdzConfig class */

} /* namespace PHZ_SOMBiasCorrection */
} /* namespace Euclid */


#endif
