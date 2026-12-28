###############################################################################
cmake_minimum_required(VERSION 3.13)
project(VVR_OGL_LABORATORY)

###############################################################################
if(NOT EMSCRIPTEN)
    find_package(OpenGL REQUIRED)

    if(UNIX OR APPLE)
        find_package(TBB REQUIRED)
    endif()
endif()



set (CMAKE_CXX_STANDARD 17)
# c++11, -g option is used to export debug symbols for gdb
if(${CMAKE_CXX_COMPILER_ID} MATCHES GNU OR
    ${CMAKE_CXX_COMPILER_ID} MATCHES Clang)
  # Using C++11 on OSX requires using libc++ instead of libstd++.
  # libc++ is an implementation of the C++ standard library for OSX.
  if(APPLE)
    if(XCODE)
      set(CMAKE_XCODE_ATTRIBUTE_CLANG_CXX_LANGUAGE_STANDARD "c++17")
      set(CMAKE_XCODE_ATTRIBUTE_CLANG_CXX_LIBRARY "libc++")
    else()
      set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++17 -stdlib=libc++")
    endif()
  else()
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++17 -g")
  endif()
endif()

if(EMSCRIPTEN)
  set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fexceptions")
  set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -fexceptions")
endif()

# define library postfix so that different builds will produce
# distinguished libraries
set(CMAKE_RELEASE_POSTFIX "_r" CACHE string "Release postfix")
set(CMAKE_DEBUG_POSTFIX "_d" CACHE string "Debug postfix")
set(CMAKE_RELWITHDEBINFO_POSTFIX "_rd" CACHE string
  "Release with debug info postfix")
set(CMAKE_MINSIZEREL_POSTFIX "_mr" CACHE string
  "Minimum size release postfix")
mark_as_advanced(CMAKE_RELEASE_POSTFIX)
mark_as_advanced(CMAKE_DEBUG_POSTFIX)
mark_as_advanced(CMAKE_RELWITHDEBINFO_POSTFIX)
mark_as_advanced(CMAKE_MINSIZEREL_POSTFIX)

# ctest
include(CTest)
enable_testing()

# for rdm (emacs)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# for grouping into folders
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

if(CMAKE_BINARY_DIR STREQUAL CMAKE_SOURCE_DIR)
  message(FATAL_ERROR "Please select another Build Directory ! (and give it a
  clever name, like bin_Visual2012_64bits/)")
endif()
if(CMAKE_SOURCE_DIR MATCHES " ")
  message( "Your Source Directory contains spaces. If you experience problems
    when compiling, this can be the cause." )
endif()
if(CMAKE_BINARY_DIR MATCHES " ")
  message("Your Build Directory contains spaces. If you experience problems
  when compiling, this can be the cause.")
endif()

# Compile external dependencies
set(CMAKE_POLICY_VERSION_MINIMUM 3.10)
add_subdirectory (external)

# On Visual 2005 and above, this module can set the debug working directory
list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/external/rpavlik-cmake-modules-fe2273")
include(MSVCMultipleProcessCompile) # /MP


########### Dear ImGui import code
set(IMGUI_PATH ${CMAKE_CURRENT_SOURCE_DIR}/external/imgui)
add_library(imgui 
        ${IMGUI_PATH}/imgui.cpp
        ${IMGUI_PATH}/imgui_draw.cpp
        ${IMGUI_PATH}/imgui_demo.cpp
        ${IMGUI_PATH}/imgui_tables.cpp
        ${IMGUI_PATH}/imgui_widgets.cpp
        ${IMGUI_PATH}/backends/imgui_impl_glfw.cpp
        ${IMGUI_PATH}/backends/imgui_impl_opengl3.cpp)
target_include_directories(imgui PUBLIC ${IMGUI_PATH}/ ${IMGUI_PATH}/backends/)

if(EMSCRIPTEN)
  target_compile_definitions(imgui PUBLIC IMGUI_IMPL_OPENGL_ES3)
else()
  target_compile_definitions(imgui PUBLIC IMGUI_IMPL_OPENGL_LOADER_GLEW)
  target_link_libraries(imgui GLEW_1130 glfw)
endif()



###############################################################################

if(NOT EMSCRIPTEN)
  include_directories(
    external/glfw-3.2.1/include/
    external/glew-1.13.0/include/
  )
endif()

include_directories(
  external/glm-0.9.7.1/
  external/Simple-OpenGL-Image-Library/include/
  external/tinyxml2/include/
  external/tinyobjloader/include/
  external/assimp/inlcude/assimp
  source_code/
  .
  )

if(EMSCRIPTEN)
  set(ALL_LIBS
    SOIL
    TINYXML2
    imgui
    assimp
  )
else()
  set(ALL_LIBS
    ${OPENGL_LIBRARY}
    glfw
    GLEW_1130
    SOIL
    TINYXML2
    imgui
    assimp
  )
endif()

if(NOT EMSCRIPTEN)
  add_definitions(
    -DTW_STATIC
    -DTW_NO_LIB_PRAGMA
    -DTW_NO_DIRECT3D
    -DGLEW_STATIC
    -D_CRT_SECURE_NO_WARNINGS
  )
endif()

###############################################################################

add_executable(source_code
  source_code/code.cpp

  common/util.cpp
  common/util.h
  common/animation.cpp
  common/animation.h
  common/gl.h
  common/shader.cpp
  common/shader.h
  common/camera.cpp
  common/camera.h
  common/model.cpp
  common/model.h
  common/texture.cpp
  common/texture.h
  common/maths_funcs.cpp
  common/maths_funcs.h
  common/RigidBody.cpp
  common/RigidBody.h
  common/aircraft.cpp
  common/aircraft.h
  common/moving_object.cpp
  common/moving_object.h
  common/IntParticleEmitter.cpp
  common/IntParticleEmitter.h
  common/FireEmitter.cpp
  common/FireEmitter.h
  common/robot.cpp
  common/robot.h
  common/BulletEmitter.cpp
  common/BulletEmitter.h
  common/light.cpp
  common/light.h

  shaders/texture.frag
  shaders/texture.vert
  shaders/ParticleShader.vert
  shaders/ParticleShader.frag
  shaders/ShadowMapping.frag
  shaders/ShadowMapping.vert
  shaders/Depth.frag
  shaders/Depth.vert
)

target_link_libraries(source_code
  ${ALL_LIBS}
)

if(EMSCRIPTEN)
  target_include_directories(source_code PRIVATE
    "${CMAKE_SOURCE_DIR}/web/include"
  )
  set_target_properties(source_code PROPERTIES
    OUTPUT_NAME "index"
    SUFFIX ".html"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/web"
  )
  target_link_options(source_code PRIVATE
    "-sUSE_GLFW=3"
    "-sMIN_WEBGL_VERSION=2"
    "-sMAX_WEBGL_VERSION=2"
    "-sALLOW_MEMORY_GROWTH=1"
    "-sSTACK_SIZE=1048576"
    "-sFORCE_FILESYSTEM=1"
    "--shell-file" "${CMAKE_SOURCE_DIR}/web/shell.html"
    "SHELL:--preload-file \"${CMAKE_SOURCE_DIR}/OBJ_files@/OBJ_files\""
    "SHELL:--preload-file \"${CMAKE_SOURCE_DIR}/shaders@/shaders\""
    "SHELL:--preload-file \"${CMAKE_SOURCE_DIR}/web/assets/Textures@/Textures\""
  )
  set_property(TARGET source_code APPEND PROPERTY LINK_DEPENDS
    "${CMAKE_SOURCE_DIR}/web/shell.html"
  )
  target_compile_options(source_code PRIVATE -fexceptions)
else()
  set_target_properties(source_code
    PROPERTIES
    XCODE_ATTRIBUTE_CONFIGURATION_BUILD_DIR "${CMAKE_CURRENT_SOURCE_DIR}/source_code/"
    PROJECT_LABEL "TOWER DEFENSE"
    FOLDER "Exercise"
  )
endif()

###############################################################################

SOURCE_GROUP(common REGULAR_EXPRESSION ".*/common/.*" )
SOURCE_GROUP(shaders REGULAR_EXPRESSION ".*/.*shader$" )
SOURCE_GROUP(obj REGULAR_EXPRESSION ".*/.*obj$" )

###############################################################################
# copy
if(NOT EMSCRIPTEN AND NOT CMAKE_GENERATOR MATCHES "Xcode")
  add_custom_command(
    TARGET source_code POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
      "$<TARGET_FILE:source_code>"
      "${CMAKE_CURRENT_SOURCE_DIR}/source_code/"
    VERBATIM
    )
endif ()
