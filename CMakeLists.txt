cmake_minimum_required(VERSION 4.0)

#cmake -G "Visual Studio 17 2022" -A x64 ..
#cmake --build . --config Release --verbose -j 18

project(data_structures)

if (MSVC)
#	set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
#	set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} /SUBSYSTEM:WINDOWS")
#	set(CMAKE_WIN32_EXECUTABLE ON)
endif (MSVC)

include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/external/mirror_utf8cpp/source
)

set(LIB_SOURCES
		src/circle_array.h
		src/stats.h
		src/detection.h
		src/detector.cpp
		src/profile.cpp
		src/detection.cpp
        src/extractor.cpp
		src/test.cpp
)

add_library(lang_det ${LIB_SOURCES})

if (MSVC)
	target_link_options(lang_det PRIVATE /nodefaultlib:MSVCPRT)
	target_compile_options(lang_det PRIVATE /utf-8 /std:c++17)
else()
	target_compile_features(lang_det PRIVATE cxx_std_17)
endif()

add_executable(test "src/test.cpp")

target_link_libraries(test PRIVATE lang_det)