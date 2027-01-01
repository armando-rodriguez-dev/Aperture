cmake_minimum_required(VERSION 3.28)
project(Aperture)

add_executable(aperture
        src/main.cpp
        src/commands/InitCommand.cpp
        src/commands/AddCommand.cpp
        src/core/Crypto.cpp
        src/core/FsUtils.cpp
)

target_include_directories(aperture PRIVATE
    src
    src/commands
    src/core
)

#Link Botan
find_package(PkgConfig REQUIRED)
pkg_check_modules(Botan REQUIRED IMPORTED_TARGET botan-2)
target_link_libraries(aperture PRIVATE PkgConfig::Botan)

target_compile_features(aperture PRIVATE cxx_std_20)

install(TARGETS aperture DESTINATION bin)

