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

/**
 * @file PHZ_SOMBiasCorrection/AdditionalFunc.h
 * @date 06/07/17
 * @author fdubath
 */

#ifndef _PHZ_SOM_BIAS_CORRECTION_ADDITIONALFUNC_H
#define _PHZ_SOM_BIAS_CORRECTION_ADDITIONALFUNC_H

#include "PHZ_SOMBiasCorrection/SourceAttributes/Feature.h"
#include "SOM/LearningRestraintFunc.h"
#include "SourceCatalog/Source.h"
#include "SourceCatalog/SourceAttributes/Pdf.h"
#include "SourceCatalog/SourceAttributes/SpectroscopicRedshift.h"
#include <cmath>
#include <string>
#include <vector>
#include "ElementsKernel/Logging.h"

namespace Euclid {
namespace PHZ_SOMBiasCorrection {
static Elements::Logging logger = Elements::Logging::getLogger("AdditionalFunc");

/*
 * Implement a LearningRestraintFunction defined a s a power decay
 *  @param initial_rate is the initial parameter which power is taken
 */
Euclid::SOM::LearningRestraintFunc::Signature powerDecay(double initial_rate);

/*
 * copy the weight as an array
 */
class WeightFunctor {
public:
  std::vector<double> operator()(const std::vector<double>& vt) {
    return vt;
  }
};

/*
 * Copy the source feature in an array
 *  @param src the reference to the source object
 */
class SourceWeightFunctor {
public:
  std::vector<double> operator()(const SourceCatalog::Source& src) {
    std::vector<double> return_array(src.getAttribute<Feature>()->size());

    int i = 0;
    for (auto feature_iter = src.getAttribute<Feature>()->begin(); feature_iter != src.getAttribute<Feature>()->end(); ++feature_iter) {
      return_array[i] = (*feature_iter).feature;
      ++i;
    }
    return return_array;
  };
};

/*
 *  Copy the source feature error in an array
 *  @param src the reference to the source object
 */
class SourceErrorFunctor {
public:
  std::vector<double> operator()(const SourceCatalog::Source& src) {
    std::vector<double> return_array(src.getAttribute<Feature>()->size());

    int i = 0;
    for (auto feature_iter = src.getAttribute<Feature>()->begin(); feature_iter != src.getAttribute<Feature>()->end(); ++feature_iter) {
      return_array[i] = (*feature_iter).error;
      ++i;
    }

    return return_array;
  };
};

/*
 * Stack the PDZ of a source to a Cell
 *  @param cell the stacked pdf for a cell
 *  @param src the reference to the source object
 *
 */
void adder(std::vector<double>& cell, const SourceCatalog::Source& src);

/*
 * Add the Spec Z from a source to the cell accumulator (and count the sources added in a cell)
 *  @param cell sum of the spec Z, number of source pair for a cell
 *  @param src the reference to the source object
 *
 */
void specZAdder(std::pair<double, double>& cell, const SourceCatalog::Source& src);

} /* namespace PHZ_SOMBiasCorrection */
}  // namespace Euclid

#endif
