cmake_minimum_required(VERSION 4.0)
project(AryxEngine VERSION 0.0.0 LANGUAGES C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED On)

set(CMAKE_INSTALL_PREFIX ../dist)

option(COMPILE_TEST_DIR "Compilar diretorio de test" On)

add_subdirectory(engine)

if (COMPILE_TEST_DIR)
  add_subdirectory(test)
endif()
