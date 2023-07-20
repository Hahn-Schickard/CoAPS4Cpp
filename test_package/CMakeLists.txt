cmake_minimum_required(VERSION 3.15)
project(PackageTest CXX)

find_package(CoAPS4Cpp CONFIG REQUIRED)

add_executable(example example.cpp)
target_link_libraries(example CoAPS4Cpp::CoAPS4Cpp)

add_custom_command(TARGET example POST_BUILD
                    COMMAND ${CMAKE_COMMAND} -E copy
                        "${PROJECT_SOURCE_DIR}/SocketConfig.json"
                        $<TARGET_FILE_DIR:example>
                    COMMENT "Copying Socket Configuration."
                        VERBATIM
)
