# estereo_gmp: visión estéreo (G/M/P) para usar desde C++.
#
# En el CMakeLists.txt de TU proyecto:
#   add_subdirectory(estereo_gmp)                    # la carpeta descomprimida
#   target_link_libraries(tu_programa PRIVATE estereo_gmp)
# y en tu código:  #include "estereo.h"
cmake_minimum_required(VERSION 3.16)
project(estereo_gmp LANGUAGES C CXX)

# Si tu programa ya enlaza OTRA biblioteca de MATLAB Coder (p. ej. la de tokens), las dos
# traen rt_nonfinite/rtGetInf/rtGetNaN: pon esta opción en ON para no repetirlos.
option(ESTEREO_SIN_RUNTIME_MATLAB "No compilar rt_nonfinite/rtGetInf/rtGetNaN" OFF)

file(GLOB _gen CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/generado/*.c")
if(ESTEREO_SIN_RUNTIME_MATLAB)
  list(FILTER _gen EXCLUDE REGEX "(^|/)(rt_nonfinite|rtGetInf|rtGetNaN)\\.c$")
endif()
add_library(estereo_gmp STATIC ${_gen} "${CMAKE_CURRENT_SOURCE_DIR}/src/estereo.c")
target_include_directories(estereo_gmp
  PUBLIC  "${CMAKE_CURRENT_SOURCE_DIR}/include"
  PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src" "${CMAKE_CURRENT_SOURCE_DIR}/generado")
# Así estereo.c encuentra python/pedir_imagenes.py sin que se lo digas.
target_compile_definitions(estereo_gmp PRIVATE ESTEREO_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(estereo_gmp PUBLIC m)

# Ejemplo (sólo si se compila esta carpeta sola): build/ejemplo
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
  add_executable(ejemplo ejemplo/main.cpp)
  target_compile_features(ejemplo PRIVATE cxx_std_17)
  target_link_libraries(ejemplo PRIVATE estereo_gmp)
endif()
