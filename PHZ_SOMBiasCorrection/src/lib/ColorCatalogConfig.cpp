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

#include <boost/algorithm/string.hpp>
#include <map>
#include <string>
#include <vector>
#include "ElementsKernel/Logging.h"
#include "PHZ_SOMBiasCorrection/SourceAttributes/ColorAttributeFromRow.h"
#include "Configuration/CatalogConfig.h"
#include "PHZ_SOMBiasCorrection/ColorCatalogConfig.h"
#include "SourceCatalog/SourceAttributes/TableRowAttributeFromRow.h"


namespace po = boost::program_options;
namespace fs = boost::filesystem;

namespace Euclid {
namespace PHZ_SOMBiasCorrection {

static Elements::Logging logger = Elements::Logging::getLogger("ColorCatalogConfig");


static const std::string COLOR_DEFINITION {"color-definition"};
static const std::string DEFAULT_ERROR {"default-error"};

ColorCatalogConfig::ColorCatalogConfig(long manager_id) : Configuration(manager_id), m_color_number(0) {
  declareDependency<Euclid::Configuration::CatalogConfig>();
}

auto ColorCatalogConfig::getProgramOptions() -> std::map<std::string, OptionDescriptionList> {
  return {{"Input catalog options", {
      {COLOR_DEFINITION.c_str(), po::value<std::vector<std::string>>()->default_value(std::vector<std::string>{}, ""),
          "A list of color to be computed from the flux. each color must follow <colorName>,<flux_1>,<error_1>,<flux_2>,<error_2> or <colorName>,<flux_1>,<flux_2>"},
      {DEFAULT_ERROR.c_str(), po::value<double>()->default_value(1E-7),
          "A default value for the error when flux are provided without error (by default 1E-7)"}
    }}};
}

void ColorCatalogConfig::initialize(const UserValues& args) {
  auto color_definition = args.at(COLOR_DEFINITION).as<std::vector<std::string>>();

  double default_error = args.at(DEFAULT_ERROR).as<double>();

  auto column_info = getDependency<Euclid::Configuration::CatalogConfig>().getColumnInfo();

  std::vector<std::pair<std::string,std::pair< std::pair<std::string, std::string>,  std::pair<std::string, std::string>>>> color_mapping;

  if (color_definition.size()==0){
    throw Elements::Exception() << "At least one color must be defined";
  }
  
  m_color_number = color_definition.size(); 

  for (auto color :  color_definition){
    std::vector<std::string> chunks;
    boost::algorithm::split(chunks, color, boost::is_any_of(","));
    if (chunks.size()==5){
         // Format <color name>,<flux1>,<error1>,<flux2>,<error2>
         auto name = chunks[0];
         auto pair_1 = std::make_pair(chunks[1],chunks[2]);
         auto pair_2 = std::make_pair(chunks[3],chunks[4]);
         auto columns = std::make_pair(pair_1,pair_2);
         color_mapping.push_back(std::make_pair(name,columns));
    } else if (chunks.size()==3){
         // Format <color name>,<flux1>,<flux2>
         auto name = chunks[0];
         auto pair_1 = std::make_pair(chunks[1],"MISSING");
         auto pair_2 = std::make_pair(chunks[2],"MISSING");
         auto columns = std::make_pair(pair_1,pair_2);
         color_mapping.push_back(std::make_pair(name,columns));

    } else {
      throw Elements::Exception() << "Miss-formed color definition :"<<color;
    }


  }

  // Add the row handler to parse the colors
  std::shared_ptr<SourceCatalog::AttributeFromRow> handler_ptr {
    new PHZ_SOMBiasCorrection::ColorAttributeFromRow {column_info,
                                                   std::move(color_mapping),"MISSING",default_error}
  };
  getDependency<Euclid::Configuration::CatalogConfig>().addAttributeHandler(std::move(handler_ptr));


  std::shared_ptr<SourceCatalog::AttributeFromRow> handler_ptr_2 {
    new SourceCatalog::TableRowAttributeFromRow {}
  };
  getDependency<Euclid::Configuration::CatalogConfig>().addAttributeHandler(std::move(handler_ptr_2));
}

  size_t ColorCatalogConfig::getColorNumber(){
      if (getCurrentState() < State::INITIALIZED) {
          throw Elements::Exception() << "getColorNumber() call to uninitialized ColorCatalogConfig";
      }
      return m_color_number;
  }



} // Configuration namespace
} // Euclid namespace



