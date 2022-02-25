cmake_minimum_required(VERSION 3.6) 

set(THIS Example)

file(GLOB sources_list "${CMAKE_CURRENT_LIST_DIR}/*.?pp")

add_executable(${THIS})

target_sources(${THIS} PRIVATE 
                       ${sources_list}
)

target_link_libraries(${THIS} PRIVATE
                              ${PROJECT_NAME}_Socket
                              HaSLL::HaSLL
                              Threads::Threads
                              stdc++fs                            
)

target_compile_features(${THIS} PUBLIC cxx_std_17)

add_custom_command(TARGET ${THIS} POST_BUILD 
                    COMMAND ${CMAKE_COMMAND} -E copy_directory
                        ${PROJECT_SOURCE_DIR}/config
                        $<TARGET_FILE_DIR:${THIS}>/config 
                    COMMENT "Copying configuration files."
                        VERBATIM
)
