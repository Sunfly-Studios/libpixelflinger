cmake_minimum_required(VERSION 3.20)
project(pixelflinger_es1 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(PF_DIR   "${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/aosp_core/libpixelflinger")
set(AGL_DIR  "${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/aosp_native/opengl/libagl")

set(PIXELFLINGER_SOURCES
    "${PF_DIR}/buffer.cpp"
    "${PF_DIR}/clear.cpp"
    "${PF_DIR}/fixed.cpp"
    "${PF_DIR}/format.cpp"
    "${PF_DIR}/picker.cpp"
    "${PF_DIR}/pixelflinger.cpp"
    "${PF_DIR}/raster.cpp"
    "${PF_DIR}/scanline.cpp"
    "${PF_DIR}/trap.cpp"
)

set(LIBAGL_SOURCES
    "${AGL_DIR}/array.cpp"
    "${AGL_DIR}/BufferObjectManager.cpp"
    "${AGL_DIR}/egl.cpp"
    "${AGL_DIR}/fp.cpp"
    "${AGL_DIR}/light.cpp"
    "${AGL_DIR}/matrix.cpp"
    "${AGL_DIR}/mipmap.cpp"
    "${AGL_DIR}/primitives.cpp"
    "${AGL_DIR}/state.cpp"
    "${AGL_DIR}/texture.cpp"
    "${AGL_DIR}/TextureObjectManager.cpp"
    "${AGL_DIR}/Tokenizer.cpp"
    "${AGL_DIR}/TokenManager.cpp"
    "${AGL_DIR}/vertex.cpp"
)

add_library(GLES_android SHARED
    ${PIXELFLINGER_SOURCES}
    ${LIBAGL_SOURCES}
    "${CMAKE_CURRENT_SOURCE_DIR}/shims/etc1_stub.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/pixelflinger.def"
)

target_include_directories(GLES_android PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/shims"
    "${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/aosp_core/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/aosp_native/opengl/include"
    "${PF_DIR}"
    "${AGL_DIR}"
)

target_compile_definitions(GLES_android PRIVATE
    _USE_MATH_DEFINES
    NOMINMAX
    WIN32_LEAN_AND_MEAN
    _CRT_SECURE_NO_WARNINGS
    GL_GLEXT_PROTOTYPES
    EGL_EGLEXT_PROTOTYPES
    __STDC_CONSTANT_MACROS
    __STDC_LIMIT_MACROS
)

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    target_compile_options(GLES_android PRIVATE
        /FIwin32_compat.h
        -Wno-register
        -Wno-c++11-narrowing
        -Wno-deprecated-declarations
        -Wno-unused-variable
        -Wno-extraneous-template-head
        -Wno-unused-function
        -Wno-sign-compare
        -Wno-writable-strings
        -Wno-non-c-typedef-for-linkage
    )
endif()

target_link_libraries(GLES_android PRIVATE gdi32 user32)

add_library(pixelflinger_test_common INTERFACE)
target_include_directories(pixelflinger_test_common INTERFACE
    "${CMAKE_CURRENT_SOURCE_DIR}/shims"
    "${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/aosp_core/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/aosp_native/opengl/include"
)
target_compile_definitions(pixelflinger_test_common INTERFACE
    WIN32_LEAN_AND_MEAN
    NOMINMAX
    EGLAPI=__declspec\(dllimport\)
    GL_API=__declspec\(dllimport\)
)
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    target_compile_options(pixelflinger_test_common INTERFACE /FIwin32_compat.h)
endif()
target_link_libraries(pixelflinger_test_common INTERFACE GLES_android gdi32 user32)

file(GLOB TEST_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tests/*.cpp")
foreach(test_src ${TEST_SOURCES})
    get_filename_component(test_name "${test_src}" NAME_WE)
    add_executable(${test_name} "${test_src}")
    target_link_libraries(${test_name} PRIVATE pixelflinger_test_common)
endforeach()

set_target_properties(GLES_android PROPERTIES
    OUTPUT_NAME "libGLES_pixelflinger"
)