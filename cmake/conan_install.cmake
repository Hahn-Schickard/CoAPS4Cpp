macro(execute_conan_install)
  if(NOT EXISTS "${CMAKE_BINARY_DIR}/conan.cmake")
      message(STATUS "Downloading conan.cmake from https://github.com/conan-io/cmake-conan")
      file(DOWNLOAD "https://raw.githubusercontent.com/conan-io/cmake-conan/0.18.1/conan.cmake"
              "${CMAKE_BINARY_DIR}/conan.cmake"
              TLS_VERIFY ON)
  endif()

  include(${CMAKE_BINARY_DIR}/conan.cmake)
  list(APPEND CMAKE_MODULE_PATH ${CMAKE_BINARY_DIR})
  list(APPEND CMAKE_PREFIX_PATH ${CMAKE_BINARY_DIR})

  if(CONAN_EXPORTED)
      MESSAGE(STATUS "Creating conan package")
      include(${CMAKE_BINARY_DIR}/conanbuildinfo.cmake)
      conan_basic_setup()
  else()
      MESSAGE(STATUS "Detecting conan settings")
      conan_cmake_autodetect(settings
                            BUILD_TYPE ${TYPE}
      )
      MESSAGE(STATUS "Running conan install")
      conan_cmake_install(PATH_OR_REFERENCE ${PROJECT_SOURCE_DIR}
                          BUILD missing
                          SETTINGS ${settings}
      )
  endif()
endmacro(execute_conan_install)
  if("${CONANFILE}" STREQUAL "")
      find_file(LOCAL_CONANFILE conanfile.txt PATHS ${PROJECT_SOURCE_DIR} NO_DEFAULT_PATH)
      if(NOT EXISTS "${LOCAL_CONANFILE}")
        message(WARNING "No conanafile found in local project directory: ${PROJECT_SOURCE_DIR}")
      else()
        message(STATUS "Using local conanfile: ${LOCAL_CONANFILE}")
        set(CONANFILE ${LOCAL_CONANFILE})

        execute_process(COMMAND ${conan_command} install ${CONANFILE}
                    RESULT_VARIABLE return_code
                    OUTPUT_VARIABLE conan_output
                    ERROR_VARIABLE conan_error
                    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
        )

        if(NOT SILENT)
          message("${conan_output}")
        endif()

        if(NOT "${return_code}" STREQUAL "0")
          message(WARNING "Conan failed to install failed!")
          message("${conan_error}")
          message(WARNING "Trying to build sources locally!")
          execute_process(COMMAND ${conan_command} install ${CONANFILE} --build=missing
                          RESULT_VARIABLE return_code
                          OUTPUT_VARIABLE conan_output
                          ERROR_VARIABLE conan_error
                          WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
          )

          if(NOT SILENT)
            message("${conan_output}")
          endif()

          if(NOT "${return_code}" STREQUAL "0")
            message(FATAL_ERROR "${conan_error}")
          endif()
        endif()

        message(STATUS "Using generated conan paths from: ${CMAKE_BINARY_DIR}/conan_paths.cmake")
        include(${CMAKE_BINARY_DIR}/conan_paths.cmake)

      endif()
    else()
      if(NOT EXISTS "${CONANFILE}")
        message(FATAL_ERROR "Provided conanafile: ${CONANFILE} does not exist!")
      endif()
    endif()

endmacro(execute_conan_install)
