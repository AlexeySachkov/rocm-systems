# Copyright (c) Advanced Micro Devices, Inc., or its affiliates.
#
# SPDX-License-Identifier: MIT
#
# Headers generated from the HIP API specs (projects/hip/api). The generated
# headers are checked in as mirrors in runtimes/api-headers/include/hip; the
# specs are their authoritative source (see docs/rfcs/hip-api-spec.md). The
# hand-written hip_runtime_api.h next to them includes them.
#
#   hip_api_include_dir(<out_var> [OUTPUT_DIR <dir>] [API_HEADERS_DIR <dir>])
#
# Assembles the HIP include tree in the build tree (default OUTPUT_DIR:
# ${CMAKE_CURRENT_BINARY_DIR}/hip-include): the headers of projects/hip/include
# plus those of runtimes/api-headers/include/hip (hip_runtime_api.h and the
# generated headers it includes), and sets <out_var> to it.
# It is assembled at configure time, because clr uses the complete tree while
# configuring, and updated when a header changes. Call it after
# hip_api_headers_generate().
#
#   hip_api_trace_generate(HEADER <path>)
#   hip_api_trace_add_source(<target>)
#   hip_prof_str_generate(HEADER <path>)
#   hip_pt_api_generate(HEADER <path>)
#   hip_exports_generate(MAP <path> EXTRA <path>)
#
# Regenerate clr's dispatch table header the same way, and generate the
# dispatch table code and the exported entry points in the build tree when
# <target> is built. Regenerate clr's hip_prof_str.h (HIP API callback IDs,
# argument structs) and amd_hip_runtime_pt_api.h (per-thread default stream
# variants of the API) the same way. Generate the version script of the
# exported symbols (MAP, in the build tree: it is not installed, so it is not
# checked in) at configure time.
#
#   hip_rocprofiler_generate(INCLUDE_DIR <dir>)
#   hip_rocprofiler_add_sources(<target>)
#
# hip_rocprofiler_generate() regenerates rocprofiler-sdk's public HIP headers
# (checked in, under INCLUDE_DIR: hip/runtime_api_id.h, hip/compiler_api_id.h,
# hip/api_args.h, cxx/hip_enum_string.hpp) the same way, and
# hip_rocprofiler_add_sources() generates its per-API tracing definitions and
# ABI checks (hip_api_info.inc, hip_abi.inc) in the build tree when <target> is
# built, from the dispatch table spec.
#
#   hip_api_headers_generate([API_HEADERS_DIR <dir>] [AMD_DETAIL_DIR <dir>])
#
# Regenerates the mirrors, and the generated headers that clr's AMD headers
# include (AMD_DETAIL_DIR, default: clr's include/hip/amd_detail), when a spec,
# the generator or a mirror changed since
# the last generation; otherwise does nothing. It runs at configure time, and the specs and the
# generator are configure dependencies: after editing a spec, the next build
# re-runs CMake, which regenerates the mirrors before anything is compiled.
# A mirror is rewritten only if its content changes. Requires Python 3 with
# PyYAML; without it, or without runtimes/api-headers (detached checkout),
# the checked-in mirrors are used as they are.

include_guard(GLOBAL)

set(_HIP_API_DIR "${CMAKE_CURRENT_LIST_DIR}/..")

set(HIP_API_HEADERS_DIR "${_HIP_API_DIR}/../../runtimes/api-headers"
    CACHE PATH "Source directory of runtimes/api-headers (holds the generated HIP headers)")

# Python with PyYAML for the generator, or "" (with a warning) if unavailable.
function(_hip_api_python out_var what)
  find_package(Python3 COMPONENTS Interpreter REQUIRED)
  execute_process(
    COMMAND "${Python3_EXECUTABLE}" -c "import yaml"
    RESULT_VARIABLE yaml_missing
    OUTPUT_QUIET ERROR_QUIET
  )
  if(yaml_missing)
    message(WARNING "PyYAML is not available for ${Python3_EXECUTABLE}: using the checked-in "
                    "${what} without regenerating them from the HIP API specs")
    set(${out_var} "" PARENT_SCOPE)
  else()
    set(${out_var} "${Python3_EXECUTABLE}" PARENT_SCOPE)
  endif()
endfunction()

# Runs COMMAND at configure time if an input or an output changed since the
# last run (recorded by a stamp in the build tree). Inputs and outputs become
# configure dependencies, so a change re-runs CMake on the next build.
function(_hip_api_run_if_stale)
  cmake_parse_arguments(PARSE_ARGV 0 ARG "" "STAMP;DESCRIPTION" "INPUTS;OUTPUTS;COMMAND")
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${ARG_INPUTS} ${ARG_OUTPUTS})
  set(stamp "${CMAKE_CURRENT_BINARY_DIR}/hip-api-headers/${ARG_STAMP}.stamp")
  set(stale FALSE)
  foreach(file IN LISTS ARG_INPUTS ARG_OUTPUTS)
    if(NOT EXISTS "${stamp}" OR "${file}" IS_NEWER_THAN "${stamp}")
      set(stale TRUE)
      break()
    endif()
  endforeach()
  if(NOT stale)
    return()
  endif()
  message(STATUS "${ARG_DESCRIPTION}")
  execute_process(COMMAND ${ARG_COMMAND} RESULT_VARIABLE failed ERROR_VARIABLE error)
  if(failed)
    message(FATAL_ERROR "${ARG_DESCRIPTION} failed:\n${error}")
  endif()
  file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/hip-api-headers")
  file(TOUCH "${stamp}")
endfunction()

function(hip_api_headers_generate)
  cmake_parse_arguments(PARSE_ARGV 0 ARG "" "API_HEADERS_DIR;AMD_DETAIL_DIR" "")
  if(NOT ARG_API_HEADERS_DIR)
    set(ARG_API_HEADERS_DIR "${HIP_API_HEADERS_DIR}")
  endif()
  if(NOT ARG_AMD_DETAIL_DIR)
    set(ARG_AMD_DETAIL_DIR "${_HIP_API_DIR}/../clr/hipamd/include/hip/amd_detail")
  endif()
  get_filename_component(hip_dir "${_HIP_API_DIR}" ABSOLUTE)
  get_filename_component(mirror_dir "${ARG_API_HEADERS_DIR}/include/hip" ABSOLUTE)
  get_filename_component(amd_detail "${ARG_AMD_DETAIL_DIR}" ABSOLUTE)
  if(NOT EXISTS "${mirror_dir}")
    message(STATUS "${mirror_dir} not found (detached checkout?): "
                   "not generating the headers from the HIP API specs")
    return()
  endif()
  _hip_api_python(python "headers in ${mirror_dir}")
  if(NOT python)
    return()
  endif()

  file(GLOB_RECURSE inputs CONFIGURE_DEPENDS
    "${hip_dir}/api/*.yaml" "${hip_dir}/tools/hipapigen/*.py")
  # The HIP runtime API spec generates the headers that hip_runtime_api.h
  # includes (the declarations shared by all platforms, and the API that the
  # HIP runtime implements), and those that the other hand-written HIP
  # headers include, one per spec file (--part).
  set(spec "${hip_dir}/api/hip_runtime_api.yaml")
  set(types "${mirror_dir}/hip_runtime_api_types.h")
  set(decls "${mirror_dir}/hip_runtime_api_decls.h")
  set(parts
    "LinkerTypes=${mirror_dir}/linker_types_decls.h"
    "Deprecated=${mirror_dir}/hip_deprecated_decls.h"
    "DriverTypes=${mirror_dir}/driver_types_decls.h"
    "TextureTypes=${mirror_dir}/texture_types_decls.h"
    "SurfaceTypes=${mirror_dir}/surface_types_decls.h"
    "LibraryTypes=${mirror_dir}/library_types_decls.h"
    "Ext=${mirror_dir}/hip_ext_decls.h"
    "ChannelDescriptor=${amd_detail}/amd_channel_descriptor_decls.h"
    "GLInterop=${amd_detail}/amd_hip_gl_interop_decls.h"
    "ProfilerExt=${amd_detail}/hip_profiler_ext_decls.h"
    "RuntimeProf=${amd_detail}/hip_runtime_prof_decls.h"
    "Debugger=${amd_detail}/amd_hip_runtime_decls.h")
  set(outputs "${types}" "${decls}")
  set(part_args "")
  foreach(part IN LISTS parts)
    string(REGEX REPLACE "^[^=]*=" "" header "${part}")
    list(APPEND outputs "${header}")
    list(APPEND part_args "--part=${part}")
  endforeach()
  _hip_api_run_if_stale(
    STAMP "hip_runtime_api"
    DESCRIPTION "Generating the HIP API headers from ${spec}"
    INPUTS ${inputs}
    OUTPUTS ${outputs}
    COMMAND "${python}" "${hip_dir}/tools/hipapigen/hipapigen.py" header "${spec}"
            --shared-output "${types}" -o "${decls}" ${part_args}
  )
  # The runtime compilation API spec generates the header hiprtc.h includes.
  set(rtc_spec "${hip_dir}/api/hiprtc.yaml")
  set(rtc_decls "${mirror_dir}/hiprtc_decls.h")
  _hip_api_run_if_stale(
    STAMP "hiprtc"
    DESCRIPTION "Generating ${rtc_decls} from ${rtc_spec}"
    INPUTS ${inputs}
    OUTPUTS "${rtc_decls}"
    COMMAND "${python}" "${hip_dir}/tools/hipapigen/hipapigen.py" header "${rtc_spec}"
            -o "${rtc_decls}"
  )
endfunction()

# Regenerates clr's dispatch table header (hip_api_trace.hpp, checked in: it is
# public) from the dispatch table spec (api/dispatch/hip_api_trace.yaml) when
# it, the API spec or the generator changed; otherwise does nothing.
function(hip_api_trace_generate)
  cmake_parse_arguments(PARSE_ARGV 0 ARG "" "HEADER" "")
  get_filename_component(hip_dir "${_HIP_API_DIR}" ABSOLUTE)
  _hip_api_python(python "dispatch table header")
  if(NOT python)
    return()
  endif()
  set(spec "${hip_dir}/api/dispatch/hip_api_trace.yaml")
  file(GLOB_RECURSE inputs CONFIGURE_DEPENDS
    "${hip_dir}/api/*.yaml" "${hip_dir}/tools/hipapigen/*.py")
  _hip_api_run_if_stale(
    STAMP "hip_api_trace.hpp"
    DESCRIPTION "Generating ${ARG_HEADER} from ${spec}"
    INPUTS ${inputs}
    OUTPUTS "${ARG_HEADER}"
    COMMAND "${python}" "${hip_dir}/tools/hipapigen/hipapigen.py" api-trace "${spec}"
            --header "${ARG_HEADER}"
  )
endfunction()

# Regenerates clr's hip_prof_str.h (checked in: it is public) from the HIP API
# callback ID spec (api/profiling/hip_api_ids.yaml) when it, the API specs or
# the generator changed; otherwise does nothing.
function(hip_prof_str_generate)
  cmake_parse_arguments(PARSE_ARGV 0 ARG "" "HEADER" "")
  get_filename_component(hip_dir "${_HIP_API_DIR}" ABSOLUTE)
  _hip_api_python(python "hip_prof_str.h")
  if(NOT python)
    return()
  endif()
  set(spec "${hip_dir}/api/profiling/hip_api_ids.yaml")
  file(GLOB_RECURSE inputs CONFIGURE_DEPENDS
    "${hip_dir}/api/*.yaml" "${hip_dir}/tools/hipapigen/*.py")
  _hip_api_run_if_stale(
    STAMP "hip_prof_str.h"
    DESCRIPTION "Generating ${ARG_HEADER} from ${spec}"
    INPUTS ${inputs}
    OUTPUTS "${ARG_HEADER}"
    COMMAND "${python}" "${hip_dir}/tools/hipapigen/hipapigen.py" prof-str "${spec}"
            --header "${ARG_HEADER}"
  )
endfunction()

# Regenerates clr's amd_hip_runtime_pt_api.h (checked in: it is public), the
# per-thread default stream variants of the APIs marked `per_thread_stream` in
# the HIP API spec, when the specs or the generator changed; otherwise does
# nothing.
function(hip_pt_api_generate)
  cmake_parse_arguments(PARSE_ARGV 0 ARG "" "HEADER" "")
  get_filename_component(hip_dir "${_HIP_API_DIR}" ABSOLUTE)
  _hip_api_python(python "amd_hip_runtime_pt_api.h")
  if(NOT python)
    return()
  endif()
  set(spec "${hip_dir}/api/hip_runtime_api.yaml")
  file(GLOB_RECURSE inputs CONFIGURE_DEPENDS
    "${hip_dir}/api/*.yaml" "${hip_dir}/tools/hipapigen/*.py")
  _hip_api_run_if_stale(
    STAMP "amd_hip_runtime_pt_api.h"
    DESCRIPTION "Generating ${ARG_HEADER} from ${spec}"
    INPUTS ${inputs}
    OUTPUTS "${ARG_HEADER}"
    COMMAND "${python}" "${hip_dir}/tools/hipapigen/hipapigen.py" pt-api "${spec}"
            --header "${ARG_HEADER}"
  )
endfunction()

# Generates MAP, in the build tree, the version script of the symbols
# libamdhip64 exports: the HIP API functions, in the versions their spec gives
# (`export`), and the runtime's other exports (EXTRA, clr's
# amdhip64_exports.yaml), at configure time, again when they or the generator
# changed. It is not installed, so it is not checked in. Requires Python 3
# with PyYAML.
function(hip_exports_generate)
  cmake_parse_arguments(PARSE_ARGV 0 ARG "" "MAP;EXTRA" "")
  get_filename_component(hip_dir "${_HIP_API_DIR}" ABSOLUTE)
  find_package(Python3 COMPONENTS Interpreter REQUIRED)
  execute_process(
    COMMAND "${Python3_EXECUTABLE}" -c "import yaml"
    RESULT_VARIABLE yaml_missing
    OUTPUT_QUIET ERROR_QUIET
  )
  if(yaml_missing)
    message(FATAL_ERROR "The version script of the HIP runtime is generated from the HIP API "
                        "specs, which requires PyYAML for ${Python3_EXECUTABLE}: pip install pyyaml")
  endif()
  set(python "${Python3_EXECUTABLE}")
  set(spec "${hip_dir}/api/dispatch/hip_api_trace.yaml")
  file(GLOB_RECURSE inputs CONFIGURE_DEPENDS
    "${hip_dir}/api/*.yaml" "${hip_dir}/tools/hipapigen/*.py")
  _hip_api_run_if_stale(
    STAMP "hip_hcc.map"
    DESCRIPTION "Generating ${ARG_MAP} from the HIP API specs and ${ARG_EXTRA}"
    INPUTS ${inputs} "${ARG_EXTRA}"
    OUTPUTS "${ARG_MAP}"
    COMMAND "${python}" "${hip_dir}/tools/hipapigen/hipapigen.py" exports "${spec}"
            --extra "${ARG_EXTRA}" --map "${ARG_MAP}"
  )
endfunction()

# Adds to <target> the build rule that generates, in the build tree,
# hip_api_trace_tables.inc (the declarations of the hip:: implementations and
# the functions that fill the dispatch tables, included by hip_api_trace.cpp)
# and hip_api_entry_points.inc (the exported HIP API functions, which call the
# dispatch tables, included by hip_table_interface.cpp), and puts them on the
# target's include path. It is a build artifact, not checked in: the
# rule re-runs when the specs or the generator change. Requires Python 3 with
# PyYAML.
function(hip_api_trace_add_source target)
  get_filename_component(hip_dir "${_HIP_API_DIR}" ABSOLUTE)
  find_package(Python3 COMPONENTS Interpreter REQUIRED)
  execute_process(
    COMMAND "${Python3_EXECUTABLE}" -c "import yaml"
    RESULT_VARIABLE yaml_missing
    OUTPUT_QUIET ERROR_QUIET
  )
  if(yaml_missing)
    message(FATAL_ERROR "Building ${target} generates its dispatch table code from the HIP API "
                        "specs, which requires PyYAML for ${Python3_EXECUTABLE}: pip install pyyaml")
  endif()
  set(spec "${hip_dir}/api/dispatch/hip_api_trace.yaml")
  file(GLOB_RECURSE inputs CONFIGURE_DEPENDS
    "${hip_dir}/api/*.yaml" "${hip_dir}/tools/hipapigen/*.py")
  set(out_dir "${CMAKE_CURRENT_BINARY_DIR}/hip-api-trace")
  set(source "${out_dir}/hip_api_trace_tables.inc")
  set(entry_points "${out_dir}/hip_api_entry_points.inc")
  set(stamp "${out_dir}/hip_api_trace.stamp")
  # The generator rewrites an .inc only when its content changes, so they are
  # byproducts of a rule stamped on every run: their includers recompile only
  # when the code actually changed.
  add_custom_command(
    OUTPUT "${stamp}"
    BYPRODUCTS "${source}" "${entry_points}"
    COMMAND "${Python3_EXECUTABLE}" "${hip_dir}/tools/hipapigen/hipapigen.py" api-trace "${spec}"
            --source "${source}" --entry-points "${entry_points}"
    COMMAND "${CMAKE_COMMAND}" -E touch "${stamp}"
    DEPENDS ${inputs}
    COMMENT "Generating ${source} and ${entry_points} from ${spec}"
    VERBATIM
  )
  target_sources(${target} PRIVATE "${stamp}")
  set_source_files_properties("${source}" "${entry_points}" "${stamp}"
                              PROPERTIES HEADER_FILE_ONLY ON)
  target_sources(${target} PRIVATE "${source}" "${entry_points}")
  target_include_directories(${target} PRIVATE "${out_dir}")
endfunction()


function(hip_api_include_dir out_var)
  cmake_parse_arguments(PARSE_ARGV 1 ARG "" "OUTPUT_DIR;API_HEADERS_DIR" "")
  if(NOT ARG_OUTPUT_DIR)
    set(ARG_OUTPUT_DIR "${CMAKE_CURRENT_BINARY_DIR}/hip-include")
  endif()
  if(NOT ARG_API_HEADERS_DIR)
    set(ARG_API_HEADERS_DIR "${HIP_API_HEADERS_DIR}")
  endif()
  get_filename_component(hip_dir "${_HIP_API_DIR}" ABSOLUTE)
  get_filename_component(mirror_dir "${ARG_API_HEADERS_DIR}/include/hip" ABSOLUTE)

  if(NOT EXISTS "${mirror_dir}/hip_runtime_api.h")
    message(FATAL_ERROR "${mirror_dir}/hip_runtime_api.h not found; "
                        "set HIP_API_HEADERS_DIR to runtimes/api-headers")
  endif()
  file(GLOB_RECURSE handwritten CONFIGURE_DEPENDS "${hip_dir}/include/*")
  file(GLOB mirrors CONFIGURE_DEPENDS "${mirror_dir}/*.h")
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${handwritten} ${mirrors})

  # file(COPY) skips files that are up to date.
  file(COPY "${hip_dir}/include/" DESTINATION "${ARG_OUTPUT_DIR}")
  file(COPY ${mirrors} DESTINATION "${ARG_OUTPUT_DIR}/hip")
  set(${out_var} "${ARG_OUTPUT_DIR}" PARENT_SCOPE)
endfunction()


# Regenerates rocprofiler-sdk's public HIP headers (checked in: they are
# installed) from the dispatch table spec when it, the API spec or the generator
# changed; otherwise does nothing.
function(hip_rocprofiler_generate)
  cmake_parse_arguments(PARSE_ARGV 0 ARG "" "INCLUDE_DIR" "")
  get_filename_component(hip_dir "${_HIP_API_DIR}" ABSOLUTE)
  _hip_api_python(python "rocprofiler-sdk's HIP headers")
  if(NOT python)
    return()
  endif()
  set(spec "${hip_dir}/api/dispatch/hip_api_trace.yaml")
  file(GLOB_RECURSE inputs CONFIGURE_DEPENDS
    "${hip_dir}/api/*.yaml" "${hip_dir}/tools/hipapigen/*.py")
  set(outputs "")
  foreach(header hip/runtime_api_id.h hip/compiler_api_id.h hip/api_args.h
                 cxx/hip_enum_string.hpp)
    list(APPEND outputs "${ARG_INCLUDE_DIR}/${header}")
  endforeach()
  _hip_api_run_if_stale(
    STAMP "rocprofiler-sdk"
    DESCRIPTION "Generating rocprofiler-sdk's HIP headers in ${ARG_INCLUDE_DIR} from ${spec}"
    INPUTS ${inputs}
    OUTPUTS ${outputs}
    COMMAND "${python}" "${hip_dir}/tools/hipapigen/hipapigen.py" rocprofiler "${spec}"
            --headers "${ARG_INCLUDE_DIR}"
  )
endfunction()

# Adds to <target> the build rule that generates, in the build tree,
# rocprofiler-sdk's per-API tracing definitions (hip_api_info.inc, included by
# hip.def.cpp) and ABI checks (hip_abi.inc, included by abi.cpp) from the
# dispatch table spec, and puts them on the target's include path. Requires
# Python 3 with PyYAML.
function(hip_rocprofiler_add_sources target)
  get_filename_component(hip_dir "${_HIP_API_DIR}" ABSOLUTE)
  find_package(Python3 COMPONENTS Interpreter REQUIRED)
  execute_process(
    COMMAND "${Python3_EXECUTABLE}" -c "import yaml"
    RESULT_VARIABLE yaml_missing
    OUTPUT_QUIET ERROR_QUIET
  )
  if(yaml_missing)
    message(FATAL_ERROR "Building ${target} generates its HIP API tracing code from the HIP API "
                        "specs, which requires PyYAML for ${Python3_EXECUTABLE}: pip install pyyaml")
  endif()
  set(spec "${hip_dir}/api/dispatch/hip_api_trace.yaml")
  file(GLOB_RECURSE inputs CONFIGURE_DEPENDS
    "${hip_dir}/api/*.yaml" "${hip_dir}/tools/hipapigen/*.py")
  set(out_dir "${CMAKE_CURRENT_BINARY_DIR}/hip-api-rocprofiler")
  set(sources "${out_dir}/hip_api_info.inc" "${out_dir}/hip_abi.inc")
  add_custom_command(
    OUTPUT "${out_dir}/rocprofiler.stamp"
    BYPRODUCTS ${sources}
    COMMAND "${Python3_EXECUTABLE}" "${hip_dir}/tools/hipapigen/hipapigen.py" rocprofiler "${spec}"
            --sources "${out_dir}"
    COMMAND "${CMAKE_COMMAND}" -E touch "${out_dir}/rocprofiler.stamp"
    DEPENDS ${inputs}
    COMMENT "Generating rocprofiler-sdk's HIP API tracing code from ${spec}"
    VERBATIM
  )
  target_sources(${target} PRIVATE "${out_dir}/rocprofiler.stamp")
  set_source_files_properties(${sources} "${out_dir}/rocprofiler.stamp"
                              PROPERTIES HEADER_FILE_ONLY ON)
  target_sources(${target} PRIVATE ${sources})
  target_include_directories(${target} PRIVATE "${out_dir}")
endfunction()
