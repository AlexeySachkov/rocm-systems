/*
 * Copyright (c) Advanced Micro Devices, Inc., or its affiliates.
 *
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include <hip/hip_common.h>
#include <hip/linker_types.h>

#if !defined(__HIP_PLATFORM_AMD__) && defined(__HIP_PLATFORM_NVIDIA__)
#include <hip/nvidia_detail/nvidia_hiprtc.h>
#elif defined(__HIP_PLATFORM_AMD__) && !defined(__HIP_PLATFORM_NVIDIA__)

#ifdef __cplusplus
#include <cstdlib>
#else
#include <stdlib.h>
#endif

#if !defined(_WIN32)
#pragma GCC visibility push(default)
#endif

// The declarations are generated from the HIP runtime compilation API spec
// (projects/hip/api/hiprtc.yaml) into hiprtc_decls.h.
#include <hip/hiprtc_decls.h>

#if !defined(_WIN32)
#pragma GCC visibility pop
#endif

#else
#error("Must define exactly one of __HIP_PLATFORM_AMD__ or __HIP_PLATFORM_NVIDIA__");
#endif
