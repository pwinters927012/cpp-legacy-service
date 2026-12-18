# Stops the build early, with a plain message, on compilers we don't support.

set(REGSERVICE_SETUP_LINK "https://github.com/pwinters927012/cpp-legacy-service#set-up-your-computer")

if(MINGW)
  message(FATAL_ERROR
    "MinGW isn't supported. See the README for Windows setup: ${REGSERVICE_SETUP_LINK}")
endif()

set(_too_old FALSE)
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND CMAKE_CXX_COMPILER_VERSION VERSION_LESS 9)
  set(_too_old TRUE)
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "Clang" AND CMAKE_CXX_COMPILER_VERSION VERSION_LESS 10)
  set(_too_old TRUE)
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "AppleClang" AND CMAKE_CXX_COMPILER_VERSION VERSION_LESS 12)
  set(_too_old TRUE)
elseif(MSVC AND MSVC_VERSION LESS 1920)
  set(_too_old TRUE)
endif()

if(_too_old)
  message(FATAL_ERROR
    "Your compiler is too old (${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}). "
    "You need g++ 9, clang 10 or Visual Studio 2019 or newer. "
    "See the README for setup: ${REGSERVICE_SETUP_LINK}")
endif()
