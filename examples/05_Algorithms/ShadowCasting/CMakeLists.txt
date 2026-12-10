cmake_minimum_required(VERSION 3.29)

project(SDL3_ShadowCasting VERSION 1.0)

add_library(SDL3_ShadowCasting_compiler_flags INTERFACE)
target_compile_features(SDL3_ShadowCasting_compiler_flags INTERFACE cxx_std_20)

set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}")

set(SetSubsystem "")
#set(SetSubsystem "/SUBSYSTEM:CONSOLE")
#set(SetSubsystem "/SUBSYSTEM:WINDOWS")

if (${CMAKE_BUILD_TYPE} STREQUAL "Debug")
	set(OutDir "cmake-build-debug")
	set(TilcLibName "TilcSharedd")
	set(TilcLibFileName "lib${TilcLibName}.so")
    set(TilcBinDir "x64-Debug")
else()
	set(OutDir "cmake-build-release")
	set(TilcLibName "TilcShared")
	set(TilcLibFileName "lib${TilcLibName}.so")
    set(TilcBinDir "x64-Release")
endif()
file(COPY "${CMAKE_CURRENT_BINARY_DIR}/../../../../libraries/${OutDir}/${TilcLibFileName}" DESTINATION ${CMAKE_CURRENT_BINARY_DIR})


function(ConfigureAfterBuild TARGET_NAME)
	add_custom_command(TARGET ${TARGET_NAME}
		PRE_BUILD
		COMMAND ${CMAKE_COMMAND} -E copy "${CMAKE_CURRENT_BINARY_DIR}/../../../../libraries/${OutDir}/${TilcLibFileName}" "${PROJECT_SOURCE_DIR}/${OutDir}/${TilcLibFileName}"
	)
endfunction()

add_executable(${PROJECT_NAME} src/ShadowCasting.cpp)
set_target_properties(${PROJECT_NAME} PROPERTIES LINKER_LANGUAGE CXX)
target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_BINARY_DIR}
	"$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/../../../libraries>"
	"$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/../../../libraries/.cache/SDL3/include>"
	"$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/../../../libraries/.cache/SDL3_image/include>"
	"$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/../../../libraries/.cache/SDL3_ttf/include>"
	"$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/../../../libraries/.cache/SDL3_mixer/include>"
	"$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/../../../libraries/Glad/include>"
	"$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/src>"
)
target_link_options(${PROJECT_NAME} PRIVATE "${SetSubsystem}")
target_link_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_BINARY_DIR}
	"$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/../../../libraries/${OutDir}/external_sdl3-build>"
	"$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/../../../libraries/${OutDir}/external_sdl3_image-build>"
	"$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/../../../libraries/${OutDir}/external_sdl3_ttf-build>"
	"$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/../../../libraries/${OutDir}/external_sdl3_mixer-build>"
	"$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/../../../libraries/${OutDir}>"
)
target_link_libraries(${PROJECT_NAME} PUBLIC SDL3_ShadowCasting_compiler_flags SDL3 SDL3_image SDL3_ttf SDL3_mixer ${TilcLibName})
set_property(TARGET ${PROJECT_NAME} PROPERTY VS_DEBUGGER_WORKING_DIRECTORY ${PROJECT_SOURCE_DIR})
add_custom_command(TARGET ${PROJECT_NAME}
	PRE_BUILD
	COMMAND ${CMAKE_COMMAND} -E copy "${CMAKE_CURRENT_BINARY_DIR}/../../../../libraries/${OutDir}/${TilcLibFileName}" "${PROJECT_SOURCE_DIR}/${OutDir}/${TilcLibFileName}"
)
ConfigureAfterBuild(${PROJECT_NAME})
