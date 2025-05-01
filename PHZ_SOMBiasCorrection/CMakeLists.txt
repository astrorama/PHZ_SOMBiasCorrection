CMAKE_MINIMUM_REQUIRED(VERSION 2.8.5)

#===============================================================================
# Load elements_subdir macro here
# Examples:
#   For declaring a project module:
#         elements_subdir(ElementsExamples)
#===============================================================================
elements_subdir(PHZ_SOMBiasCorrection)

#===============================================================================
# Load elements_depends_on_subdirs macro here
#   For creating a dependency onto an other accessible module
#         elements_depends_on_subdirs(ElementsKernel)
#===============================================================================
elements_depends_on_subdirs(ElementsKernel)
elements_depends_on_subdirs(AlexandriaKernel)
elements_depends_on_subdirs(Table)
elements_depends_on_subdirs(SourceCatalog)
elements_depends_on_subdirs(Configuration)
elements_depends_on_subdirs(SOM)

#===============================================================================
# Add the find_package macro (a pure CMake command) here to locate the
# libraries.
# Examples:
#          find_package(CppUnit)
#===============================================================================
find_package(CCfits)

#===============================================================================
# Declare the library dependencies here
# Example:
#         elements_add_library(ElementsExamples src/Lib/*.cpp
#                     LINK_LIBRARIES Boost ElementsKernel
#                     INCLUDE_DIRS Boost ElementsKernel
#                     PUBLIC_HEADERS ElementsExamples)
#===============================================================================
elements_add_library(PHZ_SOMBiasCorrection src/lib/*.cpp
                     LINK_LIBRARIES ElementsKernel AlexandriaKernel SOM Configuration SourceCatalog CCfits Table
                     PUBLIC_HEADERS PHZ_SOMBiasCorrection)
#===============================================================================
# Declare the executables here
# Example:
# elements_add_executable(ElementsProgramExample src/Program/ProgramExample.cpp
#                        LINK_LIBRARIES Boost ElementsExamples
#                        INCLUDE_DIRS Boost ElementsExamples)
#===============================================================================
elements_add_executable(TrainSOM src/program/TrainSOM.cpp
                     LINK_LIBRARIES ElementsKernel PHZ_SOMBiasCorrection)
elements_add_executable(ProjectCatalog src/program/ProjectCatalog.cpp
                     LINK_LIBRARIES ElementsKernel PHZ_SOMBiasCorrection)
elements_add_executable(MergeSomPdz src/program/MergeSomPdz.cpp
                     LINK_LIBRARIES ElementsKernel PHZ_SOMBiasCorrection)
elements_add_executable(ComputeSomMeanSpecZ src/program/ComputeSomMeanSpecZ.cpp
                     INCLUDE_DIRS ElementsKernel PHZ_SOMBiasCorrection SOM
                     LINK_LIBRARIES ElementsKernel PHZ_SOMBiasCorrection SOM )
elements_add_executable(ConvertSomFormat src/program/ConvertFormat.cpp
                     INCLUDE_DIRS ElementsKernel PHZ_SOMBiasCorrection SOM
                     LINK_LIBRARIES ElementsKernel PHZ_SOMBiasCorrection SOM )

#===============================================================================
# Declare the Boost tests here
# Example:
# elements_add_unit_test(BoostClassExample tests/src/Boost/ClassExample_test.cpp
#                       EXECUTABLE BoostClassExample_test
#                       INCLUDE_DIRS ElementsExamples
#                       LINK_LIBRARIES ElementsExamples TYPE Boost)
#===============================================================================
elements_add_unit_test(SOM_SourcesCellPersistance_test tests/src/SourcesCellPersistance_test.cpp
                     LINK_LIBRARIES PHZ_SOMBiasCorrection
                     TYPE Boost)
elements_add_unit_test(PHZ_SOMBiasCorrection_PdzCatalogConfig tests/src/PdzCatalogConfig_test.cpp
                     LINK_LIBRARIES PHZ_SOMBiasCorrection
                     TYPE Boost)

elements_add_unit_test(PHZ_SOMBiasCorrection_SerializeSOMPdf tests/src/serializeSOMPdf_test.cpp
                     LINK_LIBRARIES PHZ_SOMBiasCorrection
                     TYPE Boost)

elements_add_unit_test(PHZ_SOMBiasCorrection_Feature tests/src/Feature_test.cpp
                     LINK_LIBRARIES PHZ_SOMBiasCorrection
                     TYPE Boost)
                                
elements_add_unit_test(AdditionalFunction_test tests/src/AdditionalFunction_test.cpp
                     LINK_LIBRARIES PHZ_SOMBiasCorrection
                     TYPE Boost)            
                     
elements_add_unit_test(FeatureCatalogConfig_test tests/src/FeatureCatalogConfig_test.cpp
                     LINK_LIBRARIES PHZ_SOMBiasCorrection
                     TYPE Boost) 
                      
elements_add_unit_test(ProjectCatalogConfig_test tests/src/ProjectCatalogConfig_test.cpp
                     LINK_LIBRARIES PHZ_SOMBiasCorrection
                     TYPE Boost)   
                     
elements_add_unit_test(ComputeSomMeanSpecZConfig_test tests/src/ComputeSomMeanSpecZConfig_test.cpp
                     LINK_LIBRARIES PHZ_SOMBiasCorrection
                     TYPE Boost)                    
                                        
elements_add_unit_test(MergeSomPdzConfig_test tests/src/MergeSomPdzConfig_test.cpp
                     LINK_LIBRARIES PHZ_SOMBiasCorrection
                     TYPE Boost)  
                     
elements_add_unit_test(SOMTrainingConfig_test tests/src/SOMTrainingConfig_test.cpp
                     LINK_LIBRARIES PHZ_SOMBiasCorrection
                     TYPE Boost)  
                     
elements_add_unit_test(SpecZCatalogConfig_test tests/src/SpecZCatalogConfig_test.cpp
                     LINK_LIBRARIES PHZ_SOMBiasCorrection
                     TYPE Boost)   
elements_add_unit_test(ArchiveFormat_test tests/src/ArchiveFormat_test.cpp
                     LINK_LIBRARIES PHZ_SOMBiasCorrection
                     TYPE Boost)   
elements_add_unit_test(ConvertFormatConfig_test tests/src/ConvertFormatConfig_test.cpp
                     LINK_LIBRARIES PHZ_SOMBiasCorrection
                     TYPE Boost)   
elements_add_unit_test(ColorAttributeFromRow_test tests/src/ColorAttributeFromRow_test.cpp
                     LINK_LIBRARIES PHZ_SOMBiasCorrection
                     TYPE Boost)    
elements_add_unit_test(FluxRatioAttributeFromRow_test tests/src/FluxRatioAttributeFromRow_test.cpp
                     LINK_LIBRARIES PHZ_SOMBiasCorrection
                     TYPE Boost)                             
                          
elements_add_unit_test(LuptitudeAttributeFromRow_test tests/src/LuptitudeAttributeFromRow_test.cpp
                     LINK_LIBRARIES PHZ_SOMBiasCorrection
                     TYPE Boost)  



#===============================================================================
# Use the following macro for python modules, scripts and aux files:
#  elements_install_python_modules()
#  elements_install_scripts()
#===============================================================================
elements_install_python_modules() 

#===============================================================================
# Declare the Python programs here
# Examples :
# elements_add_python_program(PythonProgramExample
#                             ElementsExamples.PythonProgramExample)
#===============================================================================
elements_add_python_program(StackPDZForSOM PHZ_SOMBiasCorrection.StackPDZ)
elements_add_python_program(fitsWlMethodAdder PHZ_SOMBiasCorrection.MergeSomPdzWlMethodAdder)
#===============================================================================
# Add the elements_install_conf_files macro
# Examples:
#          elements_install_conf_files()
#===============================================================================
elements_install_conf_files()
