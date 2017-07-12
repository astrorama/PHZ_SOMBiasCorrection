
#include <boost/algorithm/string.hpp>
#include <map>
#include <string>
#include <vector>
#include "ElementsKernel/Logging.h"
#include "PHZ_SOMBiasCorrection/MergeSomPdzConfig.h"


namespace po = boost::program_options;
namespace fs = boost::filesystem;

namespace Euclid {
namespace PHZ_SOMBiasCorrection {

static Elements::Logging logger = Elements::Logging::getLogger("MergeSomPdzConfig");


static const std::string INPUT_SOM_PDZ_1 {"input-som-pdz-1"};
static const std::string INPUT_SOM_PDZ_2 {"input-som-pdz-2"};
static const std::string OUTPUT_SOM_PDZ {"output-som-pdz"};

MergeSomPdzConfig::MergeSomPdzConfig(long manager_id) : Configuration(manager_id) {

}

auto MergeSomPdzConfig::getProgramOptions() -> std::map<std::string, OptionDescriptionList> {
  return {{"Merge SOM PDZ options", {
      {INPUT_SOM_PDZ_1.c_str(), po::value<std::string>()->default_value(std::string{}, ""),
          "Input SOM PDZ file 1 (fits file)"},
      {INPUT_SOM_PDZ_2.c_str(), po::value<std::string>()->default_value(std::string{}, ""),
          "Input SOM PDZ file 2 (fits file)"},
      {OUTPUT_SOM_PDZ.c_str(), po::value<std::string>()->default_value(std::string{}, ""),
          "Output co-added PDZ for each cell (fits file)"}
    }}};
}

void MergeSomPdzConfig::initialize(const UserValues& args) {
  if ( args.find(INPUT_SOM_PDZ_1) != args.end() ) {
    m_input_1_file = args.at(INPUT_SOM_PDZ_1).as<std::string>();
  }
  if (m_input_1_file.size()==0){
    throw Elements::Exception() << "missing value for argument "<<INPUT_SOM_PDZ_1;
  }

  if ( args.find(INPUT_SOM_PDZ_2) != args.end() ) {
    m_input_2_file = args.at(INPUT_SOM_PDZ_2).as<std::string>();
  }
  if (m_input_2_file.size()==0){
    throw Elements::Exception() << "missing value for argument "<<INPUT_SOM_PDZ_2;
  }

  if ( args.find(OUTPUT_SOM_PDZ) != args.end() ) {
    m_output_file = args.at(OUTPUT_SOM_PDZ).as<std::string>();
   }
   if (m_output_file.size()==0){
     throw Elements::Exception() << "missing value for argument "<<OUTPUT_SOM_PDZ;
   }
}


std::string MergeSomPdzConfig::getInputSOMPDZName1() const{
  if (getCurrentState() < State::INITIALIZED) {
      throw Elements::Exception() << "getInputSOMPDZName1() call to uninitialized ProjectCatalogConfig";
  }
  return m_input_1_file;
}

std::string MergeSomPdzConfig::getInputSOMPDZName2() const{
  if (getCurrentState() < State::INITIALIZED) {
      throw Elements::Exception() << "getInputSOMPDZName2() call to uninitialized ProjectCatalogConfig";
  }
  return m_input_2_file;
}

std::string MergeSomPdzConfig::getOutputSOMPDZName() const{
  if (getCurrentState() < State::INITIALIZED) {
      throw Elements::Exception() << "getOutputSOMPDZName() call to uninitialized ProjectCatalogConfig";
  }
  return m_output_file;
}

} // Configuration namespace
} // Euclid namespace



