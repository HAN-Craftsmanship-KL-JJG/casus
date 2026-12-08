# Builds the document server with Clang, CMake and vcpkg.
# Lints every file with clang-tidy and runs the unit tests.
FROM alpine:3.23 AS build

RUN apk add --no-cache \
        autoconf automake bash bison build-base ca-certificates clang clang-extra-tools cmake \
        curl flex git libtool linux-headers ninja-build perl pkgconf python3 tar unzip zip

# VCPKG_FORCE_SYSTEM_BINARIES is needed on Alpine.
ENV VCPKG_ROOT=/opt/vcpkg VCPKG_FORCE_SYSTEM_BINARIES=1 CC=clang CXX=clang++ \
    PATH="/usr/lib/ninja-build/bin:${PATH}"

WORKDIR /src

# Own layers: vcpkg and the libraries only rebuild when vcpkg.json changes.
# vcpkg is checked out at the commit that `builtin-baseline` in vcpkg.json names.
COPY vcpkg.json ./
RUN baseline=$(python3 -c 'import json; print(json.load(open("vcpkg.json"))["builtin-baseline"])') \
    && git init -q "${VCPKG_ROOT}" \
    && git -C "${VCPKG_ROOT}" fetch -q --depth 1 https://github.com/microsoft/vcpkg "${baseline}" \
    && git -C "${VCPKG_ROOT}" checkout -q FETCH_HEAD \
    && "${VCPKG_ROOT}/bootstrap-vcpkg.sh" -disableMetrics
RUN "${VCPKG_ROOT}/vcpkg" install --x-install-root=/opt/vcpkg_installed --clean-after-build

# The same preset builds the application outside a container.
COPY .clang-tidy CMakeLists.txt CMakePresets.json ./
COPY src ./src
COPY tests ./tests
# The cache mount keeps build/ between builds, so ninja only compiles and lints changed files.
RUN --mount=type=cache,id=documentserver-build,target=/src/build \
    cmake --preset release -DVCPKG_INSTALLED_DIR=/opt/vcpkg_installed \
    && cmake --build --preset release \
    && ctest --preset release \
    && cp build/icde-documentserver /usr/local/bin/

# Pandoc and Typst come from the official image.
FROM pandoc/typst:3.8.3

RUN apk add --no-cache libstdc++
COPY --from=build /usr/local/bin/icde-documentserver /usr/local/bin/icde-documentserver
# Pandoc and Typst write their temporary files below HOME and TMPDIR.
ENV HOME=/tmp TMPDIR=/tmp
WORKDIR /tmp
USER 65534:65534
EXPOSE 8080
ENTRYPOINT ["/usr/local/bin/icde-documentserver"]
