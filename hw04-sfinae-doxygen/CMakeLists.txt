cmake_minimum_required(VERSION 3.20)

set(PATCH_VERSION "1" CACHE INTERNAL "Patch version")
set(PROJECT_VERSION 0.0.${PATCH_VERSION})

project(sfinae_doxygen VERSION ${PROJECT_VERSION})

option(WITH_TESTS "Build unit tests" ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if (MSVC)
    add_compile_options(/W4)
else ()
    add_compile_options(-Wall -Wextra -pedantic -Werror)
endif()

add_executable(sfinae_doxygen main.cpp)

if(WITH_TESTS)
    find_package(GTest REQUIRED)
    include(GoogleTest)
    enable_testing()

    add_executable(test_sfinae_doxygen test_sfinae_doxygen.cpp)
    target_link_libraries(test_sfinae_doxygen PRIVATE
        GTest::gtest_main
    )
    gtest_discover_tests(test_sfinae_doxygen)
endif()

install(TARGETS sfinae_doxygen RUNTIME DESTINATION bin)

set(CPACK_GENERATOR DEB)
set(CPACK_PACKAGE_VERSION_MAJOR "${PROJECT_VERSION_MAJOR}")
set(CPACK_PACKAGE_VERSION_MINOR "${PROJECT_VERSION_MINOR}")
set(CPACK_PACKAGE_VERSION_PATCH "${PROJECT_VERSION_PATCH}")
set(CPACK_PACKAGE_CONTACT example@example.com)
include(CPack)
