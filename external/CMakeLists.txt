if(MSVC AND NOT "${MSVC_VERSION}" LESS 1400)
    add_definitions( "/MP" )
endif()


add_definitions(
    -DTW_STATIC
    -DTW_NO_LIB_PRAGMA
    -DTW_NO_DIRECT3D
    -D_CRT_SECURE_NO_WARNINGS
)

if(NOT EMSCRIPTEN)
    add_definitions(-DGLEW_STATIC)

    ### GLFW ###

    add_subdirectory(glfw-3.2.1)

    include_directories(
        glfw-3.2.1/include/
        glew-1.13.0/include/
    )

    if(${CMAKE_SYSTEM_NAME} MATCHES "Linux")
        set(OPENGL_LIBRARY
            ${OPENGL_LIBRARY}
            -lGL -lGLU -lXrandr -lXext -lX11 -lrt
            ${CMAKE_DL_LIBS}
            ${GLFW_LIBRARIES}
        )
    elseif(${CMAKE_SYSTEM_NAME} MATCHES "Darwin")
        set(OPENGL_LIBRARY
            ${OPENGL_LIBRARY}
            ${CMAKE_DL_LIBS}
            ${GLFW_LIBRARIES}
        )
    endif()

    ### GLEW ###

    add_library(GLEW_1130 STATIC
        glew-1.13.0/src/glew.c
    )

    target_link_libraries(GLEW_1130
        ${OPENGL_LIBRARY}
        ${EXTRA_LIBS}
    )

    set_target_properties(GLEW_1130
        PROPERTIES
        PROJECT_LABEL glew_1130
        FOLDER "Libraries"
    )
endif()

### assimp ###
if(EMSCRIPTEN)
    set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
    set(ASSIMP_BUILD_ZLIB ON CACHE BOOL "" FORCE)
    set(ASSIMP_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    set(ASSIMP_BUILD_ASSIMP_TOOLS OFF CACHE BOOL "" FORCE)
    set(ASSIMP_BUILD_SAMPLES OFF CACHE BOOL "" FORCE)
    set(ASSIMP_WARNINGS_AS_ERRORS OFF CACHE BOOL "" FORCE)
    set(ASSIMP_NO_EXPORT ON CACHE BOOL "" FORCE)
    set(ASSIMP_BUILD_ALL_IMPORTERS_BY_DEFAULT OFF CACHE BOOL "" FORCE)
    set(ASSIMP_BUILD_COLLADA_IMPORTER ON CACHE BOOL "" FORCE)
endif()
add_subdirectory(assimp)
if(EMSCRIPTEN)
    target_compile_options(assimp PRIVATE
        "$<$<COMPILE_LANGUAGE:CXX>:-include>"
        "$<$<COMPILE_LANGUAGE:CXX>:exception>"
    )
endif()

### SOIL ###

add_subdirectory(Simple-OpenGL-Image-Library)

### TINYXML2 ###

set(TINYXML2_SOURCE
    tinyxml2/src/tinyxml2.cpp
)

set(TINYXML2_HEADERS
	tinyxml2/include/tinyxml2.h
)

include_directories(tinyxml2/include/)

add_library(TINYXML2 STATIC
    ${TINYXML2_SOURCE}
    ${TINYXML2_HEADERS}
)
target_link_libraries(TINYXML2)
set_target_properties(TINYXML2
    PROPERTIES
    PROJECT_LABEL tinyxml2
    FOLDER "Libraries"
)


