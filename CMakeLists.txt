cmake_minimum_required(VERSION 3.21)

include(cmake/prelude.cmake)

project(
    iperf3_simple
    VERSION 0.1.0
    DESCRIPTION "none"
    HOMEPAGE_URL "https://example.com/"
    LANGUAGES C
)

include(cmake/variables.cmake)

# ---- Declare library ----

add_library(
    iperf3_simple_lib OBJECT  
    source/server.c     
    source/client.c     
    source/utils.c 
    source/net.c   
)

target_include_directories(
    iperf3_simple_lib ${warning_guard}
    PUBLIC
    "\$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/source>"
)

target_compile_features(iperf3_simple_lib PUBLIC c_std_99)

# ---- Declare executable ----

add_executable(iperf3_simple_exe source/main.c)
add_executable(iperf3_simple::exe ALIAS iperf3_simple_exe)

set_property(TARGET iperf3_simple_exe PROPERTY OUTPUT_NAME iperf3_simple)

target_compile_features(iperf3_simple_exe PRIVATE c_std_99)

target_link_libraries(iperf3_simple_exe PRIVATE iperf3_simple_lib)

# ---- Install rules ----

if(NOT CMAKE_SKIP_INSTALL_RULES)
  include(cmake/install-rules.cmake)
endif()

# ---- Developer mode ----

if(NOT iperf3_simple_DEVELOPER_MODE)
  return()
elseif(NOT PROJECT_IS_TOP_LEVEL)
  message(
      AUTHOR_WARNING
      "Developer mode is intended for developers of iperf3_simple"
  )
endif()

include(cmake/dev-mode.cmake)
