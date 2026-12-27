if(PYTHON_EXECUTABLE)
    message(STATUS "Defined python executable is: ${PYTHON_EXECUTABLE}")
    set(Python_EXECUTABLE ${PYTHON_EXECUTABLE})
elseif("$ENV{PYTHON}" STREQUAL "")
    # https://cmake.org/cmake/help/v3.12/module/FindPython.html
    find_package(Python COMPONENTS Interpreter)
else()
    set(PYTHON $ENV{PYTHON})
    message(STATUS ${PYTHON})
endif()

if("$ENV{CYTHON}" STREQUAL "")
    find_program(CYTHON
        NAMES cython3 cython
    )
else()
    set(CYTHON $ENV{CYTHON})
    message(STATUS ${CYTHON})
endif()

set(EXT_FILES
        _graph_analysis.pxd
        graph_analysis.pyx
)

if(CYTHON)
    message(STATUS "Using python: ${Python_EXECUTABLE}")
    message(STATUS "Using cython: ${CYTHON}")

    configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/setup.py.in"
    "${CMAKE_CURRENT_BINARY_DIR}/setup.py")

    add_custom_target(graph_analysis_py-prepare)
    foreach(file ${EXT_FILES})
        add_custom_command(TARGET graph_analysis_py-prepare PRE_BUILD
            # Preserve the timestamp with -p so that setup.py only rebuilds
            # when files have changed
            COMMAND cp -p ${CMAKE_CURRENT_SOURCE_DIR}/${file} ${CMAKE_CURRENT_BINARY_DIR}
        )
    endforeach()

    # Custom python target that runs 'setup.py build' to build all python
    # components.
    option(PYTHON_SUPPORT "Build and install python wrapper" ON)
    if (PYTHON_SUPPORT)
        set(SETUP_PY "${CMAKE_CURRENT_BINARY_DIR}/setup.py")
        message(STATUS "Building python extension with setup.py: ${SETUP_PY}")

        add_custom_target(graph_analysis_py ALL DEPENDS graph_analysis graph_analysis_py-prepare
            COMMAND echo "Building extensions"
            COMMAND ${Python_EXECUTABLE} ${SETUP_PY} build
            WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
            )

        add_custom_target(pyext-clean
            COMMAND ${Python_EXECUTABLE} ${SETUP_PY} clean
            WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
            )

        # Install the module itself (no egg) into
        # <prefix>/lib/pythonX.Y/site-packages, where autoproj looks for it:
        # setuptools would otherwise install an egg, on Debian and Ubuntu
        # under <prefix>/local/lib/pythonX.Y/dist-packages
        execute_process(
            COMMAND ${Python_EXECUTABLE} -c "import sys; print('python{}.{}'.format(*sys.version_info[:2]))"
            OUTPUT_VARIABLE PYTHON_LIBDIR_NAME
            OUTPUT_STRIP_TRAILING_WHITESPACE
        )
        set(PYTHON_INSTALL_DIR ${CMAKE_INSTALL_PREFIX}/lib/${PYTHON_LIBDIR_NAME}/site-packages)
        install(
          CODE "execute_process(
            COMMAND ${Python_EXECUTABLE} ${SETUP_PY} install --prefix=${CMAKE_INSTALL_PREFIX}
                --install-lib=${PYTHON_INSTALL_DIR}
                --single-version-externally-managed --root=/
            WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})"
        )

        # nose is the python unit testing program it will run all python unit tests
        find_program(NOSETEST NAMES nosetests3)
        if(NOSETEST)
            add_test(
              NAME nosetests
              COMMAND nosetests3 ${CMAKE_SOURCE_DIR}/test/bindings/python/test.py
              WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}/test/bindings/python
            )
        else()
            message(STATUS "Nosetests could not be found - python tests not available")
        endif()
    elseif(PYTHON_SUPPORT)
        message(FATAL_ERROR "Python extension will not be built: python not found")
    endif()
else()
    message(WARNING "Python extension will not be built: cython not found")
endif()


