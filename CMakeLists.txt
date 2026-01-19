cmake_minimum_required(VERSION 3.16)
project(protobuf_example LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Generate compile_commands.json
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Symlink compile_commands.json to project root
if (CMAKE_EXPORT_COMPILE_COMMANDS)
    add_custom_target(
        compile_commands_symlink ALL
        COMMAND ${CMAKE_COMMAND} -E create_symlink
                ${CMAKE_BINARY_DIR}/compile_commands.json
                ${CMAKE_SOURCE_DIR}/compile_commands.json
        COMMENT "Symlinking compile_commands.json to project root"
    )
endif()

# Find protobuf
find_package(Protobuf REQUIRED)
find_package(absl REQUIRED)

# Proto files
set(PROTO_FILES
    proto/person.proto
)

# Generate C++ sources from .proto
protobuf_generate_cpp(PROTO_SRCS PROTO_HDRS ${PROTO_FILES})

# Executable
add_executable(protobuf_example
    src/main.cpp
    ${PROTO_SRCS}
    ${PROTO_HDRS}
)

# Include generated files
target_include_directories(protobuf_example
    PRIVATE
        ${CMAKE_CURRENT_BINARY_DIR}
)

# Link protobuf
target_link_libraries(protobuf_example
    PRIVATE
        protobuf::libprotobuf
        absl::log
        absl::log_internal_check_op
        absl::strings
        absl::base
        absl::status
)
