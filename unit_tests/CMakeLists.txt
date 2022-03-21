cmake_minimum_required(VERSION 3.6)

set(THIS Unit_Tests_Runner)

file(GLOB Socket_Config_Test_Suite "${CMAKE_CURRENT_LIST_DIR}/config_tests/*")
file(GLOB Content_Format_Tests_Suite "${CMAKE_CURRENT_LIST_DIR}/content_format_tests/*")
file(GLOB Option_Tests_Suite "${CMAKE_CURRENT_LIST_DIR}/option_tests/*")
file(GLOB Message_Decoder_Tests_Suite "${CMAKE_CURRENT_LIST_DIR}/message_decoder_tests/*")


find_package(GTest REQUIRED)

add_executable(${THIS})
target_sources(${THIS} PRIVATE 
                       "testRunner.cpp"
                       ${Socket_Config_Test_Suite}
                       ${Content_Format_Tests_Suite}
                       ${Option_Tests_Suite}
                       ${Message_Decoder_Tests_Suite}
)

target_link_libraries(${THIS} PUBLIC
                              GTest::GTest
                              ${PROJECT_NAME}_Socket
)

add_test(
    NAME ${THIS}
    COMMAND ${THIS}
)

set_target_properties(${THIS} PROPERTIES
                              CXX_STANDARD 17
)

add_custom_command(TARGET ${THIS} PRE_BUILD
                   COMMAND ${CMAKE_COMMAND} -E copy_directory
                       ${CMAKE_CURRENT_LIST_DIR}/config_tests/configs $<TARGET_FILE_DIR:${THIS}>/configs)
