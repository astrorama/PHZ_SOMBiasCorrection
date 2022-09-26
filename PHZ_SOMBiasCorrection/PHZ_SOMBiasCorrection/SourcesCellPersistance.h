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
 * @file PHZ_SOMBiasCorrection/SourcesCellPersistance.h
 * @date 06/07/17
 * @author fdubath
 */

#ifndef _PHZ_SOM_BIAS_CORRECTION_SOURCESCELLPERSISTANCE_H
#define _PHZ_SOM_BIAS_CORRECTION_SOURCESCELLPERSISTANCE_H

#include <string>
#include <utility>
#include <vector>

#include "SourceCatalog/Source.h"

namespace Euclid {
namespace PHZ_SOMBiasCorrection {

/**
 * @class SourcesCellPersistance
 * @brief
 *
 */
class SourcesCellPersistance {
 public:
  /**
   * @brief Destructor
   */
  virtual ~SourcesCellPersistance() = default;

  static void WriteToFile(
      const std::vector<SourceCatalog::Source::id_type>& sources_id,
      const std::vector<std::pair<unsigned int, unsigned int>>& sources_cell,
      const std::vector<double>& sources_dist, std::string path);

 private:
}; /* End of SourcesCellPersistance class */

} /* namespace PHZ_SOMBiasCorrection */
}  // namespace Euclid

#endif
