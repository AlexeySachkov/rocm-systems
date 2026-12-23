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
  cmake_parse_arguments(PARSE_ARGV 0 ARG "" "API_HEADERS_DIR" "")
  if(NOT ARG_API_HEADERS_DIR)
    set(ARG_API_HEADERS_DIR "${HIP_API_HEADERS_DIR}")
  endif()
  get_filename_component(hip_dir "${_HIP_API_DIR}" ABSOLUTE)
  get_filename_component(mirror_dir "${ARG_API_HEADERS_DIR}/include/hip" ABSOLUTE)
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
  # includes: the declarations shared by all platforms, and the API that the
  # HIP runtime implements.
  set(spec "${hip_dir}/api/hip_runtime_api.yaml")
  set(types "${mirror_dir}/hip_runtime_api_types.h")
  set(decls "${mirror_dir}/hip_runtime_api_decls.h")
  set(mirrors "${types}" "${decls}")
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
  message(STATUS "Generating ${types} and ${decls} from ${spec}")
  execute_process(
    COMMAND "${Python3_EXECUTABLE}" "${generator}" header "${spec}"
            --shared-output "${types}" -o "${decls}"
    RESULT_VARIABLE failed
    ERROR_VARIABLE error
  )
  if(failed)
    message(FATAL_ERROR "Generating the HIP runtime API headers from ${spec} failed:\n${error}")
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
