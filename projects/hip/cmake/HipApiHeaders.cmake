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
#   hip_api_headers_generate([API_HEADERS_DIR <dir>])
#
# Regenerates the mirrors when a spec, the generator or a mirror changed since
# the last generation; otherwise does nothing. It runs at configure time, and the specs and the
# generator are configure dependencies: after editing a spec, the next build
# re-runs CMake, which regenerates the mirror before anything is compiled.
# A mirror is rewritten only if its content changes. Requires Python 3 with
# PyYAML; without it, or without runtimes/api-headers (detached checkout),
# the checked-in mirrors are used as they are.

include_guard(GLOBAL)

set(_HIP_API_DIR "${CMAKE_CURRENT_LIST_DIR}/..")

set(HIP_API_HEADERS_DIR "${_HIP_API_DIR}/../../runtimes/api-headers"
    CACHE PATH "Source directory of runtimes/api-headers (holds the generated HIP headers)")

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

  find_package(Python3 COMPONENTS Interpreter REQUIRED)
  execute_process(
    COMMAND "${Python3_EXECUTABLE}" -c "import yaml"
    RESULT_VARIABLE yaml_missing
    OUTPUT_QUIET ERROR_QUIET
  )
  if(yaml_missing)
    message(WARNING "PyYAML is not available for ${Python3_EXECUTABLE}: "
                    "using the checked-in headers in ${mirror_dir} without "
                    "regenerating them from the HIP API specs")
    return()
  endif()

  set(generator "${hip_dir}/tools/hipapigen/hipapigen.py")
  file(GLOB_RECURSE inputs CONFIGURE_DEPENDS
    "${hip_dir}/api/*.yaml" "${hip_dir}/tools/hipapigen/*.py")
  # The HIP runtime API spec generates the headers that hip_runtime_api.h
  # includes (the declarations shared by all platforms, and the API that the
  # HIP runtime implements), and those that the other hand-written HIP
  # headers include, one per spec file (--part). The runtime compilation API
  # spec generates the header that hiprtc.h includes.
  set(spec "${hip_dir}/api/hip_runtime_api.yaml")
  set(rtc_spec "${hip_dir}/api/hiprtc.yaml")
  set(types "${mirror_dir}/hip_runtime_api_types.h")
  set(decls "${mirror_dir}/hip_runtime_api_decls.h")
  set(rtc_decls "${mirror_dir}/hiprtc_decls.h")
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
  set(mirrors "${types}" "${decls}" "${rtc_decls}")
  set(part_args "")
  foreach(part IN LISTS parts)
    string(REGEX REPLACE "^[^=]*=" "" header "${part}")
    list(APPEND mirrors "${header}")
    list(APPEND part_args "--part=${part}")
  endforeach()
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${inputs} ${mirrors})

  # The stamp records the last generation; regenerate if a spec, the
  # generator or a mirror (e.g. edited by hand) changed since.
  set(stamp "${CMAKE_CURRENT_BINARY_DIR}/hip-api-headers/hip_runtime_api.stamp")
  set(stale FALSE)
  foreach(input IN LISTS inputs mirrors)
    if(NOT EXISTS "${stamp}" OR "${input}" IS_NEWER_THAN "${stamp}")
      set(stale TRUE)
      break()
    endif()
  endforeach()
  if(NOT stale)
    return()
  endif()
  message(STATUS "Generating the HIP API headers from ${spec} and ${rtc_spec}")
  execute_process(
    COMMAND "${Python3_EXECUTABLE}" "${generator}" header "${spec}"
            --shared-output "${types}" -o "${decls}" ${part_args}
    RESULT_VARIABLE failed
    ERROR_VARIABLE error
  )
  if(NOT failed)
    execute_process(
      COMMAND "${Python3_EXECUTABLE}" "${generator}" header "${rtc_spec}" -o "${rtc_decls}"
      RESULT_VARIABLE failed
      ERROR_VARIABLE error
    )
  endif()
  if(failed)
    message(FATAL_ERROR "Generating the HIP API headers from the HIP API specs failed:\n${error}")
  endif()
  file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/hip-api-headers")
  file(TOUCH "${stamp}")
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
