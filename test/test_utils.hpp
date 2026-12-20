#ifndef GRAPH_ANALYSIS_TEST_UTILS
#define GRAPH_ANALYSIS_TEST_UTILS

#include <string>
#include <vector>
#include <graph_analysis/algorithms/LPSolver.hpp>


extern std::vector<graph_analysis::algorithms::LPSolver::Type> solverTypes;

/**
 * Retrieve the source folder of graph_analysis, with a trailing '/'
 * (set at build time, see test/CMakeLists.txt)
 */
std::string getRootDir();
#endif
