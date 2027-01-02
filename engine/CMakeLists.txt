add_library(aryx SHARED)

set(INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include)
set(SDK_DIR ${INCLUDE_DIR}/SDK)
set(INTERNAL_DIR ${INCLUDE_DIR}/internal)

set(PLATFORM_COMPILATION "")

if (WIN32)
  set(PLATFORM_COMPILATION "win32")

  target_compile_definitions(aryx PUBLIC ARYX_WIN32)
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
  set(PLATFORM_COMPILATION "linux")

  target_compile_definitions(aryx PUBLIC ARYX_LINUX)

  set_target_properties(aryx
    PROPERTIES
      C_VISIBILITY_PRESET hidden
      VISIBILITY_INLINES_HIDDEN On
  )
else()
  message(FATAL_ERROR "System Operation not supported")
endif()

target_sources(aryx
  PRIVATE
    src/aryx.c
    src/core/logger.c
    src/core/memory.c
    src/container/darray.c
    src/platform/${PLATFORM_COMPILATION}.c
)

set_target_properties(aryx
  PROPERTIES
    POSITION_INDEPENDENT_CODE On
)

target_compile_definitions(aryx PRIVATE ARYX_BUILD)

target_include_directories(aryx PUBLIC ${SDK_DIR})
target_include_directories(aryx PRIVATE ${INTERNAL_DIR})

install(
  TARGETS aryx
  LIBRARY DESTINATION lib
)

install(
  DIRECTORY ${SDK_DIR}/aryx
  DESTINATION include
)
