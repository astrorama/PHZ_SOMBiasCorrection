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

#include "PHZ_SOMBiasCorrection/AdditionalFunc.h"

namespace Euclid {
namespace PHZ_SOMBiasCorrection {

Euclid::SOM::LearningRestraintFunc::Signature powerDecay(double initial_rate) {
  return [initial_rate](std::size_t iteration, std::size_t total_iterations) -> double {
    return std::pow(initial_rate, (1.0 * iteration) / total_iterations);
  };
}

void adder(std::vector<double>& cell, const SourceCatalog::Source& src) {
  auto source_iter = src.getAttribute<SourceCatalog::Pdf<double>>()->getPdf("PDZ").begin();
  auto cell_iter   = cell.begin();
  while (cell_iter != cell.end()) {
    *cell_iter += *source_iter;
    ++cell_iter;
    ++source_iter;
  }
};

void specZAdder(std::pair<double, double>& cell, const SourceCatalog::Source& src) {
  auto source_spec_z = src.getAttribute<SourceCatalog::SpectroscopicRedshift>()->getValue();
  cell.first += source_spec_z;
  cell.second += 1;
};

}  // namespace PHZ_SOMBiasCorrection
}  // namespace Euclid