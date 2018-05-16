
#include <boost/algorithm/string.hpp>
#include <map>
#include <string>
#include <vector>
#include "ElementsKernel/Logging.h"
#include "Configuration/CatalogConfig.h"
#include "PHZ_SOMBiasCorrection/ComputeSomMeanSpecZConfig.h"
#include "PHZ_SOMBiasCorrection/ColorCatalogConfig.h"
#include "PHZ_SOMBiasCorrection/SpecZCatalogConfig.h"
#include "PHZ_SOMBiasCorrection/PipelineTaskConfig.h"


namespace po = boost::program_options;
namespace fs = boost::filesystem;

namespace Euclid {
namespace PHZ_SOMBiasCorrection {

static Elements::Logging logger = Elements::Logging::getLogger("ComputeSomMeanSpecZConfig");


static const std::string INPUT_TRAINED_SOM {"input-trained-SOM"};
static const std::string OUTPUT_SPEC_Z_NAME {"output-som-spec-z"};
static const std::string WORK_DIR {"workdir"};

ComputeSomMeanSpecZConfig::ComputeSomMeanSpecZConfig(long manager_id) : Configuration(manager_id) {
  declareDependency<PipelineTaskConfig>();
  auto& manager = Euclid::Configuration::ConfigManager::getInstance(manager_id);
  manager.registerConfiguration<SpecZCatalogConfig>();
  manager.registerConfiguration<ColorCatalogConfig>();
  manager.registerDependency<Euclid::Configuration::CatalogConfig, ComputeSomMeanSpecZConfig >();
}

auto ComputeSomMeanSpecZConfig::getProgramOptions() -> std::map<std::string, OptionDescriptionList> {
  return {{"COmpute SOM Mean Spec Z Catalog options", {
      {INPUT_TRAINED_SOM.c_str(), po::value<std::string>()->default_value(std::string{}, ""),
          "Input SOM file"},
      {OUTPUT_SPEC_Z_NAME.c_str(), po::value<std::string>()->default_value(std::string{}, ""),
          "Output mean spec z for each cell (fits file)"}
    }}};
}

void ComputeSomMeanSpecZConfig::preInitialize(const UserValues& args) {
  if (args.find(WORK_DIR) != args.end()) {
     getDependency<Euclid::Configuration::CatalogConfig>().setBaseDir(args.at(WORK_DIR).as<std::string>());
   }
}

void ComputeSomMeanSpecZConfig::initialize(const UserValues& args) {

  if ( args.find(INPUT_TRAINED_SOM) != args.end() ) {
    m_input_som_file = args.at(INPUT_TRAINED_SOM).as<std::string>();
  }
  if (m_input_som_file.size()==0){
    throw Elements::Exception() << "missing value for argument "<<INPUT_TRAINED_SOM;
  }



  if ( args.find(OUTPUT_SPEC_Z_NAME) != args.end() ) {
    m_output_spec_z_catalog_name = args.at(OUTPUT_SPEC_Z_NAME).as<std::string>();
   }
   if (m_output_spec_z_catalog_name.size()==0){
     throw Elements::Exception() << "missing value for argument "<<OUTPUT_SPEC_Z_NAME;
   }
}


std::string ComputeSomMeanSpecZConfig::getInputSOMFileName() const{
  if (getCurrentState() < State::INITIALIZED) {
      throw Elements::Exception() << "getInputSOMFileName() call to uninitialized ProjectCatalogConfig";
  }
  return  getDependency<PipelineTaskConfig>().placeInWorkDir(m_input_som_file);
}


std::string ComputeSomMeanSpecZConfig::getOutputSpecZCatalogName() const{
  if (getCurrentState() < State::INITIALIZED) {
      throw Elements::Exception() << "getOutputSpecZCatalogName() call to uninitialized ProjectCatalogConfig";
  }
  return  getDependency<PipelineTaskConfig>().placeInWorkDir(m_output_spec_z_catalog_name);
}

} // Configuration namespace
} // Euclid namespace



