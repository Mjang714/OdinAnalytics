cmake_minimum_required(VERSION ${CMAKE_MINIMUM_REQUIRED_VERSION})

# oa_config: library config helpers
# note: this is always shared so we can use dladdr() and GetModuleFileNameA()
add_library(oa_config SHARED paths.cpp version_info.cpp)
target_include_directories(
    oa_config PUBLIC
    $<BUILD_INTERFACE:${ODIN_INCLUDE_DIR}>
    $<INSTALL_INTERFACE:include>
)
# ensure the export macro is defined during shared build + use d suffix to
# distinguish the debug library from the release library
set_target_properties(
    oa_config PROPERTIES
    DEFINE_SYMBOL OA_BUILD_CONFIG_DLL
    DEBUG_POSTFIX d
)
# on Windows need kernel32 + version while POSIX systems need libdl
if(WIN32)
    target_link_libraries(oa_config PRIVATE kernel32 version)
else()
    target_link_libraries(oa_config PRIVATE dl)
endif()
# install rule for oa_config
install(
    TARGETS oa_config
    EXPORT odin_exports
    ARCHIVE COMPONENT Development
    LIBRARY COMPONENT Runtime
    RUNTIME COMPONENT Runtime
)
# install PDB when building shared for Debug config
# note: oa_config always built shared so linker PDB file can always be used
oa_pdb_install(oa_config CONFIGURATIONS Debug COMPONENT Development)
oa_embed_version_info(oa_config DESCRIPTION "OA Configuration Library")
oa_check_version_info(oa_config)

# oa_config_exe: OA configuration tool
add_executable(oa_config_exe main.cpp)
target_link_libraries(oa_config_exe PRIVATE oa_config oa_core)
# on Windows need advapi32 + kernel32
if(WIN32)
    target_link_libraries(oa_config_exe PRIVATE advapi32 kernel32)
endif()
# use snake-case style for executables
set_target_properties(oa_config_exe PROPERTIES OUTPUT_NAME "oa-config")
oa_embed_version_info(oa_config_exe DESCRIPTION "OA Configuration Tool")
oa_check_version_info(oa_config_exe)
# install rule for oa_config_exe + ensure relocatable install by setting RPATH
install(TARGETS oa_config_exe COMPONENT Runtime)
set_target_properties(oa_config_exe PROPERTIES INSTALL_RPATH "$ORIGIN/../lib")
# -h, --help tests
add_test(NAME oa_config_h COMMAND oa_config_exe -h)
add_test(NAME oa_config_help COMMAND oa_config_exe --help)
set_tests_properties(
    oa_config_h
    oa_config_help PROPERTIES
    LABELS "oa-config" PASS_REGULAR_EXPRESSION "Usage: oa-config"
)
# -v, --version tests
add_test(NAME oa_config_v COMMAND oa_config_exe -v)
add_test(NAME oa_config_version COMMAND oa_config_exe --version)
set_tests_properties(
    oa_config_v
    oa_config_version PROPERTIES
    LABELS "oa-config" PASS_REGULAR_EXPRESSION "${ODIN_VERSION}"
)
# ensure info accepts -h, --help
add_test(NAME oa_config_info_h COMMAND oa_config_exe info -h)
add_test(NAME oa_config_info_help COMMAND oa_config_exe info --help)
set_tests_properties(
    oa_config_info_h
    oa_config_info_help PROPERTIES
    LABELS "oa-config" PASS_REGULAR_EXPRESSION "Usage: oa-config"
)
# info test
# note: not installed, so install root and components should not be present
add_test(NAME oa_config_info COMMAND oa_config_exe info)
set_tests_properties(
    oa_config_info PROPERTIES
    LABELS "oa-config"
    PASS_REGULAR_EXPRESSION
    "OA install root:[ ]+NOT INSTALLED\nOA components:[ ]+NOT INSTALLED"
)
# info with extra args
add_test(NAME oa_config_info_badarg COMMAND oa_config_exe info badarg)
set_tests_properties(
    oa_config_info_badarg PROPERTIES
    LABELS "oa-config"
    PASS_REGULAR_EXPRESSION "Error \\[info\\]: Unknown option"
)
# activate/deactivate tests
if(WIN32)
    # ensure [de]activate accepts -h, --help
    add_test(NAME oa_config_activate_h COMMAND oa_config_exe activate -h)
    add_test(NAME oa_config_activate_help COMMAND oa_config_exe activate --help)
    add_test(NAME oa_config_deactivate_h COMMAND oa_config_exe deactivate -h)
    add_test(
        NAME oa_config_deactivate_help
        COMMAND oa_config_exe deactivate --help
    )
    set_tests_properties(
        oa_config_activate_h
        oa_config_activate_help
        oa_config_deactivate_h
        oa_config_deactivate_help PROPERTIES
        LABELS "oa-config" PASS_REGULAR_EXPRESSION "Usage: oa-config"
    )
    # activate "own" distribution
    # note: not installed, so should give an error about no installation root
    # note: not running deactivate directly to avoid doing the registry update
    add_test(NAME oa_config_activate COMMAND oa_config_exe activate)
    set_tests_properties(
        oa_config_activate PROPERTIES
        LABELS "oa-config"
        PASS_REGULAR_EXPRESSION "No installation root available"
    )
    # activate nonexistent directory
    add_test(
        NAME oa_config_activate_nodir
        COMMAND oa_config_exe activate nonexistent_directory
    )
    set_tests_properties(
        oa_config_activate_nodir PROPERTIES
        LABELS "oa-config" PASS_REGULAR_EXPRESSION "does not exist"
    )
    # activate directory that isn't an OA installation
    add_test(
        NAME oa_config_activate_baddir
        COMMAND oa_config_exe activate "${CMAKE_CURRENT_SOURCE_DIR}"
    )
    set_tests_properties(
        oa_config_activate_baddir PROPERTIES
        LABELS "oa-config"
        PASS_REGULAR_EXPRESSION "Invalid OA installation root"
    )
    # too many args to deactivate
    add_test(
        NAME oa_config_deactivate_badarg
        COMMAND oa_config_exe deactivate badarg
    )
    set_tests_properties(
        oa_config_deactivate_badarg PROPERTIES
        LABELS "oa-config"
        PASS_REGULAR_EXPRESSION "Error \\[deactivate\\]: Unknown option"
    )
endif()

# oa_dumpver: prints version info embedded in OA binaries
# note: although provided for testing purposes this could be useful in general
add_executable(oa_dumpver dumpver.cpp)
# need to be able to include oa/version.h
target_include_directories(oa_dumpver PRIVATE ${PROJECT_BINARY_DIR}/include)
target_link_libraries(oa_dumpver PRIVATE oa_config)
# use snake-case style for executables
set_target_properties(oa_dumpver PROPERTIES OUTPUT_NAME "oa-dumpver")
oa_embed_version_info(oa_dumpver DESCRIPTION "OA Version Dumper")
oa_check_version_info(oa_dumpver)
# install rule for oa_dumpver + ensure relocatable on install by setting RPATH
install(TARGETS oa_dumpver COMPONENT Runtime)
set_target_properties(oa_dumpver PROPERTIES INSTALL_RPATH "$ORIGIN/../lib")
# -h, --help tests
add_test(NAME oa_dumpver_h COMMAND oa_dumpver -h)
add_test(NAME oa_dumpver_help COMMAND oa_dumpver --help)
set_tests_properties(
    oa_dumpver_h
    oa_dumpver_help PROPERTIES
    LABELS "oa-dumpver" PASS_REGULAR_EXPRESSION "Usage: oa-dumpver"
)
# -v, --version tests
add_test(NAME oa_dumpver_v COMMAND oa_dumpver -v)
add_test(NAME oa_dumpver_version COMMAND oa_dumpver --version)
set_tests_properties(
    oa_dumpver_v
    oa_dumpver_version PROPERTIES
    LABELS "oa-dumpver" PASS_REGULAR_EXPRESSION "${ODIN_VERSION}"
)
# test error reported if run with no arguments
add_test(NAME oa_dumpver COMMAND oa_dumpver)
set_tests_properties(
    oa_dumpver PROPERTIES
    LABELS "oa-dumpver"
    PASS_REGULAR_EXPRESSION "Missing required value for FILE argument"
)
# check that oa-dumpver doesn't crash on incorrect file types by feeding its
# own C++ source file as the input and checking the exception message
add_test(
    NAME oa_dumpver_cpp_input
    COMMAND oa_dumpver "${CMAKE_CURRENT_SOURCE_DIR}/dumpver.cpp"
)
set_tests_properties(oa_dumpver_cpp_input PROPERTIES LABELS "oa-dumpver")
if(WIN32)
    set_tests_properties(
        oa_dumpver_cpp_input PROPERTIES
        PASS_REGULAR_EXPRESSION "image file did not contain a resource section"
    )
else()
    set_tests_properties(
        oa_dumpver_cpp_input PROPERTIES
        PASS_REGULAR_EXPRESSION "input stream doesn't point to an ELF file"
    )
endif()

# oa_config_py: SWIG module with oa_config.py module wrapper
if(SWIG_python_FOUND AND Python3_FOUND AND Python3_Development_FOUND)
    oa_swig_module(oa_config_py LANGUAGE python MODULE module.i CXX DOXYGEN)
    target_link_libraries(oa_config_py PRIVATE Python3::Module oa_config oa_sil)
else()
    message(STATUS "Skipping oa_config_py (requires SWIG + Python libraries)")
endif()

# oa_config_r: SWIG module with oa_config_r.R module wrapper
#
# note:
#
# for exposition purposes. it works, but SWIG's R support is abysmal, so
# out-of-the-box the .R wrapper is useless. loading the oa_config_r DSO with
# dyn.load() and then using .Call() works, but is of course clunky. also, the
# version_info class doesn't get wrapped correctly, and std::filesystem::path
# never has a setClass() call so R has no idea how to treat it. building R C++
# extensions also won't work on Windows with MSVC since the R toolchain uses a
# MinGW GCC toolchain which has a different ABI.
#
if(SWIG_r_FOUND AND R_FOUND AND R_Development_FOUND)
    # oa_config_r_module: SWIG module with oa.config.R module wrapper
    oa_swig_module(
        oa_config_r_module
        LANGUAGE r
        MODULE module.i
        # write NAMESPACE and oa.config.R into current binary directory to
        # avoid clobbering if there were other packages. it's also better to
        # not write them in the oa.config build tree in case we want to delete
        # it for some reason; we wouldn't have to then re-run SWIG
        OUTPUT_DIR ${CMAKE_CURRENT_BINARY_DIR}
        CXX NAMESPACE STATIC
    )
    # note: SWIG-generated R wrapper uses target name as the R package name. in
    # R, packages technically must not have underscores, so we follow the R
    # convention to match the name of the R package we will create later
    set_target_properties(oa_config_r_module PROPERTIES OUTPUT_NAME oa.config)
    # TODO: should use PRIVATE but that introduces LINK_ONLY genex
    target_link_libraries(oa_config_r_module PUBLIC R::libR oa_config oa_sil)
    # add a custom target that actually creates the package
    oa_r_package(
        oa_config_r_package
        PACKAGE oa.config
        FILES
            DESCRIPTION
            LICENSE
            src/Makevars.in
            src/dummy.cpp
        # note: linking order matters as placing oa_config before the target
        # oa_config_r_module that requires it causes oa_config to be discarded
        # before oa_config_r_module is linked in, leaving references unresolved
        LIBRARIES
            oa_config_r_module
            oa_config
        NO_TEST_LOAD
    )
    # ensure that the generated NAMESPACE + oa.config.R file go to their
    # rightful places in the R package build tree before R CMD INSTALL
    # note: copy instead of move as custom targets are always out-of-date
    add_custom_target(
        oa_config_r_package_pre
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
                ${CMAKE_CURRENT_BINARY_DIR}/NAMESPACE
                ${CMAKE_CURRENT_BINARY_DIR}/oa.config/NAMESPACE
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
                ${CMAKE_CURRENT_BINARY_DIR}/oa.config.R
                ${CMAKE_CURRENT_BINARY_DIR}/oa.config/R/oa.config.R
        VERBATIM
    )
    # ensure oa.config.R copy is done after SWIG module is built, in which case
    # we know it has been generated, and before package build
    add_dependencies(oa_config_r_package_pre oa_config_r_module)
    add_dependencies(oa_config_r_package oa_config_r_package_pre)
else()
    message(STATUS "Skipping oa_config_r_package (requires SWIG + R libraries)")
endif()
