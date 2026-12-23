/*
 * Copyright (c) Advanced Micro Devices, Inc., or its affiliates.
 *
 * SPDX-License-Identifier: MIT
 */

#ifndef HIP_INCLUDE_HIP_HIP_EXT_H
#define HIP_INCLUDE_HIP_HIP_EXT_H
#include "hip/hip_runtime.h"

#if defined(__cplusplus)
#include <array>
#include <tuple>
#include <type_traits>
#endif

// The C declarations are generated from the HIP API spec (projects/hip/api)
// into hip_ext_decls.h. (hipExtLaunchKernel is declared with the HIP runtime
// API.)
#include <hip/hip_ext_decls.h>

#if defined(__cplusplus)
/**
 * @addtogroup Execution
 * @{
 */

/**
 * @brief Launches kernel with dimention parameters and shared memory on stream
 * with templated kernel and arguments.
 *
 * @param [in] kernel  Kernel to launch.
 * @param [in] numBlocks  const number of blocks.
 * @param [in] dimBlocks  const dimension of a block.
 * @param [in] sharedMemBytes  Amount of dynamic shared memory to allocate for
 * this kernel. HIP-Clang compiler provides support for extern shared
 * declarations.
 * @param [in] stream  Stream where the kernel should be dispatched.
 * May be 0, in which case the default stream is used with associated
 * synchronization rules.
 * @param [in] startEvent  If non-null, specified event will be updated to track
 * the start time of the kernel launch. The event must be created before calling
 * this API.
 * @param [in] stopEvent  If non-null, specified event will be updated to track
 * the stop time of the kernel launch. The event must be created before calling
 * this API.
 * @param [in] flags  The value of hipExtAnyOrderLaunch, signifies if kernel can
 * be launched in any order.
 * @param [in] args  templated kernel arguments.
 *
 */
template <typename... Args, typename F = void (*)(Args...)>
inline void
hipExtLaunchKernelGGL(F kernel, const dim3 &numBlocks, const dim3 &dimBlocks,
                      std::uint32_t sharedMemBytes, hipStream_t stream,
                      hipEvent_t startEvent, hipEvent_t stopEvent,
                      std::uint32_t flags, Args... args) {
  validateArgs(kernel);
  auto k = reinterpret_cast<void *>(kernel);

  if constexpr (std::is_same_v<F, void (*)(Args...)>) {
    std::array<void *, sizeof...(Args)> ptrArgsArr{
        static_cast<void *>(&args)...};
    hipExtLaunchKernel(k, numBlocks, dimBlocks, ptrArgsArr.data(),
                       sharedMemBytes, stream, startEvent, stopEvent,
                       (int)flags);
  } else {
    auto formals = validateArgsCountType(kernel, args...);
    auto ptrArgsArr = pArgs(formals);
    hipExtLaunchKernel(k, numBlocks, dimBlocks, ptrArgsArr.data(),
                       sharedMemBytes, stream, startEvent, stopEvent,
                       (int)flags);
  }
}

// doxygen end Execution
/**
 * @}
 */
#endif // defined(__cplusplus)
#endif // #iidef HIP_INCLUDE_HIP_HIP_EXT_H
