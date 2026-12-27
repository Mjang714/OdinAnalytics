cmake_minimum_required(VERSION ${CMAKE_MINIMUM_REQUIRED_VERSION})

# oa_product: Odin product library
add_library(
    oa_product
    product_base.cpp
    fixed_rate_bond.cpp
)

target_include_directories(
    oa_product PUBLIC
    $<BUILD_INTERFACE:${ODIN_INSTALL_DIR}>
    $<BUILD_INTERFACE:${ODIN_SOURCE_DIR}>
    $<INSTALL_INTERFACE:include>
)

# set export macro for shared build + use d suffix for debug builds
set_target_properties(
    oa_product PROPERTIES
    DEFINE_SYMBOL OA_BUILD_PRODUCT_DLL
    DEBUG_POSTFIX d
)

#set fine-grained visibility macro
if(BUILD_SHARED_LIBS)
    target_compile_definitions(oa_product INTERFACE OA_PRODUCT_DLL)
endif()
target_link_libraries(
    oa_product
        PRIVATE oa_helpers oa_static_data_cache oa_derived_time
        PUBLIC oa_time
)

#install rule for oa_product
install(
    TARGETS oa_product
    EXPORT odin_exports
    ARCHIVE COMPONENT Development
    LIBRARY COMPONENT Runtime
    RUNTIME COMPONENT Runtime
)

oa_pdb_install(oa_product CONFIGURATIONS Debug COMPONENT Development)
oa_embed_version_info(oa_product DESCRIPTION "OA Product Library")
oa_check_version_info(oa_product)
