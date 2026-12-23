/*
 * Copyright (c) Advanced Micro Devices, Inc., or its affiliates.
 *
 * SPDX-License-Identifier: MIT
 */

#ifndef HIP_INCLUDE_HIP_DRIVER_TYPES_H
#define HIP_INCLUDE_HIP_DRIVER_TYPES_H

#if !defined(__HIPCC_RTC__)
#include <hip/hip_common.h>
#if __cplusplus
#include <cstdlib>
#else
#include <stdlib.h> // size_t
#endif
#endif

#if !defined(__HIP_PLATFORM_AMD__) && defined(__HIP_PLATFORM_NVIDIA__)
#include <driver_types.h>
#elif defined(__HIP_PLATFORM_AMD__) && !defined(__HIP_PLATFORM_NVIDIA__)
// The declarations are generated from the HIP API spec (projects/hip/api) into
// driver_types_decls.h.
// hiprtc's builtin header has the text of this header, after that of the
// generated one (clr's hiprtc CMakeLists.txt), and no files to include.
#ifndef HIP_INCLUDE_HIP_DRIVER_TYPES_DECLS_H
#include <hip/driver_types_decls.h>
#endif
#else
#error("Must define exactly one of __HIP_PLATFORM_AMD__ or __HIP_PLATFORM_NVIDIA__");
#endif
#endif
