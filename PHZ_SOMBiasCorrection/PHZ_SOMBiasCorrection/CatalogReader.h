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
 * @file PHZ_SOMBiasCorrection/CatalogReader.h
 * @date 06/07/17
 * @author fdubath
 */

#ifndef _PHZ_SOM_BIAS_CORRECTION_CATALOGREADER_H
#define _PHZ_SOM_BIAS_CORRECTION_CATALOGREADER_H

#include <vector>
#include <string>

namespace Euclid{
namespace PHZ_SOMBiasCorrection {

/**
 * @class CatalogReader
 * @brief
 *
 */
class CatalogReader {

public:

  CatalogReader(std::string collumn_id, std::vector<std::string> collumns_mag, std::vector<std::string> collumns_err, std::string collumn_z);
  /**
   * @brief Destructor
   */
  virtual ~CatalogReader() = default;

  void readCatalogAndComputeColors(std::string path);

  unsigned int getColorNumber() const;

  const std::vector<long>& getSourcesId() const;
  const std::vector<std::vector<double>>& getSourcesColors() const;
  const std::vector<std::vector<double>>& getSourcesErrors() const;
  const std::vector<double>& getSourcesZ() const;


protected:
    bool m_is_initialized = false;
    std::string m_collumn_id;
    std::string m_collumn_z;
    std::vector<std::string> m_collumns_mag;
    std::vector<std::string> m_collumns_err;

    std::vector<long> m_sources_id{};
    std::vector<std::vector<double>> m_sources_colors{};
    std::vector<std::vector<double>> m_sources_errors{};
    std::vector<double> m_sources_z{};

    unsigned int m_color_number;
}; /* End of CatalogReader class */

} /* namespace PHZ_SOMBiasCorrection */
}

#endif
