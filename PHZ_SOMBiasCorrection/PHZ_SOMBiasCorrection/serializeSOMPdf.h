/*
 * Copyright (C) 2012-2021 Euclid Science Ground Segment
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

#ifndef _PHZ_SOM_BIAS_CORRECTION_SERIALIZESOMPDF_H
#define _PHZ_SOM_BIAS_CORRECTION_SERIALIZESOMPDF_H

#include "SOM/SOMProjector.h"
#include <string>
#include <vector>

namespace Euclid {
namespace PHZ_SOMBiasCorrection {

void pdfGridFitsExport(const std::string& filename, const SOM::SOMProjector::ProjectGrid<std::vector<double>>& grid);

std::pair<long, long> splitBiasId(long bias_id);

SOM::SOMProjector::ProjectGrid<std::vector<double>> pdfGridFitsImport(const std::string& filename);

void specZGridFitsExport(const std::string& filename, const std::string& hduname, const SOM::SOMProjector::ProjectGrid<std::pair<double, double>>& grid);

}  // namespace PHZ_SOMBiasCorrection
}  // namespace Euclid

#endif /* _PHZ_SOM_BIAS_CORRECTION_SERIALIZESOMPDF_H */
