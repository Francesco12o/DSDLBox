# DSDLBox

## DOSBox + SDL 1.2 Developer Project for Linux ARM64

DSDLBox is a hobby project built around an old-school DOSBox 0.74-3
installation, SDL 1.2.15, and a custom Linux ARM64 launcher.

The main idea is simple:

> Take DOSBox, package its executable inside another executable, and
> launch it through a small custom launcher.

The result is a project called:

    DSDLBox

Current version:

    v0.0.1

Current status:

    Developer Testing / Hobby Project

Target architecture:

    AArch64 / ARM64 Linux


---

# ⚠️ Important: This Is a Hobby Project

DSDLBox is a **hobby project**.

It is not intended to be a production-grade DOS emulator, a commercial
application, or a guaranteed portable binary.

You should expect bugs.

You may encounter:

- SDL initialization problems
- X11 problems
- framebuffer problems
- missing libraries
- architecture-specific behavior
- strange DOSBox behavior
- crashes
- incomplete functionality
- build failures on different systems
- compiler compatibility issues
- unexpected behavior when running without a graphical session
- problems caused by modern Linux environments
- problems caused by old SDL 1.2 code
- problems caused by the original DOSBox 0.74-3 codebase

If something breaks:

**Congratulations, you found a bug.**

This project is primarily an experiment and development playground.


---

# What Is DSDLBox?

DSDLBox is a small launcher designed to package DOSBox into a single
Linux executable.

Instead of requiring the user to launch DOSBox directly from its original
installation directory, DSDLBox embeds the DOSBox executable into itself.

The project currently uses:

    DOSBox 0.74-3
    SDL 1.2.15
    GCC
    GNU binutils
    Linux ARM64
    AArch64 ELF

The resulting executable is:

    dsdlbox

The project therefore has two major components:

1. The DSDLBox launcher
2. An embedded DOSBox executable


---

# The Idea

The original DOSBox executable exists at:

    dosbox/usr/local/bin/dosbox

The project converts that executable into an ELF object:

    src/dosbox_payload.o

That object is linked into:

    dsdlbox

The launcher then accesses the embedded executable through linker symbols.

Conceptually:

    DOSBox executable
          |
          v
       objcopy
          |
          v
    dosbox_payload.o
          |
          v
        gcc
          |
          v
       dsdlbox


---

# Why?

Because it is fun.

Seriously.

There are already many ways to launch DOSBox.

This project exists because building a tiny launcher that contains another
executable is an interesting systems programming experiment.

It combines several concepts:

- ELF binaries
- linker-generated symbols
- `objcopy`
- C programming
- process execution
- temporary files
- SDL 1.2
- X11
- DOSBox
- ARM64
- GNU build systems
- Autotools
- Linux executable formats
- dynamic linking

It is less about reinventing DOSBox and more about experimenting with
how software can be packaged and launched.


---

# Current Architecture

DSDLBox currently targets:

    aarch64-unknown-linux-gnu

The DOSBox executable is:

    ELF 64-bit LSB pie executable
    ARM AArch64
    dynamically linked


The general runtime architecture looks like this:

    +--------------------------+
    |        dsdlbox            |
    |                          |
    |  DSDLBox launcher        |
    |          |               |
    |          |               |
    |          v               |
    |  Embedded DOSBox         |
    +----------|---------------+
               |
               v
          DOSBox 0.74-3
               |
               v
           SDL 1.2.15
               |
               v
       Available video backend
               |
               v
             X11
       or another backend


---

# Project Structure

The current project layout is approximately:

    Project-DSDLBox/
    │
    ├── DOCS.md
    ├── LICENSE.md
    ├── Makefile
    ├── README.md
    ├── SECURITY.md
    │
    ├── dsdlbox
    │
    ├── dosbox/
    │   └── usr/
    │       └── local/
    │           └── bin/
    │               └── dosbox
    │
    ├── sdl1215/
    │   ├── bin/
    │   ├── include/
    │   └── lib/
    │
    └── src/
        ├── dsdlbox.c
        └── dosbox_payload.o


---

# Components

## DSDLBox

The DSDLBox launcher is the main program.

Source:

    src/dsdlbox.c

Executable:

    dsdlbox

Its job is to:

1. Start.
2. Display the DSDLBox developer banner.
3. Access the embedded DOSBox payload.
4. Prepare the payload for execution.
5. Launch DOSBox.
6. Wait for DOSBox to finish.
7. Return the resulting status.


---

# DOSBox

The project currently uses:

    DOSBox 0.74-3

DOSBox is a DOS emulator originally designed to run classic DOS software
on modern operating systems.

DSDLBox does not replace DOSBox.

Instead, DSDLBox acts as a launcher and packaging experiment around it.


---

# SDL 1.2

DOSBox 0.74-3 uses SDL 1.2.

This project uses:

    SDL 1.2.15

The local SDL installation is stored inside the project:

    sdl1215/


The SDL configuration utility is:

    sdl1215/bin/sdl-config


Its configuration can be checked with:

    ./sdl1215/bin/sdl-config --version

Expected output:

    1.2.15


---

# Building SDL

SDL 1.2.15 was built separately and installed into the project tree.

The important part is that the generated `sdl-config` originally pointed to
the installation prefix used during installation.

Because the project moved the installation into:

    sdl1215/

the `sdl-config` prefix was adjusted accordingly.

The resulting configuration reports paths such as:

    /root/Project-DSDLBox/sdl1215/include/SDL

and:

    /root/Project-DSDLBox/sdl1215/lib


---

# Building DOSBox

DOSBox was configured using the local SDL installation.

Example:

    ./configure \
        --build=aarch64-unknown-linux-gnu \
        SDL_CONFIG="$HOME/Project-DSDLBox/sdl1215/bin/sdl-config"


The configure process successfully detected:

    SDL >= 1.2.0
    SDL 1.2.x
    ALSA
    X11
    OpenGL
    libpng


SDL_net and SDL_sound were not available in the tested environment, so
their corresponding optional functionality was disabled.

This is not necessarily a problem for basic DOSBox operation.


---

# Compiling DOSBox

DOSBox was compiled with:

    make -j489

The large parallel build count is intentional for the development machine.

The resulting executable was:

    src/dosbox

and was subsequently installed into:

    dosbox/usr/local/bin/dosbox


The resulting binary was verified as:

    ELF 64-bit LSB pie executable
    ARM aarch64
    dynamically linked


---

# Embedding DOSBox

The project uses GNU `objcopy`.

The DOSBox executable:

    dosbox/usr/local/bin/dosbox

is converted into:

    src/dosbox_payload.o


The conversion uses:

    -I binary
    -O elf64-littleaarch64
    -B aarch64


The payload section is also converted into a read-only section.

The generated linker symbols are renamed to:

    _binary_dosbox_payload_start
    _binary_dosbox_payload_end


These symbols are referenced by the DSDLBox C launcher.


---

# Why `dosbox_payload.o` Exists

`dosbox_payload.o` is not a normal C object file.

It is an ELF object generated from the DOSBox executable.

It effectively turns the DOSBox executable into data that the linker can
place inside DSDLBox.

Conceptually:

    DOSBox ELF
       |
       | objcopy
       v
    ELF object
       |
       | gcc / ld
       v
    DSDLBox ELF


This means the final DSDLBox executable contains the DOSBox payload.


---

# Building DSDLBox

From the project root:

    make


A normal build performs two important steps.

First:

    dosbox/usr/local/bin/dosbox
        |
        v
    src/dosbox_payload.o


Then:

    src/dsdlbox.c
    src/dosbox_payload.o
        |
        v
    dsdlbox


---

# Clean Build

To remove generated files:

    make clean


To rebuild everything:

    make rebuild


which is equivalent to:

    make clean
    make


---

# Installing

The Makefile also provides:

    make install


This installs:

    dsdlbox

into:

    /usr/local/bin/dsdlbox


After installation, it can be launched with:

    dsdlbox


Depending on the system configuration, installing to `/usr/local/bin`
may require root privileges.


---

# Running

From the project directory:

    ./dsdlbox


The launcher currently displays:

    DSDLBox v0.0.1 Developer Testing: Dosbox Linux Framebuffer

followed by DOSBox startup output.

A successful startup should eventually reach the DOSBox environment.


---

# SDL Video

One of the most important things to understand about DSDLBox is that
embedding DOSBox does not magically provide a graphical environment.

DOSBox still depends on SDL.

SDL then needs a usable video backend.

For example, when using X11, the environment needs a working X server and
a valid display.

Check:

    echo "$DISPLAY"


A typical graphical environment might report something such as:

    :0


If no usable video device is available, DOSBox can fail with:

    Exit to error: Can't init SDL No available video device


This does not automatically mean that the DSDLBox payload is broken.


---

# X11 Testing

If DSDLBox is being tested from an X11 session, check:

    echo "$DISPLAY"

and:

    echo "$XAUTHORITY"


If the graphical environment is not active, SDL 1.2 may not be able to
initialize its X11 video driver.


---

# TTY Testing

Running DSDLBox directly from a TTY is different from running it inside
an X11 session.

SDL 1.2 needs a suitable video backend.

Depending on how SDL and DOSBox were built, a pure TTY environment may not
provide a usable video device.

Therefore:

    TTY != X11

and:

    no X11 != broken DSDLBox


The project may eventually experiment with framebuffer support.


---

# Framebuffer

The current developer banner contains:

    Dosbox Linux Framebuffer

because framebuffer support is one of the areas being explored.

This should not be interpreted as a guarantee that the current build
already provides a complete framebuffer-only DOSBox environment.

The actual video backend depends on the SDL configuration and the runtime
Linux environment.


---

# Dynamic Dependencies

DSDLBox is a single executable in terms of its DOSBox payload.

However, it is **not currently a completely statically self-contained
Linux system**.

The embedded DOSBox executable is dynamically linked.

For example, the host system still provides libraries such as:

    libc
    libm
    dynamic loader

and potentially:

    SDL
    X11
    OpenGL
    ALSA
    other runtime libraries


Therefore:

> Single-file DOSBox packaging does not mean zero system dependencies.


This distinction is important.


---

# Architecture

The current build is ARM64.

The executable can be inspected using:

    file dsdlbox


The embedded DOSBox executable can be inspected with:

    file dosbox/usr/local/bin/dosbox


The current target is:

    AArch64 Linux


An ARM64 DSDLBox binary should not be expected to run natively on an
x86_64 machine.

Likewise, an x86_64 DSDLBox build would not automatically run on ARM64.


---

# Why ARM64?

This project is being developed and tested on an ARM64 Linux environment.

ARM64 is therefore the primary architecture for the current development
version.

Other architectures may be supported in the future, but there is no
promise that they will work without modifications.


---

# Debugging

If DSDLBox fails, start by checking the executable:

    file dsdlbox


Check its dependencies:

    ldd dsdlbox


The embedded DOSBox payload can also be checked:

    ldd dosbox/usr/local/bin/dosbox


Check the SDL installation:

    ./sdl1215/bin/sdl-config --version


Check SDL compiler flags:

    ./sdl1215/bin/sdl-config --cflags


Check SDL linker flags:

    ./sdl1215/bin/sdl-config --libs


Check the embedded payload symbols:

    nm src/dosbox_payload.o | grep dosbox_payload


Expected symbols:

    _binary_dosbox_payload_start
    _binary_dosbox_payload_end


---

# Common Problem: SDL Cannot Initialize

Example:

    Exit to error: Can't init SDL No available video device


Possible causes include:

- no X11 session
- invalid DISPLAY
- no available framebuffer
- missing SDL video driver
- missing X11 libraries
- incorrect environment variables
- running inside a restricted environment
- running from a TTY without an appropriate video backend


This is especially relevant when testing DSDLBox from different Linux
environments.


---

# Common Problem: SDL Was Moved

Because SDL was moved into:

    sdl1215/

the `sdl-config` file needs to reference the new installation prefix.

The expected prefix is:

    /root/Project-DSDLBox/sdl1215


Check it with:

    grep -E '^(prefix|exec_prefix|libdir|includedir)' \
        sdl1215/bin/sdl-config


The project should not silently assume that another SDL installation is
being used.


---

# Development Philosophy

DSDLBox is intentionally experimental.

The project is interested in questions such as:

- Can an old DOS emulator be packaged into a modern ARM64 launcher?
- Can an executable be embedded into another executable?
- Can the launcher remain tiny?
- Can SDL 1.2 still be used on modern Linux systems?
- How does old DOSBox behave on ARM64?
- What happens when SDL video backends change?
- How portable can the resulting binary become?
- Can framebuffer support be improved?
- Can the entire project eventually become easier to build?


The project is therefore as much a learning experiment as it is a usable
program.


---

# Expected Bugs

Again:

**Expect bugs.**

This project has not been presented as production-ready software.

Potential issues include:

    crashes
    graphical glitches
    SDL failures
    input problems
    sound problems
    DOSBox compatibility issues
    ARM64 compatibility issues
    build-system problems
    missing dependencies
    linker problems
    temporary-file problems
    X11 problems
    framebuffer problems
    weird behavior

Some of these problems may come from DSDLBox.

Some may come from DOSBox.

Some may come from SDL 1.2.

Some may come from the host Linux environment.

Some may come from the interaction between all of them.

Debugging this kind of project is part of the experiment.


---

# Security

DSDLBox executes an embedded executable.

Do not treat arbitrary DSDLBox binaries as trusted software.

Only execute binaries that you trust.

The project is currently a developer and hobby project and should be
treated accordingly.

See:

    SECURITY.md

for additional security information.


---

# Licensing

See:

    LICENSE.md


for the project's licensing information.

DOSBox and SDL have their own upstream licensing and copyright notices.

DSDLBox does not claim ownership of third-party software included in or
used by the project.


---

# Current Features

Current functionality includes:

- Linux ARM64 support
- DOSBox 0.74-3
- SDL 1.2.15
- custom DSDLBox launcher
- embedded DOSBox executable
- ELF payload generation
- automatic payload generation through Makefile
- automatic DSDLBox compilation
- developer startup banner
- DOSBox process launching
- project-local SDL installation
- GNU Autotools-based DOSBox build
- Makefile-based DSDLBox build


---

# Planned Ideas

Possible future work includes:

- better framebuffer support
- better SDL backend handling
- improved error messages
- cleaner temporary payload handling
- runtime dependency diagnostics
- improved launcher configuration
- better portability
- automated architecture detection
- improved build scripts
- release packaging
- more testing on ARM64 Linux
- testing on additional Linux distributions
- improved documentation
- optional debugging mode
- cleaner DOSBox output handling


None of these features are guaranteed.


---

# Version History

## v0.0.1

Developer Testing release.

Initial project goals:

- build SDL 1.2.15
- build DOSBox 0.74-3
- target ARM64 Linux
- create DSDLBox launcher
- embed DOSBox into DSDLBox
- provide a Makefile
- document the experimental architecture


---

# Project Status

Current status:

    DEVELOPMENT

Current release:

    v0.0.1

Stability:

    EXPERIMENTAL

Recommended usage:

    Hobby
    Development
    Testing
    Learning
    Experimentation


Not recommended as:

    Production software
    Mission-critical software
    Guaranteed portable software


---

# Final Note

DSDLBox is intentionally a little weird.

It takes an old DOS emulator, an old SDL version, a modern ARM64 Linux
environment, a custom C launcher, ELF binary embedding, and a Makefile,
then puts them together into one experimental project.

Sometimes it works.

Sometimes SDL decides it does not know what a video device is.

Sometimes the compiler complains about code that is older than the
compiler.

Sometimes an executable becomes an object file.

Sometimes an object file becomes part of another executable.

And sometimes the whole thing actually launches DOSBox.

That's the fun.

If you are using DSDLBox, expect rough edges, experiment freely, and
remember that this is a hobby project.

**Bugs are expected.**

**Breaking things is part of development.**

**And if something completely ridiculous happens, check the logs first.**

---

# DSDLBox

    DOSBox
      +
    SDL 1.2
      +
    ARM64 Linux
      +
    ELF payload embedding
      +
    custom launcher
      =
    DSDLBox

Version:

    v0.0.1

Status:

    Developer Testing

License:

    See LICENSE.md
