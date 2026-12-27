# The CMake build that rock-package_set adds to external/snap defines targets
# named 'all' and 'clean', which CMake 4 (Ubuntu 26.04) rejects. snap is an
# optional dependency of graph_analysis: leave it out there.
os_names, os_versions = Autoproj.workspace.operating_system
if os_names.include?("ubuntu") && os_versions.include?("26.04")
    Autoproj.workspace.manifest.exclude_package(
        "external/snap", "its CMake build does not work with CMake 4"
    )
end
