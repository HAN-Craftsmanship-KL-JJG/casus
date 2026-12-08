# Builds the document server with Clang, CMake and vcpkg.
# Lints every file with clang-tidy and runs the unit tests.
# Keep this file in step with api/Dockerfile.

# The build stage, with the tools to build a C++ program.
FROM alpine:3.23 AS build

# One line each for: the compilers, the tools vcpkg uses to download, and the tools that
# the libraries need to build.
RUN apk add --no-cache \
        build-base clang clang-extra-tools cmake linux-headers ninja-build \
        ca-certificates curl git tar unzip zip \
        autoconf automake bash bison flex libtool perl pkgconf python3

# VCPKG_FORCE_SYSTEM_BINARIES is needed on Alpine.
ENV VCPKG_ROOT=/opt/vcpkg \
    VCPKG_FORCE_SYSTEM_BINARIES=1 \
    CC=clang \
    CXX=clang++ \
    PATH="/usr/lib/ninja-build/bin:${PATH}"

WORKDIR /src


# vcpkg and the libraries.
# These layers only rebuild when vcpkg.json changes, so a code change skips them.
COPY vcpkg.json ./

# vcpkg itself, at the commit that `builtin-baseline` in vcpkg.json names.
RUN baseline=$(python3 -c 'import json; print(json.load(open("vcpkg.json"))["builtin-baseline"])') \
    && git init -q "${VCPKG_ROOT}" \
    && git -C "${VCPKG_ROOT}" fetch -q --depth 1 https://github.com/microsoft/vcpkg "${baseline}" \
    && git -C "${VCPKG_ROOT}" checkout -q FETCH_HEAD \
    && "${VCPKG_ROOT}/bootstrap-vcpkg.sh" -disableMetrics

# The libraries, such as Drogon.
# This step takes the longest.
RUN "${VCPKG_ROOT}/vcpkg" install --x-install-root=/opt/vcpkg_installed --clean-after-build


# The program itself.
COPY .clang-tidy CMakeLists.txt CMakePresets.json ./
COPY src ./src
COPY tests ./tests

# The preset release also builds the program outside a container.
# It runs clang-tidy on every file, so a finding stops the build, and so does a failing test.
# The cache mount keeps build/ between builds, so ninja only compiles and lints changed files.
RUN --mount=type=cache,id=documentserver-build,target=/src/build \
    cmake --preset release -DVCPKG_INSTALLED_DIR=/opt/vcpkg_installed \
    && cmake --build --preset release \
    && ctest --preset release \
    && cp build/icde-documentserver /usr/local/bin/


# The final image.
# The official pandoc/typst image brings Pandoc and Typst.
FROM pandoc/typst:3.8.3

RUN apk add --no-cache libstdc++

COPY --from=build /usr/local/bin/icde-documentserver /usr/local/bin/icde-documentserver

# Pandoc and Typst write their temporary files below HOME and TMPDIR.
ENV HOME=/tmp \
    TMPDIR=/tmp
WORKDIR /tmp

USER 65534:65534
EXPOSE 8080
ENTRYPOINT ["/usr/local/bin/icde-documentserver"]
