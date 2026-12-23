// MIT License
//
// Copyright (c) Advanced Micro Devices, Inc., or its affiliates.
//
// SPDX-License-Identifier: MIT

// WARNING: This file is generated from the HIP API specs
// (projects/hip/api/dispatch/hip_api_trace.yaml and the API spec).
// Do not edit it by hand: edit the specs and run projects/hip/tools/hipapigen/hipapigen.py.

// clang-format off

#pragma once

/**
 * @brief ROCProfiler enumeration of HIP Compiler API tracing operations
 */
typedef enum rocprofiler_hip_compiler_api_id_t  // NOLINT(performance-enum-size)
{
    ROCPROFILER_HIP_COMPILER_API_ID_NONE = -1,
    ROCPROFILER_HIP_COMPILER_API_ID___hipPopCallConfiguration = 0,
    ROCPROFILER_HIP_COMPILER_API_ID___hipPushCallConfiguration,
    ROCPROFILER_HIP_COMPILER_API_ID___hipRegisterFatBinary,
    ROCPROFILER_HIP_COMPILER_API_ID___hipRegisterFunction,
    ROCPROFILER_HIP_COMPILER_API_ID___hipRegisterManagedVar,
    ROCPROFILER_HIP_COMPILER_API_ID___hipRegisterSurface,
    ROCPROFILER_HIP_COMPILER_API_ID___hipRegisterTexture,
    ROCPROFILER_HIP_COMPILER_API_ID___hipRegisterVar,
    ROCPROFILER_HIP_COMPILER_API_ID___hipUnregisterFatBinary,
    ROCPROFILER_HIP_COMPILER_API_ID_LAST,
} rocprofiler_hip_compiler_api_id_t;
// clang-format on
