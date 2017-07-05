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
 * @file src/lib/CatalogReader.cpp
 * @date 06/07/17
 * @author fdubath
 */

#include "PHZ_SOMBiasCorrection/CatalogReader.h"
#include "AlexandriaKernel/memory_tools.h"
#include "ElementsKernel/Exception.h"
#include "Table/Table.h"
#include "Table/Row.h"

#include "Table/TableReader.h"
#include "Table/AsciiReader.h"
#include "Table/FitsReader.h"
#include "Table/CastVisitor.h"
#include <utility>


namespace Euclid{
namespace PHZ_SOMBiasCorrection {
    
    double combineError(double err_1, double err_2){
        return std::sqrt(err_1*err_1+err_2*err_2);
    } 
    
    std::pair<double, double> getColorAndError(double mag_1,double err_1, double mag_2, double err_2){
        double color;
        double error;
        
        if (mag_1 != 99. && mag_2 != 99. && mag_1 > 0 && mag_2 > 0) {// Case 1:  Good data for both
           color = mag_1 - mag_2;
           error = combineError(err_1, err_2);
        } else if (mag_1 < 0 || mag_2 < 0){  // Case 2: One or both have no measurement
            color = -99.;
            error = -99.;
        } else if (mag_1 == 99. && mag_2 != 99.){ // Case 3:  mag_1 is a limit, the color is a lower limit
            color = err_1 - mag_2;
            error = -99.;
        }  else if (mag_1 != 99. && mag_2 == 99.){ // Case 4:  mag_2 is a limit, the color is a upper limit
            color = mag_1 - err_2;
            error = 99.;
        } else {  // Case 5: Both limits
            color = -99.;
            error = -99.;
        }
        
        return std::make_pair(color,error);
    }
    
    
    
    CatalogReader::CatalogReader(std::string collumn_id, 
                                 std::vector<std::string> collumns_mag, 
                                 std::vector<std::string> collumns_err, 
                                 std::string collumn_z):m_collumn_id{std::move(collumn_id)},
                                                        m_collumn_z{std::move(collumn_z)},
                                                        m_collumns_mag{std::move(collumns_mag)},
                                                        m_collumns_err{std::move(collumns_err)}{
      if (m_collumns_mag.size() != m_collumns_err.size()){
             throw Elements::Exception("CatalogReader must be constructed with the same number of MAG and MAG_ERR.");
      } 
      
      m_color_number = m_collumns_mag.size() - 1;
   }
   
   void CatalogReader::readCatalogAndComputeColors(std::string path){
        if (m_is_initialized){
             throw Elements::Exception("The CatalogReader cannot read more than one catalog.");
        }
       
        // get the reader based on the extention
         std::unique_ptr<Table::TableReader> reader {};
         if (path.find(".fits") != std::string::npos || path.find(".FITS") != std::string::npos){
             reader = make_unique<Table::FitsReader>(path, true);
         } else {
             reader = make_unique<Table::AsciiReader>(path);
         }
         
         auto table = reader->read();
         for (auto& row : table){
              m_sources_id.push_back(boost::apply_visitor(Table::CastVisitor<long>{},row[m_collumn_id]));
              m_sources_z.push_back(boost::apply_visitor(Table::CastVisitor<double>{},row[m_collumn_z]));
              
              //read the mags & errors
              std::vector<double> mags{};
              std::vector<double> errs{};
              for (unsigned int index=0; index<m_collumns_mag.size(); ++index){
                  mags.push_back(boost::apply_visitor(Table::CastVisitor<double>{},row[m_collumns_mag[index]]));
                  errs.push_back(boost::apply_visitor(Table::CastVisitor<double>{},row[m_collumns_err[index]]));
              }
              
              // compute the colors
              std::vector<double> source_colors = std::vector<double>(m_color_number);
              std::vector<double> source_errors = std::vector<double>(m_color_number);
              for (unsigned int color_index=0; color_index<m_color_number; ++color_index){
                  auto color_and_error = getColorAndError(mags[color_index],errs[color_index],mags[color_index+1],errs[color_index+1] );
                  source_colors[color_index]=color_and_error.first;
                  source_errors[color_index]=color_and_error.second;
              }
              
              m_sources_colors.push_back(source_colors);
              m_sources_errors.push_back(source_errors);
         }
         
         m_is_initialized = true;
   }
    
    
    const std::vector<long>& CatalogReader::getSourcesId() const{
        if (!m_is_initialized){
             throw Elements::Exception("Call of a getter of the CatalogReader before reading a catalog.");
        }
        
        return m_sources_id;
    }
    
    const std::vector<std::vector<double>>& CatalogReader::getSourcesColors() const{
        if (!m_is_initialized){
             throw Elements::Exception("Call of a getter of the CatalogReader before reading a catalog.");
        }
        
        return m_sources_colors;
    }
    
    const std::vector<std::vector<double>>& CatalogReader::getSourcesErrors() const{
          if (!m_is_initialized){
               throw Elements::Exception("Call of a getter of the CatalogReader before reading a catalog.");
          }

          return m_sources_errors;
    }

    const std::vector<double>& CatalogReader::getSourcesZ() const{
       if (!m_is_initialized){
             throw Elements::Exception("Call of a getter of the CatalogReader before reading a catalog.");
        } 
        
        return m_sources_z;
    }
    
    unsigned int CatalogReader::getColorNumber() const{
       if (!m_is_initialized){
             throw Elements::Exception("Call of a getter of the CatalogReader before reading a catalog.");
        } 
        
        return m_color_number;
    }



} // SOM namespace
}


