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
#include "PHZ_SOMBiasCorrection/SourceAttributes/FluxRatioAttributeFromRow.h"
#include "PHZ_SOMBiasCorrection/SourceAttributes/LuptitudeAttributeFromRow.h"
#include "Configuration/CatalogConfig.h"
#include "PHZ_SOMBiasCorrection/FeatureCatalogConfig.h"
#include "SourceCatalog/SourceAttributes/TableRowAttributeFromRow.h"


namespace po = boost::program_options;
namespace fs = boost::filesystem;

namespace Euclid {
namespace PHZ_SOMBiasCorrection {

static Elements::Logging logger = Elements::Logging::getLogger("FeatureCatalogConfig");


static const std::string COLOR_DEFINITION {"color-definition"};
static const std::string FLUXRATIO_DEFINITION {"flux-ratio-definition"};
static const std::string LUPTITUDE_DEFINITION {"luptitude-definition"};
static const std::string DEFAULT_ERROR {"default-error"};

FeatureCatalogConfig::FeatureCatalogConfig(long manager_id) : Configuration(manager_id), m_color_number(0) {
  declareDependency<Euclid::Configuration::CatalogConfig>();
}

auto FeatureCatalogConfig::getProgramOptions() -> std::map<std::string, OptionDescriptionList> {
  return {{"Input catalog options", {
      {COLOR_DEFINITION.c_str(), po::value<std::vector<std::string>>()->default_value(std::vector<std::string>{}, ""),
          "A list of color to be computed from the fluxes. Each color must follow <colorName>,<flux_1>,<error_1>,<flux_2>,<error_2> or <colorName>,<flux_1>,<flux_2>"},
	  {FLUXRATIO_DEFINITION.c_str(), po::value<std::vector<std::string>>()->default_value(std::vector<std::string>{}, ""),
		  "A list of flux ratio to be computed from the fluxes. Each flux ratio must follow <ratioName>,<flux_1>,<error_1>,<flux_2>,<error_2> or <ratioName>,<flux_1>,<flux_2>"},
	  {LUPTITUDE_DEFINITION.c_str(), po::value<std::vector<std::string>>()->default_value(std::vector<std::string>{}, ""),
		  "A list of luptitude to be computed from the fluxes. Each luptitude must follow <LuptitudeName>,<flux>,<error>,<softening_parameter_b> or <ratioName>,<flux>,<softening_parameter_b>"},
      {DEFAULT_ERROR.c_str(), po::value<double>()->default_value(1E-7),
          "A default value for the error when flux are provided without error (by default 1E-7)"}
    }}};
}

void FeatureCatalogConfig::initialize(const UserValues& args) {
  double default_error = args.at(DEFAULT_ERROR).as<double>();

  std::vector<std::string> color_definition {};
  if (args.find(COLOR_DEFINITION) != args.end()) {
	  color_definition = args.at(COLOR_DEFINITION).as<std::vector<std::string>>();
  }

  std::vector<std::string> fluxratio_definition {};
  if (args.find(FLUXRATIO_DEFINITION) != args.end()) {
     fluxratio_definition = args.at(FLUXRATIO_DEFINITION).as<std::vector<std::string>>();
  }
  
  std::vector<std::string> luptitude_definition {};
  if (args.find(LUPTITUDE_DEFINITION) != args.end()) {
     luptitude_definition = args.at(LUPTITUDE_DEFINITION).as<std::vector<std::string>>();
  }

  auto column_info = getDependency<Euclid::Configuration::CatalogConfig>().getColumnInfo();

  std::vector<std::pair<std::string,std::pair< std::pair<std::string, std::string>,  std::pair<std::string, std::string>>>> color_mapping;
  std::vector<std::pair<std::string,std::pair< std::pair<std::string, std::string>,  std::pair<std::string, std::string>>>> ratio_mapping;
  std::vector<std::pair<std::string,std::pair< std::pair<std::string, std::string>,  double>>> luptitude_mapping;


  if (color_definition.size()==0 && fluxratio_definition.size()==0 && luptitude_definition.size()==0){
    throw Elements::Exception() << "At least one color, a flux ratio or a luptitude must be defined";
  }
  
  m_color_number = color_definition.size(); 
  m_fluxratio_number = fluxratio_definition.size();
  m_luptitude_number = luptitude_definition.size();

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
      throw Elements::Exception() << "Miss-formed color definition :" << color;
    }
  }


  for (auto ratio :  fluxratio_definition){
    std::vector<std::string> chunks;
    boost::algorithm::split(chunks, ratio, boost::is_any_of(","));
    if (chunks.size()==5){
         // Format <ratio name>,<flux1>,<error1>,<flux2>,<error2>
         auto name = chunks[0];
         auto pair_1 = std::make_pair(chunks[1],chunks[2]);
         auto pair_2 = std::make_pair(chunks[3],chunks[4]);
         auto columns = std::make_pair(pair_1,pair_2);
         ratio_mapping.push_back(std::make_pair(name,columns));
    } else if (chunks.size()==3){
         // Format <color name>,<flux1>,<flux2>
         auto name = chunks[0];
         auto pair_1 = std::make_pair(chunks[1],"MISSING");
         auto pair_2 = std::make_pair(chunks[2],"MISSING");
         auto columns = std::make_pair(pair_1,pair_2);
         ratio_mapping.push_back(std::make_pair(name,columns));

    } else {
      throw Elements::Exception() << "Miss-formed flux ratio definition :" << ratio;
    }
  }
  
  for (auto luptitude :  luptitude_definition){
    std::vector<std::string> chunks;
    boost::algorithm::split(chunks, luptitude, boost::is_any_of(","));
    if (chunks.size()==4){
         // Format <luptitude name>,<flux>,<error>,<softening_param>
         auto name = chunks[0];
         auto pair = std::make_pair(chunks[1],chunks[2]);
         auto b = std::stod(chunks[3]);
         auto lupt = std::make_pair(pair,b);
         luptitude_mapping.push_back(std::make_pair(name,lupt));
    } else if (chunks.size()==3){
         // Format <color name>,<flux>,<softening_param>
         auto name = chunks[0];
         auto pair = std::make_pair(chunks[1],"MISSING");
         auto b = std::stod(chunks[2]);
         auto lupt = std::make_pair(pair,b);
         luptitude_mapping.push_back(std::make_pair(name,lupt));

    } else {
      throw Elements::Exception() << "Miss-formed luptitude definition :" << luptitude;
    }
  }

  if (color_mapping.size()>0) {
	  logger.info() << "Adding "<<color_mapping.size()<<" color features";
	  // Add the row handler to parse the colors
	  std::shared_ptr<SourceCatalog::AttributeFromRow> handler_ptr {
	    new PHZ_SOMBiasCorrection::ColorAttributeFromRow {column_info,
	                                                   std::move(color_mapping),"MISSING",default_error}
	  };
	  getDependency<Euclid::Configuration::CatalogConfig>().addAttributeHandler(std::move(handler_ptr));
  }


  if (ratio_mapping.size()>0) {
	  logger.info() << "Adding "<<ratio_mapping.size()<<" flux ratio features";
	  // Add the row handler to parse the flux ratio
	  std::shared_ptr<SourceCatalog::AttributeFromRow> handler_ptr_ratio {
	    new PHZ_SOMBiasCorrection::FluxRatioAttributeFromRow {column_info,
	                                                     std::move(ratio_mapping),"MISSING",default_error}
	  };
	  getDependency<Euclid::Configuration::CatalogConfig>().addAttributeHandler(std::move(handler_ptr_ratio));
  }
  
   if (luptitude_mapping.size()>0) {
	  logger.info() << "Adding "<<luptitude_mapping.size()<<" luptitude features";
	  // Add the row handler to parse the luptitude
	  std::shared_ptr<SourceCatalog::AttributeFromRow> handler_ptr_luptitude {
	    new PHZ_SOMBiasCorrection::LuptitudeAttributeFromRow {column_info,
	                                                     std::move(luptitude_mapping),"MISSING",default_error}
	  };
	  getDependency<Euclid::Configuration::CatalogConfig>().addAttributeHandler(std::move(handler_ptr_luptitude));
  }



  std::shared_ptr<SourceCatalog::AttributeFromRow> handler_ptr_2 {
    new SourceCatalog::TableRowAttributeFromRow {}
  };

  getDependency<Euclid::Configuration::CatalogConfig>().addAttributeHandler(std::move(handler_ptr_2));
}

  size_t FeatureCatalogConfig::getColorNumber(){
      if (getCurrentState() < State::INITIALIZED) {
          throw Elements::Exception() << "getColorNumber() call to uninitialized FeatureCatalogConfig";
      }
      return m_color_number;
  }

  size_t FeatureCatalogConfig::getFluxRatioNumber(){
       if (getCurrentState() < State::INITIALIZED) {
           throw Elements::Exception() << "getFluxRatioNumber() call to uninitialized FeatureCatalogConfig";
       }
       return m_fluxratio_number;
   }
   
   size_t FeatureCatalogConfig::getLuptitudeNumber(){
       if (getCurrentState() < State::INITIALIZED) {
           throw Elements::Exception() << "getLuptitudeNumber() call to uninitialized FeatureCatalogConfig";
       }
       return m_luptitude_number;
   }

  size_t FeatureCatalogConfig::getFeatureNumber(){
       if (getCurrentState() < State::INITIALIZED) {
           throw Elements::Exception() << "getFeatureNumber() call to uninitialized FeatureCatalogConfig";
       }
       return m_color_number + m_fluxratio_number + m_luptitude_number;
   }



} // Configuration namespace
} // Euclid namespace



