cmake_minimum_required(VERSION 3.16)
project(onekvm_mcp LANGUAGES CXX)

set(ONEKVM_EXTENSION_VERSION "0.0.0-dev" CACHE STRING
  "OneKVM extension version written to manifest.json")
set(ONEKVM_EXTENSION_ARCH "unknown" CACHE STRING
  "OneKVM target architecture written to manifest.json")

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(PkgConfig REQUIRED)
pkg_check_modules(JSON_C REQUIRED json-c)
find_file(JSON_C_STATIC_LIBRARY
  NAMES libjson-c.a
  HINTS ${JSON_C_LIBRARY_DIRS}
  NO_DEFAULT_PATH)
if(NOT JSON_C_STATIC_LIBRARY)
  message(FATAL_ERROR "Static json-c library not found")
endif()

pkg_check_modules(LIBJPEG REQUIRED libjpeg)

add_executable(onekvm-mcp src/main.cpp src/frame_diff.cpp)
target_compile_options(onekvm-mcp PRIVATE -Wall -Wextra -Wpedantic)
target_include_directories(onekvm-mcp PRIVATE ${JSON_C_INCLUDE_DIRS} ${LIBJPEG_INCLUDE_DIRS})
target_link_libraries(onekvm-mcp PRIVATE ${JSON_C_STATIC_LIBRARY} ${LIBJPEG_LIBRARIES} m)

add_executable(onekvm-mcp-frame-diff-test tests/frame_diff_test.cpp src/frame_diff.cpp)
target_compile_options(onekvm-mcp-frame-diff-test PRIVATE -Wall -Wextra -Wpedantic)
target_include_directories(onekvm-mcp-frame-diff-test PRIVATE src)

add_executable(onekvm-mcp-listen-test tests/listen_test.cpp)
target_compile_options(onekvm-mcp-listen-test PRIVATE -Wall -Wextra -Wpedantic)
target_include_directories(onekvm-mcp-listen-test PRIVATE src)

add_executable(onekvm-mcp-tools-test tests/tools_test.cpp)
target_compile_options(onekvm-mcp-tools-test PRIVATE -Wall -Wextra -Wpedantic)
target_include_directories(onekvm-mcp-tools-test PRIVATE src ${JSON_C_INCLUDE_DIRS})
target_link_libraries(onekvm-mcp-tools-test PRIVATE ${JSON_C_STATIC_LIBRARY} m)

enable_testing()
add_executable(onekvm-mcp-request-wait-test tests/request_wait_test.cpp)
target_compile_options(onekvm-mcp-request-wait-test PRIVATE -Wall -Wextra -Wpedantic)
target_include_directories(onekvm-mcp-request-wait-test PRIVATE src)
add_executable(onekvm-mcp-peer-identity-test tests/peer_identity_test.cpp)
target_compile_options(onekvm-mcp-peer-identity-test PRIVATE -Wall -Wextra -Wpedantic)
target_include_directories(onekvm-mcp-peer-identity-test PRIVATE src)
add_test(NAME request-wait COMMAND onekvm-mcp-request-wait-test)
add_test(NAME peer-identity COMMAND onekvm-mcp-peer-identity-test)
add_test(NAME listen COMMAND onekvm-mcp-listen-test)
add_test(NAME tools COMMAND onekvm-mcp-tools-test)
add_test(NAME frame-diff COMMAND onekvm-mcp-frame-diff-test)

set(VERSION "${ONEKVM_EXTENSION_VERSION}")
set(ARCH "${ONEKVM_EXTENSION_ARCH}")
configure_file(manifest.json.in manifest.json @ONLY)

install(TARGETS onekvm-mcp RUNTIME DESTINATION bin)
install(FILES web/page.js DESTINATION web)
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/manifest.json" DESTINATION .)
