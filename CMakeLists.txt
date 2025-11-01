cmake_minimum_required(VERSION 4.1)
project(raytracer LANGUAGES C)

find_package(SDL3 REQUIRED)

add_executable(raytracer "src/main.c"
    "src/vec.h" "src/vec.c"
    "src/color.h" "src/color.c"
    "src/types.h"
    "src/ray.h" "src/ray.c"
    "src/render.h" "src/render.c"
    "src/camera.h" "src/camera.c"
    "src/trace.h" "src/trace.c"
    "src/obj.h" "src/obj.c"
    "src/world.h" "src/world.c"
)

target_link_libraries(raytracer PRIVATE SDL3::SDL3)
