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

#ifndef _PHZ_SOM_BIAS_CORRECTION_ARCHIVEFORMAT_H
#define _PHZ_SOM_BIAS_CORRECTION_ARCHIVEFORMAT_H

#include "SOM/SOM.h"
#include "SOM/serialize.h"

#include <boost/archive/text_iarchive.hpp>
#include <boost/archive/text_oarchive.hpp>
#include <fstream>

namespace Euclid {
namespace PHZ_SOMBiasCorrection {

/**
 * @enum SOMFormat
 * @brief
 *      A SOM can be serialized in multiple formats. This enum
 *      can be used to identify it.
 */
enum class SOMFormat {
  BINARY, TEXT, FITS, UNKNOWN
};

/**
 * Guess the format of the SOM based on its name
 */
SOMFormat guessSOMFormat(const std::string& path);

/**
 * Export helper
 */
template<typename TSOM>
void somExport(const std::string& path, const TSOM& som) {
  SOMFormat fmt = guessSOMFormat(path);

  if (fmt == SOMFormat::BINARY) {
    std::ofstream output(path, std::ios::binary);
    Euclid::SOM::somExport<boost::archive::binary_oarchive>(output, som);
  }
  else if (fmt == SOMFormat::TEXT) {
    std::ofstream output(path);
    Euclid::SOM::somExport<boost::archive::text_oarchive>(output, som);
  }
  else if (fmt == SOMFormat::FITS) {
    Euclid::SOM::somFitsExport(path, som);
  }
  else {
    throw Elements::Exception() << "Unknown format for SOM serialization";
  }
}

/**
 * Import helper
 */
template<int ND>
SOM::SOM<ND> somImport(const std::string& path) {
  SOMFormat fmt = guessSOMFormat(path);

  if (fmt == SOMFormat::BINARY) {
    std::ifstream input(path, std::ios::binary);
    return Euclid::SOM::somImport<boost::archive::binary_iarchive, ND>(input);
  }
  else if (fmt == SOMFormat::TEXT) {
    std::ifstream input(path);
    return Euclid::SOM::somImport<boost::archive::text_iarchive, ND>(input);
  }
  else if (fmt == SOMFormat::FITS) {
    return Euclid::SOM::somFitsImport<ND>(path);
  }
  throw Elements::Exception() << "Unknown format for SOM serialization";
}

/**
 * Readable representation of SOMFormat
 */
std::ostream& operator<<(std::ostream& os, const SOMFormat& fmt);

} // end of namespace PHZ_SOMBiasCorrection
} // end of namespace Euclid

#endif // _PHZ_SOM_BIAS_CORRECTION_ARCHIVEFORMAT_H
