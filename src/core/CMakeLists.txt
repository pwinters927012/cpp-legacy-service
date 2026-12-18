# core/: domain classes and RegistrationService.
# Add each new .cpp file here.
target_sources(regservice_lib PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/catalog.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/catalog.h
  ${CMAKE_CURRENT_SOURCE_DIR}/course.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/course.h
  ${CMAKE_CURRENT_SOURCE_DIR}/enrollment.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/enrollment.h
  ${CMAKE_CURRENT_SOURCE_DIR}/registration_service.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/registration_service.h
  ${CMAKE_CURRENT_SOURCE_DIR}/result.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/result.h
  ${CMAKE_CURRENT_SOURCE_DIR}/schedule.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/schedule.h
  ${CMAKE_CURRENT_SOURCE_DIR}/section.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/section.h
  ${CMAKE_CURRENT_SOURCE_DIR}/student.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/student.h
  ${CMAKE_CURRENT_SOURCE_DIR}/term.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/term.h
  ${CMAKE_CURRENT_SOURCE_DIR}/term_config.h
)
