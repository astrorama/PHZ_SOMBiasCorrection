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
 * @file PHZ_SOMBiasCorrection/SOMTrainingConfig.h
 * @date 07/06/17
 * @author fdubath
 */

#ifndef _PHZ_SOM_BIAS_CORRECTION_SOMTRAININGCONFIG_H
#define _PHZ_SOM_BIAS_CORRECTION_SOMTRAININGCONFIG_H

#include <vector>
#include <string>
#include <boost/filesystem.hpp>
#include "Configuration/Configuration.h"

namespace Euclid {
namespace PHZ_SOMBiasCorrection {

/**
 * @class SOMTrainingConfig
 *
 * @brief
 * Configuration class for the SOMTraining executable
 */
class SOMTrainingConfig : public Configuration::Configuration {

public:

  /**
   * @brief
   * Construct a new SOMTrainingConfig
   *
   @param manager_id
   *    The id of the Config Manager the new object has to be assigned at
   */
  SOMTrainingConfig(long manager_id);

  /// Destructor
  virtual ~SOMTrainingConfig() = default;

  /**
   * @brief
   * Returns the program options defined by the FeatureCatalogConfig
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
  *   Get the X axis dimension of the SOM grid
  *
  *  @return
  *    the X axis dimension of the SOM grid
  */
  unsigned int getXDim() const;

  /**
    * @brief
    *   Get the Y axis dimension of the SOM grid
    *
    *  @return
    *    the Y axis dimension of the SOM grid
    */
  unsigned int getYDim() const;

  /**
    * @brief
    *   Get the number of iteration for the training of the SOM
    *
    *  @return
    *     the number of iteration
    */
  unsigned int getIterationNumber() const;

  /**
    * @brief
    *   Get the Output file name to store the SOM
    *
    *  @return
    *     the Output file name
    */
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
