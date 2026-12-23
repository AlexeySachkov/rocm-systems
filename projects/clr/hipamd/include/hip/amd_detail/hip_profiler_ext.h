/*
 * Copyright (c) Advanced Micro Devices, Inc., or its affiliates.
 *
 * SPDX-License-Identifier: MIT
 */

#ifndef HIP_PROFILER_EXT_H
#define HIP_PROFILER_EXT_H

/**
 * @file hip_profiler_ext.h
 *
 * HIP built-in profiling extension — BETA API.
 *
 * This interface is under active development. Structures, function signatures,
 * and enum values may change in future releases without notice.
 * Do not use in production code.
 *
 * Version: 0.1.0
 */

#include <stddef.h>
#include <stdint.h>
#include "hip/hip_runtime_api.h"

// The declarations are generated from the HIP API spec (projects/hip/api) into
// hip_profiler_ext_decls.h.
#include <hip/amd_detail/hip_profiler_ext_decls.h>

// Inline helper: written by hand, it is not part of the HIP API spec (not
// exported by the HIP runtime).
/**
 * @brief Returns non-zero if the copy kind crosses PCIe and uses the SDMA engine.
 *
 * Convenience predicate for callers that want to separate SDMA transfers from
 * device-side blit/compute copies without enumerating every kind individually.
 */
static inline int hipCopyKindIsSDMAExt(HipCopyKindExt kind) {
  return kind == HIP_COPY_KIND_H2D_EXT || kind == HIP_COPY_KIND_H2D_RECT_EXT ||
         kind == HIP_COPY_KIND_H2D_IMAGE_EXT || kind == HIP_COPY_KIND_D2H_EXT ||
         kind == HIP_COPY_KIND_D2H_RECT_EXT || kind == HIP_COPY_KIND_D2H_IMAGE_EXT ||
         kind == HIP_COPY_KIND_BATCH_EXT;
}

#endif /* HIP_PROFILER_EXT_H */
