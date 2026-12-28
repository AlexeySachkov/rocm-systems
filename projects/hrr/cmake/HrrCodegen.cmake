# Copyright (c) Advanced Micro Devices, Inc., or its affiliates.
#
# SPDX-License-Identifier: MIT
#
# HRR's generated sources (tools/gen_hrr_api_args.py), from the HIP API specs
# of the HIP project (projects/hip: api/dispatch/hip_api_trace.yaml,
# api/hip_runtime_api.yaml).
#
#   hrr_api_args_generate(HIP_DIR <dir>)
#
# Regenerates the checked-in include/hrr/hrr_api_args.h (it is installed) when
# a spec, the HIP API generator library or HRR's generator changed since the
# last generation; otherwise does nothing. It runs at configure time, and those
# inputs are configure dependencies. Without Python's PyYAML, the checked-in
# header is used as it is.
#
#   hrr_add_generated_source(<target> CAPTURE|PLAYBACK HIP_DIR <dir>
#                            [MANUAL_CAPTURE_SOURCE <file>])
#
# Adds to <target> the build rule that generates hip_capture_generated.cpp
# (amdhip64's capture shims; MANUAL_CAPTURE_SOURCE, the hand-written
# hip_capture.cpp, is checked to define the manual ones) or
# hip_playback_generated.cpp (hrr-playback's handlers) in the build tree, and
# compiles it. They are build artifacts, not checked in. Requires Python 3
# with PyYAML.

include_guard(GLOBAL)

set(_HRR_DIR "${CMAKE_CURRENT_LIST_DIR}/..")

# Inputs of the generator: its own script, and the HIP API specs and generator
# library under <hip_dir>.
function(_hrr_codegen_inputs out_var hip_dir)
  get_filename_component(hrr_dir "${_HRR_DIR}" ABSOLUTE)
  if(NOT EXISTS "${hip_dir}/api/dispatch/hip_api_trace.yaml")
    message(FATAL_ERROR "The HIP API specs were not found in ${hip_dir}: HRR's generated "
                        "sources are generated from projects/hip")
  endif()
  file(GLOB_RECURSE inputs CONFIGURE_DEPENDS
    "${hip_dir}/api/*.yaml" "${hip_dir}/tools/hipapigen/*.py")
  list(APPEND inputs "${hrr_dir}/tools/gen_hrr_api_args.py")
  set(${out_var} ${inputs} PARENT_SCOPE)
endfunction()

function(hrr_api_args_generate)
  cmake_parse_arguments(PARSE_ARGV 0 ARG "" "HIP_DIR" "")
  get_filename_component(hrr_dir "${_HRR_DIR}" ABSOLUTE)
  get_filename_component(hip_dir "${ARG_HIP_DIR}" ABSOLUTE)
  set(header "${hrr_dir}/include/hrr/hrr_api_args.h")
  find_package(Python3 COMPONENTS Interpreter REQUIRED)
  execute_process(
    COMMAND "${Python3_EXECUTABLE}" -c "import yaml"
    RESULT_VARIABLE yaml_missing
    OUTPUT_QUIET ERROR_QUIET
  )
  if(yaml_missing)
    message(WARNING "PyYAML is not available for ${Python3_EXECUTABLE}: using the checked-in "
                    "hrr_api_args.h without regenerating it from the HIP API specs")
    return()
  endif()
  _hrr_codegen_inputs(inputs "${hip_dir}")
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${inputs} "${header}")

  # Regenerate when an input or the header changed since the last run.
  set(stamp "${CMAKE_CURRENT_BINARY_DIR}/hrr-generated/hrr_api_args.stamp")
  set(stale FALSE)
  foreach(file IN LISTS inputs header)
    if(NOT EXISTS "${stamp}" OR "${file}" IS_NEWER_THAN "${stamp}")
      set(stale TRUE)
      break()
    endif()
  endforeach()
  if(NOT stale)
    return()
  endif()
  message(STATUS "Generating ${header} from the HIP API specs")
  execute_process(
    COMMAND "${Python3_EXECUTABLE}" "${hrr_dir}/tools/gen_hrr_api_args.py" --silent
            --hip-dir "${hip_dir}" --output-header "${header}"
    RESULT_VARIABLE failed ERROR_VARIABLE error OUTPUT_VARIABLE output)
  if(failed)
    message(FATAL_ERROR "Generating ${header} failed:\n${output}${error}")
  endif()
  file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/hrr-generated")
  file(TOUCH "${stamp}")
endfunction()

function(hrr_add_generated_source target kind)
  cmake_parse_arguments(PARSE_ARGV 2 ARG "" "HIP_DIR;MANUAL_CAPTURE_SOURCE" "")
  get_filename_component(hrr_dir "${_HRR_DIR}" ABSOLUTE)
  get_filename_component(hip_dir "${ARG_HIP_DIR}" ABSOLUTE)
  find_package(Python3 COMPONENTS Interpreter REQUIRED)
  execute_process(
    COMMAND "${Python3_EXECUTABLE}" -c "import yaml"
    RESULT_VARIABLE yaml_missing
    OUTPUT_QUIET ERROR_QUIET
  )
  if(yaml_missing)
    message(FATAL_ERROR "Building ${target} generates its HRR sources from the HIP API specs, "
                        "which requires PyYAML for ${Python3_EXECUTABLE}: pip install pyyaml")
  endif()
  _hrr_codegen_inputs(inputs "${hip_dir}")
  set(out_dir "${CMAKE_CURRENT_BINARY_DIR}/hrr-generated")
  # The header is generated too (the generator always writes it), into the
  # build tree: the checked-in one is hrr_api_args_generate()'s.
  set(args --silent --hip-dir "${hip_dir}" --output-header "${out_dir}/hrr_api_args.h")
  if(kind STREQUAL "CAPTURE")
    set(source "${out_dir}/hip_capture_generated.cpp")
    list(APPEND args --output-capture "${source}")
    if(ARG_MANUAL_CAPTURE_SOURCE)
      list(APPEND args --check-hrr-coverage --manual-capture-source "${ARG_MANUAL_CAPTURE_SOURCE}")
      list(APPEND inputs "${ARG_MANUAL_CAPTURE_SOURCE}")
    endif()
  elseif(kind STREQUAL "PLAYBACK")
    set(source "${out_dir}/hip_playback_generated.cpp")
    list(APPEND args --output-playback "${source}")
  else()
    message(FATAL_ERROR "hrr_add_generated_source: CAPTURE or PLAYBACK, not ${kind}")
  endif()
  # The generator rewrites a file only when its content changes, so the source
  # is a byproduct of a rule stamped on every run: it recompiles only when the
  # code actually changed.
  set(stamp "${source}.stamp")
  add_custom_command(
    OUTPUT "${stamp}"
    BYPRODUCTS "${source}" "${out_dir}/hrr_api_args.h"
    COMMAND "${Python3_EXECUTABLE}" "${hrr_dir}/tools/gen_hrr_api_args.py" ${args}
    COMMAND "${CMAKE_COMMAND}" -E touch "${stamp}"
    DEPENDS ${inputs}
    COMMENT "Generating ${source} from the HIP API specs"
    VERBATIM
  )
  set_source_files_properties("${stamp}" PROPERTIES HEADER_FILE_ONLY ON)
  target_sources(${target} PRIVATE "${stamp}" "${source}")
endfunction()
