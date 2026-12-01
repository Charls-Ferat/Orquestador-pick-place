
cmake_minimum_required(VERSION 3.16)

project(orquestador LANGUAGES C CXX)

# GENERAL
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# DIRECTORIES
set(SRC_DIR "${CMAKE_SOURCE_DIR}/src")
set(VISION_DIR "${CMAKE_SOURCE_DIR}/vision")
set(FRONTAL_DIR "${VISION_DIR}/frontal")
set(STEREO_DIR "${VISION_DIR}/stereo/estereo_gmp")

# EXTERNAL DEPENDENCIES
find_package(OpenCV REQUIRED)
find_package(Threads REQUIRED)

# FRONTAL VISION (MATLAB GENERATED C)
set(VISIONLIB_DIR "${FRONTAL_DIR}/visionlib")

file(GLOB VISIONLIB_SRCS CONFIGURE_DEPENDS
    "${VISIONLIB_DIR}/*.c"
)

if(NOT VISIONLIB_SRCS)
    message(FATAL_ERROR
        "No generated C files found in ${VISIONLIB_DIR}"
    )
endif()

message(STATUS "Frontal vision: ${VISIONLIB_DIR}")

add_library(visionlib STATIC
    ${VISIONLIB_SRCS}
)

target_include_directories(visionlib PUBLIC
    "${VISIONLIB_DIR}"
)

target_link_libraries(visionlib PUBLIC m)

# STEREO VISION (MATLAB GENERATED C)

# The MATLAB runtime functions are already provided
# by the frontal vision library.
set(ESTEREO_SIN_RUNTIME_MATLAB ON CACHE BOOL "" FORCE)

add_subdirectory("${STEREO_DIR}")

# MAIN EXECUTABLE
add_executable(orquestador
    "${SRC_DIR}/orquestador.cpp"
)

target_include_directories(orquestador PRIVATE
    "${SRC_DIR}"
    "${FRONTAL_DIR}"
    ${OpenCV_INCLUDE_DIRS}
)

target_link_libraries(orquestador PRIVATE
    visionlib
    estereo_gmp
    ${OpenCV_LIBS}
    Threads::Threads
)

# COMPILER OPTIONS
target_compile_options(orquestador PRIVATE
    -Wall
    -Wextra
)

# RUNTIME PATHS
target_compile_definitions(orquestador PRIVATE
    ROBOT_PY="${CMAKE_SOURCE_DIR}/robot/robot.py"
    DIR_FOTOS="${CMAKE_BINARY_DIR}"
    CALIBRACION="${CMAKE_SOURCE_DIR}/config/calibracion.txt"
)

# CONFIGURATION SUMMARY
message(STATUS "-----------------------------------")
message(STATUS "Project: ${PROJECT_NAME}")
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "OpenCV: ${OpenCV_VERSION}")
message(STATUS "Frontal vision: ${FRONTAL_DIR}")
message(STATUS "Stereo vision: ${STEREO_DIR}")
message(STATUS "Robot script: ${CMAKE_SOURCE_DIR}/robot/robot.py")
message(STATUS "Calibration: ${CMAKE_SOURCE_DIR}/config/calibracion.txt")
message(STATUS "-----------------------------------")
