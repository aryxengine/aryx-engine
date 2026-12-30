add_executable(test)

target_sources(test
  PRIVATE
    ./main.c
)

target_link_libraries(test PRIVATE aryx)

set_target_properties(test
  PROPERTIES
    INSTALL_RPATH "$ORIGIN/../lib"
    BUILD_RPATH "$ORIGIN/../lib"
)

install(
  TARGETS test
  RUNTIME DESTINATION test
)
