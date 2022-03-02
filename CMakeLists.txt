cmake_minimum_required(VERSION 3.6)

#@+ ======================== User PROJECT NAME configuration ============================
set(THIS CoAPS4Cpp)
#@- =========================== END OF USER CONFIGURATION ===============================

set(VERSION "0.0.0" CACHE STRING "Project version")

project(${THIS} VERSION ${VERSION} LANGUAGES CXX) 

enable_testing()

set(INCLUDES_DIR "${PROJECT_SOURCE_DIR}/includes")
set(CMAKE_MODULE_PATH "${CMAKE_MODULE_PATH};${CMAKE_CURRENT_SOURCE_DIR}/cmake")
set(DOCS_DIR "${PROJECT_SOURCE_DIR}/docs/code_documentation")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(VERBOSE_FILE_INCLUSION ON)

#@+ ======================== User Options configuration ============================
option(LSB_NBO "Set the Network Byte Order to be Least Significant Bit first" OFF)
set(TRX_TIMEOUT 2000 CACHE STRING "Set the default timeout value in miliseconds for send commands.")
#@- =========================== END OF USER CONFIGURATION ===============================

include(GNUInstallDirs)
include(macros)
include(conan_install)
include(compiler_settings)
execute_conan_install()

#@+ ======================== User PACKAGES configuration ===========================
list(APPEND DEPENDENCIES_LIST 
            asio
            nlohmann_json
            HaSLL
            HSCUL
            Nonempty_Pointer
            Threadsafe_Containers
            Threads
)
#@- ========================= END OF USER CONFIGURATION ============================

FIND_INSTALLED_DEPENDENCIES("${DEPENDENCIES_LIST}")

add_subdirectory(sources)
add_subdirectory(unit_tests)

install(EXPORT ${PROJECT_NAME}Targets		
        FILE ${PROJECT_NAME}Targets.cmake		
        NAMESPACE ${PROJECT_NAME}::		
        DESTINATION ${CMAKE_INSTALL_PREFIX}
)

install(FILES 
        ${PROJECT_BINARY_DIR}/${PROJECT_NAME}Config.cmake
        DESTINATION ${CMAKE_INSTALL_PREFIX}
)

install(FILES 
        ${PROJECT_SOURCE_DIR}/LICENSE
        ${PROJECT_SOURCE_DIR}/NOTICE
        ${PROJECT_SOURCE_DIR}/AUTHORS
        ${PROJECT_SOURCE_DIR}/CHANGELOG
        DESTINATION ${CMAKE_INSTALL_INFODIR}
)

WRITE_PKG_CONFIG_IN_FILE(${PROJECT_NAME})		
        
include(CMakePackageConfigHelpers)	

configure_package_config_file(		
  "${PROJECT_SOURCE_DIR}/${PROJECT_NAME}Config.cmake.in"		
  "${PROJECT_BINARY_DIR}/${PROJECT_NAME}Config.cmake"		
  INSTALL_DESTINATION ${THIS_PACKAGE_NAME}/
)	

include(InstallRequiredSystemLibraries)
set(CPACK_PACKAGE_FILE_NAME "${CMAKE_PROJECT_NAME}-${CMAKE_PROJECT_VERSION}-${CMAKE_SYSTEM_NAME}-${CMAKE_BUILD_TYPE}")
set(CPACK_PACKAGE_VENDOR "Hahn-Schickard")
set(CPACK_RESOURCE_FILE_README "${CMAKE_CURRENT_SOURCE_DIR}/README.md")
set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE")
set(CPACK_PACKAGE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/package")
include(CPack)
