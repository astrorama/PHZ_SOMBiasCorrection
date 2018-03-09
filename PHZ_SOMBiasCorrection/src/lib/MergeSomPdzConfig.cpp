
#include <boost/algorithm/string.hpp>
#include <map>
#include <string>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <streambuf>
#include "ElementsKernel/Logging.h"
#include "PHZ_SOMBiasCorrection/MergeSomPdzConfig.h"
#include "PHZ_SOMBiasCorrection/PipelineTaskConfig.h"


namespace po = boost::program_options;
namespace fs = boost::filesystem;

namespace Euclid {
namespace PHZ_SOMBiasCorrection {

static Elements::Logging logger = Elements::Logging::getLogger("MergeSomPdzConfig");


static const std::string INPUT_SOM_PDZ_FILE_LIST {"input-som-pdz-file-list"};
static const std::string OUTPUT_SOM_PDZ {"output-som-pdz"};

MergeSomPdzConfig::MergeSomPdzConfig(long manager_id) : Configuration(manager_id) {
  declareDependency<PipelineTaskConfig>();
}

auto MergeSomPdzConfig::getProgramOptions() -> std::map<std::string, OptionDescriptionList> {
  return {{"Merge SOM PDZ options", {
      {INPUT_SOM_PDZ_FILE_LIST.c_str(), po::value<std::string>()->default_value(std::string{}, ""),
          "Json file containing the list of input .FITS file to be stacked in the format [\"file_1\",\"file_2\", ...]"},
      {OUTPUT_SOM_PDZ.c_str(), po::value<std::string>()->default_value(std::string{}, ""),
          "Output co-added PDZ for each cell (fits file)"}
    }}};
}


std::vector<std::string> readJson(std::string json_path){
  std::ifstream t(json_path);
  std::stringstream buffer;
  buffer << t.rdbuf();
  std::string item;
  std::vector<std::string> elems;
  while (std::getline(buffer, item, ',')) {
    auto start = item.find("\"");
    auto end = item.find("\"", start+1);
    elems.push_back(std::move(item.substr(start+1,end-1-start)));
  }

  return elems;
}


void MergeSomPdzConfig::initialize(const UserValues& args) {
  std::string input_json_file = "";
  if ( args.find(INPUT_SOM_PDZ_FILE_LIST) != args.end() ) {
    input_json_file = args.at(INPUT_SOM_PDZ_FILE_LIST).as<std::string>();
  }
  if (input_json_file.size()==0){
    throw Elements::Exception() << "missing value for argument "<<INPUT_SOM_PDZ_FILE_LIST;
  }

  input_json_file = getDependency<PipelineTaskConfig>().placeInWorkDir(input_json_file);
  // Open json file
  auto raw_list = readJson(input_json_file);
  // collect the listed files
  std::vector<std::string> list_file;
  for ( auto& f : raw_list){
    list_file.push_back(getDependency<PipelineTaskConfig>().placeInWorkDir(f));
  }
  // check total number>=2
  if (list_file.size()==0){
       throw Elements::Exception() << "The input list do not contains enough files ";
  }
  m_input_files = list_file;

  if ( args.find(OUTPUT_SOM_PDZ) != args.end() ) {
    m_output_file = args.at(OUTPUT_SOM_PDZ).as<std::string>();
   }
   if (m_output_file.size()==0){
     throw Elements::Exception() << "missing value for argument "<<OUTPUT_SOM_PDZ;
   }
}




std::vector<std::string> MergeSomPdzConfig::getInputSOMPDZfiles() const{
  if (getCurrentState() < State::INITIALIZED) {
      throw Elements::Exception() << "getInputSOMPDZfiles() call to uninitialized MergeSomPdzConfig";
  }
  return m_input_files;
}



std::string MergeSomPdzConfig::getOutputSOMPDZName() const{
  if (getCurrentState() < State::INITIALIZED) {
      throw Elements::Exception() << "getOutputSOMPDZName() call to uninitialized MergeSomPdzConfig";
  }
  return getDependency<PipelineTaskConfig>().placeInWorkDir(m_output_file);
}

} // Configuration namespace
} // Euclid namespace



