# One test executable per area, each registered with ctest.
# To add one: write tests/test_<area>.cpp and add <area> to this list.
set(REGSERVICE_TEST_AREAS
  catalog
  schedule
  registration
  holds
  api
)

foreach(area IN LISTS REGSERVICE_TEST_AREAS)
  add_executable(test_${area} test_${area}.cpp)
  target_link_libraries(test_${area} PRIVATE regservice_lib)
  target_include_directories(test_${area} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
  regservice_set_warnings(test_${area})
  add_test(NAME ${area} COMMAND test_${area})
  set_tests_properties(${area} PROPERTIES TIMEOUT 30)
endforeach()
