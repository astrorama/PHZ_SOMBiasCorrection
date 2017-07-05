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
 * @file src/program/TrainSOM.cpp
 * @date 07/05/17
 * @author fdubath
 */

#include <map>
#include <string>
#include <vector>
#include <cmath>

#include <boost/program_options.hpp>
#include "ElementsKernel/ProgramHeaders.h"

#include "PHZ_SOMBiasCorrection/CatalogReader.h"
#include "SOM/SOM.h"
#include "SOM/InitFunc.h"
#include "SOM/NeighborhoodFunc.h"
#include "SOM/LearningRestraintFunc.h"
#include "SOM/SamplingPolicy.h"
#include "SOM/SOMTrainer.h"



namespace po = boost::program_options;

using boost::program_options::options_description;
using boost::program_options::variable_value;
using boost::program_options::value;


static Elements::Logging logger = Elements::Logging::getLogger("TrainSOM");





Euclid::SOM::LearningRestraintFunc::Signature powerDecay(double initial_rate) {
  return [initial_rate](std::size_t iteration, std::size_t total_iterations) -> double {
    return std::pow(initial_rate, iteration / total_iterations);
  };
}


class TrainSOM : public Elements::Program {

public:

  options_description defineSpecificProgramOptions() override {

    options_description options {};
    options.add_options()("input-catalog", value<std::string>(), "Input catalog (ASCII file unless extension is .fits)");
    options.add_options()("output-trainded-SOM", value<std::string>(), "Output SOM file (output ASCII file unless the extension is .fits)");

    options.add_options()("map-grid-size-x", value<int>()->default_value(75), "Size of the map grid in x (default=75)");
    options.add_options()("map-grid-size-y", value<int>()->default_value(150), "Size of the map grid in y (default=150)");
    options.add_options()("training-iteration-nb", value<int>()->default_value(200000), "Number of iteration for the training (default=200000)");

    options.add_options()("input-id-column", value<std::string>()->default_value("ID"), "Input catalog Id column name (default 'ID')");
    options.add_options()("input-z-column", value<std::string>()->default_value("z_spec_S15"), "Input catalog redshift column name (default 'z_spec_S15')");
    options.add_options()("input-mag-columns", value<std::vector<std::string>>(), "Input catalog mag columns name, Colors are computed by taking difference between the seccessive mag");
    options.add_options()("input-mag-error-columns", value<std::vector<std::string>>(), "Input catalog mag error columns name, to be provided in the same order as the mag");

    return options;
  }

  Elements::ExitCode mainMethod(std::map<std::string, variable_value>& args) override {

    Elements::Logging logger = Elements::Logging::getLogger("TrainSOM");

    logger.info("#");
    logger.info("# Entering mainMethod()");
    logger.info("#");

    unsigned int x_grid_side = args["map-grid-size-x"].as<int>(); // x dimension of map
    unsigned int y_grid_side = args["map-grid-size-y"].as<int>(); // y dimension of map
    int nb_iteration = args["training-iteration-nb"].as<int>();

    auto input_cat =  args["input-catalog"].as<std::string>();
    logger.info("Reading the catalog :" + input_cat);
    std::string id_column =  args["input-id-column"].as<std::string>();
    std::string z_column =  args["input-z-column"].as<std::string>();
    std::vector<std::string> mag_columns = args["input-mag-columns"].as<std::vector<std::string>>();
    std::vector<std::string> err_columns = args["input-mag-error-columns"].as<std::vector<std::string>>();

    Euclid::PHZ_SOMBiasCorrection::CatalogReader reader{id_column,mag_columns,err_columns,z_column};
    reader.readCatalogAndComputeColors(input_cat);

    logger.info("Creating the SOM");
    Euclid::SOM::SOM<7> som {x_grid_side, y_grid_side, Euclid::SOM::InitFunc::uniformRandom(0, 1)};

    logger.info("Training the map");


    const std::vector<std::vector<double>>& trainset = reader.getSourcesColors();

    Euclid::SOM::SOMTrainer trainer { Euclid::SOM::NeighborhoodFunc::kohonen(x_grid_side, y_grid_side,3),  powerDecay(0.5)};

    auto weight_func = [](const std::vector<double>& vt) {
      std::array<double, 7> return_array;
      std::copy_n(vt.begin(), vt.size(), return_array.begin());
      return return_array;
    };

    trainer.train(som, nb_iteration, trainset.begin(), trainset.end(), weight_func, Euclid::SOM::SamplingPolicy::bootstrapFactory(trainset.begin()));


    logger.info("som(1,3)[0]:"+std::to_string(som(1,3)[0]));
  /*    auto output_map =  args["output-trainded-SOM"].as<std::string>();
      logger.info("Save the map to :" + output_map);
      MapPersistance::WriteToFile(map, output_map);*/


    logger.info("#");
    logger.info("# Exiting mainMethod()");
    logger.info("#");

    return Elements::ExitCode::OK;
  }

};

MAIN_FOR(TrainSOM)



