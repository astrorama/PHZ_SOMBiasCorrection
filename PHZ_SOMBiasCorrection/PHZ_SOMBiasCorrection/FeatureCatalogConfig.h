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
 * @file PHZ_SOMBiasCorrection/FeatureCatalogConfig.h
 * @date 07/06/17
 * @author fdubath
 */

#ifndef _PHZ_SOM_BIAS_CORRECTION_FEATURECATALOGCONFIG_H
#define _PHZ_SOM_BIAS_CORRECTION_FEATURECATALOGCONFIG_H

#include <vector>
#include <string>
#include <boost/filesystem.hpp>
#include "Configuration/Configuration.h"

namespace Euclid {
namespace PHZ_SOMBiasCorrection {

/**
 * @class FeatureCatalogConfig
 *
 * @brief
 * Configuration class for enabling computation of colors and/or flux ratio from the photometric catalog input
 */
class FeatureCatalogConfig : public Configuration::Configuration {

public:

  /**
   * @brief
   * Construct a new FeatureCatalogConfig
   *
   @param manager_id
   *    The id of the Config Manager the new object has to be assigned at
   */
	FeatureCatalogConfig(long manager_id);

  /// Destructor
  virtual ~FeatureCatalogConfig() = default;

  /**
   * @brief
   * Returns the program options defined by the FeatureCatalogConfig
   *
   * @details
   * These options are:
   * - color-definition   : must follow <colorName>,<flux_1>,<error_1>,<flux_2>,<error_2>
   * - flux-ratio-definition   : must follow <ratioName>,<flux_1>,<error_1>,<flux_2>,<error_2>
   * - default-error : default error when the error column is missing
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
   * Get the number of colors defined in the configuration inputs
   *
   * @return
   *    The number of colors
   */
  size_t getColorNumber();

  /**
    * @brief
    * Get the number of Flux Ratio defined in the configuration inputs
    *
    * @return
    *    The number of Flux Ratio
    */
  size_t getFluxRatioNumber();
  
    /**
    * @brief
    * Get the number of Luptitude defined in the configuration inputs
    *
    * @return
    *    The number of Luptitude
    */
  size_t getLuptitudeNumber();

   /**
     * @brief
     * Get the total number of feature defined in the configuration inputs
     *
     * @return
     *    The number of feature
     */
  size_t getFeatureNumber();


private:
    
    size_t m_color_number;
    size_t m_fluxratio_number;
    size_t m_luptitude_number;

}; /* End of FeatureCatalogConfig class */

} /* namespace PHZ_SOMBiasCorrection */
} /* namespace Euclid */


#endif
