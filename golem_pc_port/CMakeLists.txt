cmake_minimum_required(VERSION 3.22)
project(eg C)
enable_language(CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_EXTENSIONS ON)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(KF4_ASAN "Build with AddressSanitizer and UndefinedBehaviorSanitizer" OFF)
option(KF4_TSAN "Build with ThreadSanitizer" OFF)
option(KF4_FRAME_POINTERS "Keep frame pointers" ON)
option(KF4_LTO "Build with link-time optimization" OFF)
option(KF4_PARALLEL_GS "Build with paraLLEl-GS reference renderer" ON)
option(KF4_VULKAN_PRESENTER "Build with Vulkan swapchain presenter" ON)
option(KF4_TESTS "Build unit tests" ON)
option(EG_DECOMP_CHECK "Unused for out-of-tree Evergrace build" OFF)
set(KF4_PGO "off" CACHE STRING "Profile-guided optimization: off, generate, use")

if(KF4_TESTS AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests")
    enable_testing()
endif()

# ---- Compiler flags -----------------------------------------------------------------------------
set(ER_SAN_FLAGS "")
if(KF4_ASAN)
    list(APPEND ER_SAN_FLAGS -fsanitize=address,undefined -fno-omit-frame-pointer)
elseif(KF4_TSAN)
    list(APPEND ER_SAN_FLAGS -fsanitize=thread -fno-omit-frame-pointer)
endif()

set(ER_OPT_FLAGS "")
if(KF4_FRAME_POINTERS)
    list(APPEND ER_OPT_FLAGS -fno-omit-frame-pointer)
endif()
if(KF4_LTO)
    list(APPEND ER_OPT_FLAGS -flto)
endif()

set(ER_EE_FLOAT_FLAGS)
if(CMAKE_C_COMPILER_ID STREQUAL "Clang")
    set(ER_EE_FLOAT_FLAGS -fdenormal-fp-math=preserve-sign,preserve-sign)
endif()

set(ER_GAME_FLAGS
    -fno-strict-aliasing
    -fwrapv
    -ffp-contract=off
    -fno-fast-math
    -fno-math-errno
    -fsigned-char
    -fno-common
    -fgnu89-inline
    -fno-delete-null-pointer-checks
    -fno-stack-protector
    -Wno-unused-parameter
    -Wno-sign-compare
    -Wno-missing-field-initializers
    -Wno-unused-function
    -Wno-deprecated-non-prototype
    ${ER_EE_FLOAT_FLAGS}
    ${ER_SAN_FLAGS}
    ${ER_OPT_FLAGS}
)
if(WIN32)
    list(APPEND ER_GAME_FLAGS -mno-ms-bitfields)
    add_compile_options($<$<COMPILE_LANGUAGE:CXX>:-femulated-tls>)
endif()

set(ER_PORT_FLAGS
    -Wall
    -Wextra
    -Wno-unused-parameter
    ${ER_SAN_FLAGS}
    ${ER_OPT_FLAGS}
)

# ---- Dependencies -------------------------------------------------------------------------------
set(THREADS_PREFER_PTHREAD_FLAG ON)
find_package(Threads REQUIRED)
if(WIN32 AND NOT SDL2_DIR)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../../toolchain/shared/sdl2/x86_64-w64-mingw32")
        list(APPEND CMAKE_PREFIX_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../../toolchain/shared/sdl2/x86_64-w64-mingw32")
    endif()
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../../toolchain/pc/sdl2/x86_64-w64-mingw32")
        list(APPEND CMAKE_PREFIX_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../../toolchain/pc/sdl2/x86_64-w64-mingw32")
    endif()
endif()
find_package(SDL2 REQUIRED)
if(WIN32)
    add_link_options(-pthread)
endif()

# cJSON
add_library(cjson STATIC third_party/cjson/cJSON.c)
target_include_directories(cjson PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/third_party/cjson)

# ico-audio (SPU2 / ADPCM)
add_subdirectory(third_party/ico-audio)

# Granite checkout patches & parallel-gs
if(KF4_PARALLEL_GS OR KF4_VULKAN_PRESENTER)
    set(GRANITE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party/parallel-gs/Granite")
    include(cmake/granite_depth_bounds.cmake)
    include(cmake/granite_dynamic_state.cmake)
    include(cmake/granite_pipeline_warm.cmake)
    include(cmake/granite_descriptor_reuse.cmake)
    include(cmake/granite_msaa.cmake)
    include(cmake/granite_try_frame_context.cmake)
    include(cmake/granite_layout_sync.cmake)

    kf4_granite_depth_bounds("${GRANITE_DIR}")
    kf4_granite_dynamic_state("${GRANITE_DIR}")
    kf4_granite_pipeline_warm("${GRANITE_DIR}")
    kf4_granite_pipeline_cache_locks("${GRANITE_DIR}")
    kf4_granite_descriptor_reuse("${GRANITE_DIR}")
    kf4_granite_msaa("${GRANITE_DIR}")
    kf4_granite_try_frame_context("${GRANITE_DIR}")
    kf4_granite_layout_sync("${GRANITE_DIR}")

    set(PARALLEL_GS_STANDALONE ON CACHE BOOL "" FORCE)
    add_subdirectory(third_party/parallel-gs EXCLUDE_FROM_ALL)
endif()

# Dear ImGui
add_library(imgui STATIC
    third_party/imgui/imgui.cpp
    third_party/imgui/imgui_draw.cpp
    third_party/imgui/imgui_tables.cpp
    third_party/imgui/imgui_widgets.cpp
    third_party/imgui/backends/imgui_impl_sdl2.cpp
    third_party/imgui/backends/imgui_impl_sdlrenderer2.cpp
    third_party/imgui/backends/imgui_impl_vulkan.cpp
)
target_include_directories(imgui PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/third_party/imgui)
target_compile_definitions(imgui PUBLIC IMGUI_IMPL_VULKAN_NO_PROTOTYPES VK_NO_PROTOTYPES)
target_link_libraries(imgui PUBLIC SDL2::SDL2 granite-vulkan)

set(GOLEM_OVERLAY_BUILD_IMGUI OFF CACHE BOOL "" FORCE)
set(GOLEM_OVERLAY_BUILD_PREVIEW OFF CACHE BOOL "" FORCE)
set(GOLEM_IMGUI_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party/imgui" CACHE PATH "" FORCE)
set(GOLEM_SDL2_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../../toolchain/shared/sdl2/x86_64-w64-mingw32" CACHE PATH "" FORCE)
add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/../../toolchain/bundled/golem-overlay" "${CMAKE_CURRENT_BINARY_DIR}/golem_overlay")

# ---- Renderer & GS Stack ------------------------------------------------------------------------
add_library(er_part_moves STATIC port/render/part_moves.cpp)
target_include_directories(er_part_moves PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/port/include
    ${CMAKE_CURRENT_SOURCE_DIR}/port/render
)
target_compile_options(er_part_moves PRIVATE ${ER_PORT_FLAGS})

add_library(er_render STATIC
    port/render/pass_draw.cpp
    port/render/render.cpp
    port/render/ripple.cpp
    port/render/vu1_record.cpp
)
target_include_directories(er_render PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/port/include
    ${CMAKE_CURRENT_SOURCE_DIR}/port/gs/shared
    ${CMAKE_CURRENT_SOURCE_DIR}/port/render
)
target_link_libraries(er_render PUBLIC er_part_moves)
target_compile_options(er_render PRIVATE ${ER_PORT_FLAGS})

add_library(er_gsn_vram STATIC port/gs/shared/gsn_vram.c)
target_include_directories(er_gsn_vram PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/port/include
    ${CMAKE_CURRENT_SOURCE_DIR}/port/gs/shared
)
target_compile_options(er_gsn_vram PRIVATE ${ER_PORT_FLAGS})

set(PCR_SEED_CPP "${CMAKE_CURRENT_BINARY_DIR}/pcr_pipeline_seed.cpp")
add_custom_command(
    OUTPUT "${PCR_SEED_CPP}"
    COMMAND ${CMAKE_COMMAND}
        "-DSEED=${CMAKE_CURRENT_SOURCE_DIR}/port/gs/pc/pipeline_seed.bin"
        "-DOUT=${PCR_SEED_CPP}"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/pipeline_seed.cmake"
    DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/port/gs/pc/pipeline_seed.bin"
        "${CMAKE_CURRENT_SOURCE_DIR}/cmake/pipeline_seed.cmake"
)

add_library(er_pc STATIC
    port/gs/pc/pcr.cpp
    port/gs/pc/pcr_between.cpp
    port/gs/pc/pcr_canvas.cpp
    port/gs/pc/pcr_census.cpp
    port/gs/pc/pcr_gif.cpp
    port/gs/pc/pcr_gpu_time.cpp
    port/gs/pc/pcr_hang_watch.cpp
    port/gs/pc/pcr_native.cpp
    port/gs/pc/pcr_pipelines.cpp
    port/gs/pc/pcr_plane_pass.cpp
    port/gs/pc/pcr_rt.cpp
    port/gs/pc/pcr_textures.cpp
    "${PCR_SEED_CPP}"
)
target_include_directories(er_pc PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/port/include
    ${CMAKE_CURRENT_SOURCE_DIR}/port/gs/shared
    ${CMAKE_CURRENT_SOURCE_DIR}/port/gs/pc
    ${CMAKE_CURRENT_SOURCE_DIR}/port/render
)
target_link_libraries(er_pc PUBLIC granite-vulkan er_render er_gsn_vram Threads::Threads)
target_compile_options(er_pc PRIVATE ${ER_PORT_FLAGS})

add_library(er_gs STATIC port/gs/gs_parallel.cpp)
target_include_directories(er_gs PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/port/include
    ${CMAKE_CURRENT_SOURCE_DIR}/port/platform
    ${CMAKE_CURRENT_SOURCE_DIR}/port/gs/pc
)
target_link_libraries(er_gs PUBLIC er_pc)
if(KF4_PARALLEL_GS)
    target_link_libraries(er_gs PUBLIC parallel-gs)
    target_compile_definitions(er_gs PUBLIC KF4_HAVE_PARALLEL_GS=1)
endif()
target_compile_options(er_gs PRIVATE ${ER_PORT_FLAGS})

# ---- PS2 Newlib libm ----------------------------------------------------------------------------
file(GLOB PS2_LIBM_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/port/sdk/newlib_libm/common/*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/port/sdk/newlib_libm/math/*.c"
)
list(REMOVE_ITEM PS2_LIBM_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/port/sdk/newlib_libm/math/ef_sqrt.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/port/sdk/newlib_libm/math/wf_sqrt.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/port/sdk/newlib_libm/math/w_sqrt.c"
)
set_source_files_properties(
    "${CMAKE_CURRENT_SOURCE_DIR}/port/sdk/newlib_libm/math/sf_atan.c"
    PROPERTIES COMPILE_DEFINITIONS "atanf=ps2_atanf_newlib"
)
add_library(ps2_libm STATIC ${PS2_LIBM_SOURCES})
target_include_directories(ps2_libm PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/port/sdk/newlib_libm
    ${CMAKE_CURRENT_SOURCE_DIR}/port/sdk/newlib_libm/libc
)
target_compile_options(ps2_libm PRIVATE
    -include "${CMAKE_CURRENT_SOURCE_DIR}/port/sdk/libm_ps2_names.h"
    -fno-math-errno
    -ffp-contract=off
    -ffloat-store
    ${ER_EE_FLOAT_FLAGS}
    -w
)

# ---- Build revision header ----------------------------------------------------------------------
execute_process(
    COMMAND ${CMAKE_COMMAND}
        "-DSRC=${CMAKE_CURRENT_SOURCE_DIR}"
        "-DOUT=${CMAKE_CURRENT_BINARY_DIR}/build_rev.h"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/tools/build_rev.cmake"
)
add_custom_target(er_build_rev
    COMMAND ${CMAKE_COMMAND}
        "-DSRC=${CMAKE_CURRENT_SOURCE_DIR}"
        "-DOUT=${CMAKE_CURRENT_BINARY_DIR}/build_rev.h"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/tools/build_rev.cmake"
    COMMENT "Checking build_rev.h"
)

# ---- Port runtime library (er_port) -------------------------------------------------------------
file(GLOB PORT_PLATFORM_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/port/platform/*.c")
list(REMOVE_ITEM PORT_PLATFORM_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/port/platform/state_begin.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/port/platform/state_end.c"
)
file(GLOB PORT_AUDIO_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/port/audio/*.c")
file(GLOB PORT_DEBUG_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/port/debug/*.c")
file(GLOB PORT_MATH_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/port/math/*.c")
file(GLOB PORT_OVERLAY_C_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/port/overlay/*.c")
file(GLOB PORT_SDK_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/port/sdk/*.c")

add_library(er_port STATIC
    ${PORT_PLATFORM_SOURCES}
    port/platform/present_vk.cpp
    ${PORT_AUDIO_SOURCES}
    ${PORT_DEBUG_SOURCES}
    ${PORT_MATH_SOURCES}
    ${PORT_OVERLAY_C_SOURCES}
    port/overlay/overlay.cpp
    port/overlay/profiler.cpp
    port/overlay/profile_run_view.cpp
    ${PORT_SDK_SOURCES}
)
add_dependencies(er_port er_build_rev)
target_include_directories(er_port PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/port/include
    ${CMAKE_CURRENT_SOURCE_DIR}/port/platform
    ${CMAKE_CURRENT_SOURCE_DIR}/port/audio
    ${CMAKE_CURRENT_SOURCE_DIR}/port/overlay
    ${CMAKE_CURRENT_SOURCE_DIR}/port/gs/shared
    ${CMAKE_CURRENT_SOURCE_DIR}/port/gs/pc
    ${CMAKE_CURRENT_BINARY_DIR}
)
target_compile_definitions(er_port PUBLIC KF4_HAVE_SDL=1)
if(KF4_VULKAN_PRESENTER)
    target_compile_definitions(er_port PUBLIC KF4_HAVE_VULKAN_PRESENTER=1)
endif()
if(KF4_PARALLEL_GS)
    target_compile_definitions(er_port PUBLIC KF4_HAVE_PARALLEL_GS=1)
endif()
target_compile_options(er_port PRIVATE ${ER_PORT_FLAGS})
set_source_files_properties(
    port/platform/vu1.c
    PROPERTIES COMPILE_OPTIONS "-frounding-math;-ffp-contract=off"
)
set_source_files_properties(
    port/math/libvu0.c
    port/sdk/libm_ps2.c
    PROPERTIES COMPILE_OPTIONS "${ER_EE_FLOAT_FLAGS};-ffp-contract=off;-fno-math-errno"
)
target_link_libraries(er_port PUBLIC
    er_gs
    er_pc
    er_render
    er_gsn_vram
    ico_audio
    imgui
    golem_overlay
    cjson
    ps2_libm
    SDL2::SDL2
    Threads::Threads
)
if(WIN32)
    target_link_libraries(er_port PUBLIC winmm ws2_32 dwmapi ole32 shell32 uuid)
elseif(UNIX AND NOT APPLE)
    target_link_libraries(er_port PUBLIC m dl)
endif()

# ---- Evergrace PC executable --------------------------------------------------------------------
option(EG_USE_RECOMP "Build eg.exe with the out-of-tree static recompilation bridge" ON)
option(EG_SEMANTIC_BRIDGE "Link semantic C99 overrides from game/decomp" ON)
option(EG_VERIFY_SEMANTIC "Shadow-run semantic C99 against PS2Recomp oracle" OFF)
set(_eg_default_recomp_dir "${CMAKE_CURRENT_SOURCE_DIR}/game/recomp_src")
set(_eg_default_semantic_dir "${CMAKE_CURRENT_SOURCE_DIR}/game/decomp")
set(EG_RECOMP_SRC_DIR "${_eg_default_recomp_dir}"
    CACHE PATH "Path to local PC-port PS2Recomp C++ sources")
set(EG_SEMANTIC_SRC_DIR "${_eg_default_semantic_dir}"
    CACHE PATH "Path to local PC-port semantic C99 Evergrace decomp directory")

if(EG_USE_RECOMP AND EXISTS "${EG_RECOMP_SRC_DIR}/register_functions.cpp")
    set(EG_RECOMP_UNITY_DIR "${CMAKE_CURRENT_BINARY_DIR}/recomp_unity")
    set(EG_RECOMP_SHARDS "")
    foreach(_shard_idx RANGE 0 31)
        if(_shard_idx LESS 10)
            set(_shard_num "0${_shard_idx}")
        else()
            set(_shard_num "${_shard_idx}")
        endif()
        list(APPEND EG_RECOMP_SHARDS "${EG_RECOMP_UNITY_DIR}/recomp_unity_${_shard_num}.cpp")
    endforeach()

    find_package(Python3 COMPONENTS Interpreter QUIET)
    set(_eg_python_exe "")
    if(Python3_Interpreter_FOUND)
        set(_eg_python_exe "${Python3_EXECUTABLE}")
    else()
        find_package(Python3 COMPONENTS Interpreter REQUIRED)
        set(_eg_python_exe "${Python3_EXECUTABLE}")
    endif()

    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tools/gen_recomp_unity.py")
    execute_process(
        COMMAND "${_eg_python_exe}" "${CMAKE_CURRENT_SOURCE_DIR}/tools/gen_recomp_unity.py"
            --src "${EG_RECOMP_SRC_DIR}" --out "${EG_RECOMP_UNITY_DIR}" --shards 32
        RESULT_VARIABLE _eg_unity_result
    )
    if(NOT _eg_unity_result EQUAL 0)
        message(FATAL_ERROR "gen_recomp_unity.py failed with exit code ${_eg_unity_result}")
    endif()

    add_library(eg_recomp STATIC ${EG_RECOMP_SHARDS})
    target_compile_features(eg_recomp PRIVATE cxx_std_20)
    target_include_directories(eg_recomp PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/game/recomp_bridge
        ${CMAKE_CURRENT_SOURCE_DIR}/port/include
        ${EG_RECOMP_SRC_DIR}
    )
    target_compile_options(eg_recomp PRIVATE
        -O2 -msse4.1 -mssse3 -fno-strict-aliasing -fwrapv
        -ffp-contract=off -fno-fast-math -Wno-everything ${ER_EE_FLOAT_FLAGS}
    )

    add_library(eg_recomp_bridge STATIC
        game/recomp_bridge/bridge_runtime.cpp
        game/recomp_bridge/bridge_syscalls.cpp
        game/recomp_bridge/bridge_stubs.cpp
        game/recomp_bridge/eg_port_hooks.cpp
        game/recomp_bridge/eg_menu_mouse.cpp
    )
    target_compile_features(eg_recomp_bridge PRIVATE cxx_std_20)
    target_include_directories(eg_recomp_bridge PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/game
        ${CMAKE_CURRENT_SOURCE_DIR}/game/recomp_bridge
        ${CMAKE_CURRENT_SOURCE_DIR}/port/include
        ${EG_RECOMP_SRC_DIR}
    )
    target_compile_options(eg_recomp_bridge PRIVATE
        -O2 -msse4.1 -mssse3 -Wall -Wextra -Wno-unused-parameter
    )

    add_executable(eg
        port/platform/state_begin.c
        game/recomp_bridge/eg_recomp_main.cpp
        game/state_log.c
        game/quicksave.c
        ${EG_RECOMP_SRC_DIR}/register_functions.cpp
        port/platform/state_end.c
    )
    target_compile_features(eg PRIVATE cxx_std_20)
    target_include_directories(eg PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/game
        ${CMAKE_CURRENT_SOURCE_DIR}/game/recomp_bridge
        ${CMAKE_CURRENT_SOURCE_DIR}/port/include
        ${EG_RECOMP_SRC_DIR}
    )
    target_compile_options(eg PRIVATE
        $<$<COMPILE_LANGUAGE:C>:${ER_GAME_FLAGS}>
        $<$<COMPILE_LANGUAGE:CXX>:-O2;-msse4.1;-mssse3;-Wno-unused-parameter>
    )
    target_link_libraries(eg PRIVATE eg_recomp eg_recomp_bridge er_port ps2_libm ico_audio SDL2::SDL2)
    set(EG_SEMANTIC_MANIFEST "${CMAKE_CURRENT_SOURCE_DIR}/game/semantic_pure_overrides.json")
    set(EG_SEMANTIC_GEN "${CMAKE_CURRENT_SOURCE_DIR}/tools/gen_semantic_bridge.py")
    if(EG_SEMANTIC_BRIDGE AND EXISTS "${EG_SEMANTIC_MANIFEST}" AND EXISTS "${EG_SEMANTIC_GEN}")
        set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${EG_SEMANTIC_MANIFEST}" "${EG_SEMANTIC_GEN}")
        set(EG_SEMANTIC_BRIDGE_DIR "${CMAKE_CURRENT_BINARY_DIR}/semantic_bridge")
        execute_process(
            COMMAND "${_eg_python_exe}" "${EG_SEMANTIC_GEN}"
                --manifest "${EG_SEMANTIC_MANIFEST}"
                --repo-root "${EG_SEMANTIC_SRC_DIR}"
                --out-dir "${EG_SEMANTIC_BRIDGE_DIR}"
            RESULT_VARIABLE _eg_sem_result
        )
        if(NOT _eg_sem_result EQUAL 0)
            message(FATAL_ERROR "gen_semantic_bridge.py failed with exit code ${_eg_sem_result}")
        endif()
        include("${EG_SEMANTIC_BRIDGE_DIR}/semantic_sources.cmake")
        if(EG_SEMANTIC_C_DEPENDS)
            set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${EG_SEMANTIC_C_DEPENDS})
        endif()
        add_library(eg_semantic_c STATIC
            ${EG_SEMANTIC_C_SOURCES}
        )
        target_include_directories(eg_semantic_c PRIVATE
            ${EG_SEMANTIC_C_INCLUDES}
        )
        target_compile_options(eg_semantic_c PRIVATE ${ER_GAME_FLAGS})
        add_library(eg_semantic_bridge STATIC
            "${EG_SEMANTIC_BRIDGE_DIR}/semantic_bridge.cpp"
        )
        target_compile_features(eg_semantic_bridge PRIVATE cxx_std_20)
        target_include_directories(eg_semantic_bridge PUBLIC "${EG_SEMANTIC_BRIDGE_DIR}")
        target_include_directories(eg_semantic_bridge PRIVATE
            ${CMAKE_CURRENT_SOURCE_DIR}/game/recomp_bridge
            ${CMAKE_CURRENT_SOURCE_DIR}/port/include
            ${EG_RECOMP_SRC_DIR}
        )
        target_compile_options(eg_semantic_bridge PRIVATE
            -O2 -msse4.1 -mssse3 -Wall -Wextra -Wno-unused-parameter ${ER_EE_FLOAT_FLAGS}
        )
        if(EG_VERIFY_SEMANTIC)
            target_compile_definitions(eg_semantic_bridge PRIVATE EG_VERIFY_SEMANTIC=1)
            target_compile_definitions(eg PRIVATE EG_VERIFY_SEMANTIC=1)
        endif()
        target_link_libraries(eg_semantic_bridge PUBLIC eg_semantic_c)
        target_link_libraries(eg PRIVATE eg_semantic_bridge)
        target_compile_definitions(eg PRIVATE EG_HAVE_SEMANTIC_BRIDGE=1)
    endif()
else()
    message(FATAL_ERROR "Evergrace requires PS2Recomp sources at EG_RECOMP_SRC_DIR=${EG_RECOMP_SRC_DIR}")
endif()
if(WIN32)
    target_link_options(eg PRIVATE -Wl,--disable-dynamicbase)
else()
    target_link_options(eg PRIVATE -no-pie)
endif()
if(ER_SAN_FLAGS)
    target_link_options(eg PRIVATE ${ER_SAN_FLAGS})
endif()
if(KF4_LTO)
    target_link_options(eg PRIVATE -flto)
endif()

if(WIN32)
    get_filename_component(ER_COMPILER_BIN ${CMAKE_C_COMPILER} DIRECTORY)
    set(ER_RUNTIME_DLLS)
    foreach(dll libc++.dll libunwind.dll libwinpthread-1.dll libstdc++-6.dll libgcc_s_seh-1.dll)
        find_file(ER_DLL_${dll} ${dll} PATHS ${ER_COMPILER_BIN} ${ER_COMPILER_BIN}/../x86_64-w64-mingw32/bin
            NO_DEFAULT_PATH)
        if(ER_DLL_${dll})
            list(APPEND ER_RUNTIME_DLLS ${ER_DLL_${dll}})
        endif()
    endforeach()
    add_custom_command(TARGET eg POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:SDL2::SDL2>
            ${ER_RUNTIME_DLLS}
            $<TARGET_FILE_DIR:eg>
        COMMAND_EXPAND_LISTS
    )
endif()

# ---- Tools: er-gsreplay & er-sampler ------------------------------------------------------------
add_executable(er-gsreplay
    tools/gsreplay/gsreplay.c
    port/platform/lz4_block.c
    port/platform/profile.c
    port/platform/refresh_clock.c
    port/platform/video.c
    port/platform/vif1.c
    port/platform/vu1.c
    port/platform/vu1_hle.c
    port/platform/vu1_hle_280.c
    port/platform/vu1_hle_5a0.c
    port/platform/vu1_hle_700.c
    port/math/libvu0.c
)
set_source_files_properties(
    tools/gsreplay/gsreplay.c
    port/platform/vu1.c
    PROPERTIES COMPILE_OPTIONS "-frounding-math;-ffp-contract=off"
)
target_include_directories(er-gsreplay PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/port/include
    ${CMAKE_CURRENT_SOURCE_DIR}/port/platform
    ${CMAKE_CURRENT_SOURCE_DIR}/port/gs/pc
    ${CMAKE_CURRENT_SOURCE_DIR}/port/gs/shared
    ${CMAKE_CURRENT_SOURCE_DIR}/port/render
)
if(KF4_PARALLEL_GS)
    target_compile_definitions(er-gsreplay PRIVATE KF4_HAVE_PARALLEL_GS=1)
endif()
target_compile_options(er-gsreplay PRIVATE ${ER_PORT_FLAGS})
target_link_libraries(er-gsreplay PRIVATE er_gs er_pc er_render er_gsn_vram cjson Threads::Threads)
if(UNIX AND NOT APPLE)
    target_link_libraries(er-gsreplay PRIVATE m dl)
endif()

if(WIN32)
    add_executable(er-sampler tools/sampler/sampler.c)
    target_compile_options(er-sampler PRIVATE ${ER_PORT_FLAGS})
    target_link_libraries(er-sampler PRIVATE psapi winmm)
endif()

# ---- Unit Tests ---------------------------------------------------------------------------------
if(KF4_TESTS AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests")
    function(er_add_test name)
        add_executable(${name} ${ARGN})
        target_include_directories(${name} PRIVATE
            ${CMAKE_CURRENT_SOURCE_DIR}/port/include
            ${CMAKE_CURRENT_SOURCE_DIR}/port/platform
            ${CMAKE_CURRENT_SOURCE_DIR}/port/gs/shared
            ${CMAKE_CURRENT_SOURCE_DIR}/port/gs/pc
            ${CMAKE_CURRENT_SOURCE_DIR}/port/render
        )
        target_compile_options(${name} PRIVATE ${ER_PORT_FLAGS})
        if(UNIX AND NOT APPLE)
            target_link_libraries(${name} PRIVATE m)
        endif()
        add_test(NAME ${name} COMMAND ${name} WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})
    endfunction()

    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/bug_media_test.c")
        er_add_test(bug_media_test tests/bug_media_test.c port/debug/bug_media.c)
    endif()

    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/adaptive_sync_test.c")
    er_add_test(adaptive_sync_test tests/adaptive_sync_test.c port/platform/adaptive_sync.c)
    er_add_test(field_frames_test tests/field_frames_test.c port/platform/field_frames.c)
    er_add_test(flash_ring_test tests/flash_ring_test.cpp)
    er_add_test(gsn_vram_test tests/gsn_vram_test.c)
    target_link_libraries(gsn_vram_test PRIVATE er_gs)
    set_tests_properties(gsn_vram_test PROPERTIES SKIP_RETURN_CODE 77)

    er_add_test(interp_camera_test tests/interp_camera_test.c port/platform/interp_camera.c port/platform/mouse_lead.c port/math/libvu0.c)
    er_add_test(int_divide_test tests/int_divide_test.c port/platform/int_divide.c)
    target_compile_options(int_divide_test PRIVATE ${ER_GAME_FLAGS})
    set_target_properties(int_divide_test PROPERTIES INTERPROCEDURAL_OPTIMIZATION OFF)

    er_add_test(libm_test tests/libm_test.c port/sdk/libm_ps2.c)
    target_compile_options(libm_test PRIVATE ${ER_EE_FLOAT_FLAGS} -frounding-math -ffp-contract=off)
    target_link_libraries(libm_test PRIVATE ps2_libm)

    er_add_test(mouse_lead_test tests/mouse_lead_test.c port/platform/mouse_lead.c port/math/libvu0.c)

    er_add_test(part_moves_test tests/part_moves_test.cpp)
    target_link_libraries(part_moves_test PRIVATE er_part_moves)

    er_add_test(pass_draw_test tests/pass_draw_test.cpp port/render/pass_draw.cpp port/gs/pc/pcr_gif.cpp)
    target_link_libraries(pass_draw_test PRIVATE er_part_moves er_gsn_vram granite-vulkan Threads::Threads)

    er_add_test(pcr_blend_test tests/pcr_blend_test.cpp)
    target_link_libraries(pcr_blend_test PRIVATE granite-vulkan)
    er_add_test(pcr_copy_pool_test tests/pcr_copy_pool_test.cpp)
    er_add_test(pcr_dead_writes_test tests/pcr_dead_writes_test.cpp)
    er_add_test(pcr_frame_walk_test tests/pcr_frame_walk_test.cpp)
    er_add_test(pcr_gif_test tests/pcr_gif_test.cpp)
    target_link_libraries(pcr_gif_test PRIVATE er_pc)

    er_add_test(pcr_hang_watch_test tests/pcr_hang_watch_test.cpp port/gs/pc/pcr_hang_watch.cpp)
    target_link_libraries(pcr_hang_watch_test PRIVATE Threads::Threads)
    add_test(NAME pcr_hang_watch COMMAND pcr_hang_watch_test hang $<TARGET_FILE:pcr_hang_watch_test>
        ${CMAKE_CURRENT_BINARY_DIR}/pcr_hang_watch_out)

    er_add_test(pcr_late_test tests/pcr_late_test.cpp)
    er_add_test(pcr_spares_test tests/pcr_spares_test.cpp)
    target_link_libraries(pcr_spares_test PRIVATE granite-vulkan Threads::Threads)

    er_add_test(pcr_textures_test tests/pcr_textures_test.cpp)
    target_link_libraries(pcr_textures_test PRIVATE er_pc)

    er_add_test(plane_z_test tests/plane_z_test.cpp)
    er_add_test(profile_test tests/profile_test.c port/platform/profile.c)
    er_add_test(refresh_clock_test tests/refresh_clock_test.c port/platform/refresh_clock.c)

    er_add_test(ripple_test tests/ripple_test.cpp port/render/ripple.cpp)
    target_compile_options(ripple_test PRIVATE -frounding-math -ffp-contract=off)
    target_link_libraries(ripple_test PRIVATE er_part_moves)

    er_add_test(sampler_test tests/sampler_test.c port/platform/sample_table.c port/platform/elf_symbols.c port/platform/sampler.c)
    if(WIN32)
        target_link_libraries(sampler_test PRIVATE psapi)
    elseif(UNIX AND NOT APPLE)
        target_link_libraries(sampler_test PRIVATE dl)
    endif()

    er_add_test(twin_stick_test tests/twin_stick_test.c port/sdk/twin_stick.c port/sdk/libm_ps2.c)
    target_compile_options(twin_stick_test PRIVATE ${ER_EE_FLOAT_FLAGS})
    target_link_libraries(twin_stick_test PRIVATE ps2_libm)

    er_add_test(vu1_record_test tests/vu1_record_test.cpp
        port/render/vu1_record.cpp
        port/platform/vu1.c
        port/platform/vu1_hle.c
        port/platform/vu1_hle_280.c
        port/platform/vu1_hle_5a0.c
        port/platform/vu1_hle_700.c
        port/math/libvu0.c
    )
    target_compile_options(vu1_record_test PRIVATE -frounding-math -ffp-contract=off)
    target_link_libraries(vu1_record_test PRIVATE er_part_moves)

    er_add_test(vu1_test tests/vu1_test.c
        port/platform/vu1.c
        port/platform/vu1_hle.c
        port/platform/vu1_hle_280.c
        port/platform/vu1_hle_5a0.c
        port/platform/vu1_hle_700.c
        port/math/libvu0.c
    )
    target_compile_options(vu1_test PRIVATE -frounding-math -ffp-contract=off)
    endif()
endif()
