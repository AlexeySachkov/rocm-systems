/*
 * Copyright (c) Advanced Micro Devices, Inc., or its affiliates.
 *
 * SPDX-License-Identifier: MIT
 */

/**
 * @file hip_runtime_prof_decls.h
 *
 * @brief Declarations of the HIP API: Activity names.
 */

// WARNING: This file is generated from the HIP API spec (projects/hip/api/hip_runtime_api.yaml).
// Do not edit it by hand: edit the spec and run projects/hip/tools/hipapigen/hipapigen.py.

#ifndef HIP_INCLUDE_HIP_HIP_RUNTIME_PROF_DECLS_H
#define HIP_INCLUDE_HIP_HIP_RUNTIME_PROF_DECLS_H

#ifdef __cplusplus
extern "C" {
#endif
enum HipVdiOpId {
  kHipVdiOpIdDispatch = 0,
  kHipVdiOpIdCopy = 1,
  kHipVdiOpIdBarrier = 2,
  kHipVdiOpIdNumber = 3
};

enum HipVdiCommandKind {
  kHipVdiCommandKernel = 0x11F0,
  kHipVdiCommandTask = 0x11F1,
  kHipVdiMemcpyDeviceToHost = 0x11F3,
  kHipHipVdiMemcpyHostToDevice = 0x11F4,
  kHipVdiMemcpyDeviceToDevice = 0x11F5,
  kHipVidMemcpyDeviceToHostRect = 0x1201,
  kHipVdiMemcpyHostToDeviceRect = 0x1202,
  kHipVdiMemcpyDeviceToDeviceRect = 0x1203,
  kHipVdiFillMemory = 0x1207
};

/**
 * @brief Returns the description string for the operation kind
 *
 * @param [in] id Command kind id (@see HipVdiCommandKind)
 *
 * @returns A pointer to a const string with the command description
 */
const char* hipGetCmdName(uint32_t id);
#ifdef __cplusplus
}
#endif

#endif
