# CMake 4 (Ubuntu 26.04) no longer configures projects that declare
# compatibility with CMake < 3.5, such as external/lemon: let it try anyway
# (older CMake versions ignore this variable)
Autoproj.workspace.env.set "CMAKE_POLICY_VERSION_MINIMUM", "3.5"
