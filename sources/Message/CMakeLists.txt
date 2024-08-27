cmake_minimum_required(VERSION 3.6) 

#@+ ======================== User MODULE NAME configuration ============================
set(THIS Message)
#@- =========================== END OF USER CONFIGURATION ===============================

set(MODULE_NAME ${PROJECT_NAME}_${THIS})

list(APPEND THIS_INCLUDES_DIRS
            ${INCLUDES_DIR}/Message
            ${INCLUDES_DIR}/Message/Options
            ${INCLUDES_DIR}/Message/Content_Format_Types
)

file(GLOB message_sources "${CMAKE_CURRENT_LIST_DIR}/*.cpp")
file(GLOB option_sources "${CMAKE_CURRENT_LIST_DIR}/Options/*.cpp")
file(GLOB contnet_format_sources "${CMAKE_CURRENT_LIST_DIR}/Content_Format_Types/*.cpp")

INCLUDE_DIRS_AND_FILES("${THIS_INCLUDES_DIRS}" THIS_INCLUDES)

add_library(${MODULE_NAME})                

target_sources(${MODULE_NAME} PRIVATE 
                       ${THIS_INCLUDES}
                       ${message_sources}
                       ${option_sources}
                       ${contnet_format_sources}
)

#@+ ======================== User DEPENDENCIES configuration ============================
target_link_libraries(${MODULE_NAME} PUBLIC 
                              Nonempty::Nonempty
                              HaSLL::HaSLL
                              PRIVATE
                              HSCUL::HSCUL
)

if(WIN32)
    target_link_libraries(${MODULE_NAME} PUBLIC
                                  wsock32 
                                  ws2_32
    )
endif()                         
#@- =========================== END OF USER CONFIGURATION ===============================

target_include_directories(${MODULE_NAME} INTERFACE
                           $<BUILD_INTERFACE:${INCLUDES_DIR}/Message>
                           $<BUILD_INTERFACE:${INCLUDES_DIR}/Message/Options>
                           $<BUILD_INTERFACE:${INCLUDES_DIR}/Message/Content_Format_Types>
                           $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>
                           $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/${PROJECT_NAME}>
)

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
