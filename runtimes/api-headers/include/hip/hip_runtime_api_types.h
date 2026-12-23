/*
 * Copyright (c) Advanced Micro Devices, Inc., or its affiliates.
 *
 * SPDX-License-Identifier: MIT
 */

/**
 * @file hip_runtime_api_types.h
 *
 * @brief Declarations of the HIP runtime API that are shared by all platforms.
 */

// WARNING: This file is generated from the HIP API spec (projects/hip/api/hip_runtime_api.yaml).
// Do not edit it by hand: edit the spec and run projects/hip/tools/hipapigen/hipapigen.py.

#ifndef HIP_INCLUDE_HIP_HIP_RUNTIME_API_TYPES_H
#define HIP_INCLUDE_HIP_HIP_RUNTIME_API_TYPES_H

/**
 * @defgroup GlobalDefs Global enum and defines
 * @{
 */
typedef struct hipDeviceArch_t {
  unsigned hasGlobalInt32Atomics : 1;     ///< 32-bit integer atomics for global memory.
  unsigned hasGlobalFloatAtomicExch : 1;  ///< 32-bit float atomic exch for global memory.
  unsigned hasSharedInt32Atomics : 1;     ///< 32-bit integer atomics for shared memory.
  unsigned hasSharedFloatAtomicExch : 1;  ///< 32-bit float atomic exch for shared memory.
  unsigned hasFloatAtomicAdd : 1;         ///< 32-bit float atomic add in global and shared memory.
  unsigned hasGlobalInt64Atomics : 1;     ///< 64-bit integer atomics for global memory.
  unsigned hasSharedInt64Atomics : 1;     ///< 64-bit integer atomics for shared memory.
  unsigned hasDoubles : 1;                ///< Double-precision floating point.
  unsigned hasWarpVote : 1;               ///< Warp vote instructions (__any, __all).
  unsigned hasWarpBallot : 1;             ///< Warp ballot instructions (__ballot).
  unsigned hasWarpShuffle : 1;            ///< Warp shuffle operations. (__shfl_*).
  unsigned hasFunnelShift : 1;            ///< Funnel two words into one with shift&mask caps.
  unsigned hasThreadFenceSystem : 1;      ///< __threadfence_system.
  unsigned hasSyncThreadsExt : 1;         ///< __syncthreads_count, syncthreads_and, syncthreads_or.
  unsigned hasSurfaceFuncs : 1;           ///< Surface functions.
  unsigned has3dGrid : 1;                 ///< Grid and group dims are 3D (rather than 2D).
  unsigned hasDynamicParallelism : 1;     ///< Dynamic parallelism.
} hipDeviceArch_t;

typedef struct hipUUID_t {
  char bytes[16];
} hipUUID;

#if defined(_MSC_VER) && (_MSC_VER >= 1800)
#define UINT32_BASE :uint32_t
#else
#define UINT32_BASE
#endif

#if __cplusplus >= 201703L
#define __HIP_NODISCARD [[nodiscard]]
#else
#define __HIP_NODISCARD
#endif
/**
 * @brief HIP error type
 */
typedef enum __HIP_NODISCARD hipError_t UINT32_BASE {
  hipSuccess = 0,                   ///< Successful completion.
  hipErrorInvalidValue = 1,         ///< One or more of the parameters passed to the API call is
                                    ///< NULL or not in an acceptable range.
  hipErrorOutOfMemory = 2,          ///< out of memory range.
  hipErrorMemoryAllocation = 2,     ///< Memory allocation error. Deprecated.
  hipErrorNotInitialized = 3,       ///< Invalid not initialized
  hipErrorInitializationError = 3,  ///< Deprecated.
  hipErrorDeinitialized = 4,        ///< Deinitialized
  hipErrorProfilerDisabled = 5,
  hipErrorProfilerNotInitialized = 6,
  hipErrorProfilerAlreadyStarted = 7,
  hipErrorProfilerAlreadyStopped = 8,
  hipErrorInvalidConfiguration = 9,     ///< Invalide configuration
  hipErrorInvalidPitchValue = 12,       ///< Invalid pitch value
  hipErrorInvalidSymbol = 13,           ///< Invalid symbol
  hipErrorInvalidDevicePointer = 17,    ///< Invalid Device Pointer
  hipErrorInvalidMemcpyDirection = 21,  ///< Invalid memory copy direction
  hipErrorInsufficientDriver = 35,
  hipErrorMissingConfiguration = 52,  ///< Produced when a kernel launch configuration is missing.
  hipErrorPriorLaunchFailure = 53,
  hipErrorInvalidDeviceFunction = 98,  ///< Invalid device function
  hipErrorNoDevice = 100,              ///< Call to hipGetDeviceCount returned 0 devices
  hipErrorInvalidDevice = 101,         ///< DeviceID must be in range from 0 to compute-devices.
  hipErrorInvalidImage = 200,          ///< Invalid image
  hipErrorInvalidContext = 201,        ///< Produced when input context is invalid.
  hipErrorContextAlreadyCurrent = 202,
  hipErrorMapFailed = 205,              ///< Produced when a memory mapping operation failed.
  hipErrorMapBufferObjectFailed = 205,  ///< Produced when the IPC memory attach failed from ROCr.
                                        ///< Deprecated.
  hipErrorUnmapFailed = 206,
  hipErrorArrayIsMapped = 207,
  hipErrorAlreadyMapped = 208,
  hipErrorNoBinaryForGpu = 209,
  hipErrorAlreadyAcquired = 210,
  hipErrorNotMapped = 211,
  hipErrorNotMappedAsArray = 212,
  hipErrorNotMappedAsPointer = 213,
  hipErrorECCNotCorrectable = 214,
  hipErrorUnsupportedLimit = 215,     ///< Unsupported limit
  hipErrorContextAlreadyInUse = 216,  ///< The context is already in use
  hipErrorPeerAccessUnsupported = 217,
  hipErrorInvalidKernelFile = 218,  ///< In CUDA DRV, it is CUDA_ERROR_INVALID_PTX
  hipErrorInvalidGraphicsContext = 219,
  hipErrorInvalidSource = 300,  ///< Invalid source.
  hipErrorFileNotFound = 301,   ///< the file is not found.
  hipErrorSharedObjectSymbolNotFound = 302,
  hipErrorSharedObjectInitFailed = 303,  ///< Failed to initialize shared object.
  hipErrorOperatingSystem = 304,         ///< Not the correct operating system
  hipErrorInvalidHandle = 400,           ///< Invalide handle
  hipErrorInvalidResourceHandle = 400,   ///< Resource handle (hipEvent_t or hipStream_t) invalid.
                                         ///< Deprecated.
  hipErrorIllegalState = 401,            ///< Resource required is not in a valid state to perform
                                         ///< operation.
  hipErrorNotFound = 500,                ///< Not found
  hipErrorNotReady = 600,                ///< Indicates that asynchronous operations enqueued
                                         ///< earlier are not ready. This is not actually an error,
                                         ///< but is used to distinguish from hipSuccess (which
                                         ///< indicates completion). APIs that return this error
                                         ///< include hipEventQuery and hipStreamQuery.
  hipErrorIllegalAddress = 700,
  hipErrorLaunchOutOfResources = 701,          ///< Out of resources error.
  hipErrorLaunchTimeOut = 702,                 ///< Timeout for the launch.
  hipErrorPeerAccessAlreadyEnabled = 704,      ///< Peer access was already enabled from the current
                                               ///< device.
  hipErrorPeerAccessNotEnabled = 705,          ///< Peer access was never enabled from the current
                                               ///< device.
  hipErrorSetOnActiveProcess = 708,            ///< The process is active.
  hipErrorContextIsDestroyed = 709,            ///< The context is already destroyed
  hipErrorAssert = 710,                        ///< Produced when the kernel calls assert.
  hipErrorHostMemoryAlreadyRegistered = 712,   ///< Produced when trying to lock a page-locked
                                               ///< memory.
  hipErrorHostMemoryNotRegistered = 713,       ///< Produced when trying to unlock a non-page-locked
                                               ///< memory.
  hipErrorLaunchFailure = 719,                 ///< An exception occurred on the device while
                                               ///< executing a kernel.
  hipErrorCooperativeLaunchTooLarge = 720,     ///< This error indicates that the number of blocks
                                               ///< launched per grid for a kernel that was launched
                                               ///< via cooperative launch APIs exceeds the maximum
                                               ///< number of allowed blocks for the current device.
  hipErrorNotPermitted = 800,                  ///< The attempted operation is not permitted,
                                               ///< typically because the resource is owned by
                                               ///< another object that is responsible for releasing
                                               ///< it.
  hipErrorNotSupported = 801,                  ///< Produced when the hip API is not
                                               ///< supported/implemented
  hipErrorStreamCaptureUnsupported = 900,      ///< The operation is not permitted when the stream
                                               ///< is capturing.
  hipErrorStreamCaptureInvalidated = 901,      ///< The current capture sequence on the stream has
                                               ///< been invalidated due to a previous error.
  hipErrorStreamCaptureMerge = 902,            ///< The operation would have resulted in a merge of
                                               ///< two independent capture sequences.
  hipErrorStreamCaptureUnmatched = 903,        ///< The capture was not initiated in this stream.
  hipErrorStreamCaptureUnjoined = 904,         ///< The capture sequence contains a fork that was
                                               ///< not joined to the primary stream.
  hipErrorStreamCaptureIsolation = 905,        ///< A dependency would have been created which
                                               ///< crosses the capture sequence boundary. Only
                                               ///< implicit in-stream ordering dependencies are
                                               ///< allowed to cross the boundary
  hipErrorStreamCaptureImplicit = 906,         ///< The operation would have resulted in a
                                               ///< disallowed implicit dependency on a current
                                               ///< capture sequence from hipStreamLegacy.
  hipErrorCapturedEvent = 907,                 ///< The operation is not permitted on an event which
                                               ///< was last recorded in a capturing stream.
  hipErrorStreamCaptureWrongThread = 908,      ///< A stream capture sequence not initiated with the
                                               ///< hipStreamCaptureModeRelaxed argument to
                                               ///< hipStreamBeginCapture was passed to
                                               ///< hipStreamEndCapture in a different thread.
  hipErrorGraphExecUpdateFailure = 910,        ///< This error indicates that the graph update not
                                               ///< performed because it included changes which
                                               ///< violated constraintsspecific to instantiated
                                               ///< graph update.
  hipErrorInvalidChannelDescriptor = 911,      ///< Invalid channel descriptor.
  hipErrorInvalidTexture = 912,                ///< Invalid texture.
  hipErrorInvalidResourceType = 914,           ///< Resource type is not valid for the operation.
  hipErrorInvalidResourceConfiguration = 915,  ///< Resource configuration is not valid for the
                                               ///< operation.
  hipErrorStreamDetached = 916,                ///< The stream is detached.
  hipErrorUnknown = 999,                       ///< Unknown error.
  hipErrorRuntimeMemory = 1052,                ///< HSA runtime memory call returned error.
                                               ///< Typically not seen in production systems.
  hipErrorRuntimeOther = 1053,                 ///< HSA runtime call other than memory returned
                                               ///< error. Typically not seen in production systems.
  hipErrorInvalidClusterSize = 1054,           ///< The specified cluster size is invalid, for
                                               ///< instance when passing launch configurations to
                                               ///< occupancy calculations
  hipErrorTbd                                  ///< Marker that more error codes are needed.
} hipError_t;
#undef __HIP_NODISCARD

#undef UINT32_BASE

#if HIP_TARGET_API_VERSION < 600
typedef struct hipDeviceProp_tR0000 hipDeviceProp_t;

typedef struct hipDeviceProp_tR0600 {
} hipDeviceProp_tR0600;
#endif

#if HIP_TARGET_API_VERSION >= 600
typedef struct hipDeviceProp_t {
  char name[256];                                ///< Device name.
  hipUUID uuid;                                  ///< UUID of a device
  char luid[8];                                  ///< 8-byte unique identifier. Only valid on
                                                 ///< windows
  unsigned int luidDeviceNodeMask;               ///< LUID node mask
  size_t totalGlobalMem;                         ///< Size of global memory region (in bytes).
  size_t sharedMemPerBlock;                      ///< Size of shared memory per block (in bytes).
  int regsPerBlock;                              ///< Registers per block.
  int warpSize;                                  ///< Warp size.
  size_t memPitch;                               ///< Maximum pitch in bytes allowed by memory
                                                 ///< copies pitched memory
  int maxThreadsPerBlock;                        ///< Max work items per work group or workgroup max
                                                 ///< size.
  int maxThreadsDim[3];                          ///< Max number of threads in each dimension (XYZ)
                                                 ///< of a block.
  int maxGridSize[3];                            ///< Max grid dimensions (XYZ).
  int clockRate;                                 ///< Max clock frequency of the multiProcessors in
                                                 ///< khz.
  size_t totalConstMem;                          ///< Size of shared constant memory region on the
                                                 ///< device (in bytes).
  int major;                                     ///< Major compute capability version. This
                                                 ///< indicates the core instruction set of the GPU
                                                 ///< architecture. For example, a value of 11 would
                                                 ///< correspond to Navi III (RDNA3). See the arch
                                                 ///< feature flags for portable ways to query
                                                 ///< feature caps.
  int minor;                                     ///< Minor compute capability version. This
                                                 ///< indicates a particular configuration, feature
                                                 ///< set, or variation within the group represented
                                                 ///< by the major compute capability version. For
                                                 ///< example, different models within the same
                                                 ///< major version might have varying levels of
                                                 ///< support for certain features or optimizations.
                                                 ///< See the arch feature flags for portable ways
                                                 ///< to query feature caps.
  size_t textureAlignment;                       ///< Alignment requirement for textures
  size_t texturePitchAlignment;                  ///< Pitch alignment requirement for texture
                                                 ///< references bound to
  int deviceOverlap;                             ///< Deprecated: Use asyncEngineCount instead.
  int multiProcessorCount;                       ///< Number of multi-processors. When the GPU works
                                                 ///< in Compute Unit (CU) mode, this value equals
                                                 ///< the number of CUs; when in Workgroup Processor
                                                 ///< (WGP) mode, this value equels half of CUs,
                                                 ///< because a single WGP contains two CUs.
  int kernelExecTimeoutEnabled;                  ///< Run time limit for kernels executed on the
                                                 ///< device
  int integrated;                                ///< APU vs dGPU
  int canMapHostMemory;                          ///< Check whether HIP can map host memory
  int computeMode;                               ///< Compute mode.
  int maxTexture1D;                              ///< Maximum number of elements in 1D images
  int maxTexture1DMipmap;                        ///< Maximum 1D mipmap texture size
  int maxTexture1DLinear;                        ///< Maximum size for 1D textures bound to linear
                                                 ///< memory
  int maxTexture2D[2];                           ///< Maximum dimensions (width, height) of 2D
                                                 ///< images, in image elements
  int maxTexture2DMipmap[2];                     ///< Maximum number of elements in 2D array mipmap
                                                 ///< of images
  int maxTexture2DLinear[3];                     ///< Maximum 2D tex dimensions if tex are bound to
                                                 ///< pitched memory
  int maxTexture2DGather[2];                     ///< Maximum 2D tex dimensions if gather has to be
                                                 ///< performed
  int maxTexture3D[3];                           ///< Maximum dimensions (width, height, depth) of
                                                 ///< 3D images, in image elements
  int maxTexture3DAlt[3];                        ///< Maximum alternate 3D texture dims
  int maxTextureCubemap;                         ///< Maximum cubemap texture dims
  int maxTexture1DLayered[2];                    ///< Maximum number of elements in 1D array images
  int maxTexture2DLayered[3];                    ///< Maximum number of elements in 2D array images
  int maxTextureCubemapLayered[2];               ///< Maximum cubemaps layered texture dims
  int maxSurface1D;                              ///< Maximum 1D surface size
  int maxSurface2D[2];                           ///< Maximum 2D surface size
  int maxSurface3D[3];                           ///< Maximum 3D surface size
  int maxSurface1DLayered[2];                    ///< Maximum 1D layered surface size
  int maxSurface2DLayered[3];                    ///< Maximum 2D layared surface size
  int maxSurfaceCubemap;                         ///< Maximum cubemap surface size
  int maxSurfaceCubemapLayered[2];               ///< Maximum cubemap layered surface size
  size_t surfaceAlignment;                       ///< Alignment requirement for surface
  int concurrentKernels;                         ///< Device can possibly execute multiple kernels
                                                 ///< concurrently.
  int ECCEnabled;                                ///< Device has ECC support enabled
  int pciBusID;                                  ///< PCI Bus ID.
  int pciDeviceID;                               ///< PCI Device ID
  int pciDomainID;                               ///< PCI Domain ID
  int tccDriver;                                 ///< 1:If device is Tesla device using TCC driver,
                                                 ///< else 0
  int asyncEngineCount;                          ///< Number of async engines
  int unifiedAddressing;                         ///< Does device and host share unified address
                                                 ///< space
  int memoryClockRate;                           ///< Max global memory clock frequency in khz.
  int memoryBusWidth;                            ///< Global memory bus width in bits.
  int l2CacheSize;                               ///< L2 cache size.
  int persistingL2CacheMaxSize;                  ///< Maximum L2 cache size in bytes available for
                                                 ///< persisting accesses. 0 when the device does
                                                 ///< not support L2 persistence. Applications
                                                 ///< should check this value before calling
                                                 ///< hipDeviceSetLimit with
                                                 ///< hipLimitPersistingL2CacheSize.
  int maxThreadsPerMultiProcessor;               ///< Maximum resident threads per multi-processor.
  int streamPrioritiesSupported;                 ///< Device supports stream priority
  int globalL1CacheSupported;                    ///< Indicates globals are cached in L1
  int localL1CacheSupported;                     ///< Locals are cahced in L1
  size_t sharedMemPerMultiprocessor;             ///< Amount of shared memory available per
                                                 ///< multiprocessor.
  int regsPerMultiprocessor;                     ///< registers available per multiprocessor
  int managedMemory;                             ///< Device supports allocating managed memory on
                                                 ///< this system
  int isMultiGpuBoard;                           ///< 1 if device is on a multi-GPU board, 0 if not.
  int multiGpuBoardGroupID;                      ///< Unique identifier for a group of devices on
                                                 ///< same multiboard GPU
  int hostNativeAtomicSupported;                 ///< Link between host and device supports native
                                                 ///< atomics
  int singleToDoublePrecisionPerfRatio;          ///< Deprecated: CUDA only.
  int pageableMemoryAccess;                      ///< Device supports coherently accessing pageable
                                                 ///< memory without calling hipHostRegister on it
  int concurrentManagedAccess;                   ///< Device can coherently access managed memory
                                                 ///< concurrently with the CPU
  int computePreemptionSupported;                ///< Is compute preemption supported on the device
  int canUseHostPointerForRegisteredMem;         ///< Device can access host registered memory with
                                                 ///< same address as the host
  int cooperativeLaunch;                         ///< HIP device supports cooperative launch
  int cooperativeMultiDeviceLaunch;              ///< HIP device supports cooperative launch on
                                                 ///< multiple devices
  size_t sharedMemPerBlockOptin;                 ///< Per device m ax shared mem per block usable by
                                                 ///< special opt in
  int pageableMemoryAccessUsesHostPageTables;    ///< Device accesses pageable memory via the host's
                                                 ///< page tables
  int directManagedMemAccessFromHost;            ///< Host can directly access managed memory on the
                                                 ///< device without migration
  int maxBlocksPerMultiProcessor;                ///< Max number of blocks on CU
  int accessPolicyMaxWindowSize;                 ///< Max value of access policy window
  size_t reservedSharedMemPerBlock;              ///< Shared memory reserved by driver per block
  int hostRegisterSupported;                     ///< Device supports hipHostRegister
  int sparseHipArraySupported;                   ///< Indicates if device supports sparse hip arrays
  int hostRegisterReadOnlySupported;             ///< Device supports using the
                                                 ///< hipHostRegisterReadOnly flag with
                                                 ///< hipHostRegistger
  int timelineSemaphoreInteropSupported;         ///< Indicates external timeline semaphore support
  int memoryPoolsSupported;                      ///< Indicates if device supports hipMallocAsync
                                                 ///< and hipMemPool APIs
  int gpuDirectRDMASupported;                    ///< Indicates device support of RDMA APIs
  unsigned int gpuDirectRDMAFlushWritesOptions;  ///< Bitmask to be interpreted according to
                                                 ///< hipFlushGPUDirectRDMAWritesOptions
  int gpuDirectRDMAWritesOrdering;               ///< value of hipGPUDirectRDMAWritesOrdering
  unsigned int memoryPoolSupportedHandleTypes;   ///< Bitmask of handle types support with mempool
                                                 ///< based IPC
  int deferredMappingHipArraySupported;          ///< Device supports deferred mapping HIP arrays
                                                 ///< and HIP mipmapped arrays
  int ipcEventSupported;                         ///< Device supports IPC events
  int clusterLaunch;                             ///< Device supports cluster launch
  int unifiedFunctionPointers;                   ///< Indicates device supports unified function
                                                 ///< pointers
  int reserved[63];                              ///< CUDA Reserved.
  int hipReserved[32];                           ///< Reserved for adding new entries for HIP/CUDA.
  char gcnArchName[256];                         ///< AMD GCN Arch Name. HIP Only.
  size_t maxSharedMemoryPerMultiProcessor;       ///< Maximum Shared Memory Per CU. HIP Only.
  int clockInstructionRate;                      ///< Frequency in khz of the timer used by the
                                                 ///< device-side "clock*" instructions. New for
                                                 ///< HIP.
  hipDeviceArch_t arch;                          ///< Architectural feature flags. New for HIP.
  unsigned int* hdpMemFlushCntl;                 ///< Addres of HDP_MEM_COHERENCY_FLUSH_CNTL
                                                 ///< register
  unsigned int* hdpRegFlushCntl;                 ///< Addres of HDP_REG_COHERENCY_FLUSH_CNTL
                                                 ///< register
  int cooperativeMultiDeviceUnmatchedFunc;       ///< HIP device supports cooperative launch on
                                                 ///< multiple
  int cooperativeMultiDeviceUnmatchedGridDim;    ///< devices with unmatched functions HIP device
                                                 ///< supports cooperative launch on multiple
  int cooperativeMultiDeviceUnmatchedBlockDim;   ///< devices with unmatched grid dimensions HIP
                                                 ///< device supports cooperative launch on multiple
  int cooperativeMultiDeviceUnmatchedSharedMem;  ///< devices with unmatched block dimensions HIP
                                                 ///< device supports cooperative launch on multiple
  int isLargeBar;                                ///< devices with unmatched shared memories 1: if
                                                 ///< it is a large PCI bar device, else 0
  int asicRevision;                              ///< Revision of the GPU in this device
} hipDeviceProp_t;

typedef hipDeviceProp_t hipDeviceProp_tR0600;
#endif

/**
 * @brief hipMemoryType (for pointer attributes)
 *
 * @note hipMemoryType enum values are combination of cudaMemoryType and cuMemoryType and AMD
 * specific enum values.
 */
typedef enum hipMemoryType {
  hipMemoryTypeUnregistered = 0,  ///< Unregistered memory
  hipMemoryTypeHost = 1,          ///< Memory is physically located on host
  hipMemoryTypeDevice = 2,        ///< Memory is physically located on device. (see deviceId for
                                  ///< specific device)
  hipMemoryTypeManaged = 3,       ///< Managed memory, automaticallly managed by the unified memory
                                  ///< system place holder for new values.
  hipMemoryTypeArray = 10,        ///< Array memory, physically located on device. (see deviceId for
                                  ///< specific device)
  hipMemoryTypeUnified = 11       ///< unified address space
} hipMemoryType;

/**
 * @brief Pointer attributes
 */
typedef struct hipPointerAttribute_t {
  enum hipMemoryType type;
  int device;
  void* devicePointer;
  void* hostPointer;
  int isManaged;
  unsigned allocationFlags;
} hipPointerAttribute_t;

/**
 * @brief hipDeviceAttributeUnused number: 5
 */
typedef enum hipDeviceAttribute_t {
  hipDeviceAttributeCudaCompatibleBegin = 0,
  /**
   * Whether ECC support is enabled.
   */
  hipDeviceAttributeEccEnabled = hipDeviceAttributeCudaCompatibleBegin,
  hipDeviceAttributeAccessPolicyMaxWindowSize,  ///< Cuda only. The maximum size of the window
                                                ///< policy in bytes.
  hipDeviceAttributeAsyncEngineCount,  ///< Asynchronous engines number.
  hipDeviceAttributeCanMapHostMemory,  ///< Whether host memory can be mapped into device address
                                       ///< space
  hipDeviceAttributeCanUseHostPointerForRegisteredMem,  ///< Device can access host registered
                                                        ///< memory at the same virtual address as
                                                        ///< the CPU
  hipDeviceAttributeClockRate,  ///< Peak clock frequency in kilohertz.
  hipDeviceAttributeComputeMode,  ///< Compute mode that device is currently in.
  hipDeviceAttributeComputePreemptionSupported,  ///< Device supports Compute Preemption.
  hipDeviceAttributeConcurrentKernels,  ///< Device can possibly execute multiple kernels
                                        ///< concurrently.
  hipDeviceAttributeConcurrentManagedAccess,  ///< Device can coherently access managed memory
                                              ///< concurrently with the CPU
  hipDeviceAttributeCooperativeLaunch,  ///< Support cooperative launch
  hipDeviceAttributeCooperativeMultiDeviceLaunch,  ///< Support cooperative launch on multiple
                                                   ///< devices
  hipDeviceAttributeDeviceOverlap,  ///< Device can concurrently copy memory and execute a kernel.
                                    ///< Deprecated: Use instead asyncEngineCount.
  hipDeviceAttributeDirectManagedMemAccessFromHost,  ///< Host can directly access managed memory on
                                                     ///< the device without migration
  hipDeviceAttributeGlobalL1CacheSupported,  ///< Device supports caching globals in L1
  hipDeviceAttributeHostNativeAtomicSupported,  ///< Link between the device and the host supports
                                                ///< native atomic operations
  hipDeviceAttributeIntegrated,  ///< Device is integrated GPU
  hipDeviceAttributeIsMultiGpuBoard,  ///< Multiple GPU devices.
  hipDeviceAttributeKernelExecTimeout,  ///< Run time limit for kernels executed on the device
  hipDeviceAttributeL2CacheSize,  ///< Size of L2 cache in bytes. 0 if the device doesn't have L2
                                  ///< cache.
  hipDeviceAttributeLocalL1CacheSupported,  ///< caching locals in L1 is supported
  hipDeviceAttributeLuid,  ///< 8-byte locally unique identifier in 8 bytes. Undefined on TCC and
                           ///< non-Windows platforms
  hipDeviceAttributeLuidDeviceNodeMask,  ///< Luid device node mask. Undefined on TCC and
                                         ///< non-Windows platforms
  hipDeviceAttributeComputeCapabilityMajor,  ///< Major compute capability version number.
  hipDeviceAttributeManagedMemory,  ///< Device supports allocating managed memory on this system
  hipDeviceAttributeMaxBlocksPerMultiProcessor,  ///< Max block size per multiprocessor
  hipDeviceAttributeMaxBlockDimX,  ///< Max block size in width.
  hipDeviceAttributeMaxBlockDimY,  ///< Max block size in height.
  hipDeviceAttributeMaxBlockDimZ,  ///< Max block size in depth.
  hipDeviceAttributeMaxGridDimX,  ///< Max grid size in width.
  hipDeviceAttributeMaxGridDimY,  ///< Max grid size in height.
  hipDeviceAttributeMaxGridDimZ,  ///< Max grid size in depth.
  hipDeviceAttributeMaxSurface1D,  ///< Maximum size of 1D surface.
  hipDeviceAttributeMaxSurface1DLayered,  ///< Cuda only. Maximum dimensions of 1D layered surface.
  hipDeviceAttributeMaxSurface2D,  ///< Maximum dimension (width, height) of 2D surface.
  hipDeviceAttributeMaxSurface2DLayered,  ///< Cuda only. Maximum dimensions of 2D layered surface.
  hipDeviceAttributeMaxSurface3D,  ///< Maximum dimension (width, height, depth) of 3D surface.
  hipDeviceAttributeMaxSurfaceCubemap,  ///< Cuda only. Maximum dimensions of Cubemap surface.
  hipDeviceAttributeMaxSurfaceCubemapLayered,  ///< Cuda only. Maximum dimension of Cubemap layered
                                               ///< surface.
  hipDeviceAttributeMaxTexture1DWidth,  ///< Maximum size of 1D texture.
  hipDeviceAttributeMaxTexture1DLayered,  ///< Maximum dimensions of 1D layered texture.
  hipDeviceAttributeMaxTexture1DLinear,  ///< Maximum number of elements allocatable in a 1D linear
                                         ///< texture. Use cudaDeviceGetTexture1DLinearMaxWidth()
                                         ///< instead on Cuda.
  hipDeviceAttributeMaxTexture1DMipmap,  ///< Maximum size of 1D mipmapped texture.
  hipDeviceAttributeMaxTexture2DWidth,  ///< Maximum dimension width of 2D texture.
  hipDeviceAttributeMaxTexture2DHeight,  ///< Maximum dimension hight of 2D texture.
  hipDeviceAttributeMaxTexture2DGather,  ///< Maximum dimensions of 2D texture if gather operations
                                         ///< performed.
  hipDeviceAttributeMaxTexture2DLayered,  ///< Maximum dimensions of 2D layered texture.
  hipDeviceAttributeMaxTexture2DLinear,  ///< Maximum dimensions (width, height, pitch) of 2D
                                         ///< textures bound to pitched memory.
  hipDeviceAttributeMaxTexture2DMipmap,  ///< Maximum dimensions of 2D mipmapped texture.
  hipDeviceAttributeMaxTexture3DWidth,  ///< Maximum dimension width of 3D texture.
  hipDeviceAttributeMaxTexture3DHeight,  ///< Maximum dimension height of 3D texture.
  hipDeviceAttributeMaxTexture3DDepth,  ///< Maximum dimension depth of 3D texture.
  hipDeviceAttributeMaxTexture3DAlt,  ///< Maximum dimensions of alternate 3D texture.
  hipDeviceAttributeMaxTextureCubemap,  ///< Maximum dimensions of Cubemap texture
  hipDeviceAttributeMaxTextureCubemapLayered,  ///< Maximum dimensions of Cubemap layered texture.
  hipDeviceAttributeMaxThreadsDim,  ///< Maximum dimension of a block
  hipDeviceAttributeMaxThreadsPerBlock,  ///< Maximum number of threads per block.
  hipDeviceAttributeMaxThreadsPerMultiProcessor,  ///< Maximum resident threads per multiprocessor.
  hipDeviceAttributeMaxPitch,  ///< Maximum pitch in bytes allowed by memory copies
  hipDeviceAttributeMemoryBusWidth,  ///< Global memory bus width in bits.
  hipDeviceAttributeMemoryClockRate,  ///< Peak memory clock frequency in kilohertz.
  hipDeviceAttributeComputeCapabilityMinor,  ///< Minor compute capability version number.
  hipDeviceAttributeMultiGpuBoardGroupID,  ///< Unique ID of device group on the same multi-GPU
                                           ///< board
  hipDeviceAttributeMultiprocessorCount,  ///< Number of multi-processors. When the GPU works in
                                          ///< Compute Unit (CU) mode, this value equals the number
                                          ///< of CUs; when in Workgroup Processor (WGP) mode, this
                                          ///< value equels half of CUs, because a single WGP
                                          ///< contains two CUs.
  hipDeviceAttributeUnused1,  ///< Previously hipDeviceAttributeName
  hipDeviceAttributePageableMemoryAccess,  ///< Device supports coherently accessing pageable memory
                                           ///< without calling hipHostRegister on it
  hipDeviceAttributePageableMemoryAccessUsesHostPageTables,  ///< Device accesses pageable memory
                                                             ///< via the host's page tables
  hipDeviceAttributePciBusId,  ///< PCI Bus ID.
  hipDeviceAttributePciDeviceId,  ///< PCI Device ID. Returns pcie slot id
  hipDeviceAttributePciDomainId,  ///< PCI Domain Id.
  /**
   * PCI Domain ID, for backward compatibility.
   */
  hipDeviceAttributePciDomainID = hipDeviceAttributePciDomainId,
  hipDeviceAttributePersistingL2CacheMaxSize,  ///< Maximum l2 persisting lines capacity in bytes
  hipDeviceAttributeMaxRegistersPerBlock,  ///< 32-bit registers available to a thread block. This
                                           ///< number is shared by all thread blocks simultaneously
                                           ///< resident on a multiprocessor.
  hipDeviceAttributeMaxRegistersPerMultiprocessor,  ///< 32-bit registers available per block.
  hipDeviceAttributeReservedSharedMemPerBlock,  ///< Shared memory reserved by CUDA driver per
                                                ///< block.
  hipDeviceAttributeMaxSharedMemoryPerBlock,  ///< Maximum shared memory available per block in
                                              ///< bytes.
  hipDeviceAttributeSharedMemPerBlockOptin,  ///< Maximum shared memory per block usable by special
                                             ///< opt in.
  hipDeviceAttributeSharedMemPerMultiprocessor,  ///< Shared memory available per multiprocessor.
  hipDeviceAttributeSingleToDoublePrecisionPerfRatio,  ///< Cuda only. Performance ratio of single
                                                       ///< precision to double precision.
  hipDeviceAttributeStreamPrioritiesSupported,  ///< Whether to support stream priorities.
  hipDeviceAttributeSurfaceAlignment,  ///< Alignment requirement for surfaces
  hipDeviceAttributeTccDriver,  ///< Cuda only. Whether device is a Tesla device using TCC driver
  hipDeviceAttributeTextureAlignment,  ///< Alignment requirement for textures
  hipDeviceAttributeTexturePitchAlignment,  ///< Pitch alignment requirement for 2D texture
                                            ///< references bound to pitched memory;
  hipDeviceAttributeTotalConstantMemory,  ///< Constant memory size in bytes.
  hipDeviceAttributeTotalGlobalMem,  ///< Global memory available on devicice.
  hipDeviceAttributeUnifiedAddressing,  ///< Cuda only. An unified address space shared with the
                                        ///< host.
  hipDeviceAttributeUnused2,  ///< Previously hipDeviceAttributeUuid
  hipDeviceAttributeWarpSize,  ///< Warp size in threads.
  hipDeviceAttributeMemoryPoolsSupported,  ///< Device supports HIP Stream Ordered Memory Allocator
  hipDeviceAttributeVirtualMemoryManagementSupported,  ///< Device supports HIP virtual memory
                                                       ///< management
  hipDeviceAttributeHostRegisterSupported,  ///< Can device support host memory registration via
                                            ///< hipHostRegister
  hipDeviceAttributeMemoryPoolSupportedHandleTypes,  ///< Supported handle mask for HIP Stream
                                                     ///< Ordered Memory Allocator
  hipDeviceAttributeHostNumaId,  ///< NUMA ID of the cpu node closest to the device, or -1 when NUMA
                                 ///< isn't supported
  hipDeviceAttributeDmaBufSupported,  ///< Device supports DMABuf buffer sharing
  hipDeviceAttributeGPUDirectRDMAWithHipVMMSupported,  ///< GPU Direct RDMA with HIP VMM is
                                                       ///< supported (requires DMA-Buf, HIP virtual
                                                       ///< memory management and GPUDirect RDMA
                                                       ///< support)
  hipDeviceAttributeHandleTypeFabricSupported,  ///< Device supports exporting memory to a fabric
                                                ///< handle
  hipDeviceAttributeHostAllocDmaBufSupported,  ///< Device supports host-allocated DMABuf buffer
                                               ///< sharing
  hipDeviceAttributeGPUDirectRDMASupported,  ///< Device supports GPUDirect RDMA APIs. When set, the
                                             ///< device also reports native write ordering or at
                                             ///< least one flush option
  hipDeviceAttributeGPUDirectRDMAFlushWritesOptions,  ///< Bitmask of
                                                      ///< hipFlushGPUDirectRDMAWritesOptions
                                                      ///< describing the flush paths the device
                                                      ///< supports
  hipDeviceAttributeGPUDirectRDMAWritesOrdering,  ///< A hipGPUDirectRDMAWritesOrdering value giving
                                                  ///< the scope at which GPUDirect RDMA writes are
                                                  ///< naturally ordered, i.e. visible without an
                                                  ///< explicit flush
  hipDeviceAttributeCudaCompatibleEnd = 9999,
  hipDeviceAttributeAmdSpecificBegin = 10000,
  /**
   * Frequency in khz of the timer used by the device-side "clock*"
   */
  hipDeviceAttributeClockInstructionRate = hipDeviceAttributeAmdSpecificBegin,
  hipDeviceAttributeUnused3,  ///< Previously hipDeviceAttributeArch
  hipDeviceAttributeMaxSharedMemoryPerMultiprocessor,  ///< Maximum Shared Memory PerMultiprocessor.
  hipDeviceAttributeUnused4,  ///< Previously hipDeviceAttributeGcnArch
  hipDeviceAttributeUnused5,  ///< Previously hipDeviceAttributeGcnArchName
  hipDeviceAttributeHdpMemFlushCntl,  ///< Address of the HDP_MEM_COHERENCY_FLUSH_CNTL register
  hipDeviceAttributeHdpRegFlushCntl,  ///< Address of the HDP_REG_COHERENCY_FLUSH_CNTL register
  hipDeviceAttributeCooperativeMultiDeviceUnmatchedFunc,  ///< Supports cooperative launch on
                                                          ///< multiple devices with unmatched
                                                          ///< functions
  hipDeviceAttributeCooperativeMultiDeviceUnmatchedGridDim,  ///< Supports cooperative launch on
                                                             ///< multiple devices with unmatched
                                                             ///< grid dimensions
  hipDeviceAttributeCooperativeMultiDeviceUnmatchedBlockDim,  ///< Supports cooperative launch on
                                                              ///< multiple devices with unmatched
                                                              ///< block dimensions
  hipDeviceAttributeCooperativeMultiDeviceUnmatchedSharedMem,  ///< Supports cooperative launch on
                                                               ///< multiple devices with unmatched
                                                               ///< shared memories
  hipDeviceAttributeIsLargeBar,  ///< Whether it is LargeBar
  hipDeviceAttributeAsicRevision,  ///< Revision of the GPU in this device
  hipDeviceAttributeCanUseStreamWaitValue,  ///< '1' if Device supports hipStreamWaitValue32() and
                                            ///< hipStreamWaitValue64(), '0' otherwise.
  hipDeviceAttributeImageSupport,  ///< '1' if Device supports image, '0' otherwise.
  hipDeviceAttributePhysicalMultiProcessorCount,  ///< All available physical compute units for the
                                                  ///< device
  hipDeviceAttributeFineGrainSupport,  ///< '1' if Device supports fine grain, '0' otherwise
  hipDeviceAttributeWallClockRate,  ///< Constant frequency of wall clock in kilohertz.
  hipDeviceAttributeNumberOfXccs,  ///< Number of XCC(s) in the device’s current compute
                                   ///< partition(XCP). An XCC is AMD’s fundamental GPU compute
                                   ///< tile. Devices like MI300X include multiple XCCs per package.
                                   ///< Value varies by boot‑time partition mode(compute or memory).
                                   ///< Partition modes can be set using amd‑smi.
  hipDeviceAttributeMaxAvailableVgprsPerThread,  ///< Max number of available (directly or
                                                 ///< indirectly addressable) VGPRs per thread in
                                                 ///< DWORDs.
  hipDeviceAttributePciChipId,  ///< GPU Manufacturer device id
  hipDeviceAttributeExpertSchedMode,  ///< '1' if Device supports expert scheduling mode, '0'
                                      ///< otherwise.
  hipDeviceAttributeMaxDynDataPrefetchRegions,  ///< Maximum number of dynamic data prefetch regions
                                                ///< per kernel launch (0 if unsupported).
  hipDeviceAttributeAmdSpecificEnd = 19999,
  hipDeviceAttributeVendorSpecificBegin = 20000
} hipDeviceAttribute_t;

/**
 * @brief Execution affinity types, mirroring CUDA's CUexecAffinityType.
 */
typedef enum hipExecAffinityType {
  hipExecAffinityTypeCUCount = 0,                ///< Compute-unit count affinity (==
                                                 ///< CU_EXEC_AFFINITY_TYPE_SM_COUNT); always
                                                 ///< supported
  hipExecAffinityTypeMax,                        ///< Sentinel (== CU_EXEC_AFFINITY_TYPE_MAX)
  hipExtExecAffinityTypeGranularityCU = 0x1000,  ///< Per-CU CU-mask granularity. Valid only on Rocm
                                                 ///< device.
  hipExtExecAffinityTypeGranularityWGP = 0x1001  ///< Per-WGP CU-mask granularity. Valid only on
                                                 ///< Rocm device.
} hipExecAffinityType;

/**
 * @brief Default flag. Equivalent to HIP_GET_PROC_ADDRESS_PER_THREAD_DEFAULT_STREAM if compiled with
 *  -fgpu-default-stream=per-thread flag or HIP_API_PER_THREAD_DEFAULT_STREAM macro is
 * defined.
 */
#define HIP_GET_PROC_ADDRESS_DEFAULT 0x0

/**
 * @brief Search for all symbols except the corresponding per-thread versions.
 */
#define HIP_GET_PROC_ADDRESS_LEGACY_STREAM 0x1

/**
 * @brief Search for all symbols including the per-thread versions. If a per-thread version cannot
 * be found, returns the legacy version.
 */
#define HIP_GET_PROC_ADDRESS_PER_THREAD_DEFAULT_STREAM 0x2

typedef enum hipDriverProcAddressQueryResult {
  HIP_GET_PROC_ADDRESS_SUCCESS = 0,
  HIP_GET_PROC_ADDRESS_SYMBOL_NOT_FOUND = 1,
  HIP_GET_PROC_ADDRESS_VERSION_NOT_SUFFICIENT = 2
} hipDriverProcAddressQueryResult;

enum hipComputeMode {
  hipComputeModeDefault = 0,
  hipComputeModeExclusive = 1,
  hipComputeModeProhibited = 2,
  hipComputeModeExclusiveProcess = 3
};

/**
 * @brief The ways a device supports flushing of outstanding GPUDirect RDMA writes.
 *
 * The supported options are reported as a bitmask by
 * hipDeviceAttributeGPUDirectRDMAFlushWritesOptions.
 */
enum hipFlushGPUDirectRDMAWritesOptions {
  hipFlushGPUDirectRDMAWritesOptionHost = 1 << 0,   ///< hipDeviceFlushGPUDirectRDMAWrites() is
                                                    ///< supported
  hipFlushGPUDirectRDMAWritesOptionMemOps = 1 << 1  ///< The memory operations API supports remote
                                                    ///< write ordering
};

enum hipGPUDirectRDMAWritesOrdering {
  hipGPUDirectRDMAWritesOrderingNone = 0,
  hipGPUDirectRDMAWritesOrderingOwner = 100,
  hipGPUDirectRDMAWritesOrderingAllDevices = 200
};

/**
 * @brief The target of a hipDeviceFlushGPUDirectRDMAWrites operation.
 */
enum hipFlushGPUDirectRDMAWritesTarget {
  hipFlushGPUDirectRDMAWritesTargetCurrentDevice = 0  ///< Memory of the current HIP device
};

/**
 * @brief The scope at which hipDeviceFlushGPUDirectRDMAWrites makes pending remote writes visible.
 *
 * The enumerator values match hipGPUDirectRDMAWritesOrdering, so a device whose
 * hipDeviceAttributeGPUDirectRDMAWritesOrdering is greater than or equal to the requested
 * scope already orders those writes and needs no explicit flush.
 */
enum hipFlushGPUDirectRDMAWritesScope {
  hipFlushGPUDirectRDMAWritesToOwner = 100,      ///< Visible to the device owning the memory
  hipFlushGPUDirectRDMAWritesToAllDevices = 200  ///< Visible to all HIP devices
};

/**
 * @}
 */

#endif
