/*
 * Copyright (c) Advanced Micro Devices, Inc., or its affiliates.
 *
 * SPDX-License-Identifier: MIT
 */

/**
 * @file amd_channel_descriptor_decls.h
 *
 * @brief Declarations of the HIP API: Channel descriptors.
 */

// WARNING: This file is generated from the HIP API spec (projects/hip/api/hip_runtime_api.yaml).
// Do not edit it by hand: edit the spec and run projects/hip/tools/hipapigen/hipapigen.py.

#ifndef HIP_INCLUDE_HIP_AMD_CHANNEL_DESCRIPTOR_DECLS_H
#define HIP_INCLUDE_HIP_AMD_CHANNEL_DESCRIPTOR_DECLS_H

#ifdef __cplusplus
extern "C" {
#endif
hipChannelFormatDesc hipCreateChannelDesc(int x, int y, int z, int w, hipChannelFormatKind f);
#ifdef __cplusplus
}
#endif

#endif
