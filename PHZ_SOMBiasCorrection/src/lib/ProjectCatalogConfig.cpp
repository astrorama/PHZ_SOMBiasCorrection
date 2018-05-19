
#include <boost/algorithm/string.hpp>
#include <map>
#include <string>
#include <vector>
#include "ElementsKernel/Logging.h"
#include "Configuration/CatalogConfig.h"
#include "PHZ_SOMBiasCorrection/ProjectCatalogConfig.h"
#include "PHZ_SOMBiasCorrection/ColorCatalogConfig.h"
#include "PHZ_SOMBiasCorrection/PdzCatalogConfig.h"
#include "PHZ_SOMBiasCorrection/PipelineTaskConfig.h"


namespace po = boost::program_options;
namespace fs = boost::filesystem;

namespace Euclid {
namespace PHZ_SOMBiasCorrection {

static Elements::Logging logger = Elements::Logging::getLogger("ProjectCatalogConfig");


static const std::string INPUT_TRAINED_SOM {"input-trained-SOM"};
static const std::string OUTPUT_CATALOG_NAME {"output-cell-catalog"};
static const std::string OUTPUT_PDFS_NAME {"output-som-pdz"};
static const std::string FLAG_COLUMN {"flag-column-id"};
static const std::string WORK_DIR {"workdir"};

ProjectCatalogConfig::ProjectCatalogConfig(long manager_id) : Configuration(manager_id) {
  declareDependency<PipelineTaskConfig>();
  auto& manager = Euclid::Configuration::ConfigManager::getInstance(manager_id);
  manager.registerConfiguration<PdzCatalogConfig>();
  manager.registerConfiguration<ColorCatalogConfig>();
  manager.registerDependency<Euclid::Configuration::CatalogConfig, ProjectCatalogConfig >();
}

auto ProjectCatalogConfig::getProgramOptions() -> std::map<std::string, OptionDescriptionList> {
  return {{"Project Catalog options", {
      {INPUT_TRAINED_SOM.c_str(), po::value<std::string>()->default_value(std::string{}, ""),
          "Input SOM file"},
      {OUTPUT_CATALOG_NAME.c_str(), po::value<std::string>()->default_value(std::string{}, ""),
          "Output Sources-cell attribution catalog name"},
      {OUTPUT_PDFS_NAME.c_str(), po::value<std::string>()->default_value(std::string{}, ""),
          "Output co-added PDZ for each cell (fits file)"},
      {FLAG_COLUMN.c_str(), po::value<std::string>()->default_value(std::string{}, ""),
           "(Optional) if defined exclude sources with thie column set to 0 from the stacking of pdz"}
    }}};
}

void ProjectCatalogConfig::preInitialize(const UserValues& args) {
  if (args.find(WORK_DIR) != args.end()) {
     getDependency<Euclid::Configuration::CatalogConfig>().setBaseDir(args.at(WORK_DIR).as<std::string>());
   }
}

void ProjectCatalogConfig::initialize(const UserValues& args) {



  if ( args.find(INPUT_TRAINED_SOM) != args.end() ) {
    m_input_som_file = args.at(INPUT_TRAINED_SOM).as<std::string>();
  }
  if (m_input_som_file.size()==0){
    throw Elements::Exception() << "missing value for argument "<<INPUT_TRAINED_SOM;
  }

  if ( args.find(OUTPUT_CATALOG_NAME) != args.end() ) {
    m_output_catalog_name = args.at(OUTPUT_CATALOG_NAME).as<std::string>();
  }
  if (m_output_catalog_name.size()==0){
    throw Elements::Exception() << "missing value for argument "<<OUTPUT_CATALOG_NAME;
  }

  if ( args.find(OUTPUT_PDFS_NAME) != args.end() ) {
    m_output_cell_pdz_name = args.at(OUTPUT_PDFS_NAME).as<std::string>();
   }
   if (m_output_cell_pdz_name.size()==0){
     throw Elements::Exception() << "missing value for argument "<<OUTPUT_PDFS_NAME;
   }

   if ( args.find(FLAG_COLUMN) != args.end() ) {
     m_flag_column_name = args.at(FLAG_COLUMN).as<std::string>();
   }
}


std::string ProjectCatalogConfig::getInputSOMFileName() const{
  if (getCurrentState() < State::INITIALIZED) {
      throw Elements::Exception() << "getInputSOMFileName() call to uninitialized ProjectCatalogConfig";
  }
  return  getDependency<PipelineTaskConfig>().placeInWorkDir(m_input_som_file);
}

std::string ProjectCatalogConfig::getOutputCatalogName() const{
  if (getCurrentState() < State::INITIALIZED) {
      throw Elements::Exception() << "getOutputCatalogName() call to uninitialized ProjectCatalogConfig";
  }
  return  getDependency<PipelineTaskConfig>().placeInWorkDir(m_output_catalog_name);
}

std::string ProjectCatalogConfig::getOutputCellPDZName() const{
  if (getCurrentState() < State::INITIALIZED) {
      throw Elements::Exception() << "getOutputCellPDZName() call to uninitialized ProjectCatalogConfig";
  }
  return  getDependency<PipelineTaskConfig>().placeInWorkDir(m_output_cell_pdz_name);
}


std::string ProjectCatalogConfig::getFlagColumnName() const{
  if (getCurrentState() < State::INITIALIZED) {
        throw Elements::Exception() << "getFlagColumnName() call to uninitialized ProjectCatalogConfig";
    }
    return  getDependency<PipelineTaskConfig>().placeInWorkDir(m_flag_column_name);
}

} // Configuration namespace
} // Euclid namespace



