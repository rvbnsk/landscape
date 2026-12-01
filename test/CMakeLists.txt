set(NAME tests)

include(FetchContent)

FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG        v1.17.0
)

# Use the same CRT as the tests on MSVC
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

add_executable(${NAME})

target_sources(${NAME} PRIVATE src/test.cpp)

target_link_libraries(${NAME} PRIVATE
        GTest::gtest_main
        Landscape::Landscape
)

include(GoogleTest)
gtest_discover_tests(${NAME})
