cmake_minimum_required(VERSION 3.6)

set(THIS Unit_Tests_Runner)

file(GLOB Socket_Config_Test_Suite "${CMAKE_CURRENT_LIST_DIR}/config_tests/*")
file(GLOB Content_Format_Tests_Suite "${CMAKE_CURRENT_LIST_DIR}/content_format_tests/*")
file(GLOB Message_Decoder_Tests_Suite "${CMAKE_CURRENT_LIST_DIR}/message_decoder_tests/*")
file(GLOB Option_Tests_Suite "${CMAKE_CURRENT_LIST_DIR}/option_tests/*")

#@+ ====================== User TEST_SUITES configuration ==========================
list(APPEND TEST_SUITES
                       ${Socket_Config_Test_Suite}
                       ${Content_Format_Tests_Suite}
                       ${Option_Tests_Suite}
                       ${Message_Decoder_Tests_Suite}
)
#@- ========================= END OF USER CONFIGURATION ============================

find_package(GTest REQUIRED)

add_executable(${THIS})
target_sources(${THIS} PRIVATE
                       "testRunner.cpp"
                       ${TEST_SUITES}
)

#@+ ==================== User TEST_DEPENDCIES configuration =======================
list(APPEND TEST_DEPENDCIES
                              ${PROJECT_NAME}_Socket
)
#@- ========================= END OF USER CONFIGURATION ===========================

target_link_libraries(${THIS} PUBLIC
                              ${TEST_DEPENDCIES}
                              GTest::gtest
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
                   ${CMAKE_CURRENT_LIST_DIR}/config_tests/configs 
                   $<TARGET_FILE_DIR:${THIS}>/configs
)

if(WIN32)
    add_custom_command(TARGET ${THIS} POST_BUILD
                        COMMAND ${CMAKE_COMMAND} -E copy 
                        -t $<TARGET_FILE_DIR:${THIS}> 
                        $<TARGET_RUNTIME_DLLS:${THIS}>
                        COMMAND_EXPAND_LISTS
    )
    # Workaround to get conan .dll files into build
    foreach(directory ${CONAN_RUNTIME_LIB_DIRS})
        file(GLOB dir_dependencies "${directory}/*.dll")
        if(dir_dependencies)
            list(APPEND dependencies "${dir_dependencies}")
        endif()
    endforeach()
    add_custom_command(TARGET ${THIS} POST_BUILD
                        COMMAND ${CMAKE_COMMAND} -E copy 
                        -t $<TARGET_FILE_DIR:${THIS}> 
                        ${dependencies}
                        COMMAND_EXPAND_LISTS
    )
endif()
