# legacy/: the older registration module.
# Add each new .cpp file here.
target_sources(regservice_lib PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/reg_legacy.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/reg_legacy.h
)
