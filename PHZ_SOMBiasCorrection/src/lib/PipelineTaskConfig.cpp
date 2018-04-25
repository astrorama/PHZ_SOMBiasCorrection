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
 * @file src/lib/PipelineTaskConfig.cpp
 * @date 09/03/18
 * @author dubathf
 */

#include <string>
#include <boost/filesystem.hpp>


#include "ElementsKernel/Exception.h"
#include "PHZ_SOMBiasCorrection/PipelineTaskConfig.h"

namespace Euclid {
namespace PHZ_SOMBiasCorrection {

using namespace Euclid::Configuration;
namespace po = boost::program_options;

namespace {

const std::string WORK_DIR {"workdir"};
const std::string LOG_DIR {"logdir"};

}

PipelineTaskConfig::PipelineTaskConfig(long manager_id) : Configuration(manager_id) {
}

auto PipelineTaskConfig::getProgramOptions() -> std::map<std::string, OptionDescriptionList> {
  return {{"Pipeline Task Options", {
      {WORK_DIR.c_str(), po::value<std::string>()->default_value("./"), "The name of the working directory. Every relative path will be relative to the workdir"},
      {LOG_DIR.c_str(), po::value<std::string>()->default_value("./"), "The name of the loggin directory"}
    }}};
}



void PipelineTaskConfig::preInitialize(const UserValues& args) {
  if (args.find(WORK_DIR) != args.end()) {
    m_workdir = args.at(WORK_DIR).as<std::string>();
  } else{
    throw Elements::Exception() <<  "missing value for argument " << WORK_DIR;
  }
  if (args.find(LOG_DIR) != args.end()) {
    m_logdir = args.at(LOG_DIR).as<std::string>();
  } else {
    throw Elements::Exception() <<  "missing value for argument " << LOG_DIR;
  }

}


std::string PipelineTaskConfig::getWorkDir() const{
  if (getCurrentState() < State::PRE_INITIALIZED) {
      throw Elements::Exception() << "getWorkDir() call to uninitialized PipelineTaskConfig";
  }
  return m_workdir;
}


std::string PipelineTaskConfig::placeInWorkDir(const std::string& file_path) const{
  if (file_path.find("/") == 0){
    //absolute path do not change:
    return file_path;
  } else {
    // relative: add the workdir as root
    auto base_path = boost::filesystem::path(m_workdir);
    base_path/=file_path;
    return base_path.generic_string();
  }
}



std::string PipelineTaskConfig::getLogDir() const{
  if (getCurrentState() < State::PRE_INITIALIZED) {
      throw Elements::Exception() << "getLogDir() call to uninitialized PipelineTaskConfig";
  }
  return m_logdir;
}





} // PHZ_SOMBiasCorrection namespace
} // Euclid namespace



