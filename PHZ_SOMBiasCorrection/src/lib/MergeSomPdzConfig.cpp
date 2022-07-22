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

#include "PHZ_SOMBiasCorrection/MergeSomPdzConfig.h"

#include <boost/algorithm/string.hpp>
#include <fstream>
#include <map>
#include <sstream>
#include <streambuf>
#include <string>
#include <vector>

#include "ElementsKernel/Logging.h"

namespace po = boost::program_options;
namespace fs = boost::filesystem;

namespace Euclid {
namespace PHZ_SOMBiasCorrection {

static Elements::Logging logger =
    Elements::Logging::getLogger("MergeSomPdzConfig");

static const std::string INPUT_SOM_PDZ_FILE_LIST{"input-som-pdz-file-list"};
static const std::string OUTPUT_SOM_PDZ{"output-som-pdz"};

MergeSomPdzConfig::MergeSomPdzConfig(long manager_id)
    : Configuration(manager_id) {}

auto MergeSomPdzConfig::getProgramOptions()
    -> std::map<std::string, OptionDescriptionList> {
  return {{"Merge SOM PDZ options",
           {{INPUT_SOM_PDZ_FILE_LIST.c_str(),
             po::value<std::string>()->default_value(std::string{}, ""),
             "Json file containing the list of input .FITS file to be stacked "
             "in the format [\"file_1\",\"file_2\", ...]"},
            {OUTPUT_SOM_PDZ.c_str(),
             po::value<std::string>()->default_value(std::string{}, ""),
             "Output co-added PDZ for each cell (fits file)"}}}};
}

std::vector<std::string> MergeSomPdzConfig::readJson(std::string json_path) {
  std::ifstream t(json_path);
  std::stringstream buffer;
  buffer << t.rdbuf();
  std::string item;
  std::vector<std::string> elems;
  while (std::getline(buffer, item, ',')) {
    auto start = item.find("\"");
    auto end = item.find("\"", start + 1);
    elems.push_back(std::move(item.substr(start + 1, end - 1 - start)));
  }

  return elems;
}

void MergeSomPdzConfig::initialize(const UserValues& args) {
  std::string input_json_file = "";
  if (args.find(INPUT_SOM_PDZ_FILE_LIST) != args.end()) {
    input_json_file = args.at(INPUT_SOM_PDZ_FILE_LIST).as<std::string>();
  }
  if (input_json_file.size() == 0) {
    throw Elements::Exception()
        << "missing value for argument " << INPUT_SOM_PDZ_FILE_LIST;
  }

  // Open json file
  auto raw_list = readJson(input_json_file);

  // check total number>=2
  if (raw_list.size() < 1) {
    throw Elements::Exception()
        << "The input list do not contains enough files ";
  }
  m_input_files = raw_list;

  if (args.find(OUTPUT_SOM_PDZ) != args.end()) {
    m_output_file = args.at(OUTPUT_SOM_PDZ).as<std::string>();
  }

  if (m_output_file.size() == 0) {
    throw Elements::Exception()
        << "missing value for argument " << OUTPUT_SOM_PDZ;
  }
}

std::vector<std::string> MergeSomPdzConfig::getInputSOMPDZfiles() const {
  if (getCurrentState() < State::INITIALIZED) {
    throw Elements::Exception()
        << "getInputSOMPDZfiles() call to uninitialized MergeSomPdzConfig";
  }
  return m_input_files;
}

std::string MergeSomPdzConfig::getOutputSOMPDZName() const {
  if (getCurrentState() < State::INITIALIZED) {
    throw Elements::Exception()
        << "getOutputSOMPDZName() call to uninitialized MergeSomPdzConfig";
  }
  return m_output_file;
}

}  // namespace PHZ_SOMBiasCorrection
}  // namespace Euclid
