install(
    TARGETS iperf3_simple_exe
    RUNTIME COMPONENT iperf3_simple_Runtime
)

if(PROJECT_IS_TOP_LEVEL)
  include(CPack)
endif()
