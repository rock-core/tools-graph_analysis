# Ubuntu 22.04 and 26.04 have no Qt4, and rock-core/package_set adds the
# rock-core/qt4 PPA only for focal and noble: installing the (optional) qt4
# osdeps there makes the whole osdeps step fail. Ignore them on these releases
# (autoproj fails on optional osdeps declared nonexistent), so packages that
# support both use Qt5.
os_names, os_versions = Autoproj.workspace.operating_system
if os_names.include?("ubuntu") && (os_versions & ["22.04", "26.04"]).any?
    Autoproj.workspace.os_package_resolver.add_entries(
        { "qt4" => "ignore", "qt4-opengl" => "ignore" },
        file: __FILE__
    )
end
