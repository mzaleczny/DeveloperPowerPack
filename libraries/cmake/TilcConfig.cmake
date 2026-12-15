# Locate the tilc library

set(LibName "Tilc")

set( _TILC_HEADER_SEARCH_DIRS
"/usr/include"
"/usr/local/include"
"${CMAKE_CURRENT_LIST_DIR}/.."
)

# Check environment for root search directory
set( _TILC_ENV_ROOT $ENV{TILC_ROOT} )
if( NOT TILC_ROOT AND _TILC_ENV_ROOT )
	set(TILC_ROOT ${_TILC_ENV_ROOT} )
endif()

# Put user specified location at beginning of search
if( TILC_ROOT )
	list( INSERT _TILC_HEADER_SEARCH_DIRS 0 "${TILC_ROOT}/include" )
endif()

# Search for the header
find_path(TILC_INCLUDE_DIR NAMES "${LibName}/Tilc.h" PATHS ${_TILC_HEADER_SEARCH_DIRS} )

include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(Tilc DEFAULT_MSG TILC_INCLUDE_DIR)

if (CMAKE_BUILD_TYPE STREQUAL "Release")
    #message("RELEASE")
    set(CommonBinDir "Release")
    set(BinDir "x64-Release")
    if (NOT DEFINED LibSuffix)
        set(LibSuffix "")
    endif()
else()
    #message("DEBUG")
    set(CommonBinDir "Debug")
    set(BinDir "x64-Debug")
    if (NOT DEFINED LibSuffix)
        set(LibSuffix "d")
    endif()
endif()

if( NOT TilcOutDir )
    set(TilcOutDir "out")
endif()

if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    if(TILC_OUT_DIR)
        set(TilcOutDir ${TILC_OUT_DIR})
    endif()
    set(TilcBuildDir "${CMAKE_CURRENT_LIST_DIR}/../${TilcOutDir}")
    set(TILC_LIBRARY "${TilcBuildDir}/libTilcShared${LibSuffix}.so")
    set(ASSIMP_LIBRARY "${TilcBuildDir}/external_assimp-build/bin/libassimp${LibSuffix}.so")
    message(${TilcBuildDir})
else()
    set(TilcBuildDir "${CMAKE_CURRENT_LIST_DIR}/../${TilcBuildDir}/build/${BinDir}")

    if(EXISTS "${TilcBuildDir}/${LibName}Shared.lib")
        if ("${LibSuffix}" STREQUAL "d")
            set(LibSuffix "")
        endif()
    endif()

    set(TILC_LIBRARY "${TilcBuildDir}/${LibName}Shared${LibSuffix}.lib")
    if(EXISTS "${TilcBuildDir}/external_assimp-build/lib/assimp-vc145-mtd.lib")
        set(ASSIMP_LIBRARY "assimp-vc145-mtd")
    elseif(EXISTS "${TilcBuildDir}/external_assimp-build/lib/assimp-vc145-mt.lib")
        set(ASSIMP_LIBRARY "assimp-vc145-mt")
    else()
        set(ASSIMP_LIBRARY "assimp${LibSuffix}")
    endif()
endif()

if(EXISTS "${TilcBuildDir}/../../../.cache" AND IS_DIRECTORY "${MY_DIR}")
    set(CacheDir "${TilcBuildDir}/../../../.cache")
else()
    set(CacheDir "${TilcBuildDir}/../.cache")
endif()

add_library(${LibName} INTERFACE)
target_include_directories(${LibName} INTERFACE ${CMAKE_CURRENT_BINARY_DIR}
    "$<BUILD_INTERFACE:${CacheDir}/SDL3/include>"
    "$<BUILD_INTERFACE:${CacheDir}/SDL3_image/include>"
    "$<BUILD_INTERFACE:${CacheDir}/SDL3_mixer/include>"
    "$<BUILD_INTERFACE:${CacheDir}/SDL3_ttf/include>"
    "$<BUILD_INTERFACE:${CacheDir}/../Glad/include>"
    "$<BUILD_INTERFACE:${CacheDir}/glm>"
    "$<BUILD_INTERFACE:${CacheDir}/SDL3_ttf/external/freetype/include>"
    "$<BUILD_INTERFACE:${CacheDir}/SDL3_ttf/external/harfbuzz/src>"
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/..>"
    "$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/src>")

target_link_directories(${LibName} INTERFACE ${CMAKE_CURRENT_BINARY_DIR}
    "$<BUILD_INTERFACE:${TilcBuildDir}>"
    "$<BUILD_INTERFACE:${TilcBuildDir}/external_assimp-build/lib>"
    "$<BUILD_INTERFACE:${TilcBuildDir}/external_sdl3_image-build>"
    "$<BUILD_INTERFACE:${TilcBuildDir}/external_sdl3_mixer-build>"
    "$<BUILD_INTERFACE:${TilcBuildDir}/external_sdl3_ttf-build>"
    "$<BUILD_INTERFACE:${TilcBuildDir}/external_sdl3-build>"
)

add_library(${LibName}_compiler_flags INTERFACE)
target_compile_features(${LibName}_compiler_flags INTERFACE cxx_std_23)
set_target_properties(${LibName}_compiler_flags PROPERTIES CXX_EXTENSIONS OFF)

if ("${BUILD_WITH_SDL3}" STREQUAL "1")
    target_link_libraries(${LibName} INTERFACE ${LibName}_compiler_flags ${TILC_LIBRARY} SDL3 SDL3_image SDL3_ttf SDL3_mixer ${ASSIMP_LIBRARY})
else()
    target_link_libraries(${LibName} INTERFACE ${LibName}_compiler_flags ${TILC_LIBRARY})
endif()

add_library(Tilc::Tilc ALIAS Tilc)


function(TilcNonGraphicsCopyRuntimeDlls TARGET_NAME)
    message("TilcCopyRuntimeDlls")
    if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
        if(EXISTS "${TilcBuildDir}/libTilcShared${LibSuffix}.so")
            add_custom_command(TARGET ${TARGET_NAME} POST_BUILD
	        COMMAND ${CMAKE_COMMAND} -E copy "${TilcBuildDir}/libTilcShared${LibSuffix}.so" "${PROJECT_SOURCE_DIR}/${TilcOutDir}/libTilcShared${LibSuffix}.so"
            )
        endif()
    else()
        add_custom_command(TARGET ${TARGET_NAME} POST_BUILD
	        COMMAND ${CMAKE_COMMAND} -E copy "${TilcBuildDir}/TilcShared${LibSuffix}.dll" "${PROJECT_SOURCE_DIR}/${TilcOutDir}/build/${BinDir}/TilcShared${LibSuffix}.dll"
	        COMMAND ${CMAKE_COMMAND} -E copy "${TilcBuildDir}/.cache/zlib/zd.dll" "${PROJECT_SOURCE_DIR}/out/build/${BinDir}/zd.dll"
        )
    endif()
endfunction()

function(TilcCopyRuntimeDlls TARGET_NAME)
    message("TilcCopyRuntimeDlls")
    if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
        if(EXISTS "${TilcBuildDir}/libTilcShared${LibSuffix}.so")
            add_custom_command(TARGET ${TARGET_NAME} POST_BUILD
	        COMMAND ${CMAKE_COMMAND} -E copy "${TilcBuildDir}/libTilcShared${LibSuffix}.so" "${PROJECT_SOURCE_DIR}/${TilcOutDir}/libTilcShared${LibSuffix}.so"
            )
        endif()
        if(EXISTS "${TilcBuildDir}/external_assimp-build/bin/libassimp${LibSuffix}.so")
            add_custom_command(TARGET ${TARGET_NAME} POST_BUILD
	        COMMAND ${CMAKE_COMMAND} -E copy "${TilcBuildDir}/external_assimp-build/bin/libassimp${LibSuffix}.so" "${PROJECT_SOURCE_DIR}/${TilcOutDir}/libassimp${LibSuffix}.so"
            )
        endif()
        add_custom_command(TARGET ${TARGET_NAME} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy "${TilcBuildDir}/external_sdl3_image-build/libSDL3_image.so" "${PROJECT_SOURCE_DIR}/${TilcOutDir}/libSDL3_image.so"
	        COMMAND ${CMAKE_COMMAND} -E copy "${TilcBuildDir}/external_sdl3_mixer-build/libSDL3_mixer.so" "${PROJECT_SOURCE_DIR}/${TilcOutDir}/libSDL3_mixer.so"
	        COMMAND ${CMAKE_COMMAND} -E copy "${TilcBuildDir}/external_sdl3_ttf-build/libSDL3_ttf.so" "${PROJECT_SOURCE_DIR}/${TilcOutDir}/libSDL3_ttf.so"
	        COMMAND ${CMAKE_COMMAND} -E copy "${TilcBuildDir}/external_sdl3-build/libSDL3.so" "${PROJECT_SOURCE_DIR}/${TilcOutDir}/libSDL3.so"
        )
    else()
        add_custom_command(TARGET ${TARGET_NAME} POST_BUILD
	        COMMAND ${CMAKE_COMMAND} -E copy "${TilcBuildDir}/TilcShared${LibSuffix}.dll" "${PROJECT_SOURCE_DIR}/${TilcOutDir}/build/${BinDir}/TilcShared${LibSuffix}.dll"
	        COMMAND ${CMAKE_COMMAND} -E copy "${TilcBuildDir}/external_sdl3_image-build/SDL3_image.dll" "${PROJECT_SOURCE_DIR}/${TilcOutDir}/build/${BinDir}/SDL3_image.dll"
	        COMMAND ${CMAKE_COMMAND} -E copy "${TilcBuildDir}/external_sdl3_mixer-build/SDL3_mixer.dll" "${PROJECT_SOURCE_DIR}/${TilcOutDir}/build/${BinDir}/SDL3_mixer.dll"
	        COMMAND ${CMAKE_COMMAND} -E copy "${TilcBuildDir}/external_sdl3_ttf-build/SDL3_ttf.dll" "${PROJECT_SOURCE_DIR}/${TilcOutDir}/build/${BinDir}/SDL3_ttf.dll"
	        COMMAND ${CMAKE_COMMAND} -E copy "${TilcBuildDir}/external_sdl3-build/SDL3.dll" "${PROJECT_SOURCE_DIR}/${TilcOutDir}/build/${BinDir}/SDL3.dll"
        )
        # Visual C compiler and clang++ compiler produces assimp library with different names so we copy only the one that exists, otherwise we get cmake error
        if(EXISTS "${TilcBuildDir}/external_assimp-build/lib/assimp-vc145-mtd.lib")
            add_custom_command(TARGET ${TARGET_NAME} POST_BUILD
	            COMMAND ${CMAKE_COMMAND} -E copy "${TilcBuildDir}/external_assimp-build/bin/assimp-vc145-mtd.dll" "${PROJECT_SOURCE_DIR}/${TilcOutDir}/build/${BinDir}/assimp-vc145-mtd.dll"
            )
        elseif(EXISTS "${TilcBuildDir}/external_assimp-build/lib/assimp-vc145-mt.lib")
            add_custom_command(TARGET ${TARGET_NAME} POST_BUILD
	            COMMAND ${CMAKE_COMMAND} -E copy "${TilcBuildDir}/external_assimp-build/bin/assimp-vc145-mt.dll" "${PROJECT_SOURCE_DIR}/${TilcOutDir}/build/${BinDir}/assimp-vc145-mt.dll"
            )
        else()
            add_custom_command(TARGET ${TARGET_NAME} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy "${TilcBuildDir}/external_assimp-build/bin/assimp${LibSuffix}.dll" "${PROJECT_SOURCE_DIR}/${TilcOutDir}/build/${BinDir}/assimp${LibSuffix}.dll"
            )
        endif()
    endif()
endfunction()

function(MariaDBCopyRuntimeDlls TARGET_NAME)
    if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
        # Disable MariaDB cpp connector
        #message("MariaDBCopyRuntimeDlls for Linux, SET: ${TilcBuildDir}/${CommonBinDir}/mariadb/libmariadbcpp.so => ${PROJECT_SOURCE_DIR}/out/libmariadbcpp.so")
        #add_custom_command(TARGET ${TARGET_NAME} POST_BUILD
	    #    COMMAND ${CMAKE_COMMAND} -E copy "${TilcBuildDir}/${CommonBinDir}/mariadb/libmariadbcpp.so" "${PROJECT_SOURCE_DIR}/out/libmariadbcpp.so"
        #)
        # Use Mariadb c connector - update it TODO
        message("MariaDBCopyRuntimeDlls for Linux, SET: ${TilcBuildDir}/${CommonBinDir}/mariadb/libmariadbcpp.so => ${PROJECT_SOURCE_DIR}/${TilcOutDir}/libmariadbcpp.so")
        add_custom_command(TARGET ${TARGET_NAME} POST_BUILD
	        COMMAND ${CMAKE_COMMAND} -E copy "${TilcBuildDir}/${CommonBinDir}/mariadb/libmariadbcpp.so" "${PROJECT_SOURCE_DIR}/${TilcOutDir}/libmariadbcpp.so"
        )
    else()
        # Disable MariaDB cpp connector
        #message("MariaDBCopyRuntimeDlls for Other, SET: ${TilcBuildDir}/../../${CommonBinDir}/mariadb/mariadbcpp.dll => ${PROJECT_SOURCE_DIR}/${TilcOutDir}/build/${BinDir}/mariadbcpp.dll")
        #add_custom_command(TARGET ${TARGET_NAME} POST_BUILD
	    #    COMMAND ${CMAKE_COMMAND} -E copy "${TilcBuildDir}/../../${CommonBinDir}/mariadb/mariadbcpp.dll" "${PROJECT_SOURCE_DIR}/${TilcOutDir}/build/${BinDir}/mariadbcpp.dll"
        #)
        # Use Mariadb c connector
        message("MariaDBCopyRuntimeDlls for Other, SET: ${TilcBuildDir}/../../${CommonBinDir}/mariadb/libmariadb/libmariadb.dll => ${PROJECT_SOURCE_DIR}/${TilcOutDir}/build/${BinDir}/libmariadb/mariadb.dll")
        add_custom_command(TARGET ${TARGET_NAME} POST_BUILD
	        COMMAND ${CMAKE_COMMAND} -E copy "${TilcBuildDir}/../../${CommonBinDir}/mariadb/libmariadb/libmariadb.dll" "${PROJECT_SOURCE_DIR}/${TilcOutDir}/build/${BinDir}/libmariadb.dll"
        )
    endif()
endfunction()

function(CurlCopyRuntimeDlls TARGET_NAME)
    if(CMAKE_SYSTEM_NAME STREQUAL "Windows")
        message("libcurl-x64.dll for Windows, SET: ${TilcBuildDir}/../../../.cache/curl-8.21.0_5-win64-mingw/bin/libcurl-x64.dll => ${PROJECT_SOURCE_DIR}/${TilcOutDir}/build/${BinDir}/libcurl-x64.dll")
        add_custom_command(TARGET ${TARGET_NAME} POST_BUILD
	        COMMAND ${CMAKE_COMMAND} -E copy "${TilcBuildDir}/../../../.cache/curl-8.21.0_5-win64-mingw/bin/libcurl-x64.dll" "${PROJECT_SOURCE_DIR}/${TilcOutDir}/build/${BinDir}/libcurl-x64.dll"
        )
    endif()
endfunction()
