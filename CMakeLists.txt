cmake_minimum_required(VERSION 3.20)
set(PROJECT_NAME LPAd)
project(LPAd)

include(FindPkgConfig)
set(CMAKE_BUILD_TYPE Debug)
set(CMAKE_CXX_STANDARD 20)

option(LPAD_ENABLE_GBINDER "Build the gbinder modem driver" OFF)
option(LPAD_ENABLE_MBIM "Build the MBIM modem driver" OFF)
option(LPAD_USE_SYSTEM_LIBEUICC "Use system libeuicc" OFF)

if (NOT LPAD_ENABLE_GBINDER AND NOT LPAD_ENABLE_MBIM)
	message(FATAL_ERROR "At least one modem driver must be enabled")
endif ()

if (LPAD_USE_SYSTEM_LIBEUICC)
    pkg_check_modules(EUICC REQUIRED IMPORTED_TARGET libeuicc)
    set(EUICC_TARGET PkgConfig::EUICC)
    set(EUICC_INCS ${EUICC_INCLUDE_DIRS})
else()
    set(LPAC_DYNAMIC_LIBEUICC ON)
    set(LPAC_BUILD_LIBRARY ON)
    add_subdirectory(lpac)
    set(EUICC_TARGET euicc)
    set(EUICC_INCS ${CMAKE_CURRENT_SOURCE_DIR}/lpac)
endif()

find_package(sdbus-c++ REQUIRED)
pkg_check_modules(CURL REQUIRED libcurl)

if (LPAD_ENABLE_GBINDER)
    pkg_check_modules(GBINDER REQUIRED libgbinder)
	pkg_check_modules(GLIB REQUIRED glib-2.0)
endif ()

if (LPAD_ENABLE_MBIM)
	pkg_check_modules(MBIM REQUIRED mbim-glib)
endif ()

add_subdirectory(drivers)

add_executable(${PROJECT_NAME} main.cpp lpa.cpp curl.cpp threadpool.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE SDBusCpp::sdbus-c++ ${EUICC_TARGET} lpad-drivers ${CURL_LIBRARIES})
target_include_directories(${PROJECT_NAME} PRIVATE ${EUICC_INCS} ${CMAKE_CURRENT_SOURCE_DIR}/include ${CURL_INCLUDE_DIRS})

include(CTest)
if (BUILD_TESTING)
    add_executable(lpad-hex-test tests/hex_test.cpp)
    target_include_directories(lpad-hex-test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
    add_test(NAME hex-to-bytes COMMAND lpad-hex-test)
endif ()
