cmake_minimum_required(VERSION 3.6) 

set(THIS CoAP_Message)

list(APPEND THIS_INCLUDES_DIRS
            ${INCLUDES_DIR}/Message
            ${INCLUDES_DIR}/Message/Options
            ${INCLUDES_DIR}/Message/Payload_Decoder
            ${INCLUDES_DIR}/Message/Content_Format_Types
)

file(GLOB message_sources "${CMAKE_CURRENT_LIST_DIR}/*.cpp")
file(GLOB utilities "${CMAKE_CURRENT_LIST_DIR}/Utilities/*.hpp")
file(GLOB option_sources "${CMAKE_CURRENT_LIST_DIR}/Options/*.cpp")
file(GLOB contnet_format_sources "${CMAKE_CURRENT_LIST_DIR}/Content_Format_Types/*.cpp")

INCLUDE_DIRS_AND_FILES("${THIS_INCLUDES_DIRS}" THIS_INCLUDES)

add_library(${THIS} OBJECT)                

target_sources(${THIS} PRIVATE 
                       ${THIS_INCLUDES}
                       ${utilities}
                       ${message_sources}
                       ${option_sources}
                       ${contnet_format_sources}
)

target_include_directories(${THIS} INTERFACE
                           $<BUILD_INTERFACE:${INCLUDES_DIR}/Message>
                           $<BUILD_INTERFACE:${INCLUDES_DIR}/Message/Utilities>
                           $<BUILD_INTERFACE:${INCLUDES_DIR}/Message/Options>
                           $<BUILD_INTERFACE:${INCLUDES_DIR}/Message/Payload_Decoder>
                           $<BUILD_INTERFACE:${INCLUDES_DIR}/Message/Content_Format_Types>
                           $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>
                           $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/CoAP>
)

target_compile_features(${THIS} PUBLIC cxx_std_17)

if(BUILD_SHARED_LIBS)
    set_property(TARGET ${THIS} PROPERTY POSITION_INDEPENDENT_CODE ON)
endif()

PRINT_TARGET_PROPERTIES(${THIS})

install(
    TARGETS ${THIS}
    EXPORT ${PROJECT_NAME}Targets
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(
    FILES ${THIS_INCLUDES}
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/CoAP
)
