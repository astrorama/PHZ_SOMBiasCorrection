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
 * @file PHZ_SOMBiasCorrection/AdditionalFunc.h
 * @date 06/07/17
 * @author fdubath
 */

#ifndef _PHZ_SOM_BIAS_CORRECTION_ADDITIONALFUNC_H
#define _PHZ_SOM_BIAS_CORRECTION_ADDITIONALFUNC_H

#include <vector>
#include <string>
#include "SOM/LearningRestraintFunc.h"
#include "SourceCatalog/Source.h"
#include "PHZ_SOMBiasCorrection/SourceAttributes/Color.h"
#include "SourceCatalog/Source.h"
#include "SourceCatalog/SourceAttributes/Pdf.h"
#include "SourceCatalog/SourceAttributes/SpectroscopicRedshift.h"

namespace Euclid{
namespace PHZ_SOMBiasCorrection {
    

    
/*
 * Implement a LearningRestraintFunction defined a s a power decay
 *  @param initial_rate is the initial parameter which power is taken
 */
Euclid::SOM::LearningRestraintFunc::Signature powerDecay(double initial_rate) {
  return [initial_rate](std::size_t iteration, std::size_t total_iterations) -> double {
    return std::pow(initial_rate, (1.0*iteration) / total_iterations);
  };
}

/*
 * copy the weight as an array
 */
template<typename RA>
class WeightFunctor{
    public:
      RA operator () (const std::vector<double>& vt){
        RA return_array;
        std::copy_n(vt.begin(), vt.size(), return_array.begin());
        return return_array;
      }
};

/*
 * Copy the source color in an array
 *  @param src the reference to the source object
 */
template<typename RA>
class SourceWeightFunctor{
    public:
      RA operator () (const SourceCatalog::Source&  src ) {
        RA return_array;

        int i=0;
        for (auto color_iter = src.getAttribute<Color>()->begin();color_iter != src.getAttribute<Color>()->end();++color_iter ){
          return_array[i]=(*color_iter).color;
          ++i;
        }

        return return_array;
      };
};

/*
 *  Copy the source color error in an array
 *  @param src the reference to the source object
 */
template<typename RA>
class SourceErrorFunctor{
    public:
      RA operator () (const SourceCatalog::Source& src ) {
        RA return_array;

        int i=0;
        for (auto color_iter = src.getAttribute<Color>()->begin();color_iter != src.getAttribute<Color>()->end();++color_iter ){
             return_array[i]=(*color_iter).error;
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
auto adder = [](std::vector<double>& cell, const SourceCatalog::Source& src) {
   auto source_iter = src.getAttribute<SourceCatalog::Pdf<double>>()->getPdf("PDZ").begin();
   auto cell_iter =cell.begin();
   while (cell_iter != cell.end()){
     *cell_iter += *source_iter;
     ++cell_iter;
     ++source_iter;
   }
  };


/*
 * Add the Spec Z from a source to the cell accumulator (and count the sources added in a cell)
 *  @param cell sum of the spec Z, number of source pair for a cell
 *  @param src the reference to the source object
 *
 */
auto specZAdder = [](std::pair<double, double>& cell, const SourceCatalog::Source& src) {
   auto source_spec_z = src.getAttribute<SourceCatalog::SpectroscopicRedshift>()->getValue();
   cell.first+=source_spec_z;
   cell.second+=1;
  };



} /* namespace PHZ_SOMBiasCorrection */
}

#endif
