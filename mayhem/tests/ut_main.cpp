// Minimal gtest main for the upstream unit tests built by mayhem/build.sh.
// Upstream's test/main.cpp also pulls in brpc and the graph factory, which the
// self-contained tests below (date/time, spatial, bolt hydrator) do not need.
#include "gtest/gtest.h"
#include "tools/lgraph_log.h"
int _ut_argc;
char** _ut_argv;
bool _ut_buffer_log = true;
bool _ut_run_benchmarks = false;
int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    _ut_argc = argc;
    _ut_argv = argv;
    lgraph_log::LoggerManager::GetInstance().Init("", lgraph_log::severity_level::ERROR);
    return RUN_ALL_TESTS();
}
