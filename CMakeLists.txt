cmake_minimum_required(VERSION 4.0)
project(AryxEngine VERSION 0.0.0 LANGUAGES C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED On)

set(CMAKE_INSTALL_PREFIX ../dist)

option(COMPILE_TEST_DIR "Compilar diretorio de test" On)
option(ARYX_ENABLE_ASAN "Enable AddressSanitizer" On)

if (ARYX_ENABLE_ASAN)
    if (CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
        add_compile_options(
            -fsanitize=address
            -fno-omit-frame-pointer
            -g
        )

        add_link_options(
            -fsanitize=address
        )
    else()
        message(WARNING "AddressSanitizer is not configured for this compiler")
    endif()
endif()

add_subdirectory(engine)

if (COMPILE_TEST_DIR)
  add_subdirectory(test)
endif()
