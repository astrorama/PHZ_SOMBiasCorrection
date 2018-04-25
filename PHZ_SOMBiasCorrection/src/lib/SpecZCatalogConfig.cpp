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
 * @file src/lib/SpecZCatalogConfig.cpp
 * @date 07/11/17
 * @author nikoapos
 */

#include <CCfits/CCfits>
#include <boost/algorithm/string/replace.hpp>
#include <boost/algorithm/string/split.hpp>
#include <boost/algorithm/string/classification.hpp>

#include "ElementsKernel/Exception.h"
#include "Configuration/CatalogConfig.h"
#include "Configuration/PdfCatalogConfig.h"
#include "PHZ_SOMBiasCorrection/SpecZCatalogConfig.h"
#include "SourceCatalog/SourceAttributes/SpectroscopicRedshiftAttributeFromRow.h"

namespace Euclid {
namespace PHZ_SOMBiasCorrection {

using namespace Euclid::Configuration;
namespace po = boost::program_options;

namespace {

const std::string SPEC_Z_COLUMN {"spec_z_column"};
const std::string SPEC_Z_ERROR_COLUMN {"spec_z_err_column"};

}

SpecZCatalogConfig::SpecZCatalogConfig(long manager_id) : Configuration(manager_id) {
  declareDependency<CatalogConfig>();
}

auto SpecZCatalogConfig::getProgramOptions() -> std::map<std::string, OptionDescriptionList> {
  return {{"Input catalog options", {
      {SPEC_Z_COLUMN.c_str(), po::value<std::string>(), "The name of the Spec Z column"},
      {SPEC_Z_ERROR_COLUMN.c_str(), po::value<std::string>(), "The name of the Spec Z error column"}
    }}};
}

void SpecZCatalogConfig::preInitialize(const UserValues& args) {
  if (args.find(SPEC_Z_COLUMN) == args.end()) {
    throw Elements::Exception() <<  "missing value for argument " << SPEC_Z_COLUMN;
  }

  if (args.find(SPEC_Z_ERROR_COLUMN) == args.end()) {
     throw Elements::Exception() <<  "missing value for argument " << SPEC_Z_ERROR_COLUMN;
   }
}

void SpecZCatalogConfig::initialize(const UserValues& args) {
  // Get the name of the PDZ column and check it exists in the file
  auto spec_z_col = args.at(SPEC_Z_COLUMN).as<std::string>();
  if (getDependency<CatalogConfig>().getColumnInfo()->find(spec_z_col) == nullptr) {
    throw Elements::Exception() << "Input catalog does not contain the column " << spec_z_col;
  }

  auto spec_z_err_col = args.at(SPEC_Z_ERROR_COLUMN).as<std::string>();
  if (getDependency<CatalogConfig>().getColumnInfo()->find(spec_z_err_col) == nullptr) {
     throw Elements::Exception() << "Input catalog does not contain the column " << spec_z_err_col;
  }

  // Add the row handler to parse the spec z
  std::shared_ptr<SourceCatalog::AttributeFromRow> handler_ptr {
    new SourceCatalog::SpectroscopicRedshiftAttributeFromRow {getDependency<CatalogConfig>().getColumnInfo(),
                                                   std::move(spec_z_col),
                                                   std::move(spec_z_err_col)}
  };
  getDependency<Euclid::Configuration::CatalogConfig>().addAttributeHandler(std::move(handler_ptr));

}

} // PHZ_SOMBiasCorrection namespace
} // Euclid namespace



