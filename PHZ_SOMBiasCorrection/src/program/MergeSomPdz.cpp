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
 * @file src/program/MergeSomPdz.cpp
 * @date 07/12/17
 * @author fdubath
 */


#include <map>
#include <string>
#include <fstream>

#include <boost/program_options.hpp>
#include "ElementsKernel/ProgramHeaders.h"

#include "Configuration/Utils.h"
#include "Configuration/ConfigManager.h"
#include "Configuration/CatalogConfig.h"
#include "PHZ_SOMBiasCorrection/MergeSomPdzConfig.h"
#include "PHZ_SOMBiasCorrection/serializeSOMPdf.h"
#include "SOM/_impl/ImplTools.h"
#include "ElementsKernel/Exception.h"
#include "SOM/SOMProjector.h"




namespace po = boost::program_options;

using boost::program_options::options_description;
using boost::program_options::variable_value;
using boost::program_options::value;



static long config_manager_id = Euclid::Configuration::getUniqueManagerId();


static Elements::Logging logger = Elements::Logging::getLogger("MergeSomPdz");

class MergeSomPdz : public Elements::Program {

public:

  options_description defineSpecificProgramOptions() override {
     auto& config_manager = Euclid::Configuration::ConfigManager::getInstance(config_manager_id);
     config_manager.registerConfiguration<Euclid::PHZ_SOMBiasCorrection::MergeSomPdzConfig>();
     return config_manager.closeRegistration();
  }


  void checkCompatibility(std::size_t x, std::size_t y, std::size_t pdf_size, const Euclid::SOM::SOMProjector::ProjectGrid<std::vector<double>>& grid){
       std::size_t x_1 = grid.getAxis<0>().size();
       std::size_t y_1 = grid.getAxis<1>().size();
       std::size_t pdf_size_1 = grid.begin()->size();

       if (x_1!=x) {
            throw Elements::Exception() << "SOM Grids have not the same x dimention " << x_1 << ", " << x;
       }

       if (y_1!=y) {
            throw Elements::Exception() << "SOM Grids have not the same y dimention " << y_1 << ", " << y;
       }

       if (pdf_size_1!=pdf_size) {
            throw Elements::Exception() << "PDZ have not the same size " << pdf_size_1 << ", " << pdf_size;
       }
  }

  Elements::ExitCode mainMethod(std::map<std::string, variable_value>& args) override {

    Elements::Logging logger = Elements::Logging::getLogger("MergeSomPdz");

    logger.info("#");
    logger.info("# Entering mainMethod()");
    logger.info("#");

    auto& config_manager = Euclid::Configuration::ConfigManager::getInstance(config_manager_id);
    config_manager.initialize(args);

    auto list_files = config_manager.getConfiguration<Euclid::PHZ_SOMBiasCorrection::MergeSomPdzConfig>().getInputSOMPDZfiles();

    auto file_iter = list_files.begin();
    logger.info("Reading info from file :" + *file_iter);
    auto grid = Euclid::PHZ_SOMBiasCorrection::pdfGridFitsImport(*file_iter);
    std::size_t x = grid.getAxis<0>().size();
    std::size_t y = grid.getAxis<1>().size();
    std::size_t pdf_size = grid.begin()->size();

    logger.info("SOM grid has "+std::to_string(x)+ "x" +std::to_string(y) + " cells.");
    logger.info("Each PDZ contains "+ std::to_string(pdf_size) + " samples.");

    auto init_cell = std::vector<double>(pdf_size,0.);
    Euclid::SOM::SOMProjector::ProjectGrid<std::vector<double>> result {Euclid::SOM::ImplTools::indexAxis("X", x), Euclid::SOM::ImplTools::indexAxis("Y", y)};
    for (auto& cell : result) {
       cell = init_cell;
    }

    while(file_iter!=list_files.end()){
      logger.info("Adding SOM PDZ file :" + *file_iter);
      auto grid_added = Euclid::PHZ_SOMBiasCorrection::pdfGridFitsImport(*file_iter);
      checkCompatibility(x, y, pdf_size, grid_added);

      auto iter = grid_added.begin();
      auto iter_res = result.begin();
      while (iter_res!=result.end()){
          for ( std::size_t  i=0;i<pdf_size;++i){
            (*iter_res)[i]+=(*iter)[i];
          }
          ++iter;
          ++iter_res;
      }

      ++file_iter;
    }

    auto out_file_name =  config_manager.getConfiguration<Euclid::PHZ_SOMBiasCorrection::MergeSomPdzConfig>().getOutputSOMPDZName();
    logger.info("Writing result SOM PDZ file  :" + out_file_name);

    Euclid::PHZ_SOMBiasCorrection::pdfGridFitsExport(out_file_name, result);


    logger.info("#");
    logger.info("# Exiting mainMethod()");
    logger.info("#");

    return Elements::ExitCode::OK;
  }

};

MAIN_FOR(MergeSomPdz)



