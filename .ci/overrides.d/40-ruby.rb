# orocos-toolchain/autoproj defines ruby-dev only in its osdeps files for the
# Ruby versions it knows (up to orocos.osdeps-ruby32): with Ruby 3.3 (Ubuntu
# 26.04) the osdeps that refer to ruby-dev fail to resolve. Define it as these
# files do (the CI image installs ruby-dev itself).
resolver = Autoproj.workspace.os_package_resolver
unless resolver.include?("ruby-dev")
    resolver.add_entries({ "ruby-dev" => "ignore" }, file: __FILE__)
end
