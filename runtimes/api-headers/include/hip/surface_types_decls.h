/*
 * Copyright (c) Advanced Micro Devices, Inc., or its affiliates.
 *
 * SPDX-License-Identifier: MIT
 */

/**
 * @file surface_types_decls.h
 *
 * @brief Declarations of the HIP API: Surface types.
 */

// WARNING: This file is generated from the HIP API spec (projects/hip/api/hip_runtime_api.yaml).
// Do not edit it by hand: edit the spec and run projects/hip/tools/hipapigen/hipapigen.py.

#ifndef HIP_INCLUDE_HIP_SURFACE_TYPES_DECLS_H
#define HIP_INCLUDE_HIP_SURFACE_TYPES_DECLS_H

/**
 * @brief An opaque value that represents a hip surface object
 */
typedef struct __hip_surface* hipSurfaceObject_t;

/**
 * @brief hip surface reference
 */
struct surfaceReference {
  hipSurfaceObject_t surfaceObject;
};

/**
 * @brief hip surface boundary modes
 */
enum hipSurfaceBoundaryMode {
  hipBoundaryModeZero = 0,
  hipBoundaryModeTrap = 1,
  hipBoundaryModeClamp = 2
};

#endif
