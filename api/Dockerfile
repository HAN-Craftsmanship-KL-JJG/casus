# Builds the application server with Clang, CMake and vcpkg.
# The stage build compiles the program and runs the unit tests.
# The stage lint runs clang-tidy, see .github/workflows/image.yml.
# The stage tests runs all tests and measures the coverage, see .github/workflows/ci.yml.
# Keep this file in step with documentserver/Dockerfile.

# The tools and the libraries, shared by the stages build and lint.
FROM alpine:3.25 AS deps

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
# api/ and documentserver/ have the same vcpkg.json, so they share these layers in the CI cache.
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


# The program itself, built without clang-tidy, because clang-tidy makes a build about 10
# times slower. The stage lint runs it instead.
FROM deps AS build

COPY .clang-tidy CMakeLists.txt CMakePresets.json ./
COPY src ./src
COPY tests ./tests

# A failing test stops the build.
# The cache mount keeps build/ between builds on a laptop, so ninja only compiles changed files.
RUN --mount=type=cache,id=api-build,target=/src/build \
    cmake --preset release -DVCPKG_INSTALLED_DIR=/opt/vcpkg_installed -DCMAKE_CXX_CLANG_TIDY= \
    && cmake --build --preset release \
    && ctest --preset release \
    && cp build/icde-api /usr/local/bin/


# The program and its tests again, compiled to record which lines run.
# compiler-rt is the library of Clang that records them.
FROM deps AS coverage

RUN apk add --no-cache compiler-rt

COPY CMakeLists.txt CMakePresets.json ./
COPY src ./src
COPY tests ./tests

RUN cmake --preset coverage -DVCPKG_INSTALLED_DIR=/opt/vcpkg_installed \
    && cmake --build --preset coverage \
    && cd build-coverage \
    && cp icde-api icde_tests icde_integration_tests /usr/local/bin/


# Runs all tests, and writes a report with the coverage to /report.
# The integration tests need a database, so this cannot happen during the build.
# The job tests in .github/workflows/ci.yml runs this stage as a container.
FROM alpine:3.25 AS tests

RUN apk add --no-cache libstdc++ llvm

COPY --from=coverage /usr/local/bin/ /usr/local/bin/
# At the same path as in the stage coverage, so the report can show the source.
COPY src /src/src

# The tests start a fake documentserver at the second address.
# Each program writes a file of its own with the lines that ran.
ENV API_URL=http://127.0.0.1:8080 \
    DOCUMENTSERVER_URL=http://127.0.0.1:8081 \
    LLVM_PROFILE_FILE=/tmp/profiles/%p.profraw

COPY --chmod=755 <<'EOF' /usr/local/bin/run-tests
#!/bin/sh
set -eo pipefail
icde_tests | tee /report/unit-tests.txt
icde-api &
api=$!
# Waits until the port of the API answers.
timeout 30 sh -c 'until nc -z 127.0.0.1 8080; do sleep 1; done'
icde_integration_tests | tee /report/integration-tests.txt
# The API writes its file when it stops.
kill $api
wait $api
cd /usr/local/bin
llvm-profdata merge /tmp/profiles -o /tmp/all.profdata
# Compares the recorded lines with those in src/, so without the tests and the libraries.
set -- icde_tests -object icde_integration_tests -object icde-api -instr-profile=/tmp/all.profdata
llvm-cov report "$@" -show-region-summary=false -show-branch-summary=false /src/src \
    > /report/coverage.txt
llvm-cov show "$@" -format=html -output-dir=/report/html /src/src
EOF

USER 65534:65534
CMD ["run-tests"]


# clang-tidy on the files in LINT_FILES, or on every file when it is "all".
# A finding stops the build, because .clang-tidy turns every warning into an error.
FROM deps AS lint

COPY .clang-tidy CMakeLists.txt CMakePresets.json ./
COPY src ./src
COPY tests ./tests

ARG LINT_FILES=all
RUN cmake --preset release -DVCPKG_INSTALLED_DIR=/opt/vcpkg_installed \
        -DCMAKE_EXPORT_COMPILE_COMMANDS=ON \
    && if [ "${LINT_FILES}" = all ]; then files=$(find src tests -name '*.cpp'); \
       else files="${LINT_FILES}"; fi \
    && printf '%s\n' ${files} | xargs -n 1 -P "$(nproc)" clang-tidy -p build --quiet


# The final image, with only the program and the C++ library.
FROM alpine:3.25

RUN apk add --no-cache libstdc++

COPY --from=build /usr/local/bin/icde-api /usr/local/bin/icde-api

USER 65534:65534
EXPOSE 8080
ENTRYPOINT ["/usr/local/bin/icde-api"]
