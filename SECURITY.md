# Security Policy

## DSDLBox

DSDLBox is an experimental hobby project that embeds and executes a
DOSBox binary from inside a custom Linux executable.

Current version:

    v0.0.1

Current status:

    Developer Testing

Current target:

    Linux AArch64 / ARM64


---

# Important Security Notice

DSDLBox is **not production-grade software**.

It is a hobby and developer-testing project.

Security issues, unexpected behavior, crashes, unsafe assumptions, and
other bugs may exist.

Users should not rely on DSDLBox for security-critical, production, or
mission-critical workloads.


---

# Executable Payload

DSDLBox embeds a DOSBox executable into the final launcher.

The embedded payload is not automatically trusted simply because it is
inside the DSDLBox executable.

A DSDLBox binary should be treated as executable software.

Only run DSDLBox binaries obtained from sources you trust.


---

# Third-Party Software

DSDLBox uses third-party software, including:

- DOSBox
- SDL 1.2
- Linux system libraries
- GNU toolchain components

Security issues in third-party components may affect DSDLBox.

In particular, DOSBox and SDL 1.2 are older software projects and may
contain vulnerabilities or compatibility problems that are not present
in newer software.


---

# Dynamic Libraries

Embedding DOSBox does not embed every library required by DOSBox.

The executable may dynamically load libraries supplied by the host Linux
system.

Examples can include:

    libc
    libm
    SDL
    X11
    OpenGL
    ALSA

The security of the resulting application therefore depends partly on
the host operating system and its installed libraries.


---

# Untrusted DOS Software

DOSBox is designed to execute DOS programs.

Users should be careful when running unknown or untrusted DOS software.

A DOS program running inside an emulator should not automatically be
considered harmless.

Do not assume that emulation provides perfect isolation.


---

# Temporary Files

DSDLBox may use temporary filesystem locations when preparing its
embedded DOSBox payload for execution.

Temporary-file handling is therefore considered part of the security
surface of the launcher.

Future versions may improve this area with stronger temporary-file
handling and additional validation.


---

# File Permissions

Users should avoid making DSDLBox writable or executable by untrusted
users unless that behavior is specifically intended.

For example:

    chmod 755 dsdlbox

is generally preferable to making the executable world-writable.


---

# Source Code

The main launcher source is:

    src/dsdlbox.c

The embedded DOSBox payload is generated during the build process.

The Makefile is responsible for converting the DOSBox executable into an
ELF payload object and linking it into DSDLBox.


---

# Build Security

When building DSDLBox, make sure that the DOSBox executable being embedded
is the intended executable.

The build process effectively performs:

    DOSBox executable
            |
            v
      ELF payload
            |
            v
        DSDLBox


If a malicious or modified DOSBox executable is supplied to the build,
the resulting DSDLBox executable will contain that payload.


---

# Supply Chain Considerations

Because DSDLBox incorporates third-party software, users building the
project should consider the source of:

- DOSBox
- SDL
- compiler toolchains
- system libraries
- build dependencies

For security-sensitive environments, verify source archives, checksums,
signatures, or repository history where appropriate.


---

# Reporting a Security Issue

If you discover a potential security issue in DSDLBox, please report it
privately to the project maintainer rather than immediately publishing
details that could allow exploitation.

When reporting an issue, provide as much useful information as possible.

Useful information includes:

- DSDLBox version
- Linux distribution
- CPU architecture
- compiler version
- SDL version
- DOSBox version
- reproduction steps
- relevant command output
- crash information
- logs
- whether the issue occurs with a clean build


Please do not include passwords, private keys, access tokens, or other
sensitive information in a report.


---

# Security Report Example

A useful report might look like:

    Version: v0.0.1
    Architecture: AArch64
    OS: Linux
    SDL: 1.2.15
    DOSBox: 0.74-3

    Steps:
    1. Build DSDLBox.
    2. Run ./dsdlbox.
    3. Perform <specific action>.
    4. Observe <specific behavior>.

    Result:
    <description>


---

# Known Security Limitations

The current development version has several known limitations.

These include:

- experimental launcher code
- older third-party software
- dynamically linked runtime dependencies
- temporary payload execution
- limited input validation
- limited sandboxing
- no formal security audit
- no security certification
- no guarantee of isolation
- architecture-specific testing


These limitations are expected for a hobby project.


---

# Sandboxing

DSDLBox does not currently provide a complete security sandbox around
DOSBox.

Running DOSBox through DSDLBox should therefore not be treated as
equivalent to running DOSBox inside a virtual machine or security
sandbox.


For stronger isolation, use an appropriate operating-system sandbox,
container, virtual machine, or other security boundary.


---

# Security Updates

Because DSDLBox is a hobby project, security updates may not follow a
fixed release schedule.

Users should check the project repository for updates and review changes
to:

    DOSBox
    SDL
    DSDLBox
    build dependencies


---

# Responsible Disclosure

Security researchers are encouraged to report vulnerabilities responsibly.

Please avoid:

- intentionally damaging other systems
- accessing data that does not belong to you
- deploying proof-of-concept code against systems without permission
- publishing sensitive information
- including credentials in reports


A good security report should demonstrate the issue with the minimum
amount of information necessary to reproduce it.


---

# No Security Guarantee

DSDLBox is provided as an experimental hobby project.

There is no guarantee that:

- the software is secure
- the software is vulnerability-free
- the embedded DOSBox payload is safe
- the software provides isolation
- the software is suitable for production
- the software is suitable for handling sensitive data


Use it at your own risk.


---

# Development Philosophy

Security is important, but DSDLBox is primarily an experimental project.

The project aims to improve over time through:

- testing
- code review
- bug reports
- better error handling
- safer temporary-file handling
- dependency updates where practical
- improved documentation
- community feedback


Security improvements are welcome contributions.


---

# Status

Current security status:

    Experimental

Current release:

    v0.0.1

Security audit:

    None

Production security guarantee:

    None


---

# Final Note

DSDLBox is a hobby project.

Expect bugs.

Some bugs may have security implications.

Do not run software from untrusted sources simply because it is packaged
inside DSDLBox.

Verify what you build, verify what you run, and keep the host system and
its dependencies updated where possible.


**Stay curious. Build carefully. Test everything.**
