/*
 * Copyright (c) Advanced Micro Devices, Inc., or its affiliates.
 *
 * SPDX-License-Identifier: MIT
 */

/**
 *  @file  surface_types.h
 *  @brief Defines surface types for HIP runtime.
 */

#ifndef HIP_INCLUDE_HIP_SURFACE_TYPES_H
#define HIP_INCLUDE_HIP_SURFACE_TYPES_H

#if defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wreserved-identifier"
#endif

#if !defined(__HIPCC_RTC__)
#include <hip/driver_types.h>
#endif

// The declarations are generated from the HIP API spec (projects/hip/api) into
// surface_types_decls.h.
// hiprtc's builtin header has the text of this header, after that of the
// generated one (clr's hiprtc CMakeLists.txt), and no files to include.
#ifndef HIP_INCLUDE_HIP_SURFACE_TYPES_DECLS_H
#include <hip/surface_types_decls.h>
#endif

#if defined(__clang__)
#pragma clang diagnostic pop
#endif

#endif /* !HIP_INCLUDE_HIP_SURFACE_TYPES_H */
