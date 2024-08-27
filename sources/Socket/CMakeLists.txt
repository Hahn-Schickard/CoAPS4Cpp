cmake_minimum_required(VERSION 3.6) 

#@+ ======================== User MODULE NAME configuration ============================
set(THIS Socket)
#@- =========================== END OF USER CONFIGURATION ===============================

set(MODULE_NAME ${PROJECT_NAME}_${THIS})

list(APPEND THIS_INCLUDES_DIRS
            ${INCLUDES_DIR}/Socket
)

file(GLOB sources_list "${CMAKE_CURRENT_LIST_DIR}/*.?pp")

INCLUDE_DIRS_AND_FILES("${THIS_INCLUDES_DIRS}" THIS_INCLUDES)

add_library(${MODULE_NAME})                

target_sources(${MODULE_NAME} PRIVATE 
                       ${THIS_INCLUDES}
                       ${sources_list}
)

#@+ ======================== User DEPENDENCIES configuration ============================
target_link_libraries(${MODULE_NAME} PUBLIC
                              ${PROJECT_NAME}_Message
                              HaSLL::HaSLL
                              Threadsafe_Containers::Threadsafe_Containers
                              nlohmann_json::nlohmann_json
                              PRIVATE 
                              asio::asio
)
#@- =========================== END OF USER CONFIGURATION ===============================

target_include_directories(${MODULE_NAME} INTERFACE
                           $<BUILD_INTERFACE:${INCLUDES_DIR}/Socket>
                           $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>
                           $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/${PROJECT_NAME}>
)

if(TRX_TIMEOUT)
    if(TRX_TIMEOUT MATCHES "^[0-9]+$")
        target_compile_definitions(${MODULE_NAME} PUBLIC ACK_TIMEOUT=${TRX_TIMEOUT})
        message(INFO " Transmission Timeout is set to ${TRX_TIMEOUT}")
    else()
        message(WARNING " Provided Transmission Timeout Preprocessor Definition: ${TRX_TIMEOUT} is not recognized as a number!")
    endif()
endif()

target_compile_features(${MODULE_NAME} PUBLIC cxx_std_17)

PRINT_TARGET_PROPERTIES(${MODULE_NAME})

install(
    TARGETS ${MODULE_NAME}
    EXPORT ${PROJECT_NAME}Targets
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

install(
    FILES ${THIS_INCLUDES}
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/${PROJECT_NAME}
)
