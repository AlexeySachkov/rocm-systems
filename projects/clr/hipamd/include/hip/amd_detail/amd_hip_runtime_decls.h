/*
 * Copyright (c) Advanced Micro Devices, Inc., or its affiliates.
 *
 * SPDX-License-Identifier: MIT
 */

/**
 * @file amd_hip_runtime_decls.h
 *
 * @brief Declarations of the HIP API: Debugger.
 */

// WARNING: This file is generated from the HIP API spec (projects/hip/api/hip_runtime_api.yaml).
// Do not edit it by hand: edit the spec and run projects/hip/tools/hipapigen/hipapigen.py.

#ifndef HIP_INCLUDE_HIP_AMD_HIP_RUNTIME_DECLS_H
#define HIP_INCLUDE_HIP_AMD_HIP_RUNTIME_DECLS_H

#ifdef __cplusplus
extern "C" {
#endif
/**
 * @brief Query the installed library build name.
 *
 * @returns Returns a string describing the build version of the library. The string is owned by the
 * library.
 *
 * This function can be used even when the library is not initialized.
 */
const char* amd_dbgapi_get_build_name(void);

/**
 * @brief Query the installed library git hash.
 *
 * @returns Returns git hash of the library.
 *
 * This function can be used even when the library is not initialized.
 */
const char* amd_dbgapi_get_git_hash(void);

/**
 * @brief Query the installed library build ID.
 *
 * @returns Returns build ID of the library.
 *
 * This function can be used even when the library is not initialized.
 */
size_t amd_dbgapi_get_build_id(void);
#ifdef __cplusplus
}
#endif

#endif
