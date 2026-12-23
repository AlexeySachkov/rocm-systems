/*
 * Copyright (c) Advanced Micro Devices, Inc., or its affiliates.
 *
 * SPDX-License-Identifier: MIT
 */

/**
 * @file hip_ext_decls.h
 *
 * @brief Declarations of the HIP API: Execution Control.
 */

// WARNING: This file is generated from the HIP API spec (projects/hip/api/hip_runtime_api.yaml).
// Do not edit it by hand: edit the spec and run projects/hip/tools/hipapigen/hipapigen.py.

#ifndef HIP_INCLUDE_HIP_HIP_EXT_DECLS_H
#define HIP_INCLUDE_HIP_HIP_EXT_DECLS_H

/**
 * @addtogroup Execution Execution Control
 * @{
 */
#ifdef __cplusplus
extern "C" {
#endif
/**
 * @brief Launches kernel with parameters and shared memory on stream with arguments passed to
 * kernel params or extra arguments.
 *
 * @param [in] f Kernel to launch.
 * @param [in] globalWorkSizeX X grid dimension specified in work-items.
 * @param [in] globalWorkSizeY Y grid dimension specified in work-items.
 * @param [in] globalWorkSizeZ Z grid dimension specified in work-items.
 * @param [in] localWorkSizeX X block dimension specified in work-items.
 * @param [in] localWorkSizeY Y block dimension specified in work-items.
 * @param [in] localWorkSizeZ Z block dimension specified in work-items.
 * @param [in] sharedMemBytes Amount of dynamic shared memory to allocate for this kernel. HIP-Clang
 * compiler provides support for extern shared declarations.
 * @param [in] hStream Stream where the kernel should be dispatched. May be 0, in which case the
 * default stream is used with associated synchronization rules.
 * @param [in] kernelParams pointer to kernel parameters.
 * @param [in] extra Pointer to kernel arguments. These are passed directly to the kernel and must
 * be in the memory layout and alignment expected by the kernel. All passed arguments must be
 * naturally aligned according to their type. The memory address of each argument should be a
 * multiple of its size in bytes. Please refer to hip_porting_driver_api.md for sample usage.
 * @param [in] startEvent If non-null, specified event will be updated to track the start time of
 * the kernel launch. The event must be created before calling this API.
 * @param [in] stopEvent If non-null, specified event will be updated to track the stop time of the
 * kernel launch. The event must be created before calling this API.
 * @param [in] flags The value of hipExtAnyOrderLaunch, signifies if kernel can be launched in any
 * order.
 *
 * @returns #hipSuccess, #hipInvalidDeviceId, #hipErrorNotInitialized, #hipErrorInvalidValue.
 *
 * HIP/ROCm actually updates the start event when the associated kernel completes.
 * Currently, timing between startEvent and stopEvent does not include the time it takes to perform
 * a system scope release/cache flush - only the time it takes to issues writes to cache.
 *
 * @note For this HIP API, the flag 'hipExtAnyOrderLaunch' is not supported on AMD GFX9xx boards.
 */
hipError_t hipExtModuleLaunchKernel(hipFunction_t f, uint32_t globalWorkSizeX,
                                    uint32_t globalWorkSizeY, uint32_t globalWorkSizeZ,
                                    uint32_t localWorkSizeX, uint32_t localWorkSizeY,
                                    uint32_t localWorkSizeZ, size_t sharedMemBytes,
                                    hipStream_t hStream, void** kernelParams, void** extra,
                                    hipEvent_t startEvent __dparm(NULL),
                                    hipEvent_t stopEvent __dparm(NULL), uint32_t flags __dparm(0));

/**
 * @brief This HIP API is deprecated, please use hipExtModuleLaunchKernel() instead. [Deprecated]
 */
HIP_DEPRECATED("use hipExtModuleLaunchKernel instead")
hipError_t hipHccModuleLaunchKernel(hipFunction_t f, uint32_t globalWorkSizeX,
                                    uint32_t globalWorkSizeY, uint32_t globalWorkSizeZ,
                                    uint32_t localWorkSizeX, uint32_t localWorkSizeY,
                                    uint32_t localWorkSizeZ, size_t sharedMemBytes,
                                    hipStream_t hStream, void** kernelParams, void** extra,
                                    hipEvent_t startEvent __dparm(NULL),
                                    hipEvent_t stopEvent __dparm(NULL));
#ifdef __cplusplus
}
#endif

/**
 * @}
 */

#endif
