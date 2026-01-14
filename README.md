# Calorie Tracker (C++ Core)

A cross-platform C++ core for calorie tracking using barcode scanning and nutrition lookup.

## Goals
- Clean, reusable native C++ core
- Platform-specific camera adapters (Linux, Android, iOS)
- Barcode scanning (OpenCV + ZBar)
- CLI and GUI frontends

## Project Structure
apps/
    cli/
    core/
    platform/
        linux/
    tests/

## Status
Early Development

## Build
mkdir build && cd build
cmake ..
make

