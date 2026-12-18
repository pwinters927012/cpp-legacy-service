# Turns on warnings for one of our targets. vendor/ code is a SYSTEM include,
# so its warnings stay quiet.
#
# CI configures with -DREGSERVICE_WARNINGS_AS_ERRORS=ON so any warning fails the build.

option(REGSERVICE_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)

function(regservice_set_warnings target)
  if(MSVC)
    target_compile_options(${target} PRIVATE /W4 /permissive- /utf-8
      /external:anglebrackets /external:W0)
    if(REGSERVICE_WARNINGS_AS_ERRORS)
      target_compile_options(${target} PRIVATE /WX)
    endif()
  else()
    target_compile_options(${target} PRIVATE -Wall -Wextra)
    if(REGSERVICE_WARNINGS_AS_ERRORS)
      target_compile_options(${target} PRIVATE -Werror)
    endif()
  endif()
endfunction()
