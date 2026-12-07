# Find Geode SDK module
find_path(GEODE_INCLUDE_DIR NAMES Geode/Geode.hpp PATHS third_party/geode/include /opt/geode/include)
find_library(GEODE_LIBRARY NAMES geode PATHS third_party/geode/lib /opt/geode/lib)
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(Geode REQUIRED_VARS GEODE_LIBRARY GEODE_INCLUDE_DIR)
