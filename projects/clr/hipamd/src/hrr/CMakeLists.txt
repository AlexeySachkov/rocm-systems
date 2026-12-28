# HRR In-Tree Capture Layer
# Adds capture source files to the amdhip64 target.
# No separate library — capture is compiled into amdhip64 directly.
#
# The capture shims (hip_capture_generated.cpp) are generated from the HIP API
# specs in the build tree, and the checked-in HRR wire format header
# (projects/hrr/include/hrr/hrr_api_args.h) is regenerated when the specs change
# (projects/hrr/cmake/HrrCodegen.cmake).
set(HRR_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../../../hrr")
include("${HRR_SOURCE_DIR}/cmake/HrrCodegen.cmake")
hrr_api_args_generate(HIP_DIR "${HIP_COMMON_DIR}")
hrr_add_generated_source(amdhip64 CAPTURE
  HIP_DIR "${HIP_COMMON_DIR}"
  MANUAL_CAPTURE_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/hip_capture.cpp")

target_sources(amdhip64 PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/hip_capture.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/hip_capture_metadata.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/hip_capture_scrub.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/hip_capture_writer.cpp
)

# Capture headers live here; the shared HRR archive wire format now lives in
# projects/hrr/include and is included as "hrr/hrr_api_args.h".
# Playback tools (hrr-playback, hrr_reader) now live in projects/hrr.
target_include_directories(amdhip64 PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${HRR_SOURCE_DIR}/include
)
