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

#include "PHZ_SOMBiasCorrection/ArchiveFormat.h"
#include <boost/filesystem.hpp>

namespace Euclid {
namespace PHZ_SOMBiasCorrection {

static SOMFormat guessSOMFormatFromContent(const boost::filesystem::path& path) {
  std::ifstream istream(path.native(), std::ios_base::binary);
  if (!istream) {
    throw Elements::Exception() << "Could not open existing SOM file " << path;
  }

  std::vector<char> buffer(64);
  istream.read(buffer.data(), buffer.size());

  if (strncmp(buffer.data(), "22 serialization::archive", 25) == 0) {
    return SOMFormat::TEXT;
  }
  else if (strncmp(buffer.data(), "SIMPLE  = ", 10) == 0) {
    return SOMFormat::FITS;
  }
  return SOMFormat::BINARY;
}

static SOMFormat guessSOMFormatFromName(const boost::filesystem::path& path) {
  if (path.extension() == ".fits") {
    return SOMFormat::FITS;
  }
  else if (path.extension() == ".txt" || path.extension() == ".text") {
    return SOMFormat::TEXT;
  }
  return SOMFormat::BINARY;
}

SOMFormat guessSOMFormat(const std::string& path) {
  if (boost::filesystem::exists(path)) {
    return guessSOMFormatFromContent(path);
  }
  return guessSOMFormatFromName(path);
}

std::ostream& operator<<(std::ostream& os, const SOMFormat& fmt) {
  switch (fmt) {
    case SOMFormat::BINARY:
      os << "BINARY";
      break;
    case SOMFormat::TEXT:
      os << "TEXT";
      break;
    case SOMFormat::FITS:
      os << "FITS";
      break;
    default:
      os << "UNKNOWN";
  }
  return os;
}

} // end of namespace PHZ_SOMBiasCorrection
} // end of namespace Euclid
