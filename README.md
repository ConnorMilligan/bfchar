# bfchar

## Quick start

```sh
cmake -B build
cmake --build build
./build/bfchar
```

This uses the default backend: `vt` (runs in a terminal) on Linux, macOS and BSD, and `wincon` (Windows console) on Windows.
The default build type is `Release`. Pass `-DCMAKE_BUILD_TYPE=Debug` for a debug build.

## Backends

PDCursesMod can draw to a terminal or to its own window. Choose a backend with `-DPDC_BACKEND=<name>`:

| Backend  | Where it runs                                      | Needs                                         |
|----------|----------------------------------------------------|-----------------------------------------------|
| `vt`     | Terminal on Linux, macOS, BSD and Windows 10+      | nothing extra                                 |
| `wincon` | Windows console                                    | nothing extra (Windows only)                  |
| `wingui` | Its own window on Windows                          | nothing extra (Windows only)                  |
| `x11`    | Its own X11 window                                 | libX11                                        |
| `sdl2`   | Its own SDL2 window                                | SDL2, and SDL2_ttf when `PDC_WIDE` is on      |
| `gl`     | Its own OpenGL window via SDL2                     | SDL2, SDL2_ttf, OpenGL                        |
| `fb`     | Linux framebuffer console (no X or Wayland)        | nothing extra; uses libdrm if it is installed |

Example:

```sh
cmake -B build-x11 -DPDC_BACKEND=x11
cmake --build build-x11
```

Use a separate build directory for each backend, or delete `build/` before switching to a different one.

## Options

| Option                                   | Default      | Meaning                                                    |
|------------------------------------------|--------------|------------------------------------------------------------|
| `PDC_BACKEND`                            | `vt`/`wincon`| Which backend to build (see above)                         |
| `PDC_WIDE`                               | `OFF`         | Wide-character and UTF-8 support. Turn it off if `sdl2` can't find SDL2_ttf. |
| `FETCHCONTENT_SOURCE_DIR_PDCURSESMOD`    | unset        | Path to a local PDCursesMod copy, used instead of downloading |
