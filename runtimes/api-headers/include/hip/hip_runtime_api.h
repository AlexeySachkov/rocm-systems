/*
 * Copyright (c) Advanced Micro Devices, Inc., or its affiliates.
 *
 * SPDX-License-Identifier: MIT
 */

/**
 * @file hip_runtime_api.h
 *
 * @brief Defines the API signatures for HIP runtime. This file can be compiled
 * with a standard compiler.
 */

// The declarations are generated from the HIP API spec (projects/hip/api) into
// hip_runtime_api_types.h and hip_runtime_api_decls.h. This header, written by
// hand, puts them together with the headers they depend on and the C++
// wrappers (hip_runtime_api_cxx.h), and selects the platform.

#ifndef HIP_INCLUDE_HIP_HIP_RUNTIME_API_H
#define HIP_INCLUDE_HIP_HIP_RUNTIME_API_H

// size_t, uint64_t, UINT_MAX, ...; std::forward (C++ wrappers).
#ifdef __cplusplus
#include <climits>
#include <cstdint>
#include <cstdlib>
#include <utility>
#else
#include <limits.h>
#include <stdint.h>
#include <stdlib.h>
#endif

// HIP_VERSION_MAJOR, HIP_VERSION_MINOR, ...
#include <hip/hip_version.h>
// The platform macros (__HIP_PLATFORM_AMD__, ...), HIP_API_VERSION and
// HIP_TARGET_API_VERSION (which selects the versioned APIs).
#include <hip/hip_common.h>
// hipJitOption, hipJitInputType, ... (hipLink* APIs).
#include <hip/linker_types.h>

#if HIP_TARGET_API_VERSION > HIP_API_VERSION
#error "HIP_TARGET_API_VERSION is newer than the installed HIP headers"
#endif

// Legacy error constants, not part of the HIP API spec. Nothing in HIP uses
// them, and only HIP_SUCCESS and HIP_ERROR_INVALID_VALUE match their hipError_t
// counterparts (hipErrorNotInitialized is 3, hipErrorLaunchOutOfResources 701).
// TODO: deprecate them, then remove them; use hipError_t instead.
enum {
  HIP_SUCCESS = 0,
  HIP_ERROR_INVALID_VALUE,
  HIP_ERROR_NOT_INITIALIZED,
  HIP_ERROR_LAUNCH_OUT_OF_RESOURCES
};

// Declarations shared by all platforms: hipError_t, hipDeviceProp_t,
// hipMemoryType, ... The headers below need them.
#include <hip/hip_runtime_api_types.h>

#if HIP_TARGET_API_VERSION < 600
// hipDeviceProp_tR0000 (hipDeviceProp_t before HIP 6.0).
#include <hip/hip_deprecated.h>
#endif

#if defined(__HIP_PLATFORM_AMD__) && !defined(__HIP_PLATFORM_NVIDIA__)
// __host__, __device__, ...
#include <hip/amd_detail/host_defines.h>
// hipArray_t, hipChannelFormatDesc, hipMemcpy3DParms, ...
#include <hip/driver_types.h>
// textureReference, hipTextureObject_t, ...
#include <hip/texture_types.h>
// hipSurfaceObject_t, ...
#include <hip/surface_types.h>
#elif !defined(__HIP_PLATFORM_AMD__) && defined(__HIP_PLATFORM_NVIDIA__)
// The HIP API implemented on top of CUDA, in place of
// hip_runtime_api_decls.h.
#include "hip/nvidia_detail/nvidia_hip_runtime_api.h"
#else
#error "Define exactly one of __HIP_PLATFORM_AMD__ or __HIP_PLATFORM_NVIDIA__"
#endif

// The HIP runtime exports the API with default visibility: declare it so, also
// in code built with -fvisibility=hidden.
#ifdef __GNUC__
#pragma GCC visibility push(default)
#endif
#if defined(__HIP_PLATFORM_AMD__) && !defined(__HIP_PLATFORM_NVIDIA__)
// The HIP API that the HIP runtime implements.
#include <hip/hip_runtime_api_decls.h>
#endif
// C++ wrappers: templates and overloads (not part of the ABI).
#include <hip/hip_runtime_api_cxx.h>
#ifdef __GNUC__
#pragma GCC visibility pop
#endif

#endif

// Per-thread default stream variants (*_spt) of the APIs above.
#include <hip/amd_detail/amd_hip_runtime_pt_api.h>

#if USE_PROF_API
// Profiling and tracing support of the HIP runtime (API IDs, argument structs).
#include <hip/amd_detail/hip_prof_str.h>
#endif
