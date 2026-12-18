# legacy_bridge/: std::string wrappers around the legacy module.
# Add each new .cpp file here.
target_sources(regservice_lib PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/legacy_bridge.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/legacy_bridge.h
)
