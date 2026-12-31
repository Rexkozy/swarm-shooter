cmake_minimum_required(VERSION 3.16)
project(swarm_shooter C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Debug or Release" FORCE)
endif()

option(ENABLE_ASAN "Build with AddressSanitizer" OFF)

find_package(SDL2 REQUIRED)
# Older distributions (e.g. Ubuntu 22.04) ship SDL2_image/SDL2_ttf without
# CMake config files, so fall back to pkg-config for those two.
find_package(SDL2_image QUIET)
find_package(SDL2_ttf QUIET)
find_package(SDL2_mixer QUIET)

if(NOT TARGET SDL2_image::SDL2_image OR NOT TARGET SDL2_ttf::SDL2_ttf
   OR NOT TARGET SDL2_mixer::SDL2_mixer)
  find_package(PkgConfig REQUIRED)
endif()
if(NOT TARGET SDL2_mixer::SDL2_mixer)
  pkg_check_modules(SDL2_MIXER REQUIRED IMPORTED_TARGET SDL2_mixer)
  add_library(SDL2_mixer::SDL2_mixer INTERFACE IMPORTED)
  target_link_libraries(SDL2_mixer::SDL2_mixer INTERFACE PkgConfig::SDL2_MIXER)
endif()
if(NOT TARGET SDL2_image::SDL2_image)
  pkg_check_modules(SDL2_IMAGE REQUIRED IMPORTED_TARGET SDL2_image)
  add_library(SDL2_image::SDL2_image INTERFACE IMPORTED)
  target_link_libraries(SDL2_image::SDL2_image INTERFACE PkgConfig::SDL2_IMAGE)
endif()
if(NOT TARGET SDL2_ttf::SDL2_ttf)
  pkg_check_modules(SDL2_TTF REQUIRED IMPORTED_TARGET SDL2_ttf)
  add_library(SDL2_ttf::SDL2_ttf INTERFACE IMPORTED)
  target_link_libraries(SDL2_ttf::SDL2_ttf INTERFACE PkgConfig::SDL2_TTF)
endif()

# List every file explicitly. Add a module here in the milestone that creates it.
add_executable(swarm_shooter
  src/main.c
  src/game.c
  src/player.c
  src/bullet.c
  src/enemy.c
  src/shield.c
  src/highscore.c
  src/assets.c
  src/audio.c
  src/fx.c
  src/ui.c
)

target_compile_options(swarm_shooter PRIVATE -Wall -Wextra)

if(TARGET SDL2::SDL2)
  target_link_libraries(swarm_shooter PRIVATE SDL2::SDL2)
else()
  target_include_directories(swarm_shooter PRIVATE ${SDL2_INCLUDE_DIRS})
  target_link_libraries(swarm_shooter PRIVATE ${SDL2_LIBRARIES})
endif()
target_link_libraries(swarm_shooter PRIVATE
  SDL2_image::SDL2_image SDL2_ttf::SDL2_ttf SDL2_mixer::SDL2_mixer m)

if(ENABLE_ASAN)
  target_compile_options(swarm_shooter PRIVATE
    -fsanitize=address -fno-omit-frame-pointer -g)
  target_link_options(swarm_shooter PRIVATE -fsanitize=address)
endif()


# Put assets next to the binary on every build. The game finds them with
# SDL_GetBasePath(), so it runs from any working directory.
add_custom_target(copy_assets ALL
  COMMAND ${CMAKE_COMMAND} -E copy_directory
          ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:swarm_shooter>/assets)
