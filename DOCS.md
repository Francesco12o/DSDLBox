# DSDLBox Documentation

## Overview

DSDLBox is a developer-testing launcher that embeds a Linux ARM64 DOSBox
executable directly into the `dsdlbox` executable.

The goal is to provide a single executable that can launch DOSBox without
requiring the original DOSBox executable to remain beside it.

Current version:

    DSDLBox v0.0.1

Current target:

    Linux ARM64 (AArch64)

Current DOSBox version:

    DOSBox 0.74-3

Current SDL version:

    SDL 1.2.15


## Project Structure

    Project-DSDLBox/
    ├── DOCS.md
    ├── LICENSE.md
    ├── Makefile
    ├── README.md
    ├── SECURITY.md
    ├── dsdlbox
    ├── dosbox/
    │   └── usr/local/bin/dosbox
    ├── sdl1215/
    │   ├── bin/
    │   ├── include/
    │   └── lib/
    └── src/
        ├── dsdlbox.c
        └── dosbox_payload.o


## How DSDLBox Works

The original DOSBox executable is located at:

    dosbox/usr/local/bin/dosbox

The Makefile converts this executable into an ELF object file using
`objcopy`:

    src/dosbox_payload.o

The payload object is then linked directly into the DSDLBox executable.

The C launcher accesses the embedded payload through linker symbols:

    _binary_dosbox_payload_start
    _binary_dosbox_payload_end

This allows DSDLBox to contain the complete DOSBox executable inside itself.


## Single-File Design

The main goal of DSDLBox is to make the launcher independent from the
original DOSBox executable.

Instead of doing:

    ./dosbox/usr/local/bin/dosbox

DSDLBox contains the DOSBox executable internally.

The resulting executable is:

    ./dsdlbox

The DOSBox payload is therefore not required as a separate executable at
runtime.


## Building

From the project root:

    make

A clean rebuild can be performed with:

    make clean
    make

Or:

    make rebuild


## Makefile Targets

### `make`

Builds DSDLBox and its embedded DOSBox payload.

### `make clean`

Removes generated build files:

    dsdlbox
    src/dosbox_payload.o

### `make rebuild`

Performs a clean build.

Equivalent to:

    make clean
    make

### `make install`

Installs DSDLBox as:

    /usr/local/bin/dsdlbox


## Embedded Payload

The Makefile uses `objcopy` to convert the DOSBox executable into an
AArch64 ELF object.

The payload is generated with:

    -I binary
    -O elf64-littleaarch64
    -B aarch64

The generated symbols are renamed to:

    _binary_dosbox_payload_start
    _binary_dosbox_payload_end

The payload section is also converted to a read-only section.


## DOSBox

DSDLBox currently embeds:

    DOSBox 0.74-3

DOSBox is a DOS emulator capable of running many classic DOS applications
and games.

DSDLBox does not replace DOSBox. It acts as a launcher and packaging layer
around the DOSBox executable.


## SDL

DOSBox 0.74-3 uses SDL 1.2.

This project contains a local SDL 1.2.15 installation:

    sdl1215/

The SDL configuration utility is:

    sdl1215/bin/sdl-config

Its installation prefix is configured to:

    /root/Project-DSDLBox/sdl1215

The project uses this SDL installation when configuring DOSBox.

Example:

    ./configure \
        --build=aarch64-unknown-linux-gnu \
        SDL_CONFIG="$HOME/Project-DSDLBox/sdl1215/bin/sdl-config"


## SDL Runtime

SDL 1.2 requires a usable video backend.

For an X11 session, the environment normally needs a valid display.

For example:

    echo "$DISPLAY"

If X11 is unavailable, DOSBox may terminate with:

    Exit to error: Can't init SDL No available video device

This is a runtime environment problem and does not necessarily indicate
that DSDLBox or the embedded DOSBox payload is broken.


## Building DOSBox

DOSBox was configured for the ARM64 Linux environment using the local
SDL 1.2 installation.

The resulting executable can be checked with:

    file dosbox/usr/local/bin/dosbox

Expected architecture:

    ELF 64-bit LSB pie executable, ARM aarch64


## Verifying the Embedded Payload

After building:

    nm src/dosbox_payload.o | grep dosbox_payload

The expected linker symbols are:

    _binary_dosbox_payload_start
    _binary_dosbox_payload_end


## Running

Start DSDLBox with:

    ./dsdlbox

The launcher displays:

    DSDLBox v0.0.1 Developer Testing: Dosbox Linux Framebuffer

followed by the DOSBox startup output.


## Runtime Concept

The launcher follows this general process:

    Start DSDLBox
          |
          v
    Display DSDLBox banner
          |
          v
    Locate embedded DOSBox payload
          |
          v
    Create a temporary executable
          |
          v
    Launch DOSBox
          |
          v
    DOSBox initializes SDL
          |
          v
    SDL initializes the available video backend
          |
          v
    DOSBox starts


## Current Limitations

### Linux ARM64

The current build targets:

    aarch64-unknown-linux-gnu

The embedded DOSBox executable is therefore architecture-specific.

The current binary cannot simply be copied to an x86_64 Linux system and
expected to run.

### SDL Video

DOSBox requires a working SDL video backend.

If no X11, framebuffer, or other supported video backend is available,
DOSBox may fail during SDL initialization.

### External Runtime Libraries

Embedding DOSBox does not automatically embed its system libraries.

The DOSBox executable remains dynamically linked against libraries provided
by the Linux system.

The payload therefore removes the need for the separate DOSBox executable,
but it does not create a completely static Linux system.


## Development

Source code for the launcher:

    src/dsdlbox.c

Embedded payload object:

    src/dosbox_payload.o

Build configuration:

    Makefile


## Development Status

DSDLBox is currently a developer-testing project.

Current status:

    [x] SDL 1.2.15 built
    [x] SDL installation moved into the project
    [x] DOSBox configured for ARM64
    [x] DOSBox compiled successfully
    [x] DOSBox executable packaged as an ELF payload
    [x] DOSBox payload embedded into DSDLBox
    [x] Single-file launcher produced
    [ ] Fully portable runtime
    [ ] Final framebuffer backend
    [ ] Production release


## Version

Current development version:

    v0.0.1

Status:

    Developer Testing


## License

See:

    LICENSE.md

for the project's licensing information.

DOSBox and SDL retain their respective upstream licensing and copyright
notices.
