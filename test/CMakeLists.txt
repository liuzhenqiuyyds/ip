# Parent project does not export its library target, so this CML implicitly
# depends on being added from it, i.e. the testing is done only from the build
# tree and is not feasible from an install location

project(iperf3_simpleTests LANGUAGES C)

# ---- Tests ----

add_executable(iperf3_simple_test source/iperf3_simple_test.c)
target_link_libraries(iperf3_simple_test PRIVATE iperf3_simple_lib)
target_compile_features(iperf3_simple_test PRIVATE c_std_99)

add_test(NAME iperf3_simple_test COMMAND iperf3_simple_test)

# ---- End-of-file commands ----

add_folders(Test)
