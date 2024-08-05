cmake_minimum_required(VERSION 3.6) 

set(THIS Example)
set(MODULE_NAME ${PROJECT_NAME}_${THIS})

file(GLOB sources_list "${CMAKE_CURRENT_LIST_DIR}/*.?pp")

add_executable(${MODULE_NAME})

target_sources(${MODULE_NAME} PRIVATE 
                       ${sources_list}
)

target_link_libraries(${MODULE_NAME} PRIVATE
                              ${PROJECT_NAME}_Socket
                              HaSLL::HaSLL
                              Threads::Threads
                              stdc++fs                            
)

target_compile_features(${MODULE_NAME} PUBLIC cxx_std_17)

add_custom_command(TARGET ${MODULE_NAME} POST_BUILD 
                    COMMAND ${CMAKE_COMMAND} -E copy_directory
                        ${PROJECT_SOURCE_DIR}/config
                        $<TARGET_FILE_DIR:${MODULE_NAME}>/config 
                    COMMENT "Copying configuration files."
                        VERBATIM
)

if(WIN32)
    add_custom_command(TARGET ${MODULE_NAME} POST_BUILD
                        COMMAND ${CMAKE_COMMAND} -E copy 
                        -t $<TARGET_FILE_DIR:${MODULE_NAME}> 
                        $<TARGET_RUNTIME_DLLS:${MODULE_NAME}>
                        COMMAND_EXPAND_LISTS
    )
    install(RUNTIME_DEPENDENCY_SET ${MODULE_NAME}
            PRE_EXCLUDE_REGEXES
                [[api-ms-win-.*]]
                [[ext-ms-.*]]
                [[kernel32\.dll]]
                [[libc\.so\..*]] [[libgcc_s\.so\..*]] [[libm\.so\..*]] [[libstdc\+\+\.so\..*]]
            POST_EXCLUDE_REGEXES
                [[.*/system32/.*\.dll]]
                [[^/lib.*]]
                [[^/usr/lib.*]]
            DIRECTORIES ${CONAN_RUNTIME_LIB_DIRS}
    )
endif()
