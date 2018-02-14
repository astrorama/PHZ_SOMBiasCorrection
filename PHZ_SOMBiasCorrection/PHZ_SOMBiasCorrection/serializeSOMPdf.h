

#ifndef _PHZ_SOM_BIAS_CORRECTION_SERIALIZESOMPDF_H
#define _PHZ_SOM_BIAS_CORRECTION_SERIALIZESOMPDF_H

#include <iostream>
#include <CCfits/CCfits>
#include "ElementsKernel/Exception.h"
#include "SOM/SOMProjector.h"
#include "SOM/_impl/ImplTools.h"
#include "PHZ_SOMBiasCorrection/serializeSOMPdf.h"

namespace Euclid {
namespace PHZ_SOMBiasCorrection {


void pdfGridFitsExport(const std::string& filename, const SOM::SOMProjector::ProjectGrid<std::vector<double>>& grid) {

  // Create the output file and the array HDU
  int n_axes = 3;
  std::size_t x = grid.getAxis<0>().size();
  std::size_t y = grid.getAxis<1>().size();
  std::size_t pdf_size = grid.begin()->size();

  long ax_sizes[3] = {(long)x, (long)y, (long)pdf_size};
  CCfits::FITS fits (filename, DOUBLE_IMG, n_axes, ax_sizes);

  // Create a valarray with the projected PDF data
  std::size_t total_size = x * y * pdf_size;
  std::valarray<double> data (total_size);
  int i = 0;
  for (std::size_t w_i = 0; w_i < pdf_size; ++w_i) {
    for (auto& w_arr : grid) {
      data[i] = w_arr[w_i];
      ++i;
    }
  }
  fits.pHDU().write(1, total_size, data);

}

SOM::SOMProjector::ProjectGrid<std::vector<double>> pdfGridFitsImport(const std::string& filename) {

  CCfits::FITS fits (filename, CCfits::Read);

  // Check that the type of the DistFunc is correct
  std::string dist_func_type;

  // Get the dimensions of the data in the file
  if (fits.pHDU().axes() != 3) {
    throw Elements::Exception() << "Data array in file " << filename << " does not have 3 dimensions";
  }

  std::size_t x = fits.pHDU().axis(0);
  std::size_t y = fits.pHDU().axis(1);
  std::size_t pdf_size = fits.pHDU().axis(2);

  // Read the data from the file
  std::valarray<double> data;
  fits.pHDU().read(data);

  // Copy the data in a SOM object
  SOM::SOMProjector::ProjectGrid<std::vector<double>> result {SOM::ImplTools::indexAxis("X", x), SOM::ImplTools::indexAxis("Y", y)};

  auto init_cell = std::vector<double>(pdf_size,0.);
  for (auto& cell : result) {
     cell = init_cell;
  }

  int i = 0;
  for (std::size_t w_i = 0; w_i < pdf_size; ++w_i) {
    for (auto& w_arr : result) {
      w_arr[w_i] = data[i];
      ++i;
    }
  }

  return std::move(result);
}

}
}

#endif /* _PHZ_SOM_BIAS_CORRECTION_SERIALIZESOMPDF_H */

