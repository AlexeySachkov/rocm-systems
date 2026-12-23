/*
 * Copyright (c) Advanced Micro Devices, Inc., or its affiliates.
 *
 * SPDX-License-Identifier: MIT
 */

/**
 * @file hip_runtime_api_cxx.h
 *
 * @brief C++ wrappers of the HIP runtime API: templates and overloads.
 */

// C++ conveniences on top of the HIP runtime API: templates and overloads
// that are defined here, in the header. They are not part of the ABI, so they
// are not in the HIP API spec. Included by hip_runtime_api.h, after the
// declarations of the API.

#ifndef HIP_INCLUDE_HIP_HIP_RUNTIME_API_CXX_H
#define HIP_INCLUDE_HIP_HIP_RUNTIME_API_CXX_H

#ifdef __cplusplus
#if defined(__HIP_PLATFORM_AMD__) && !defined(__HIP_PLATFORM_NVIDIA__)
// Left over from the HCC runtime, which defined it: the HIP runtime no longer
// does (nor exports it), so calling it fails to link. Its only user,
// amd_detail/functional_grid_launch.hpp, is not included anywhere.
// TODO: remove it.
namespace hip_impl {
hipError_t hip_init(void);
}

/**
 * @addtogroup API
 * @{
 */
#if defined(__clang__) && defined(__HIP__)
template <typename T>
static __host__ inline hipError_t
hipOccupancyMaxPotentialBlockSize(int *gridSize, int *blockSize, T f,
                                  size_t dynSharedMemPerBlk = 0,
                                  int blockSizeLimit = 0) {
  return hipOccupancyMaxPotentialBlockSize(gridSize, blockSize,
                                           reinterpret_cast<const void *>(f),
                                           dynSharedMemPerBlk, blockSizeLimit);
}

template <typename T>
static __host__ inline hipError_t hipOccupancyMaxPotentialBlockSizeWithFlags(
    int *gridSize, int *blockSize, T f, size_t dynSharedMemPerBlk = 0,
    int blockSizeLimit = 0, unsigned int flags = 0) {
  (void)flags;
  return hipOccupancyMaxPotentialBlockSize(gridSize, blockSize,
                                           reinterpret_cast<const void *>(f),
                                           dynSharedMemPerBlk, blockSizeLimit);
}
#endif

/**
 * @brief Gets the address of a symbol.
 *
 * @param [out] devPtr - Returns device pointer associated with symbol.
 * @param [in] symbol - Device symbol.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * @ingroup Memory
 */
template <typename T>
hipError_t hipGetSymbolAddress(void **devPtr, const T &symbol) {
  return ::hipGetSymbolAddress(devPtr, (const void *)&symbol);
}

/**
 * @brief Gets the size of a symbol.
 *
 * @param [out] size - Returns the size of a symbol.
 * @param [in] symbol - Device symbol address.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * @ingroup Memory
 */
template <typename T>
hipError_t hipGetSymbolSize(size_t *size, const T &symbol) {
  return ::hipGetSymbolSize(size, (const void *)&symbol);
}

/**
 * @brief Copies data to the given symbol on the device.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidMemcpyDirection
 * @retval #hipErrorInvalidValue
 *
 * @see hipMemcpyToSymbol
 *
 * @ingroup Memory
 */
template <typename T>
hipError_t hipMemcpyToSymbol(const T &symbol, const void *src, size_t sizeBytes,
                             size_t offset = 0,
                             hipMemcpyKind kind = hipMemcpyHostToDevice) {
  return ::hipMemcpyToSymbol((const void *)&symbol, src, sizeBytes, offset,
                             kind);
}

/**
 * @brief Copies data to the given symbol on the device asynchronously on the
 * stream.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidMemcpyDirection
 * @retval #hipErrorInvalidValue
 *
 * @see hipMemcpyToSymbolAsync
 *
 * @ingroup Memory
 */
template <typename T>
hipError_t hipMemcpyToSymbolAsync(const T &symbol, const void *src,
                                  size_t sizeBytes, size_t offset,
                                  hipMemcpyKind kind, hipStream_t stream = 0) {
  return ::hipMemcpyToSymbolAsync((const void *)&symbol, src, sizeBytes, offset,
                                  kind, stream);
}

/**
 * @brief Copies data from the given symbol on the device.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidMemcpyDirection
 * @retval #hipErrorInvalidValue
 *
 * @see hipMemcpyFromSymbol
 *
 * @ingroup Memory
 */
template <typename T>
hipError_t hipMemcpyFromSymbol(void *dst, const T &symbol, size_t sizeBytes,
                               size_t offset = 0,
                               hipMemcpyKind kind = hipMemcpyDeviceToHost) {
  return ::hipMemcpyFromSymbol(dst, (const void *)&symbol, sizeBytes, offset,
                               kind);
}

/**
 * @brief Copies data from the given symbol on the device asynchronously on the
 * stream.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidMemcpyDirection
 * @retval #hipErrorInvalidValue
 *
 * @see hipMemcpyFromSymbolAsync
 *
 * @ingroup Memory
 */
template <typename T>
hipError_t hipMemcpyFromSymbolAsync(void *dst, const T &symbol,
                                    size_t sizeBytes, size_t offset,
                                    hipMemcpyKind kind,
                                    hipStream_t stream = 0) {
  return ::hipMemcpyFromSymbolAsync(dst, (const void *)&symbol, sizeBytes,
                                    offset, kind, stream);
}

/**
 * @brief Returns occupancy for a kernel function.
 *
 * @param [out] numBlocks - Pointer of occupancy in number of blocks.
 * @param [in] f - The kernel function to launch on the device.
 * @param [in] blockSize - The block size as kernel launched.
 * @param [in] dynSharedMemPerBlk - Dynamic shared memory in bytes per block.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * @ingroup Occupancy
 */
template <class T>
inline hipError_t
hipOccupancyMaxActiveBlocksPerMultiprocessor(int *numBlocks, T f, int blockSize,
                                             size_t dynSharedMemPerBlk) {
  return hipOccupancyMaxActiveBlocksPerMultiprocessor(
      numBlocks, reinterpret_cast<const void *>(f), blockSize,
      dynSharedMemPerBlk);
}

/**
 * @brief Returns occupancy for a device function with the specified flags.
 *
 * @param [out] numBlocks - Pointer of occupancy in number of blocks.
 * @param [in] f - The kernel function to launch on the device.
 * @param [in] blockSize - The block size as kernel launched.
 * @param [in] dynSharedMemPerBlk - Dynamic shared memory in bytes per block.
 * @param [in] flags - Flag to handle the behavior for the occupancy calculator.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * @ingroup Occupancy
 */
template <class T>
inline hipError_t hipOccupancyMaxActiveBlocksPerMultiprocessorWithFlags(
    int *numBlocks, T f, int blockSize, size_t dynSharedMemPerBlk,
    unsigned int flags) {
  return hipOccupancyMaxActiveBlocksPerMultiprocessorWithFlags(
      numBlocks, reinterpret_cast<const void *>(f), blockSize,
      dynSharedMemPerBlk, flags);
}

/**
 * @brief Returns grid and block size that achieves maximum potential occupancy
 * for a device function
 *
 * @param [out] min_grid_size minimum grid size needed to achieve the best
 * potential occupancy
 * @param [out] block_size block size required for the best potential occupancy
 * @param [in] func device function symbol
 * @param [in] block_size_to_dynamic_smem_size - a unary function/functor that
 * takes block size, and returns the size, in bytes, of dynamic shared memory
 * needed for a block
 * @param [in] block_size_limit the maximum block size \p func is designed to
 * work with. 0 means no limit.
 * @param [in] flags reserved
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDevice
 * @retval #hipErrorInvalidDeviceFunction
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorUnknown
 *
 * @ingroup Occupancy Returns in \p *min_grid_size and \p *block_size a
 * suggested grid / block size pair that achieves the best potential occupancy
 * (i.e. the maximum number of active warps on the current device with the
 * smallest number of blocks for a particular function).
 */
template <typename UnaryFunction, class T>
static __host__ inline hipError_t
hipOccupancyMaxPotentialBlockSizeVariableSMemWithFlags(
    int *min_grid_size, int *block_size, T func,
    UnaryFunction block_size_to_dynamic_smem_size, int block_size_limit = 0,
    unsigned int flags = 0) {
  if (min_grid_size == nullptr || block_size == nullptr ||
      reinterpret_cast<const void *>(func) == nullptr) {
    return hipErrorInvalidValue;
  }

  int dev;
  hipError_t status;
  if ((status = hipGetDevice(&dev)) != hipSuccess) {
    return status;
  }

  int max_threads_per_cu;
  if ((status = hipDeviceGetAttribute(
           &max_threads_per_cu, hipDeviceAttributeMaxThreadsPerMultiProcessor,
           dev)) != hipSuccess) {
    return status;
  }

  int warp_size;
  if ((status = hipDeviceGetAttribute(&warp_size, hipDeviceAttributeWarpSize,
                                      dev)) != hipSuccess) {
    return status;
  }

  int max_cu_count;
  if ((status = hipDeviceGetAttribute(&max_cu_count,
                                      hipDeviceAttributeMultiprocessorCount,
                                      dev)) != hipSuccess) {
    return status;
  }

  struct hipFuncAttributes attr;
  if ((status = hipFuncGetAttributes(
           &attr, reinterpret_cast<const void *>(func))) != hipSuccess) {
    return status;
  }

  // Initial limits for the execution
  const int func_max_threads_per_block = attr.maxThreadsPerBlock;
  if (block_size_limit == 0) {
    block_size_limit = func_max_threads_per_block;
  }

  if (func_max_threads_per_block < block_size_limit) {
    block_size_limit = func_max_threads_per_block;
  }

  const int block_size_limit_aligned =
      ((block_size_limit + (warp_size - 1)) / warp_size) * warp_size;

  // For maximum search
  int max_threads = 0;
  int max_block_size{};
  int max_num_blocks{};
  for (int block_size_check_aligned = block_size_limit_aligned;
       block_size_check_aligned > 0; block_size_check_aligned -= warp_size) {
    // Make sure the logic uses the requested limit and not aligned
    int block_size_check = (block_size_limit < block_size_check_aligned)
                               ? block_size_limit
                               : block_size_check_aligned;

    size_t dyn_smem_size = block_size_to_dynamic_smem_size(block_size_check);
    int optimal_blocks;
    if ((status = hipOccupancyMaxActiveBlocksPerMultiprocessorWithFlags(
             &optimal_blocks, func, block_size_check, dyn_smem_size, flags)) !=
        hipSuccess) {
      return status;
    }

    int total_threads = block_size_check * optimal_blocks;
    if (total_threads > max_threads) {
      max_block_size = block_size_check;
      max_num_blocks = optimal_blocks;
      max_threads = total_threads;
    }

    // Break if the logic reached possible maximum
    if (max_threads_per_cu == max_threads) {
      break;
    }
  }

  // Grid size is the number of blocks per CU * CU count
  *min_grid_size = max_num_blocks * max_cu_count;
  *block_size = max_block_size;

  return status;
}

/**
 * @brief Returns grid and block size that achieves maximum potential occupancy
 * for a device function
 *
 * @param [out] min_grid_size minimum grid size needed to achieve the best
 * potential occupancy
 * @param [out] block_size block size required for the best potential occupancy
 * @param [in] func device function symbol
 * @param [in] block_size_to_dynamic_smem_size - a unary function/functor that
 * takes block size, and returns the size, in bytes, of dynamic shared memory
 * needed for a block
 * @param [in] block_size_limit the maximum block size \p func is designed to
 * work with. 0 means no limit.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDevice
 * @retval #hipErrorInvalidDeviceFunction
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorUnknown
 *
 * @ingroup Occupancy Returns in \p *min_grid_size and \p *block_size a
 * suggested grid / block size pair that achieves the best potential occupancy
 * (i.e. the maximum number of active warps on the current device with the
 * smallest number of blocks for a particular function).
 */
template <typename UnaryFunction, class T>
static __host__ inline hipError_t hipOccupancyMaxPotentialBlockSizeVariableSMem(
    int *min_grid_size, int *block_size, T func,
    UnaryFunction block_size_to_dynamic_smem_size, int block_size_limit = 0) {
  return hipOccupancyMaxPotentialBlockSizeVariableSMemWithFlags(
      min_grid_size, block_size, func, block_size_to_dynamic_smem_size,
      block_size_limit);
}

/**
 * @brief Returns grid and block size that achieves maximum potential occupancy
 * for a device function
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDevice
 * @retval #hipErrorInvalidValue
 *
 * Returns in \p *min_grid_size and \p *block_size a suggested grid /
 * block size pair that achieves the best potential occupancy
 * (i.e. the maximum number of active warps on the current device with the
 * smallest number of blocks for a particular function).
 *
 * @see hipOccupancyMaxPotentialBlockSize
 *
 * @ingroup Occupancy
 */
template <typename F>
inline hipError_t hipOccupancyMaxPotentialBlockSize(int *gridSize,
                                                    int *blockSize, F kernel,
                                                    size_t dynSharedMemPerBlk,
                                                    uint32_t blockSizeLimit) {
  return hipOccupancyMaxPotentialBlockSize(gridSize, blockSize,
                                           (hipFunction_t)kernel,
                                           dynSharedMemPerBlk, blockSizeLimit);
}

/**
 * @brief Returns dynamic shared memory available per block when launching
 * numBlocks blocks on SM.
 *
 * @param [out] dynamicSmemSize Returned maximum dynamic shared memory.
 * @param [in] f Kernel function for which occupancy is calculated.
 * @param [in] numBlocks Number of blocks to fit on SM
 * @param [in] blockSize Size of the block
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDevice
 * @retval #hipErrorInvalidDeviceFunction
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorUnknown
 *
 * @ingroup Occupancy Returns in \p *dynamicSmemSize the maximum size of dynamic
 * shared memory / to allow numBlocks blocks per SM.
 */
template <typename F>
inline hipError_t
hipOccupancyAvailableDynamicSMemPerBlock(size_t *dynamicSmemSize, F f,
                                         int numBlocks, int blockSize) {
  return hipOccupancyAvailableDynamicSMemPerBlock(
      dynamicSmemSize, reinterpret_cast<const void *>(f), numBlocks, blockSize);
}

/**
 * @brief Launches a device function
 *
 * @tparam T The type of the kernel function.
 *
 * @param [in] f Kernel function to launch.
 * @param [in] gridDim Grid dimensions specified as multiple of blockDim.
 * @param [in] blockDim Block dimensions specified in work-items.
 * @param [in] kernelParams A list of kernel arguments.
 * @param [in] sharedMemBytes Amount of dynamic shared memory to allocate for
 * this kernel. The HIP-Clang compiler provides support for extern shared
 * declarations.
 * @param [in] stream Stream which on the kernel launched.
 *
 * @retval #hipSuccess
 * @retval #hipErrorLaunchFailure
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidResourceHandle
 *
 * @ingroup Execution
 *
 * @ingroup ModuleCooperativeG
 */
template <class T>
inline hipError_t hipLaunchCooperativeKernel(T f, dim3 gridDim, dim3 blockDim,
                                             void **kernelParams,
                                             unsigned int sharedMemBytes,
                                             hipStream_t stream) {
  return hipLaunchCooperativeKernel(reinterpret_cast<const void *>(f), gridDim,
                                    blockDim, kernelParams, sharedMemBytes,
                                    stream);
}

/**
 * @brief Launches kernel function on multiple devices, where thread blocks can
 * cooperate and synchronize on execution.
 *
 * @param [in] launchParamsList List of kernel launch parameters, one per
 * device.
 * @param [in] numDevices Size of launchParamsList array.
 * @param [in] flags Flag to handle launch behavior.
 *
 * @retval #hipSuccess
 * @retval #hipErrorLaunchFailure
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidResourceHandle
 *
 * @ingroup Execution
 *
 * @ingroup ModuleCooperativeG
 */
template <class T>
inline hipError_t
hipLaunchCooperativeKernelMultiDevice(hipLaunchParams *launchParamsList,
                                      unsigned int numDevices,
                                      unsigned int flags = 0) {
  return hipLaunchCooperativeKernelMultiDevice(launchParamsList, numDevices,
                                               flags);
}

/**
 * @brief Launches kernels on multiple devices and guarantees all specified
 * kernels are dispatched on respective streams before enqueuing any other work
 * on the specified streams from any other threads
 *
 * @param [in] launchParamsList List of launch parameters, one per device.
 * @param [in] numDevices Size of the launchParamsList array.
 * @param [in] flags Flags to control launch behavior.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * @ingroup Execution
 */
template <class T>
inline hipError_t
hipExtLaunchMultiKernelMultiDevice(hipLaunchParams *launchParamsList,
                                   unsigned int numDevices,
                                   unsigned int flags = 0) {
  return hipExtLaunchMultiKernelMultiDevice(launchParamsList, numDevices,
                                            flags);
}

/**
 * @brief Binds a memory area to a texture [Deprecated]
 *
 * @param [in] offset Offset in bytes.
 * @param [in] tex Texture to bind.
 * @param [in] devPtr Pointer of memory on the device.
 * @param [in] size Size of memory in bites.
 *
 * @warning This API is deprecated.
 *
 * @ingroup TextureD
 */
template <class T, int dim, enum hipTextureReadMode readMode>
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
static inline hipError_t
    hipBindTexture(size_t *offset, const struct texture<T, dim, readMode> &tex,
                   const void *devPtr, size_t size = UINT_MAX) {
  return hipBindTexture(offset, &tex, devPtr, &tex.channelDesc, size);
}

/**
 * @brief Binds a memory area to a texture [Deprecated]
 *
 * @param [in] offset Offset in bytes.
 * @param [in] tex Texture to bind.
 * @param [in] devPtr Pointer of memory on the device.
 * @param [in] desc Texture channel format.
 * @param [in] size Size of memory in bites.
 *
 * @warning This API is deprecated.
 *
 * @ingroup TextureD
 */
template <class T, int dim, enum hipTextureReadMode readMode>
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
static inline hipError_t
    hipBindTexture(size_t *offset, const struct texture<T, dim, readMode> &tex,
                   const void *devPtr, const struct hipChannelFormatDesc &desc,
                   size_t size = UINT_MAX) {
  return hipBindTexture(offset, &tex, devPtr, &desc, size);
}

/**
 * @brief Binds a 2D memory area to a texture [Deprecated]
 *
 * @param [in] offset Offset in bytes.
 * @param [in] tex Texture to bind.
 * @param [in] devPtr Pointer of 2D memory area on the device.
 * @param [in] width Width in texel units.
 * @param [in] height Height in texel units.
 * @param [in] pitch Pitch in bytes.
 *
 * @warning This API is deprecated.
 *
 * @ingroup TextureD
 */
template <class T, int dim, enum hipTextureReadMode readMode>
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
static inline hipError_t
    hipBindTexture2D(size_t *offset,
                     const struct texture<T, dim, readMode> &tex,
                     const void *devPtr, size_t width, size_t height,
                     size_t pitch) {
  return hipBindTexture2D(offset, &tex, devPtr, &tex.channelDesc, width, height,
                          pitch);
}

/**
 * @brief Binds a 2D memory area to a texture [Deprecated]
 *
 * @param [in] offset Offset in bytes.
 * @param [in] tex Texture to bind.
 * @param [in] devPtr Pointer of 2D memory area on the device.
 * @param [in] desc Texture channel format.
 * @param [in] width Width in texel units.
 * @param [in] height Height in texel units.
 * @param [in] pitch Pitch in bytes.
 *
 * @warning This API is deprecated.
 *
 * @ingroup TextureD
 */
template <class T, int dim, enum hipTextureReadMode readMode>
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
static inline hipError_t
    hipBindTexture2D(size_t *offset,
                     const struct texture<T, dim, readMode> &tex,
                     const void *devPtr,
                     const struct hipChannelFormatDesc &desc, size_t width,
                     size_t height, size_t pitch) {
  return hipBindTexture2D(offset, &tex, devPtr, &desc, width, height, pitch);
}

/**
 * @brief Binds an array to a texture [Deprecated]
 *
 * @param [in] tex Texture to bind.
 * @param [in] array Array of memory on the device.
 *
 * @warning This API is deprecated.
 *
 * @ingroup TextureD
 */
template <class T, int dim, enum hipTextureReadMode readMode>
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
static inline hipError_t
    hipBindTextureToArray(const struct texture<T, dim, readMode> &tex,
                          hipArray_const_t array) {
  struct hipChannelFormatDesc desc;
  hipError_t err = hipGetChannelDesc(&desc, array);
  return (err == hipSuccess) ? hipBindTextureToArray(&tex, array, &desc) : err;
}

/**
 * @brief Binds an array to a texture [Deprecated]
 *
 * @param [in] tex Texture to bind.
 * @param [in] array Array of memory on the device.
 * @param [in] desc Texture channel format.
 *
 * @warning This API is deprecated.
 *
 * @ingroup TextureD
 */
template <class T, int dim, enum hipTextureReadMode readMode>
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
static inline hipError_t
    hipBindTextureToArray(const struct texture<T, dim, readMode> &tex,
                          hipArray_const_t array,
                          const struct hipChannelFormatDesc &desc) {
  return hipBindTextureToArray(&tex, array, &desc);
}

/**
 * @brief Binds a mipmapped array to a texture [Deprecated]
 *
 * @param [in] tex Texture to bind.
 * @param [in] mipmappedArray Mipmapped Array of memory on the device.
 *
 * @warning This API is deprecated.
 *
 * @ingroup TextureD
 */
template <class T, int dim, enum hipTextureReadMode readMode>
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
static inline hipError_t
    hipBindTextureToMipmappedArray(const struct texture<T, dim, readMode> &tex,
                                   hipMipmappedArray_const_t mipmappedArray) {
  struct hipChannelFormatDesc desc;
  hipArray_t levelArray;
  hipError_t err = hipGetMipmappedArrayLevel(&levelArray, mipmappedArray, 0);
  if (err != hipSuccess) {
    return err;
  }
  err = hipGetChannelDesc(&desc, levelArray);
  return (err == hipSuccess)
             ? hipBindTextureToMipmappedArray(&tex, mipmappedArray, &desc)
             : err;
}

/**
 * @brief Binds a mipmapped array to a texture [Deprecated]
 *
 * @param [in] tex Texture to bind.
 * @param [in] mipmappedArray Mipmapped Array of memory on the device.
 * @param [in] desc Texture channel format.
 *
 * @warning This API is deprecated.
 *
 * @ingroup TextureD
 */
template <class T, int dim, enum hipTextureReadMode readMode>
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
static inline hipError_t
    hipBindTextureToMipmappedArray(const struct texture<T, dim, readMode> &tex,
                                   hipMipmappedArray_const_t mipmappedArray,
                                   const struct hipChannelFormatDesc &desc) {
  return hipBindTextureToMipmappedArray(&tex, mipmappedArray, &desc);
}

/**
 * @brief Unbinds a texture [Depreacated] [Deprecated]
 *
 * @param [in] tex Texture to unbind.
 *
 * @warning This API is deprecated.
 *
 * @ingroup TextureD
 */
template <class T, int dim, enum hipTextureReadMode readMode>
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
static inline hipError_t
    hipUnbindTexture(const struct texture<T, dim, readMode> &tex) {
  return hipUnbindTexture(&tex);
}

/**
 * @addtogroup StreamO
 * @{
 * @brief This section describes wrappers for stream Ordered allocation from
 * memory pool functions of HIP runtime API.
 *
 * @note APIs in this section are implemented on Linux, under development on
 * Windows.
 */
/**
 * @brief C++ wrappers for allocations from a memory pool
 *
 * This is an alternate C++ calls for @p hipMallocFromPoolAsync made available
 * through function overloading.
 *
 * @note This API is implemented on Linux and is under development on Microsoft
 * Windows.
 *
 * @see hipMallocFromPoolAsync
 */
static inline hipError_t hipMallocAsync(void **dev_ptr, size_t size,
                                        hipMemPool_t mem_pool,
                                        hipStream_t stream) {
  return hipMallocFromPoolAsync(dev_ptr, size, mem_pool, stream);
}

/**
 * @brief C++ wrappers for allocations from a memory pool on the stream
 *
 * This is an alternate C++ calls for @p hipMallocFromPoolAsync made available
 * through function overloading.
 *
 * @note This API is implemented on Linux and is under development on Microsoft
 * Windows.
 *
 * @see hipMallocFromPoolAsync
 */
template <class T>
static inline hipError_t hipMallocAsync(T **dev_ptr, size_t size,
                                        hipMemPool_t mem_pool,
                                        hipStream_t stream) {
  return hipMallocFromPoolAsync(reinterpret_cast<void **>(dev_ptr), size,
                                mem_pool, stream);
}

/**
 * @brief C++ wrappers for allocations from a memory pool
 *
 * This is an alternate C++ calls for @p hipMallocFromPoolAsync made available
 * through function overloading.
 *
 * @note This API is implemented on Linux and is under development on Microsoft
 * Windows.
 *
 * @see hipMallocFromPoolAsync
 */
template <class T>
static inline hipError_t hipMallocAsync(T **dev_ptr, size_t size,
                                        hipStream_t stream) {
  return hipMallocAsync(reinterpret_cast<void **>(dev_ptr), size, stream);
}

/**
 * @brief C++ wrappers for allocations from a memory pool
 *
 * This is an alternate C++ calls for @p hipMallocFromPoolAsync made available
 * through function overloading.
 *
 * @note This API is implemented on Linux and is under development on Microsoft
 * Windows.
 *
 * @see hipMallocFromPoolAsync
 */
template <class T>
static inline hipError_t hipMallocFromPoolAsync(T **dev_ptr, size_t size,
                                                hipMemPool_t mem_pool,
                                                hipStream_t stream) {
  return hipMallocFromPoolAsync(reinterpret_cast<void **>(dev_ptr), size,
                                mem_pool, stream);
}

/**
 * @brief Launches a HIP kernel using the specified configuration.
 *
 * @param [in] config Pointer to the kernel launch configuration structure.
 * @param [in] kernel Pointer to the device kernel function to be launched.
 * @param [in] args Variadic list of arguments to be passed to the kernel.
 *
 * @returns #hipSuccess if the kernel is launched successfully, otherwise an
 * appropriate error code.
 *
 * This function dispatches the provided kernel with the given launch
 * configuration and forwards the kernel arguments.
 *
 * @ingroup Execution
 */
template <typename... KernelArgs, typename... Params>
static inline __host__ hipError_t
hipLaunchKernelEx(const hipLaunchConfig_t *config,
                  void (*kernel)(KernelArgs...), Params &&...args) {
  return [&](KernelArgs... convertedArgs) {
    void *pArgs[] = {&convertedArgs...};
    return ::hipLaunchKernelExC(config, reinterpret_cast<void *>(kernel),
                                pArgs);
  }(std::forward<Params>(args)...);
}

/**
 * @}
 */

/**
 * @}
 */
#endif // defined(__HIP_PLATFORM_AMD__) && !defined(__HIP_PLATFORM_NVIDIA__)

/**
 * @addtogroup API
 * @{
 */
#if !defined(__HIP_DISABLE_CPP_FUNCTIONS__)
/**
 * @brief C++ wrapper for hipMalloc
 *
 * __HIP_DISABLE_CPP_FUNCTIONS__ macro can be defined to suppress these
 * wrappers. It is useful for applications which need to obtain decltypes of
 * HIP runtime APIs.
 *
 * @see hipMalloc
 *
 * @ingroup Memory Perform automatic type conversion to eliminate the need for
 * excessive typecasting (ie void**)
 */
template <class T> static inline hipError_t hipMalloc(T **devPtr, size_t size) {
  return hipMalloc((void **)devPtr, size);
}

/**
 * @brief C++ wrapper for hipMallocPitch
 *
 * __HIP_DISABLE_CPP_FUNCTIONS__ macro can be defined to suppress these
 * wrappers. It is useful for applications which need to obtain decltypes of
 * HIP runtime APIs.
 *
 * @see hipMallocPitch
 *
 * @ingroup Memory Perform automatic type conversion to eliminate the need for
 * excessive typecasting (ie void**)
 */
template <class T>
static inline hipError_t hipMallocPitch(T **devPtr, size_t *pitch, size_t width,
                                        size_t height) {
  return hipMallocPitch((void **)devPtr, pitch, width, height);
}

/**
 * @brief C++ wrapper for hipHostMalloc
 *
 * __HIP_DISABLE_CPP_FUNCTIONS__ macro can be defined to suppress these
 * wrappers. It is useful for applications which need to obtain decltypes of
 * HIP runtime APIs.
 *
 * @see hipHostMalloc
 *
 * @ingroup Memory Provide an override to automatically typecast the pointer
 * type from void**, and also provide a default for the flags.
 */
template <class T>
static inline hipError_t
hipHostMalloc(T **ptr, size_t size, unsigned int flags = hipHostMallocDefault) {
  return hipHostMalloc((void **)ptr, size, flags);
}

/**
 * @brief C++ wrapper for hipHostAlloc
 *
 * __HIP_DISABLE_CPP_FUNCTIONS__ macro can be defined to suppress these
 * wrappers. It is useful for applications which need to obtain decltypes of
 * HIP runtime APIs.
 *
 * @see hipHostAlloc
 *
 * @ingroup Memory Provide an override to automatically typecast the pointer
 * type from void**, and also provide a default for the flags.
 */
template <class T>
static inline hipError_t
hipHostAlloc(T **ptr, size_t size, unsigned int flags = hipHostAllocDefault) {
  return hipHostAlloc((void **)ptr, size, flags);
}

/**
 * @brief C++ wrapper for hipMallocManaged
 *
 * __HIP_DISABLE_CPP_FUNCTIONS__ macro can be defined to suppress these
 * wrappers. It is useful for applications which need to obtain decltypes of
 * HIP runtime APIs.
 *
 * @see hipMallocManaged
 *
 * @ingroup MemoryM Provide an override to automatically typecast the pointer
 * type from void**, and also provide a default for the flags.
 */
template <class T>
static inline hipError_t
hipMallocManaged(T **devPtr, size_t size,
                 unsigned int flags = hipMemAttachGlobal) {
  return hipMallocManaged((void **)devPtr, size, flags);
}
#endif // !defined(__HIP_DISABLE_CPP_FUNCTIONS__)

/**
 * @}
 */
#endif // __cplusplus

#endif
