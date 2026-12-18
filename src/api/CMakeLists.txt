# api/: the route table and one handler function per route.
# Add each new handler .cpp file here. server.cpp is listed in src/CMakeLists.txt.
target_sources(regservice_lib PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/handlers.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/handlers.h
  ${CMAKE_CURRENT_SOURCE_DIR}/json_output.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/json_output.h
  ${CMAKE_CURRENT_SOURCE_DIR}/routes.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/routes.h
)
