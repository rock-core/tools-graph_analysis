// Do NOT add anything to this file
// This header from boost takes ages to compile, so we make sure it is compiled
// only once (here)
#define BOOST_TEST_MAIN
#include <boost/test/unit_test.hpp>
#include "test_utils.hpp"

// The source folder of graph_analysis, with a trailing '/', as set by
// test/CMakeLists.txt
std::string getRootDir()
{
    return GRAPH_ANALYSIS_SOURCE_DIR;
}
