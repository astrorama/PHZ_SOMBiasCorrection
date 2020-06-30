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
 * @file src/lib/PdzCatalogConfig.cpp
 * @date 07/11/17
 * @author nikoapos
 */

#include <CCfits/CCfits>
#include <boost/algorithm/string/replace.hpp>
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

#include <boost/algorithm/string/split.hpp>
#include <boost/algorithm/string/classification.hpp>

#include "ElementsKernel/Exception.h"
#include "Configuration/CatalogConfig.h"
#include "Configuration/PdfCatalogConfig.h"
#include "PHZ_SOMBiasCorrection/PdzCatalogConfig.h"

namespace Euclid {
namespace PHZ_SOMBiasCorrection {

using namespace Euclid::Configuration;
namespace po = boost::program_options;

namespace {

const std::string PDZ_COLUMN {"pdz_column"};

}

PdzCatalogConfig::PdzCatalogConfig(long manager_id) : Configuration(manager_id) {
  declareDependency<CatalogConfig>();
  auto& config_manager = ConfigManager::getInstance(manager_id);
  config_manager.registerConfiguration<PdfCatalogConfig<double>>();
  config_manager.registerDependency<PdfCatalogConfig<double>, PdzCatalogConfig>();
}

auto PdzCatalogConfig::getProgramOptions() -> std::map<std::string, OptionDescriptionList> {
  return {{"Input catalog options", {
      {PDZ_COLUMN.c_str(), po::value<std::string>(), "The name of the PDZ column"}
    }}};
}

void PdzCatalogConfig::preInitialize(const UserValues& args) {
  if (args.find(PDZ_COLUMN) == args.end()) {
    throw Elements::Exception() <<  "missing value for argument " << PDZ_COLUMN;
  }
}

void PdzCatalogConfig::initialize(const UserValues& args) {
  // Get the name of the PDZ column and check it exists in the file
  auto pdz_col = args.at(PDZ_COLUMN).as<std::string>();
  if (getDependency<CatalogConfig>().getColumnInfo()->find(pdz_col) == nullptr) {
    throw Elements::Exception() << "Input catalog does not contain the column " << pdz_col;
  }

  std::vector<double> zs;
  for (int id=0; id<601; ++id) {
      zs.push_back(0.01*id);
  }

  getDependency<PdfCatalogConfig<double>>().addPdfColumn("PDZ", pdz_col, std::move(zs));
}

} // PHZ_SOMBiasCorrection namespace
} // Euclid namespace



