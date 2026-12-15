# Build:   cmake -B build [-DPDC_BACKEND=<backend>] && cmake --build build
#
# Backends (PDCursesMod):
#   vt      ANSI/VT terminal - Linux, macOS, BSD, Windows 10+   (default off Windows)
#   wincon  Windows console                                     (default on Windows)
#   wingui  native Windows GUI window
#   x11     X11 window (x11new port)                            needs libX11
#   sdl3    SDL3 window (PDCursesMod newer than 4.5.4)          needs SDL3 (+SDL3_ttf if PDC_WIDE)
#   gl      OpenGL via SDL2                                     needs SDL2, SDL2_ttf, OpenGL
#   fb      Linux framebuffer console (uses DRM if libdrm found)
#
# Cross-compile for Windows from Linux, e.g.:
#   cmake -B build-win -DCMAKE_SYSTEM_NAME=Windows \
#         -DCMAKE_C_COMPILER=x86_64-w64-mingw32-gcc -DPDC_BACKEND=wingui
cmake_minimum_required(VERSION 3.20)

# ---------------------------------------------------------------------------
# Project settings
# ---------------------------------------------------------------------------
set(APP_NAME bfchar)
set(PDCURSESMOD_VERSION 4.5.4)

project(${APP_NAME} LANGUAGES C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# ---------------------------------------------------------------------------
# Options
# ---------------------------------------------------------------------------
if(WIN32)
    set(_default_backend wincon)
else()
    set(_default_backend vt)
endif()

set(PDC_BACKEND ${_default_backend} CACHE STRING "PDCursesMod backend")
set(_backends vt wincon wingui x11 sdl2 sdl3 gl fb)
set_property(CACHE PDC_BACKEND PROPERTY STRINGS ${_backends})
if(NOT PDC_BACKEND IN_LIST _backends)
    message(FATAL_ERROR "Unknown PDC_BACKEND '${PDC_BACKEND}' (choose one of: ${_backends})")
endif()
option(PDC_WIDE "Wide-character / UTF-8 support (SDL and GL backends need SDL_ttf)" OFF)

# ---------------------------------------------------------------------------
# Fetch the PDCursesMod release source. To use a local checkout instead of downloading, pass
#   -DFETCHCONTENT_SOURCE_DIR_PDCURSESMOD=/path/to/PDCursesMod
# Only the sources are fetched; PDCursesMod's own CMake files are not used.
# ---------------------------------------------------------------------------
include(FetchContent)
FetchContent_Declare(pdcursesmod
    URL https://github.com/Bill-Gray/PDCursesMod/archive/refs/tags/v${PDCURSESMOD_VERSION}.tar.gz
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_GetProperties(pdcursesmod)
if(NOT pdcursesmod_POPULATED)
    if(POLICY CMP0169)
        cmake_policy(SET CMP0169 OLD) # allow FetchContent_Populate without add_subdirectory
    endif()
    FetchContent_Populate(pdcursesmod)
endif()
set(PDC_DIR ${pdcursesmod_SOURCE_DIR})

# ---------------------------------------------------------------------------
# The curses library
# ---------------------------------------------------------------------------
set(_backend_dir ${PDC_BACKEND})
if(PDC_BACKEND STREQUAL "x11")
    set(_backend_dir x11new) # the classic x11 port needs Xaw/autoconf
endif()
if(NOT IS_DIRECTORY ${PDC_DIR}/${_backend_dir})
    message(FATAL_ERROR "PDCursesMod ${PDCURSESMOD_VERSION} has no '${PDC_BACKEND}' "
                        "backend; set PDCURSESMOD_VERSION to a newer release")
endif()

file(GLOB _pdc_core ${PDC_DIR}/pdcurses/*.c)
set(_pdc_backend pdcclip pdcdisp pdcgetsc pdckbd pdcscrn pdcsetsc pdcutil)
if(PDC_BACKEND STREQUAL "fb")
    list(APPEND _pdc_backend pdcmouse)
endif()
list(TRANSFORM _pdc_backend PREPEND ${PDC_DIR}/${_backend_dir}/)
list(TRANSFORM _pdc_backend APPEND .c)

add_library(pdcurses STATIC ${_pdc_core} ${_pdc_backend})
target_include_directories(pdcurses
    PUBLIC  ${PDC_DIR}
    PRIVATE ${PDC_DIR}/${_backend_dir} ${PDC_DIR}/common)

# PDCursesMod's curses.h changes struct layouts based on these, so they must
# be PUBLIC: the program and the library have to agree.
if(PDC_WIDE)
    target_compile_definitions(pdcurses PUBLIC PDC_WIDE PDC_FORCE_UTF8)
endif()
# PDCursesMod is written against C99 with platform extensions (e.g. termios,
# POSIX timers), so let it use the compiler's GNU dialect where available.
set_target_properties(pdcurses PROPERTIES C_STANDARD 99 C_EXTENSIONS ON)
if(UNIX)
    target_compile_definitions(pdcurses PRIVATE _XOPEN_SOURCE=700 _DEFAULT_SOURCE _DARWIN_C_SOURCE)
endif()

set(_gui_app OFF) # build the exe as a Windows GUI subsystem app?

if(PDC_BACKEND STREQUAL "vt")
    if(WIN32)
        target_link_libraries(pdcurses PUBLIC winmm)
    endif()

elseif(PDC_BACKEND STREQUAL "wincon")
    if(NOT WIN32)
        message(FATAL_ERROR "wincon backend is Windows-only")
    endif()
    target_link_libraries(pdcurses PUBLIC winmm)

elseif(PDC_BACKEND STREQUAL "wingui")
    if(NOT WIN32)
        message(FATAL_ERROR "wingui backend is Windows-only")
    endif()
    target_link_libraries(pdcurses PUBLIC gdi32 comdlg32 winmm)
    set(_gui_app ON)

elseif(PDC_BACKEND STREQUAL "x11")
    find_package(X11 REQUIRED)
    find_package(Threads REQUIRED)
    target_link_libraries(pdcurses PUBLIC X11::X11 Threads::Threads)

elseif(PDC_BACKEND STREQUAL "sdl2" OR PDC_BACKEND STREQUAL "gl")
    find_package(SDL2 REQUIRED CONFIG)
    target_link_libraries(pdcurses PUBLIC SDL2::SDL2)
    if(TARGET SDL2::SDL2main)
        target_link_libraries(pdcurses PUBLIC SDL2::SDL2main)
    endif()
    if(PDC_WIDE OR PDC_BACKEND STREQUAL "gl")
        find_package(SDL2_ttf REQUIRED CONFIG)
        target_link_libraries(pdcurses PUBLIC SDL2_ttf::SDL2_ttf)
    endif()
    if(PDC_BACKEND STREQUAL "gl")
        find_package(OpenGL REQUIRED)
        target_link_libraries(pdcurses PUBLIC OpenGL::GL)
    endif()

elseif(PDC_BACKEND STREQUAL "sdl3")
    find_package(SDL3 REQUIRED CONFIG)
    target_link_libraries(pdcurses PUBLIC SDL3::SDL3)
    if(PDC_WIDE)
        find_package(SDL3_ttf REQUIRED CONFIG)
        target_link_libraries(pdcurses PUBLIC SDL3_ttf::SDL3_ttf)
    endif()

elseif(PDC_BACKEND STREQUAL "fb")
    if(NOT CMAKE_SYSTEM_NAME STREQUAL "Linux")
        message(FATAL_ERROR "fb backend is Linux-only")
    endif()
    target_compile_definitions(pdcurses PRIVATE HAVE_MOUSE)
    # Optional: also drive the display through DRM when libdrm is present.
    find_package(PkgConfig QUIET)
    if(PkgConfig_FOUND)
        pkg_check_modules(LIBDRM QUIET IMPORTED_TARGET libdrm)
    endif()
    if(LIBDRM_FOUND)
        target_compile_definitions(pdcurses PRIVATE USE_DRM)
        target_link_libraries(pdcurses PUBLIC PkgConfig::LIBDRM)
    endif()
endif()

# ---------------------------------------------------------------------------
# The program
# ---------------------------------------------------------------------------
file(GLOB_RECURSE APP_SOURCES CONFIGURE_DEPENDS
    ${CMAKE_SOURCE_DIR}/src/*.c
    ${CMAKE_SOURCE_DIR}/data/*.c)
add_executable(${PROJECT_NAME} ${APP_SOURCES})
# Headers are included relative to src/ (e.g. "core/util.h"); engine.h is also
# included bare from outside src/core, so that directory is on the path too.
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/core)
target_link_libraries(${PROJECT_NAME} PRIVATE pdcurses)
if(_gui_app)
    set_target_properties(${PROJECT_NAME} PROPERTIES WIN32_EXECUTABLE ON)
    if(MSVC)
        # Keep using main() instead of WinMain().
        target_link_options(${PROJECT_NAME} PRIVATE /ENTRY:mainCRTStartup)
    endif()
endif()

if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4)
else()
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wpedantic)
endif()

install(TARGETS ${PROJECT_NAME} RUNTIME DESTINATION bin)
