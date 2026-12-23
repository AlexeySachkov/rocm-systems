/*
 * Copyright (c) Advanced Micro Devices, Inc., or its affiliates.
 *
 * SPDX-License-Identifier: MIT
 */

/**
 * @file hip_runtime_api_decls.h
 *
 * @brief Declarations of the HIP runtime API that the HIP runtime implements.
 */

// WARNING: This file is generated from the HIP API spec (projects/hip/api/hip_runtime_api.yaml).
// Do not edit it by hand: edit the spec and run projects/hip/tools/hipapigen/hipapigen.py.

#ifndef HIP_INCLUDE_HIP_HIP_RUNTIME_API_DECLS_H
#define HIP_INCLUDE_HIP_HIP_RUNTIME_API_DECLS_H

/**
 * @addtogroup DriverTypes
 * @{
 */
#ifdef __cplusplus
#define __dparm(x) = x
#else
#define __dparm(x)
#endif
#if defined(HIP_ABI_IMPL)
#define HIP_DEPRECATED(x)
#elif defined(_MSC_VER)
#define HIP_DEPRECATED(msg) __declspec(deprecated(msg))
#else
#define HIP_DEPRECATED(msg) __attribute__((deprecated(msg)))
#endif
#define HIP_DEPRECATED_MSG                                                                         \
  "This API is marked as deprecated and might not be supported in future releases. For more "      \
  "details please refer "                                                                          \
  "https://github.com/ROCm/HIP/blob/develop/docs/reference/deprecated_api_list.md"
#ifdef __cplusplus
extern "C" {
#endif
/**
 * @brief HIP 2D memory copy parameters
 */
typedef struct hip_Memcpy2D {
  size_t srcXInBytes;           ///< Source width in bytes
  size_t srcY;                  ///< Source height
  hipMemoryType srcMemoryType;  ///< Source memory type
  const void* srcHost;          ///< Source pointer
  hipDeviceptr_t srcDevice;     ///< Source device
  hipArray_t srcArray;          ///< Source array
  size_t srcPitch;              ///< Source pitch
  size_t dstXInBytes;           ///< Destination width in bytes
  size_t dstY;                  ///< Destination height
  hipMemoryType dstMemoryType;  ///< Destination memory type
  void* dstHost;                ///< Destination pointer
  hipDeviceptr_t dstDevice;     ///< Destination device
  hipArray_t dstArray;          ///< Destination array
  size_t dstPitch;              ///< Destination pitch
  size_t WidthInBytes;          ///< Width in bytes of the 2D memory copy
  size_t Height;                ///< Height of the 2D memory copy
} hip_Memcpy2D;

/**
 * @brief Memory copy types
 */
typedef enum hipMemcpyKind {
  hipMemcpyHostToHost = 0,            ///< Host-to-Host Copy
  hipMemcpyHostToDevice = 1,          ///< Host-to-Device Copy
  hipMemcpyDeviceToHost = 2,          ///< Device-to-Host Copy
  hipMemcpyDeviceToDevice = 3,        ///< Device-to-Device Copy
  hipMemcpyDefault = 4,               ///< Runtime will automatically determine copy-kind based on
                                      ///< virtual addresses.
  hipMemcpyDeviceToDeviceNoCU = 1024  ///< Device-to-Device Copy without using compute units
} hipMemcpyKind;

/**
 * @brief HIP pithed pointer
 */
typedef struct hipPitchedPtr {
  void* ptr;     ///< Pointer to the allocated memory
  size_t pitch;  ///< Pitch in bytes
  size_t xsize;  ///< Logical size of the first dimension of allocation in elements
  size_t ysize;  ///< Logical size of the second dimension of allocation in elements
} hipPitchedPtr;

/**
 * @brief HIP extent
 */
typedef struct hipExtent {
  size_t width;
  size_t height;
  size_t depth;
} hipExtent;

/**
 * @brief HIP position
 */
typedef struct hipPos {
  size_t x;  ///< X coordinate
  size_t y;  ///< Y coordinate
  size_t z;  ///< Z coordinate
} hipPos;

/**
 * @brief HIP 3D memory copy parameters
 */
typedef struct hipMemcpy3DParms {
  hipArray_t srcArray;          ///< Source array
  struct hipPos srcPos;         ///< Source position
  struct hipPitchedPtr srcPtr;  ///< Source pointer
  hipArray_t dstArray;          ///< Destination array
  struct hipPos dstPos;         ///< Destination position
  struct hipPitchedPtr dstPtr;  ///< Destination pointer
  struct hipExtent extent;      ///< Extent of 3D memory copy
  enum hipMemcpyKind kind;      ///< Kind of 3D memory copy
} hipMemcpy3DParms;

/**
 * @brief HIP 3D memory copy
 */
typedef struct HIP_MEMCPY3D {
  size_t srcXInBytes;           ///< Source X in bytes
  size_t srcY;                  ///< Source Y
  size_t srcZ;                  ///< Source Z
  size_t srcLOD;                ///< Source LOD
  hipMemoryType srcMemoryType;  ///< Source memory type
  const void* srcHost;          ///< Source host pointer
  hipDeviceptr_t srcDevice;     ///< Source device
  hipArray_t srcArray;          ///< Source array
  size_t srcPitch;              ///< Source pitch
  size_t srcHeight;             ///< Source height
  size_t dstXInBytes;           ///< Destination X in bytes
  size_t dstY;                  ///< Destination Y
  size_t dstZ;                  ///< Destination Z
  size_t dstLOD;                ///< Destination LOD
  hipMemoryType dstMemoryType;  ///< Destination memory type
  void* dstHost;                ///< Destination host pointer
  hipDeviceptr_t dstDevice;     ///< Destination device
  hipArray_t dstArray;          ///< Destination array
  size_t dstPitch;              ///< Destination pitch
  size_t dstHeight;             ///< Destination height
  size_t WidthInBytes;          ///< Width in bytes of 3D memory copy
  size_t Height;                ///< Height in bytes of 3D memory copy
  size_t Depth;                 ///< Depth in bytes of 3D memory copy
} HIP_MEMCPY3D;

/**
 * @brief Specifies the type of location
 */
typedef enum hipMemLocationType {
  hipMemLocationTypeInvalid = 0,
  hipMemLocationTypeNone = 0,
  hipMemLocationTypeDevice = 1,          ///< Device location, thus it's HIP device ID
  hipMemLocationTypeHost = 2,            ///< Host location, id is ignored
  hipMemLocationTypeHostNuma = 3,        ///< Host NUMA node location, id is host NUMA node id
  hipMemLocationTypeHostNumaCurrent = 4  ///< Host NUMA node closest to current thread’s CPU, id is
                                         ///< ignored
} hipMemLocationType;

/**
 * @brief Specifies a memory location.
 *
 * To specify a gpu, set type = @p hipMemLocationTypeDevice and set id = the gpu's device ID
 */
typedef struct hipMemLocation {
  hipMemLocationType type;  ///< Specifies the location type, which describes the meaning of id
  int id;                   ///< Identifier for the provided location type @p hipMemLocationType
} hipMemLocation;

/**
 * @brief Flags to specify for copies within a batch. Used with hipMemcpyBatchAsync
 */
typedef enum hipMemcpyFlags {
  hipMemcpyFlagDefault = 0x0,                    ///< Default flag
  hipMemcpyFlagPreferOverlapWithCompute = 0x1,   ///< Tries to overlap copy with compute work.
  hipMemcpyFlagExtPreferCE = 0x100,              ///< Prefer copy engine over compute engine.
  hipMemcpyFlagExtOpSwap = 0x200,                ///< Swap contents of src and dst.
  hipMemcpyFlagExtOpIndirectSrc = 0x400,         ///< The src pointer holds the address of the real
                                                 ///< source pointer, read when the copy runs rather
                                                 ///< than when it is submitted.
  hipMemcpyFlagExtOpIndirectDst = 0x800,         ///< Same as IndirectSrc, but for the dst pointer.
  hipMemcpyFlagExtPreferComputeEngine = 0x1000,  ///< Prefer compute engine over copy engine. Linear
                                                 ///< copies only. hipExtMemcpyBatchAsync only.
  hipMemcpyFlagExtPreferLinear = 0x2000,         ///< Prefer issuing each copy individually.
                                                 ///< hipExtMemcpyBatchAsync only.
  hipMemcpyFlagExtPreferBroadcast = 0x4000       ///< Prefer one broadcast for copies with the same
                                                 ///< src and size. Linear copies only.
                                                 ///< hipExtMemcpyBatchAsync only.
} hipMemcpyFlags;

/**
 * @brief Comparison function for a per-entry wait in hipExtMemcpyBatchAsync. Numbered to match the
 * underlying HSA wait function.
 */
typedef enum hipExtMemcpyWaitOp {
  hipExtMemcpyWaitNone = 0,  ///< No wait; addr must be NULL
  hipExtMemcpyWaitLt = 1,    ///< *addr < value
  hipExtMemcpyWaitLe = 2,    ///< *addr <= value
  hipExtMemcpyWaitEq = 3,    ///< *addr == value
  hipExtMemcpyWaitNe = 4,    ///< *addr != value
  hipExtMemcpyWaitGe = 5,    ///< *addr >= value
  hipExtMemcpyWaitGt = 6     ///< *addr > value
} hipExtMemcpyWaitOp;

/**
 * @brief Per-entry wait condition for hipExtMemcpyBatchAsync, polled by the copy engine before the
 * copy.
 */
typedef struct hipExtMemcpyWait {
  void* addr;            ///< 8-byte aligned address to poll; NULL iff compareOp is None
  uint64_t value;        ///< Reference value for comparison
  uint64_t mask;         ///< AND mask applied before comparison (0 = full 64-bit word; needs 64-bit
                         ///< poll support)
  uint32_t compareOp;    ///< Comparison function; see hipExtMemcpyWaitOp
  uint32_t reserved0;    ///< Reserved; must be 0
  uint64_t reserved[4];  ///< Reserved; must be 0 (future use)
} hipExtMemcpyWait;

/**
 * @brief Atomic operation for a per-entry signal in hipExtMemcpyBatchAsync.
 */
typedef enum hipExtMemcpySignalOp {
  hipExtMemcpySignalNone = 0,   ///< No signal; addr must be NULL
  hipExtMemcpySignalWrite = 1,  ///< *addr = data
  hipExtMemcpySignalAdd = 2,    ///< *addr += data
  hipExtMemcpySignalSub = 3     ///< *addr -= data
} hipExtMemcpySignalOp;

/**
 * @brief Per-entry signal-after-copy for hipExtMemcpyBatchAsync, applied by the copy engine after
 * the copy.
 */
typedef struct hipExtMemcpySignal {
  void* addr;            ///< 8-byte aligned address to signal; NULL iff signalOp is None
  uint64_t data;         ///< Data value for the atomic operation
  uint32_t signalOp;     ///< Atomic operation; see hipExtMemcpySignalOp
  uint32_t reserved0;    ///< Reserved; must be 0
  uint64_t reserved[5];  ///< Reserved; must be 0 (future use)
} hipExtMemcpySignal;

/**
 * @brief Flags to specify order in which source pointer is accessed by Batch memcpy
 */
typedef enum hipMemcpySrcAccessOrder {
  hipMemcpySrcAccessOrderInvalid = 0x0,        ///< Default Invalid.
  hipMemcpySrcAccessOrderStream = 0x1,         ///< Access to source pointer must be in stream
                                               ///< order.
  hipMemcpySrcAccessOrderDuringApiCall = 0x2,  ///< Access to source pointer can be out of stream
                                               ///< order and all accesses must be complete before
                                               ///< API call returns.
  hipMemcpySrcAccessOrderAny = 0x3,            ///< Access to the source pointer can be out of
                                               ///< stream order and the accesses can happen even
                                               ///< after the API call return.
  hipMemcpySrcAccessOrderMax = 0x7FFFFFFF
} hipMemcpySrcAccessOrder;

/**
 * @brief Attributes for copies within a batch.
 */
typedef struct hipMemcpyAttributes {
  hipMemcpySrcAccessOrder srcAccessOrder;  ///< Source access ordering to be observed for copies
                                           ///< with this attribute.
  hipMemLocation srcLocHint;               ///< Location hint for src operand.
  hipMemLocation dstLocHint;               ///< Location hint for destination operand.
  unsigned int flags;                      ///< Additional Flags for copies. See hipMemcpyFlags.
} hipMemcpyAttributes;

/**
 * @brief Attributes for copies within a batch submitted through hipExtMemcpyBatchAsync.
 * hipMemcpyAttributes plus a reserved tail; do not cast between the two.
 */
typedef struct hipExtMemcpyAttributes {
  hipMemcpySrcAccessOrder srcAccessOrder;  ///< Source access ordering; see hipMemcpySrcAccessOrder.
  hipMemLocation srcLocHint;               ///< Location hint for src operand.
  hipMemLocation dstLocHint;               ///< Location hint for destination operand.
  unsigned int flags;                      ///< Op selection and hints; see hipMemcpyFlags.
  uint32_t reserved[8];                    ///< Reserved; must be 0 (future use).
} hipExtMemcpyAttributes;

/**
 * @brief Operand types for individual copies within a batch
 */
typedef enum hipMemcpy3DOperandType {
  hipMemcpyOperandTypePointer = 0x1,  ///< Mempcy operand is a valid pointer.
  hipMemcpyOperandTypeArray = 0x2,    ///< Memcpy operand is a valid hipArray.
  hipMemcpyOperandTypeMax = 0x7FFFFFFF
} hipMemcpy3DOperandType;

/**
 * @brief Struct representing offset into a hipArray_t in elements.
 */
typedef struct hipOffset3D {
  size_t x;
  size_t y;
  size_t z;
} hipOffset3D;

/**
 * @brief Struct representing an operand for copy with hipMemcpy3DBatchAsync.
 */
typedef struct hipMemcpy3DOperand {
  hipMemcpy3DOperandType type;
  union {
    struct {
      void* ptr;
      size_t rowLength;        ///< Length of each row in elements.
      size_t layerHeight;      ///< Height of each layer in elements.
      hipMemLocation locHint;  ///< Location Hint for the operand.
    } ptr;
    struct {
      hipArray_t array;    ///< Array struct for hipMemcpyOperandTypeArray.
      hipOffset3D offset;  ///< Offset into array in elements.
    } array;
  } op;
} hipMemcpy3DOperand;

/**
 * @brief HIP 3D Batch Op
 */
typedef struct hipMemcpy3DBatchOp {
  hipMemcpy3DOperand src;
  hipMemcpy3DOperand dst;
  hipExtent extent;
  hipMemcpySrcAccessOrder srcAccessOrder;
  unsigned int flags;
} hipMemcpy3DBatchOp;

typedef struct hipMemcpy3DPeerParms {
  hipArray_t srcArray;   ///< Source memory address
  hipPos srcPos;         ///< Source position offset
  hipPitchedPtr srcPtr;  ///< Pitched source memory address
  int srcDevice;         ///< Source device
  hipArray_t dstArray;   ///< Destination memory address
  hipPos dstPos;         ///< Destination position offset
  hipPitchedPtr dstPtr;  ///< Pitched destination memory address
  int dstDevice;         ///< Destination device
  hipExtent extent;      ///< Requested memory copy size
} hipMemcpy3DPeerParms;

typedef enum hipFunction_attribute {
  HIP_FUNC_ATTRIBUTE_MAX_THREADS_PER_BLOCK,  ///< The maximum number of threads per block. Depends
                                             ///< on function and device.
  HIP_FUNC_ATTRIBUTE_SHARED_SIZE_BYTES,  ///< The statically allocated shared memory size in bytes
                                         ///< per block required by the function.
  HIP_FUNC_ATTRIBUTE_CONST_SIZE_BYTES,  ///< The user-allocated constant memory by the function in
                                        ///< bytes.
  HIP_FUNC_ATTRIBUTE_LOCAL_SIZE_BYTES,  ///< The local memory usage of each thread by this function
                                        ///< in bytes.
  HIP_FUNC_ATTRIBUTE_NUM_REGS,  ///< The number of registers used by each thread of this function.
  HIP_FUNC_ATTRIBUTE_PTX_VERSION,  ///< PTX version
  HIP_FUNC_ATTRIBUTE_BINARY_VERSION,  ///< Binary version
  HIP_FUNC_ATTRIBUTE_CACHE_MODE_CA,  ///< Cache mode
  HIP_FUNC_ATTRIBUTE_MAX_DYNAMIC_SHARED_SIZE_BYTES,  ///< The maximum dynamic shared memory per
                                                     ///< block for this function in bytes.
  HIP_FUNC_ATTRIBUTE_PREFERRED_SHARED_MEMORY_CARVEOUT,  ///< The shared memory carveout preference
                                                        ///< in percent of the maximum shared
                                                        ///< memory.
  HIP_FUNC_ATTRIBUTE_CLUSTER_DIM_MUST_BE_SET,  ///< the kernel must launch with a valid cluster size
                                               ///< specified.
  HIP_FUNC_ATTRIBUTE_REQUIRED_CLUSTER_WIDTH,  ///< The required cluster width in blocks
  HIP_FUNC_ATTRIBUTE_REQUIRED_CLUSTER_HEIGHT,  ///< The required cluster height in blocks
  HIP_FUNC_ATTRIBUTE_REQUIRED_CLUSTER_DEPTH,  ///< The required cluster depth in blocks
  HIP_FUNC_ATTRIBUTE_NON_PORTABLE_CLUSTER_SIZE_ALLOWED,  ///< Is the function allowed to launch with
                                                         ///< non-portable cluster size.
  HIP_FUNC_ATTRIBUTE_CLUSTER_SCHEDULING_POLICY_PREFERENCE,  ///< The block scheduling policy of a
                                                            ///< function.
  HIP_FUNC_ATTRIBUTE_MAX
} hipFunction_attribute;

typedef enum hipPointer_attribute {
  HIP_POINTER_ATTRIBUTE_CONTEXT = 1,                 ///< The context on which a pointer was
                                                     ///< allocated
                                                     ///< @warning This attribute is not supported
                                                     ///< in HIP
  HIP_POINTER_ATTRIBUTE_MEMORY_TYPE,                 ///< memory type describing the location of a
                                                     ///< pointer
  HIP_POINTER_ATTRIBUTE_DEVICE_POINTER,              ///< address at which the pointer is allocated
                                                     ///< on the device
  HIP_POINTER_ATTRIBUTE_HOST_POINTER,                ///< address at which the pointer is allocated
                                                     ///< on the host
  HIP_POINTER_ATTRIBUTE_P2P_TOKENS,                  ///< A pair of tokens for use with Linux kernel
                                                     ///< interface
                                                     ///< @warning This attribute is not supported
                                                     ///< in HIP
  HIP_POINTER_ATTRIBUTE_SYNC_MEMOPS,                 ///< Synchronize every synchronous memory
                                                     ///< operation initiated on this region
  HIP_POINTER_ATTRIBUTE_BUFFER_ID,                   ///< Unique ID for an allocated memory region
  HIP_POINTER_ATTRIBUTE_IS_MANAGED,                  ///< Indicates if the pointer points to managed
                                                     ///< memory
  HIP_POINTER_ATTRIBUTE_DEVICE_ORDINAL,              ///< device ordinal of a device on which a
                                                     ///< pointer was allocated or registered
  HIP_POINTER_ATTRIBUTE_IS_LEGACY_HIP_IPC_CAPABLE,   ///< if this pointer maps to an allocation
                                                     ///< that is suitable for hipIpcGetMemHandle
                                                     ///< @warning This attribute is not supported
                                                     ///< in
                                                     ///< HIP
  HIP_POINTER_ATTRIBUTE_RANGE_START_ADDR,            ///< Starting address for this requested
                                                     ///< pointer
  HIP_POINTER_ATTRIBUTE_RANGE_SIZE,                  ///< Size of the address range for this
                                                     ///< requested pointer
  HIP_POINTER_ATTRIBUTE_MAPPED,                      ///< tells if this pointer is in a valid
                                                     ///< address range that is mapped to a backing
                                                     ///< allocation
  HIP_POINTER_ATTRIBUTE_ALLOWED_HANDLE_TYPES,        ///< Bitmask of allowed
                                                     ///< hipmemAllocationHandleType for this
                                                     ///< allocation @warning This attribute is not
                                                     ///< supported in HIP
  HIP_POINTER_ATTRIBUTE_IS_GPU_DIRECT_RDMA_CAPABLE,  ///< returns if the memory referenced by
                                                     ///< this pointer can be used with the
                                                     ///< GPUDirect RDMA API
                                                     ///< @warning This attribute is not supported
                                                     ///< in HIP
  HIP_POINTER_ATTRIBUTE_ACCESS_FLAGS,                ///< Returns the access flags the device
                                                     ///< associated with for the corresponding
                                                     ///< memory referenced by the ptr
  HIP_POINTER_ATTRIBUTE_MEMPOOL_HANDLE               ///< Returns the mempool handle for the
                                                     ///< allocation if
                                                     ///< it was allocated from a mempool
                                                     ///< @warning This attribute is not supported
                                                     ///< in HIP
} hipPointer_attribute;

/**
 * @}
 */

/**
 * @addtogroup GlobalDefs
 * @{
 */
typedef struct ihipCtx_t* hipCtx_t;
typedef struct ihipExecutionCtx_t* hipExecutionCtx_t;
typedef struct ihipDevResourceDesc_t* hipDevResourceDesc_t;
typedef struct ihipStream_t* hipStream_t;
typedef struct ihipModule_t* hipModule_t;
typedef struct ihipModuleSymbol_t* hipFunction_t;
typedef struct ihipLinkState_t* hipLinkState_t;
typedef struct ihipLibrary_t* hipLibrary_t;
typedef struct ihipKernel_t* hipKernel_t;

/**
 * @brief HIP memory pool
 */
typedef struct ihipMemPoolHandle_t* hipMemPool_t;
typedef struct ihipEvent_t* hipEvent_t;
typedef void* hipExternalMemory_t;
typedef void* hipExternalSemaphore_t;
typedef struct _hipGraphicsResource hipGraphicsResource;
typedef hipGraphicsResource* hipGraphicsResource_t;

/**
 * @brief An opaque value that represents a hip graph
 */
typedef struct ihipGraph* hipGraph_t;

/**
 * @brief An opaque value that represents a hip graph node
 */
typedef struct hipGraphNode* hipGraphNode_t;

/**
 * @brief An opaque value that represents a hip graph Exec
 */
typedef struct hipGraphExec* hipGraphExec_t;

/**
 * @brief An opaque value that represents a user obj
 */
typedef struct hipUserObject* hipUserObject_t;

/**
 * @brief Generic handle for memory allocation
 */
typedef struct ihipMemGenericAllocationHandle* hipMemGenericAllocationHandle_t;
#define HIP_LAUNCH_PARAM_BUFFER_POINTER ((void*)0x01)
#define HIP_LAUNCH_PARAM_BUFFER_SIZE ((void*)0x02)
#define HIP_LAUNCH_PARAM_END ((void*)0x03)

typedef enum hipDevResourceType {
  hipDevResourceTypeInvalid = 0,
  hipDevResourceTypeSm = 1,
  hipDevResourceTypeWorkqueueConfig = 1000,
  hipDevResourceTypeWorkqueue = 10000
} hipDevResourceType;

typedef enum hipDevSmResourceGroup_flags {
  hipDevSmResourceGroupDefault = 0,
  hipDevSmResourceGroupBackfill = 0x1
} hipDevSmResourceGroup_flags;

typedef enum hipDevSmResourceSplitByCount_flags {
  hipDevSmResourceSplitIgnoreSmCoscheduling = 0x1,
  hipDevSmResourceSplitMaxPotentialClusterSize = 0x2
} hipDevSmResourceSplitByCount_flags;

typedef enum hipDevWorkqueueConfigScope {
  hipDevWorkqueueConfigScopeDeviceCtx = 0,
  hipDevWorkqueueConfigScopeGreenCtxBalanced = 1
} hipDevWorkqueueConfigScope;

#define HIP_RESOURCE_ABI_BYTES 40

typedef struct hipDevSmResource {
  unsigned int smCount;
  unsigned int minSmPartitionSize;
  unsigned int smCoscheduledAlignment;
  unsigned int flags;
} hipDevSmResource;

typedef struct hipDevWorkqueueConfigResource {
  int device;
  unsigned int wqConcurrencyLimit;
  hipDevWorkqueueConfigScope sharingScope;
} hipDevWorkqueueConfigResource;

typedef struct hipDevWorkqueueResource {
  unsigned char reserved[HIP_RESOURCE_ABI_BYTES];
} hipDevWorkqueueResource;

typedef struct hipDevResource_st {
  hipDevResourceType type;
  unsigned char _internal_padding[92];
  union {
    hipDevSmResource sm;
    hipDevWorkqueueConfigResource wqConfig;
    hipDevWorkqueueResource wq;
    unsigned char _oversize[HIP_RESOURCE_ABI_BYTES];
  };
  struct hipDevResource_st* nextResource;
} hipDevResource;

typedef struct hipDevSmResourceGroupParams_st {
  unsigned int smCount;
  unsigned int coscheduledSmCount;
  unsigned int preferredCoscheduledSmCount;
  unsigned int flags;
  unsigned int reserved[12];
} hipDevSmResourceGroupParams;

typedef int hipDevice_t;

typedef enum hipDeviceP2PAttr {
  hipDevP2PAttrPerformanceRank = 0,
  hipDevP2PAttrAccessSupported,
  hipDevP2PAttrNativeAtomicSupported,
  hipDevP2PAttrHipArrayAccessSupported
} hipDeviceP2PAttr;

typedef enum hipDriverEntryPointQueryResult {
  hipDriverEntryPointSuccess = 0,
  hipDriverEntryPointSymbolNotFound = 1,
  hipDriverEntryPointVersionNotSufficent = 2
} hipDriverEntryPointQueryResult;

#define hipIpcMemLazyEnablePeerAccess 0x01
#define HIP_IPC_HANDLE_SIZE 64

typedef struct hipIpcMemHandle_st {
  char reserved[HIP_IPC_HANDLE_SIZE];
} hipIpcMemHandle_t;

typedef struct hipIpcEventHandle_st {
  char reserved[HIP_IPC_HANDLE_SIZE];
} hipIpcEventHandle_t;

typedef struct hipMemFabricHandle_st {
  unsigned char data[HIP_IPC_HANDLE_SIZE];
} hipMemFabricHandle_t;

typedef struct hipFuncAttributes {
  int binaryVersion;
  int cacheModeCA;
  size_t constSizeBytes;
  size_t localSizeBytes;
  int maxDynamicSharedSizeBytes;
  int maxThreadsPerBlock;
  int numRegs;
  int preferredShmemCarveout;
  int ptxVersion;
  size_t sharedSizeBytes;
} hipFuncAttributes;

/**
 * @note In HIP device limit-related APIs, any input limit value other than those defined in the
 * enum is treated as "UnsupportedLimit" by default.
 */
enum hipLimit_t {
  hipLimitStackSize = 0x0,               ///< Limit of stack size in bytes on the current device,
                                         ///< per thread. The size is in units of 256 dwords, up to
                                         ///< the limit of (128K - 16)
  hipLimitPrintfFifoSize = 0x01,         ///< Size limit in bytes of fifo used by printf call on the
                                         ///< device. Currently not supported
  hipLimitMallocHeapSize = 0x02,         ///< Limit of heap size in bytes on the current device,
                                         ///< should be less than the global memory size on the
                                         ///< device
  hipLimitPersistingL2CacheSize = 0x03,  ///< Requested persisting L2 cache size in bytes for the
                                         ///< current device. This size can be set to a value up to
                                         ///< persistingL2CacheMaxSize reported in hipDeviceProp_t.
  hipExtLimitScratchMin = 0x1000,        ///< Minimum allowed value in bytes for scratch limit on
                                         ///< this device. Valid only on Rocm device. This is read
                                         ///< only.
  hipExtLimitScratchMax = 0x1001,        ///< Maximum allowed value in bytes for scratch limit on
                                         ///< this device. Valid only on Rocm device. This is read
                                         ///< only.
  hipExtLimitScratchCurrent = 0x1002,    ///< Current scratch limit threshold in bytes on this
                                         ///< device. Must be between hipExtLimitScratchMin and
                                         ///< hipExtLimitScratchMaxValid values. Valid only on Rocm
                                         ///< device. This can be modified.
  hipLimitRange                          ///< Supported limit range
};

/**
 * @brief Default stream creation flags. These are used with hipStreamCreate().
 */
#define hipStreamDefault 0x00

#define hipStreamNonBlocking 0x01  ///< Stream does not implicitly synchronize with null stream.

#define hipEventDefault 0x0  ///< Default flags.

/**
 * @brief Waiting will yield CPU. Power-friendly and usage-friendly but may increase latency.
 */
#define hipEventBlockingSync 0x1

/**
 * @brief Disable event's capability to record timing information. May improve performance.
 */
#define hipEventDisableTiming 0x2

/**
 * @brief Event can support IPC. hipEventDisableTiming also must be set.
 */
#define hipEventInterprocess 0x4

#define hipEventRecordDefault 0x00  ///< Default flag.

/**
 * @brief Event is captured in the graph as an external event node when performing stream capture.
 */
#define hipEventRecordExternal 0x01

#define hipEventWaitDefault 0x00  ///< Default flag.

/**
 * @brief Wait is captured in the graph as an external event node when performing stream capture.
 */
#define hipEventWaitExternal 0x01

/**
 * @brief Disable performing a system scope sequentially consistent memory fence when the event
 * transitions from recording to recorded. This can be used for events that are only being used to
 * measure timing, and do not require the event inspection operations (see ::hipEventSynchronize,
 * ::hipEventQuery, and ::hipEventElapsedTime) to synchronize-with the work on which the recorded
 * event (see ::hipEventRecord) is waiting. On some AMD GPU devices this can improve the accuracy of
 * timing measurements by avoiding the cost of cache writeback and invalidation, and the performance
 * impact of those actions on the execution of following work.
 */
#define hipEventDisableSystemFence 0x20000000

/**
 * @brief Use a device-scope release when recording this event. This flag is useful to obtain more
 * precise timings of commands between events. The flag is a no-op on CUDA platforms.
 */
#define hipEventReleaseToDevice 0x40000000

/**
 * @brief Use a system-scope release when recording this event. This flag is useful to make
 * non-coherent host memory visible to the host. The flag is a no-op on CUDA platforms.
 */
#define hipEventReleaseToSystem 0x80000000

/**
 * @brief Default flag. Equivalent to hipEnablePerThreadDefaultStream if compiled with
 *  -fgpu-default-stream=per-thread flag or HIP_API_PER_THREAD_DEFAULT_STREAM macro is
 * defined.
 */
#define hipEnableDefault 0x0

/**
 * @brief Search for all symbols except the corresponding per-thread versions.
 */
#define hipEnableLegacyStream 0x1

/**
 * @brief Search for all symbols including the per-thread versions. If a per-thread version cannot
 * be found, returns the legacy version.
 */
#define hipEnablePerThreadDefaultStream 0x2

#define hipHostAllocDefault 0x0  ///< Default pinned memory allocation on the host.

/**
 * @brief Default pinned memory allocation on the host.
 *
 * @note This is the same definition as #hipHostAllocPortable.
 */
#define hipHostMallocDefault 0x0

#define hipHostAllocPortable 0x1  ///< Memory is considered allocated by all contexts.

/**
 * @brief Memory is considered allocated by all contexts.
 *
 * @note This is the same definition as #hipHostAllocPortable.
 */
#define hipHostMallocPortable 0x1

/**
 * @brief Map the allocation into the address space for the current device. The device pointer can
 * be obtained with #hipHostGetDevicePointer.
 */
#define hipHostAllocMapped 0x2

/**
 * @brief Map the allocation into the address space for the current device. The device pointer can
 * be obtained with #hipHostGetDevicePointer.
 *
 * @note This is the same #hipHostMallocMapped.
 */
#define hipHostMallocMapped 0x2

/**
 * @brief Allocates the memory as write-combined. On some system configurations, write-combined
 * allocation may be transferred faster across the PCI Express bus, however, could have low read
 * efficiency by most CPUs. It's a good option for data transfer from host to device via mapped
 * pinned memory.
 *
 * @note This flag is only for CUDA source compatibility but not functional within HIP runtime,
 * because the allocation path is currently not supported on the AMD platform.
 */
#define hipHostAllocWriteCombined 0x4

/**
 * @brief Allocates the memory as write-combined. On some system configurations, write-combined
 * allocation may be transferred faster across the PCI Express bus, however, could have low read
 * efficiency by most CPUs. It's a good option for data transfer from host to device via mapped
 * pinned memory.
 *
 * @note This flag is the same definition as #hipHostAllocWriteCombined which is equivalent to
 * cudaHostAllocWriteCombined. It is only for CUDA source compatibility but not functional within
 * HIP runtime, because the allocation path is currently not supported on the AMD platform.
 */
#define hipHostMallocWriteCombined 0x4

/**
 * @brief Host memory will be forcedly allocated on extended fine grained system memory pool which
 * is with MTYPE_UC.
 *
 * @note This allocation flag is applicable on AMD devices, except for Navi4X, in Linux only.
 */
#define hipHostMallocUncached 0x10000000

#define hipHostAllocUncached hipHostMallocUncached  ///< Alias of #hipHostMallocUncached.

/**
 * @brief Host memory allocation will follow numa policy set by user.
 *
 * @note This numa allocation flag is applicable on Linux, under development on Windows.
 */
#define hipHostMallocNumaUser 0x20000000

/**
 * @brief Allocate coherent memory. Overrides HIP_HOST_COHERENT for specific allocation.
 */
#define hipHostMallocCoherent 0x40000000

/**
 * @brief Allocate non-coherent memory. Overrides HIP_HOST_COHERENT for specific allocation.
 */
#define hipHostMallocNonCoherent 0x80000000

#define hipMemAttachGlobal 0x01  ///< Memory can be accessed by any stream on any device

#define hipMemAttachHost 0x02  ///< Memory cannot be accessed by any stream on any device.

/**
 * @brief Memory can only be accessed by a single stream on the associated device.
 */
#define hipMemAttachSingle 0x04

#define hipDeviceMallocDefault 0x0  ///< Default device memory allocation flag.

#define hipDeviceMallocFinegrained 0x1  ///< Memory is allocated in fine grained region of device.

#define hipMallocSignalMemory 0x2  ///< Memory represents a HSA signal.

#define hipDeviceMallocUncached 0x3  ///< Memory allocated will be uncached.

#define hipDeviceMallocContiguous 0x4  ///< Memory allocated will be contiguous.

#define hipHostRegisterDefault 0x0  ///< Memory is Mapped and Portable.

#define hipHostRegisterPortable 0x1  ///< Memory is considered registered by all contexts.

/**
 * @brief Map the allocation into the address space for the current device. The device pointer can
 * be obtained with #hipHostGetDevicePointer.
 */
#define hipHostRegisterMapped 0x2

/**
 * @brief The passed memory pointer is treated as pointing to some memory-mapped I/O space, e.g.
 * belonging to a third-party PCIe device, and it will be marked as non cache-coherent and
 * contiguous.
 */
#define hipHostRegisterIoMemory 0x4

#define hipHostRegisterReadOnly 0x08  ///< This flag is ignored On AMD devices.

#define hipExtHostRegisterCoarseGrained 0x8  ///< Coarse Grained host memory lock.

/**
 * @brief Map host memory onto extended fine grained access host memory pool when enabled. It is
 * applicable on AMD devices, except for Navi4X, in Linux only.
 */
#define hipExtHostRegisterUncached 0x80000000

#define hipDeviceScheduleAuto 0x0  ///< Automatically select between Spin and Yield.

/**
 * @brief Dedicate a CPU core to spin-wait. Provides lowest latency, but burns a CPU core and may
 * consume more power.
 */
#define hipDeviceScheduleSpin 0x1

/**
 * @brief Yield the CPU to the operating system when waiting. May increase latency, but lowers power
 * and is friendlier to other threads in the system.
 */
#define hipDeviceScheduleYield 0x2

/**
 * @brief Use blocking synchronization when waiting on the device.
 */
#define hipDeviceScheduleBlockingSync 0x4
#define hipDeviceScheduleMask 0x7

#define hipDeviceMapHost 0x8  ///< Support mapping host memory into the device address space.

#define hipDeviceLmemResizeToMax 0x10  ///< Resize the per-thread local memory to the maximum size.

/**
 * @brief Indicates that the deviceFlags passed to hipInitDevice() are valid and should be applied.
 */
#define hipInitDeviceFlagsAreValid 0x1

#define hipArrayDefault 0x00  ///< Default HIP array allocation flag.
#define hipArrayLayered 0x01
#define hipArraySurfaceLoadStore 0x02
#define hipArrayCubemap 0x04
#define hipArrayTextureGather 0x08
#define hipOccupancyDefault 0x00
#define hipOccupancyDisableCachingOverride 0x01
#define hipCooperativeLaunchMultiDeviceNoPreSync 0x01
#define hipCooperativeLaunchMultiDeviceNoPostSync 0x02
#define hipCpuDeviceId ((int)-1)

#define hipInvalidDeviceId ((int)-2)  ///< Sentinel value representing an invalid device ordinal.

#define hipExtAnyOrderLaunch 0x01  ///< AnyOrderLaunch of kernels.

#define hipStreamWaitValueGte 0x0  ///< Wait until *ptr & mask >= value.

#define hipStreamWaitValueEq 0x1  ///< Wait until *ptr & mask == value.

#define hipStreamWaitValueAnd 0x2  ///< Wait until ((*ptr & mask) & value) != 0.

#define hipStreamWaitValueNor 0x3  ///< Wait until ~((*ptr & mask) | (value & mask)) != 0.
#define hipStreamWriteValueDefault 0x0
#define hipExtStreamWriteValueIncrement 0x1000
#define hipExtStreamWriteValueDecrement 0x1001

/**
 * @brief Operations for hipStreamBatchMemOp
 */
typedef enum hipStreamBatchMemOpType {
  hipStreamMemOpWaitValue32 = 0x1,
  hipStreamMemOpWriteValue32 = 0x2,
  hipStreamMemOpWaitValue64 = 0x4,
  hipStreamMemOpWriteValue64 = 0x5,
  hipStreamMemOpBarrier = 0x6,           ///< Currently not supported
  hipStreamMemOpFlushRemoteWrites = 0x3  ///< Currently not supported
} hipStreamBatchMemOpType;

/**
 * @brief Union representing batch memory operation parameters for HIP streams.
 *
 * hipStreamBatchMemOpParams is used to specify the parameters for batch memory
 * operations in a HIP stream. This union supports various operations including
 * waiting for a specific value, writing a value, and different flags for wait conditions.
 *
 * The union includes fields for different types of operations defined in the
 * enum hipStreamBatchMemOpType:
 * - hipStreamMemOpWaitValue32:  Wait for a 32-bit value.
 * - hipStreamMemOpWriteValue32: Write a 32-bit value.
 * - hipStreamMemOpWaitValue64:  Wait for a 64-bit value.
 * - hipStreamMemOpWriteValue64: Write a 64-bit value.
 *
 * Each operation type includes an address, the value to wait for or write, flags, and an
 * optional alias that is not relevant on AMD GPUs. Flags can be used to specify different
 * wait conditions such as equality, bitwise AND, greater than or equal, and bitwise NOR.
 *
 * Example usage:
 * @code
 * hipStreamBatchMemOpParams myArray[2];
 * myArray[0].operation = hipStreamMemOpWaitValue32;
 * myArray[0].waitValue.address = waitAddr1;
 * myArray[0].waitValue.value = 0x1;
 * myArray[0].waitValue.flags = CU_STREAM_WAIT_VALUE_EQ;
 *
 * myArray[1].operation = hipStreamMemOpWriteValue32;
 * myArray[1].writeValue.address = writeAddr1;
 * myArray[1].writeValue.value = 0x1;
 * myArray[1].writeValue.flags = 0x0;
 *
 * result = hipStreamBatchMemOp(stream, 2, myArray, 0);
 * @endcode
 */
typedef union hipStreamBatchMemOpParams_union {
  hipStreamBatchMemOpType operation;
  struct hipStreamMemOpWaitValueParams_t {
    hipStreamBatchMemOpType operation;
    hipDeviceptr_t address;
    union {
      uint32_t value;
      uint64_t value64;
    };
    unsigned int flags;
    hipDeviceptr_t alias;  ///< Not valid for AMD backend. Initial value is unimportant
  } waitValue;
  struct hipStreamMemOpWriteValueParams_t {
    hipStreamBatchMemOpType operation;
    hipDeviceptr_t address;
    union {
      uint32_t value;
      uint64_t value64;
    };
    unsigned int flags;
    hipDeviceptr_t alias;  ///< Not valid for AMD backend. Initial value is unimportant
  } writeValue;
  struct hipStreamMemOpFlushRemoteWritesParams_t {
    hipStreamBatchMemOpType operation;
    unsigned int flags;
  } flushRemoteWrites;  ///< Currently not supported on AMD
  struct hipStreamMemOpMemoryBarrierParams_t {
    hipStreamBatchMemOpType operation;
    unsigned int flags;
  } memoryBarrier;      ///< Currently not supported on AMD
  uint64_t pad[6];
} hipStreamBatchMemOpParams;

/**
 * @brief Structure representing node parameters for batch memory operations in HIP graphs.
 *
 * hipBatchMemOpNodeParams is used to specify the parameters for batch memory
 * operations in HIP graphs. This struct includes the context to use for the operations, the
 * number of operations, and an array of hipStreamBatchMemOpParams that describe the operations.
 *
 * The structure includes the following fields:
 * - ctx: The HIP context to use for the operations.
 * - count: The number of operations in the paramArray.
 * - paramArray: A pointer to an array of hipStreamBatchMemOpParams.
 * - flags: Flags to control the node.
 *
 * Example usage:
 * @code
 * hipBatchMemOpNodeParams nodeParams;
 * nodeParams.ctx = context;
 * nodeParams.count = ARRAY_SIZE;
 * nodeParams.paramArray = myArray;
 * nodeParams.flags = 0;
 *
 * Pass nodeParams to a HIP graph APIs hipGraphAddBatchMemOpNode, hipGraphBatchMemOpNodeGetParams,
 * hipGraphBatchMemOpNodeSetParams, hipGraphExecBatchMemOpNodeSetParams
 * @endcode
 */
typedef struct hipBatchMemOpNodeParams {
  hipCtx_t ctx;
  unsigned int count;
  hipStreamBatchMemOpParams* paramArray;
  unsigned int flags;
} hipBatchMemOpNodeParams;

#define hipStreamPerThread ((hipStream_t)2)  ///< Implicit stream per application thread.
#define hipStreamLegacy ((hipStream_t)1)
#define hipExternalMemoryDedicated 0x1

/**
 * @brief HIP Memory Advise values
 *
 * @note This memory advise enumeration is used on Linux, not Windows.
 */
typedef enum hipMemoryAdvise {
  hipMemAdviseSetReadMostly = 1,           ///< Data will mostly be read and only occassionally be
                                           ///< written to
  hipMemAdviseUnsetReadMostly = 2,         ///< Undo the effect of hipMemAdviseSetReadMostly
  hipMemAdviseSetPreferredLocation = 3,    ///< Set the preferred location for the data as the
                                           ///< specified device
  hipMemAdviseUnsetPreferredLocation = 4,  ///< Clear the preferred location for the data
  hipMemAdviseSetAccessedBy = 5,           ///< Data will be accessed by the specified device so
                                           ///< prevent page faults as much as possible
  hipMemAdviseUnsetAccessedBy = 6,         ///< Let HIP to decide on the page faulting policy for
                                           ///< the specified device
  hipMemAdviseSetCoarseGrain = 100,        ///< The default memory model is fine-grain. That allows
                                           ///< coherent operations between host and device, while
                                           ///< executing kernels. The coarse-grain can be used for
                                           ///< data that only needs to be coherent at dispatch
                                           ///< boundaries for better performance
  hipMemAdviseUnsetCoarseGrain = 101       ///< Restores cache coherency policy back to fine-grain
} hipMemoryAdvise;

/**
 * @brief HIP Coherency Mode
 */
typedef enum hipMemRangeCoherencyMode {
  hipMemRangeCoherencyModeFineGrain = 0,     ///< Updates to memory with this attribute can be done
                                             ///< coherently from all devices
  hipMemRangeCoherencyModeCoarseGrain = 1,   ///< Writes to memory with this attribute can be
                                             ///< performed by a single device at a time
  hipMemRangeCoherencyModeIndeterminate = 2  ///< Memory region queried contains subregions with
                                             ///< both hipMemRangeCoherencyModeFineGrain and
                                             ///< hipMemRangeCoherencyModeCoarseGrain attributes
} hipMemRangeCoherencyMode;

/**
 * @brief HIP range attributes
 */
typedef enum hipMemRangeAttribute {
  hipMemRangeAttributeReadMostly = 1,            ///< Whether the range will mostly be read and only
                                                 ///< occassionally be written to
  hipMemRangeAttributePreferredLocation = 2,     ///< The preferred location of the range
  hipMemRangeAttributeAccessedBy = 3,            ///< Memory range has hipMemAdviseSetAccessedBy set
                                                 ///< for the specified device
  hipMemRangeAttributeLastPrefetchLocation = 4,  ///< The last location to where the range was
                                                 ///< prefetched
  hipMemRangeAttributeCoherencyMode = 100        ///< Returns coherency mode @ref
                                                 ///< hipMemRangeCoherencyMode for the range
} hipMemRangeAttribute;

/**
 * @brief HIP memory pool attributes
 */
typedef enum hipMemPoolAttr {
  hipMemPoolReuseFollowEventDependencies = 0x1,    ///< (value type = int) Allow @p hipMemAllocAsync
                                                   ///< to use memory asynchronously freed in
                                                   ///< another streams as long as a stream ordering
                                                   ///< dependency of the allocating stream on the
                                                   ///< free action exists. hip events and null
                                                   ///< stream interactions can create the required
                                                   ///< stream ordered dependencies. (default
                                                   ///< enabled)
  hipMemPoolReuseAllowOpportunistic = 0x2,         ///< (value type = int) Allow reuse of already
                                                   ///< completed frees when there is no dependency
                                                   ///< between the free and allocation. (default
                                                   ///< enabled)
  hipMemPoolReuseAllowInternalDependencies = 0x3,  ///< (value type = int) Allow @p hipMemAllocAsync
                                                   ///< to insert new stream dependencies in order
                                                   ///< to establish the stream ordering required to
                                                   ///< reuse a piece of memory released by
                                                   ///< cuFreeAsync (default enabled).
  hipMemPoolAttrReleaseThreshold = 0x4,            ///< (value type = uint64_t) Amount of reserved
                                                   ///< memory in bytes to hold onto before trying
                                                   ///< to release memory back to the OS. When more
                                                   ///< than the release threshold bytes of memory
                                                   ///< are held by the memory pool, the allocator
                                                   ///< will try to release memory back to the OS on
                                                   ///< the next call to stream, event or context
                                                   ///< synchronize. (default 0)
  hipMemPoolAttrReservedMemCurrent = 0x5,          ///< (value type = uint64_t) Amount of backing
                                                   ///< memory currently allocated for the mempool.
  hipMemPoolAttrReservedMemHigh = 0x6,             ///< (value type = uint64_t) High watermark of
                                                   ///< backing memory allocated for the mempool
                                                   ///< since the last time it was reset. High
                                                   ///< watermark can only be reset to zero.
  hipMemPoolAttrUsedMemCurrent = 0x7,              ///< (value type = uint64_t) Amount of memory
                                                   ///< from the pool that is currently in use by
                                                   ///< the application.
  hipMemPoolAttrUsedMemHigh = 0x8                  ///< (value type = uint64_t) High watermark of
                                                   ///< the amount of memory from the pool that was
                                                   ///< in use by the application since the last
                                                   ///< time it was reset. High watermark can only
                                                   ///< be reset to zero.
} hipMemPoolAttr;

/**
 * @brief Specifies the memory protection flags for mapping
 */
typedef enum hipMemAccessFlags {
  hipMemAccessFlagsProtNone = 0,      ///< Default, make the address range not accessible
  hipMemAccessFlagsProtRead = 1,      ///< Set the address range read accessible
  hipMemAccessFlagsProtReadWrite = 3  ///< Set the address range read-write accessible
} hipMemAccessFlags;

/**
 * @brief Memory access descriptor structure is used to specify memory access permissions for a
 * virtual memory region in Virtual Memory Management API. This structure changes read, and write
 * permissions for specific memory regions.
 */
typedef struct hipMemAccessDesc {
  hipMemLocation location;  ///< Location on which the accessibility has to change
  hipMemAccessFlags flags;  ///< Accessibility flags to set
} hipMemAccessDesc;

/**
 * @brief Defines the allocation types
 */
typedef enum hipMemAllocationType {
  hipMemAllocationTypeInvalid = 0x0,
  hipMemAllocationTypePinned = 0x1,  ///< This allocation type is 'pinned', i.e. cannot migrate from
                                     ///< its current location while the application is actively
                                     ///< using it
  hipMemAllocationTypeManaged = 0x2,
  hipMemAllocationTypeUncached = 0x40000000,  ///< Allocation is uncached memory.
  hipMemAllocationTypeMax = 0x7FFFFFFF
} hipMemAllocationType;

/**
 * @brief Flags for specifying handle types for memory pool allocations
 */
typedef enum hipMemAllocationHandleType {
  hipMemHandleTypeNone = 0x0,                 ///< Does not allow any export mechanism
  hipMemHandleTypePosixFileDescriptor = 0x1,  ///< Allows a file descriptor for exporting. Permitted
                                              ///< only on POSIX systems
  hipMemHandleTypeWin32 = 0x2,                ///< Allows a Win32 NT handle for exporting. (HANDLE)
  hipMemHandleTypeWin32Kmt = 0x4,             ///< Allows a Win32 KMT handle for exporting.
                                              ///< (D3DKMT_HANDLE)
  hipMemHandleTypeFabric = 0x8                ///< Allows a fabric handle to be used for exporting.
} hipMemAllocationHandleType;

/**
 * @brief Specifies the properties of allocations made from the pool.
 */
typedef struct hipMemPoolProps {
  hipMemAllocationType allocType;          ///< Allocation type. Currently must be specified as @p
                                           ///< hipMemAllocationTypePinned
  hipMemAllocationHandleType handleTypes;  ///< Handle types that will be supported by allocations
                                           ///< from the pool
  hipMemLocation location;                 ///< Location where allocations should reside
  void* win32SecurityAttributes;           ///< Windows-specific LPSECURITYATTRIBUTES required when
                                           ///< @p hipMemHandleTypeWin32 is specified
  size_t maxSize;                          ///< Maximum pool size. When set to 0, defaults to a
                                           ///< system dependent value
  unsigned char reserved[56];              ///< Reserved for future use, must be 0
} hipMemPoolProps;

/**
 * @brief Opaque data structure for exporting a pool allocation
 */
typedef struct hipMemPoolPtrExportData {
  unsigned char reserved[64];
} hipMemPoolPtrExportData;

/**
 * @warning On AMD devices and some Nvidia devices, these hints and controls are ignored.
 */
typedef enum hipFuncAttribute {
  hipFuncAttributeMaxDynamicSharedMemorySize = 8,  ///< The maximum number of bytes requested for
                                                   ///< dynamically allocated shared memory
  hipFuncAttributePreferredSharedMemoryCarveout = 9,  ///< Sets the percentage of total shared
                                                      ///< memory allocated as the shared memory
                                                      ///< carveout
  hipFuncAttributeClusterDimMustBeSet = 10,  ///< The kernel must launch with a valid cluster size
                                             ///< specified.
  hipFuncAttributeRequiredClusterWidth = 11,  ///< The required cluster width in blocks
  hipFuncAttributeRequiredClusterHeight = 12,  ///< The required cluster height in blocks
  hipFuncAttributeRequiredClusterDepth = 13,  ///< The required cluster depth in blocks
  hipFuncAttributeNonPortableClusterSizeAllowed = 14,  ///< Is the function allowed to launch with
                                                       ///< non-portable cluster size.
  hipFuncAttributeClusterSchedulingPolicyPreference = 15,  ///< The block scheduling policy of a
                                                           ///< function.
  hipFuncAttributeMax
} hipFuncAttribute;

/**
 * @warning On AMD devices and some Nvidia devices, these hints and controls are ignored.
 */
typedef enum hipFuncCache_t {
  hipFuncCachePreferNone,    ///< no preference for shared memory or L1 (default)
  hipFuncCachePreferShared,  ///< prefer larger shared memory and smaller L1 cache
  hipFuncCachePreferL1,      ///< prefer larger L1 cache and smaller shared memory
  hipFuncCachePreferEqual    ///< prefer equal size L1 cache and shared memory
} hipFuncCache_t;

/**
 * @warning On AMD devices and some Nvidia devices, these hints and controls are ignored.
 */
typedef enum hipSharedMemConfig {
  hipSharedMemBankSizeDefault,   ///< The compiler selects a device-specific value for the banking.
  hipSharedMemBankSizeFourByte,  ///< Shared mem is banked at 4-bytes intervals and performs best
                                 ///< when adjacent threads access data 4 bytes apart.
  hipSharedMemBankSizeEightByte  ///< Shared mem is banked at 8-byte intervals and performs best
                                 ///< when adjacent threads access data 4 bytes apart.
} hipSharedMemConfig;

/**
 * @brief Struct for data in 3D
 */
typedef struct dim3 {
  uint32_t x;  ///< x
  uint32_t y;  ///< y
  uint32_t z;  ///< z
#ifdef __cplusplus
  constexpr __host__ __device__ dim3(uint32_t _x = 1, uint32_t _y = 1, uint32_t _z = 1)
      : x(_x), y(_y), z(_z) {}
#endif
} dim3;

typedef struct hipLaunchParams_t {
  void* func;          ///< Device function symbol
  dim3 gridDim;        ///< Grid dimensions
  dim3 blockDim;       ///< Block dimensions
  void** args;         ///< Arguments
  size_t sharedMem;    ///< Shared memory
  hipStream_t stream;  ///< Stream identifier
} hipLaunchParams;

typedef struct hipFunctionLaunchParams_t {
  hipFunction_t function;       ///< Kernel to launch
  unsigned int gridDimX;        ///< Width(X) of grid in blocks
  unsigned int gridDimY;        ///< Height(Y) of grid in blocks
  unsigned int gridDimZ;        ///< Depth(Z) of grid in blocks
  unsigned int blockDimX;       ///< X dimension of each thread block
  unsigned int blockDimY;       ///< Y dimension of each thread block
  unsigned int blockDimZ;       ///< Z dimension of each thread block
  unsigned int sharedMemBytes;  ///< Shared memory
  hipStream_t hStream;          ///< Stream identifier
  void** kernelParams;          ///< Kernel parameters
} hipFunctionLaunchParams;

typedef enum hipExternalMemoryHandleType_enum {
  hipExternalMemoryHandleTypeOpaqueFd = 1,
  hipExternalMemoryHandleTypeOpaqueWin32 = 2,
  hipExternalMemoryHandleTypeOpaqueWin32Kmt = 3,
  hipExternalMemoryHandleTypeD3D12Heap = 4,
  hipExternalMemoryHandleTypeD3D12Resource = 5,
  hipExternalMemoryHandleTypeD3D11Resource = 6,
  hipExternalMemoryHandleTypeD3D11ResourceKmt = 7,
  hipExternalMemoryHandleTypeNvSciBuf = 8
} hipExternalMemoryHandleType;

typedef struct hipExternalMemoryHandleDesc_st {
  hipExternalMemoryHandleType type;
  union {
    int fd;
    struct {
      void* handle;
      const void* name;
    } win32;
    const void* nvSciBufObject;
  } handle;
  unsigned long long size;
  unsigned int flags;
  unsigned int reserved[16];
} hipExternalMemoryHandleDesc;

typedef struct hipExternalMemoryBufferDesc_st {
  unsigned long long offset;
  unsigned long long size;
  unsigned int flags;
  unsigned int reserved[16];
} hipExternalMemoryBufferDesc;

typedef struct hipExternalMemoryMipmappedArrayDesc_st {
  unsigned long long offset;
  hipChannelFormatDesc formatDesc;
  hipExtent extent;
  unsigned int flags;
  unsigned int numLevels;
} hipExternalMemoryMipmappedArrayDesc;

typedef enum hipExternalSemaphoreHandleType_enum {
  hipExternalSemaphoreHandleTypeOpaqueFd = 1,
  hipExternalSemaphoreHandleTypeOpaqueWin32 = 2,
  hipExternalSemaphoreHandleTypeOpaqueWin32Kmt = 3,
  hipExternalSemaphoreHandleTypeD3D12Fence = 4,
  hipExternalSemaphoreHandleTypeD3D11Fence = 5,
  hipExternalSemaphoreHandleTypeNvSciSync = 6,
  hipExternalSemaphoreHandleTypeKeyedMutex = 7,
  hipExternalSemaphoreHandleTypeKeyedMutexKmt = 8,
  hipExternalSemaphoreHandleTypeTimelineSemaphoreFd = 9,
  hipExternalSemaphoreHandleTypeTimelineSemaphoreWin32 = 10
} hipExternalSemaphoreHandleType;

typedef struct hipExternalSemaphoreHandleDesc_st {
  hipExternalSemaphoreHandleType type;
  union {
    int fd;
    struct {
      void* handle;
      const void* name;
    } win32;
    const void* NvSciSyncObj;
  } handle;
  unsigned int flags;
  unsigned int reserved[16];
} hipExternalSemaphoreHandleDesc;

typedef struct hipExternalSemaphoreSignalParams_st {
  struct {
    struct {
      unsigned long long value;
    } fence;
    union {
      void* fence;
      unsigned long long reserved;
    } nvSciSync;
    struct {
      unsigned long long key;
    } keyedMutex;
    unsigned int reserved[12];
  } params;
  unsigned int flags;
  unsigned int reserved[16];
} hipExternalSemaphoreSignalParams;

/**
 * @brief External semaphore wait parameters, compatible with driver type
 */
typedef struct hipExternalSemaphoreWaitParams_st {
  struct {
    struct {
      unsigned long long value;
    } fence;
    union {
      void* fence;
      unsigned long long reserved;
    } nvSciSync;
    struct {
      unsigned long long key;
      unsigned int timeoutMs;
    } keyedMutex;
    unsigned int reserved[10];
  } params;
  unsigned int flags;
  unsigned int reserved[16];
} hipExternalSemaphoreWaitParams;

/**
 * @brief Internal use only. This API may change in the future Pre-Compiled header for online
 * compilation
 */
void __hipGetPCH(const char** pch, unsigned int* size);

/**
 * @brief HIP Access falgs for Interop resources.
 */
typedef enum hipGraphicsRegisterFlags {
  hipGraphicsRegisterFlagsNone = 0,
  hipGraphicsRegisterFlagsReadOnly = 1,          ///< HIP will not write to this registered
                                                 ///< resource, read only
  hipGraphicsRegisterFlagsWriteDiscard = 2,      ///< HIP will only write and will not read from
                                                 ///< this registered resource, write only
  hipGraphicsRegisterFlagsSurfaceLoadStore = 4,  ///< HIP will bind this resource to a surface, read
                                                 ///< and write
  hipGraphicsRegisterFlagsTextureGather = 8      ///< HIP will perform texture gather operations on
                                                 ///< this registered resource, read and write or
                                                 ///< read only
} hipGraphicsRegisterFlags;

typedef enum hipGraphNodeType {
  hipGraphNodeTypeKernel = 0,              ///< GPU kernel node
  hipGraphNodeTypeMemcpy = 1,              ///< Memcpy node
  hipGraphNodeTypeMemset = 2,              ///< Memset node
  hipGraphNodeTypeHost = 3,                ///< Host (executable) node
  hipGraphNodeTypeGraph = 4,               ///< Node which executes an embedded graph
  hipGraphNodeTypeEmpty = 5,               ///< Empty (no-op) node
  hipGraphNodeTypeWaitEvent = 6,           ///< External event wait node
  hipGraphNodeTypeEventRecord = 7,         ///< External event record node
  hipGraphNodeTypeExtSemaphoreSignal = 8,  ///< External Semaphore signal node
  hipGraphNodeTypeExtSemaphoreWait = 9,    ///< External Semaphore wait node
  hipGraphNodeTypeMemAlloc = 10,           ///< Memory alloc node
  hipGraphNodeTypeMemFree = 11,            ///< Memory free node
  hipGraphNodeTypeMemcpyFromSymbol = 12,   ///< MemcpyFromSymbol node
  hipGraphNodeTypeMemcpyToSymbol = 13,     ///< MemcpyToSymbol node
  hipGraphNodeTypeBatchMemOp = 14,         ///< BatchMemOp node
  hipGraphNodeTypeMemcpyBatch = 15,        ///< Batch of 1D memcpy node; see hipMemcpyBatchAsync
  hipGraphNodeTypeExtMemcpyBatch = 1024,   ///< Batch of 1D memcpy node; see hipExtMemcpyBatchAsync
  hipGraphNodeTypeCount
} hipGraphNodeType;

typedef void (*hipHostFn_t)(void* userData);

typedef struct hipHostNodeParams {
  hipHostFn_t fn;
  void* userData;
} hipHostNodeParams;

typedef struct hipKernelNodeParams {
  dim3 blockDim;
  void** extra;
  void* func;
  dim3 gridDim;
  void** kernelParams;
  unsigned int sharedMemBytes;
} hipKernelNodeParams;

typedef struct hipMemsetParams {
  void* dst;
  unsigned int elementSize;
  size_t height;
  size_t pitch;
  unsigned int value;
  size_t width;
} hipMemsetParams;

typedef struct hipMemAllocNodeParams {
  hipMemPoolProps poolProps;            ///< Pool properties, which contain where the location
                                        ///< should reside
  const hipMemAccessDesc* accessDescs;  ///< The number of memory access descriptors.
  size_t accessDescCount;               ///< The number of access descriptors. Must not be bigger
                                        ///< than the number of GPUs
  size_t bytesize;                      ///< The size of the requested allocation in bytes
  void* dptr;                           ///< Returned device address of the allocation
} hipMemAllocNodeParams;

/**
 * @brief Specifies performance hint with hipAccessPolicyWindow
 */
typedef enum hipAccessProperty {
  hipAccessPropertyNormal = 0,     ///< Normal cache persistence.
  hipAccessPropertyStreaming = 1,  ///< Streaming access is less likely to persist from cache
  hipAccessPropertyPersisting = 2  ///< Persisting access is more likely to persist in cache
} hipAccessProperty;

/**
 * @brief Specifies access policy for a window, a contiguous extent of memory beginning at base_ptr
 * and ending at base_ptr + num_bytes.
 */
typedef struct hipAccessPolicyWindow {
  void* base_ptr;              ///< Starting address of the access policy window
  hipAccessProperty hitProp;   ///< hipAccessProperty set for hit
  float hitRatio;              ///< hitRatio specifies percentage of lines assigned hitProp
  hipAccessProperty missProp;  ///< hipAccessProperty set for miss
  size_t num_bytes;            ///< Size in bytes of the window policy.
} hipAccessPolicyWindow;

/**
 * @brief Memory Synchronization Domain map
 */
typedef struct hipLaunchMemSyncDomainMap {
  unsigned char default_;  ///< The default domain ID to use for designated kernels
  unsigned char remote;    ///< The remote domain ID to use for designated kernels
} hipLaunchMemSyncDomainMap;

/**
 * @brief Memory Synchronization Domain
 */
typedef enum hipLaunchMemSyncDomain {
  hipLaunchMemSyncDomainDefault = 0,  ///< Launch kernels in the default domain
  hipLaunchMemSyncDomainRemote = 1    ///< Launch kernels in the remote domain
} hipLaunchMemSyncDomain;

/**
 * @brief Stream Synchronization Policy. Can be set with hipStreamSetAttribute
 */
typedef enum hipSynchronizationPolicy {
  hipSyncPolicyAuto = 1,         ///< Default Synchronization Policy. Host thread waits actively
  hipSyncPolicySpin = 2,         ///< Host thread spins in tight loop waiting for completition
  hipSyncPolicyYield = 3,        ///< Host spins but yields to other threads, reducing CPU usage
  hipSyncPolicyBlockingSync = 4  ///< Host thread blocks (sleeps) until the stream completes
} hipSynchronizationPolicy;

typedef enum hipClusterSchedulingPolicy {
  hipClusterSchedulingPolicyDefault = 0,       ///< the default scheduling policy
  hipClusterSchedulingPolicySpread = 1,        ///< distribute blocks evenly across cluster's CUs
  hipClusterSchedulingPolicyLoadBalancing = 2  ///< Dynamically balance block assignment to optimize
                                               ///< resource usage
} hipClusterSchedulingPolicy;

/**
 * @brief Temporal locality hint for dynamic data prefetch.
 */
typedef enum hipExtDynDataPrefetchTemporal {
  hipExtDynDataPrefetchTemporalRegular = 0,  ///< Regular temporal locality
  hipExtDynDataPrefetchTemporalHigh = 1      ///< High temporal locality (prefer caching)
} hipExtDynDataPrefetchTemporal;

/**
 * @brief Describes one 2D memory region to prefetch into L2 cache.
 *
 * @p address must be aligned to the device's L2 cache line size.
 * @p width is measured in bytes and must be a multiple of the cache line size.
 * @p height is the number of rows to prefetch.
 * @p stride is the byte stride between the start of consecutive rows.
 */
typedef struct hipExtDynDataPrefetchRegion {
  void* address;  ///< Base address (must be cache-line aligned)
  size_t stride;  ///< Stride between row starts in bytes
  size_t width;   ///< Width of each row in bytes (must be a multiple of cache line size)
  size_t height;  ///< Number of rows to prefetch
} hipExtDynDataPrefetchRegion;

/**
 * @brief Compile-time upper bound for the number of prefetch regions in @ref
 * hipExtDynDataPrefetchConfig. The actual device limit is queried at runtime via @ref
 * hipDeviceAttributeMaxDynDataPrefetchRegions.
 */
#define HIP_EXT_DYN_DATA_PREFETCH_MAX_REGIONS 2

/**
 * @brief Configuration for dynamic data prefetch.
 *
 * Pointed to by a launch attribute via @ref hipLaunchAttributeExtDynDataPrefetch.
 * @p numRegions must not exceed the device limit queried via
 * @ref hipDeviceAttributeMaxDynDataPrefetchRegions (use @ref hipDeviceGetAttribute).
 *
 * Cooperative prefetch is always enabled internally; the user only controls
 * the temporal policy.
 */
typedef struct hipExtDynDataPrefetchConfig {
  unsigned int numRegions;  ///< Number of valid regions (1-max)
  hipExtDynDataPrefetchTemporal temporal;  ///< Cache retention policy for prefetched data
  /**
   * Prefetch regions
   */
  hipExtDynDataPrefetchRegion regions[HIP_EXT_DYN_DATA_PREFETCH_MAX_REGIONS];
} hipExtDynDataPrefetchConfig;

/**
 * @brief Launch Attribute ID
 */
typedef enum hipLaunchAttributeID {
  hipLaunchAttributeIgnore = 0,  ///< Ignored entry
  hipLaunchAttributeAccessPolicyWindow = 1,  ///< Valid for Streams, graph nodes, launches
  hipLaunchAttributeCooperative = 2,  ///< Valid for graph nodes, launches
  hipLaunchAttributeSynchronizationPolicy = 3,  ///< Valid for streams
  hipLaunchAttributeClusterDimension = 4,  ///< Valid for graph nodes, launches
  hipLaunchAttributeClusterSchedulingPolicyPreference = 5,  ///< Valid for graph nodes, launches
  hipLaunchAttributePriority = 8,  ///< Valid for graph node, streams, launches
  hipLaunchAttributeMemSyncDomainMap = 9,  ///< Valid for streams, graph nodes, launches
  hipLaunchAttributeMemSyncDomain = 10,  ///< Valid for streams, graph nodes, launches
  hipLaunchAttributeExtDynDataPrefetch = 1024,  ///< Valid for launches. Prefetch data into L2
                                                ///< before kernel execution.
  hipLaunchAttributeMax
} hipLaunchAttributeID;

/**
 * @brief Launch Attribute Value
 */
typedef union hipLaunchAttributeValue {
  char pad[64];  ///< 64 byte padding
  hipAccessPolicyWindow accessPolicyWindow;  ///< Value of launch attribute
                                             ///< ::hipLaunchAttributeAccessPolicyWindow.
  int cooperative;  ///< Value of launch attribute ::hipLaunchAttributeCooperative. Indicates
                    ///< whether the kernel is cooperative.
  int priority;  ///< Value of launch attribute :: hipLaunchAttributePriority. Execution priority of
                 ///< kernel
  hipSynchronizationPolicy syncPolicy;  ///< Value of launch attribute ::
                                        ///< hipLaunchAttributeSynchronizationPolicy. Used to work
                                        ///< queued up in stream
  hipLaunchMemSyncDomainMap memSyncDomainMap;  ///< Value of launch attribute
                                               ///< hipLaunchAttributeMemSyncDomainMap
  hipLaunchMemSyncDomain memSyncDomain;  ///< Value of launch attribute
                                         ///< hipLaunchAttributeMemSyncDomain
  struct {
    unsigned int x;
    unsigned int y;
    unsigned int z;
  } clusterDim;  ///< @brief Specifies the desired cluster dimensions for a kernel launch.
                 ///<
                 ///< This opaque type is used as the value for the launch attribute
                 ///< ::hipLaunchAttributeClusterDimension. It defines the dimensions of the
                 ///< compute cluster in terms of blocks, where each field must evenly divide
                 ///< the corresponding grid dimension:
                 ///<
                 ///<  - \p x: Number of blocks along the X-axis.
                 ///<  - \p y: Number of blocks along the Y-axis.
                 ///<  - \p z: Number of blocks along the Z-axis.
  hipClusterSchedulingPolicy clusterSchedulingPolicyPreference;  ///< Value of launch attribute ::
                                                                 ///< hipLaunchAttributeClusterSchedulingPolicyPreference
                                                                 ///< determines the preferred
                                                                 ///< strategy for distributing
                                                                 ///< blocks within a compute
                                                                 ///< cluster
  const hipExtDynDataPrefetchConfig* dynDataPrefetch;  ///< Value of launch attribute
                                                       ///< ::hipLaunchAttributeExtDynDataPrefetch
} hipLaunchAttributeValue;

#define hipStreamAttrID hipLaunchAttributeID  ///< Stream attributes
#define hipStreamAttributeAccessPolicyWindow hipLaunchAttributeAccessPolicyWindow
#define hipStreamAttributeSynchronizationPolicy hipLaunchAttributeSynchronizationPolicy
#define hipStreamAttributeMemSyncDomainMap hipLaunchAttributeMemSyncDomainMap
#define hipStreamAttributeMemSyncDomain hipLaunchAttributeMemSyncDomain
#define hipStreamAttributePriority hipLaunchAttributePriority
#define hipStreamAttrValue hipLaunchAttributeValue

#define hipKernelNodeAttrID hipLaunchAttributeID  ///< Kernel node attributeID
#define hipKernelNodeAttributeAccessPolicyWindow hipLaunchAttributeAccessPolicyWindow
#define hipKernelNodeAttributeCooperative hipLaunchAttributeCooperative
#define hipKernelNodeAttributePriority hipLaunchAttributePriority

#define hipKernelNodeAttrValue hipLaunchAttributeValue  ///< Kernel node attribute value

#define hipDrvLaunchAttributeCooperative hipLaunchAttributeCooperative  ///< hip Drv attributes
#define hipDrvLaunchAttributeID hipLaunchAttributeID
#define hipDrvLaunchAttributeValue hipLaunchAttributeValue
#define hipDrvLaunchAttribute hipLaunchAttribute

/**
 * @brief Graph execution update result
 */
typedef enum hipGraphExecUpdateResult {
  hipGraphExecUpdateSuccess = 0x0,                 ///< The update succeeded
  hipGraphExecUpdateError = 0x1,                   ///< The update failed for an unexpected reason
                                                   ///< which is described in the return value of
                                                   ///< the function
  hipGraphExecUpdateErrorTopologyChanged = 0x2,    ///< The update failed because the topology
                                                   ///< changed
  hipGraphExecUpdateErrorNodeTypeChanged = 0x3,    ///< The update failed because a node type
                                                   ///< changed
  hipGraphExecUpdateErrorFunctionChanged = 0x4,    ///< The update failed because the function of a
                                                   ///< kernel node changed
  hipGraphExecUpdateErrorParametersChanged = 0x5,  ///< The update failed because the parameters
                                                   ///< changed in a way that is not supported
  hipGraphExecUpdateErrorNotSupported = 0x6,       ///< The update failed because something about
                                                   ///< the node is not supported
  hipGraphExecUpdateErrorUnsupportedFunctionChange = 0x7
} hipGraphExecUpdateResult;

typedef enum hipStreamCaptureMode {
  hipStreamCaptureModeGlobal = 0,
  hipStreamCaptureModeThreadLocal,
  hipStreamCaptureModeRelaxed
} hipStreamCaptureMode;

typedef enum hipStreamCaptureStatus {
  hipStreamCaptureStatusNone = 0,    ///< Stream is not capturing
  hipStreamCaptureStatusActive,      ///< Stream is actively capturing
  hipStreamCaptureStatusInvalidated  ///< Stream is part of a capture sequence that has been
                                     ///< invalidated, but not terminated
} hipStreamCaptureStatus;

typedef enum hipStreamUpdateCaptureDependenciesFlags {
  hipStreamAddCaptureDependencies = 0,  ///< Add new nodes to the dependency set
  hipStreamSetCaptureDependencies       ///< Replace the dependency set with the new nodes
} hipStreamUpdateCaptureDependenciesFlags;

typedef enum hipGraphMemAttributeType {
  hipGraphMemAttrUsedMemCurrent = 0,  ///< Amount of memory, in bytes, currently associated with
                                      ///< graphs
  hipGraphMemAttrUsedMemHigh,         ///< High watermark of memory, in bytes, associated with
                                      ///< graphs since the last time.
  hipGraphMemAttrReservedMemCurrent,  ///< Amount of memory, in bytes, currently allocated for
                                      ///< graphs.
  hipGraphMemAttrReservedMemHigh      ///< High watermark of memory, in bytes, currently allocated
                                      ///< for graphs
} hipGraphMemAttributeType;

typedef enum hipUserObjectFlags {
  hipUserObjectNoDestructorSync = 0x1  ///< Destructor execution is not synchronized.
} hipUserObjectFlags;

typedef enum hipUserObjectRetainFlags {
  hipGraphUserObjectMove = 0x1  ///< Add new reference or retain.
} hipUserObjectRetainFlags;

typedef enum hipGraphInstantiateFlags {
  hipGraphInstantiateFlagAutoFreeOnLaunch = 1,  ///< Automatically free memory allocated in a graph
                                                ///< before relaunching.
  hipGraphInstantiateFlagUpload = 2,            ///< Automatically upload the graph after
                                                ///< instantiation.
  hipGraphInstantiateFlagDeviceLaunch = 4,      ///< Instantiate the graph to be launched from the
                                                ///< device.
  hipGraphInstantiateFlagUseNodePriority = 8    ///< Run the graph using the per-node priority
                                                ///< attributes rather than the priority of the
                                                ///< stream it is launched into.
} hipGraphInstantiateFlags;

enum hipGraphDebugDotFlags {
  hipGraphDebugDotFlagsVerbose = 1 << 0,  ///< Output all debug data as if every debug flag is
                                          ///< enabled
  hipGraphDebugDotFlagsKernelNodeParams = 1 << 2,  ///< Adds hipKernelNodeParams to output
  hipGraphDebugDotFlagsMemcpyNodeParams = 1 << 3,  ///< Adds hipMemcpy3DParms to output
  hipGraphDebugDotFlagsMemsetNodeParams = 1 << 4,  ///< Adds hipMemsetParams to output
  hipGraphDebugDotFlagsHostNodeParams = 1 << 5,  ///< Adds hipHostNodeParams to output
  hipGraphDebugDotFlagsEventNodeParams = 1 << 6,  ///< Adds hipEvent_t handle from record and wait
                                                  ///< nodes to output
  hipGraphDebugDotFlagsExtSemasSignalNodeParams = 1 << 7,  ///< Adds
                                                           ///< hipExternalSemaphoreSignalNodeParams
                                                           ///< values to output
  hipGraphDebugDotFlagsExtSemasWaitNodeParams = 1 << 8,  ///< Adds
                                                         ///< hipExternalSemaphoreWaitNodeParams to
                                                         ///< output
  hipGraphDebugDotFlagsKernelNodeAttributes = 1 << 9,  ///< Adds hipKernelNodeAttrID values to
                                                       ///< output
  hipGraphDebugDotFlagsHandles = 1 << 10,  ///< Adds node handles and every kernel function handle
                                           ///< to output
  hipGraphDebugDotFlagsMemcpyBatchNodeParams = 1 << 16  ///< Adds hipMemcpyBatchNodeParams to output
};

/**
 * @brief hipGraphInstantiateWithParams results
 */
typedef enum hipGraphInstantiateResult {
  hipGraphInstantiateSuccess = 0,                     ///< Instantiation Success
  hipGraphInstantiateError = 1,                       ///< Instantiation failed for an unexpected
                                                      ///< reason which is described in the return
                                                      ///< value of the function
  hipGraphInstantiateInvalidStructure = 2,            ///< Instantiation failed due to invalid
                                                      ///< structure, such as cycles
  hipGraphInstantiateNodeOperationNotSupported = 3,   ///< Instantiation for device launch failed
                                                      ///< because the graph contained an
                                                      ///< unsupported operation
  hipGraphInstantiateMultipleDevicesNotSupported = 4  ///< Instantiation for device launch failed
                                                      ///< due to the nodes belonging to different
                                                      ///< contexts
} hipGraphInstantiateResult;

/**
 * @brief Graph Instantiation parameters
 */
typedef struct hipGraphInstantiateParams {
  hipGraphNode_t errNode_out;            ///< The node which caused instantiation to fail, if any
  unsigned long long flags;              ///< Instantiation flags
  hipGraphInstantiateResult result_out;  ///< Whether instantiation was successful. If it failed,
                                         ///< the reason why
  hipStream_t uploadStream;              ///< Upload stream
} hipGraphInstantiateParams;

/**
 * @brief Memory allocation properties
 */
typedef struct hipMemAllocationProp {
  hipMemAllocationType type;  ///< Memory allocation type
  union {
    hipMemAllocationHandleType requestedHandleType;   ///< Requested handle type
    hipMemAllocationHandleType requestedHandleTypes;  ///< Requested handle types
  };
  hipMemLocation location;    ///< Memory location
  void* win32HandleMetaData;  ///< Metadata for Win32 handles
  struct {
    unsigned char compressionType;       ///< Compression type
    unsigned char gpuDirectRDMACapable;  ///< RDMA capable
    unsigned short usage;                ///< Usage
  } allocFlags;
} hipMemAllocationProp;

/**
 * @brief External semaphore signal node parameters
 */
typedef struct hipExternalSemaphoreSignalNodeParams {
  hipExternalSemaphore_t* extSemArray;  ///< Array containing external semaphore handles.
  const hipExternalSemaphoreSignalParams* paramsArray;  ///< Array containing parameters of external
                                                        ///< signal semaphore.
  unsigned int numExtSems;  ///< Total number of handles and parameters contained in extSemArray and
                            ///< paramsArray.
} hipExternalSemaphoreSignalNodeParams;

/**
 * @brief External semaphore wait node parameters
 */
typedef struct hipExternalSemaphoreWaitNodeParams {
  hipExternalSemaphore_t* extSemArray;                ///< Array containing external semaphore
                                                      ///< handles.
  const hipExternalSemaphoreWaitParams* paramsArray;  ///< Array containing parameters of external
                                                      ///< wait semaphore.
  unsigned int numExtSems;                            ///< Total number of handles and parameters
                                                      ///< contained in extSemArray and paramsArray.
} hipExternalSemaphoreWaitNodeParams;

/**
 * @brief Flags for granularity
 */
typedef enum hipMemAllocationGranularity_flags {
  hipMemAllocationGranularityMinimum = 0x0,     ///< Minimum granularity
  hipMemAllocationGranularityRecommended = 0x1  ///< Recommended granularity for performance
} hipMemAllocationGranularity_flags;

/**
 * @brief Memory handle type
 */
typedef enum hipMemHandleType {
  hipMemHandleTypeGeneric = 0x0  ///< Generic handle type
} hipMemHandleType;

/**
 * @brief Memory operation types
 */
typedef enum hipMemOperationType {
  hipMemOperationTypeMap = 0x1,   ///< Map operation
  hipMemOperationTypeUnmap = 0x2  ///< Unmap operation
} hipMemOperationType;

/**
 * @brief Subresource types for sparse arrays
 */
typedef enum hipArraySparseSubresourceType {
  hipArraySparseSubresourceTypeSparseLevel = 0x0,  ///< Sparse level
  hipArraySparseSubresourceTypeMiptail = 0x1       ///< Miptail
} hipArraySparseSubresourceType;

/**
 * @brief Map info for arrays
 */
typedef struct hipArrayMapInfo {
  hipResourceType resourceType;  ///< Resource type
  union {
    hipMipmappedArray mipmap;
    hipArray_t array;
  } resource;
  hipArraySparseSubresourceType subresourceType;  ///< Sparse subresource type
  union {
    struct {
      unsigned int level;         ///< For mipmapped arrays must be a valid mipmap level. For arrays
                                  ///< must be zero
      unsigned int layer;         ///< For layered arrays must be a valid layer index. Otherwise,
                                  ///< must be zero
      unsigned int offsetX;       ///< X offset in elements
      unsigned int offsetY;       ///< Y offset in elements
      unsigned int offsetZ;       ///< Z offset in elements
      unsigned int extentWidth;   ///< Width in elements
      unsigned int extentHeight;  ///< Height in elements
      unsigned int extentDepth;   ///< Depth in elements
    } sparseLevel;
    struct {
      unsigned int layer;         ///< For layered arrays must be a valid layer index. Otherwise,
                                  ///< must be zero
      unsigned long long offset;  ///< Offset within mip tail
      unsigned long long size;    ///< Extent in bytes
    } miptail;
  } subresource;
  hipMemOperationType memOperationType;  ///< Memory operation type
  hipMemHandleType memHandleType;        ///< Memory handle type
  union {
    hipMemGenericAllocationHandle_t memHandle;
  } memHandle;
  unsigned long long offset;   ///< Offset within the memory
  unsigned int deviceBitMask;  ///< Device ordinal bit mask
  unsigned int flags;          ///< flags for future use, must be zero now.
  unsigned int reserved[2];    ///< Reserved for future use, must be zero now.
} hipArrayMapInfo;

/**
 * @brief Memcpy node params
 */
typedef struct hipMemcpyNodeParams {
  int flags;                    ///< Must be zero.
  int reserved[3];              ///< Must be zero.
  hipMemcpy3DParms copyParams;  ///< Params set for the memory copy.
} hipMemcpyNodeParams;

/**
 * @brief Child graph node params
 */
typedef struct hipChildGraphNodeParams {
  hipGraph_t graph;  ///< Either the child graph to clone into the node, or a handle to the graph
                     ///< possesed by the node used during query
} hipChildGraphNodeParams;

/**
 * @brief Event record node params
 */
typedef struct hipEventWaitNodeParams {
  hipEvent_t event;  ///< Event to wait on
} hipEventWaitNodeParams;

/**
 * @brief Event record node params
 */
typedef struct hipEventRecordNodeParams {
  hipEvent_t event;  ///< The event to be recorded when node executes
} hipEventRecordNodeParams;

/**
 * @brief Memory free node params
 */
typedef struct hipMemFreeNodeParams {
  void* dptr;  ///< the pointer to be freed
} hipMemFreeNodeParams;

/**
 * @brief Batch memcpy node params: the arguments of #hipMemcpyBatchAsync, as a node. The node
 * deep-copies every array, so the caller's storage need not outlive the call. Add, update and
 * replace the node with #hipGraphAddNode, #hipGraphNodeSetParams, #hipGraphExecNodeSetParams and
 * #hipGraphExecUpdate.
 *
 * The copies run as one node, unordered with respect to each other. Every copy must run on the
 * device of the stream the graph is launched on, and host-to-host copies are rejected with
 * #hipErrorNotSupported, because neither can be expressed as work on a single graph node.
 */
typedef struct hipMemcpyBatchNodeParams {
  size_t count;                ///< Size of \p dsts, \p srcs and \p sizes. Cannot be updated in an
                               ///< instantiated graph.
  void** dsts;                 ///< Array of destination pointers. Can be updated in an instantiated
                               ///< graph.
  void** srcs;                 ///< Array of source pointers. Can be updated in an instantiated
                               ///< graph.
  size_t* sizes;               ///< Array of copy sizes in bytes. A size of 0 disables that copy.
                               ///< Can be updated in an instantiated graph.
  hipMemcpyAttributes* attrs;  ///< Array of \p numAttrs attributes, or NULL. Cannot be updated in
                               ///< an instantiated graph.
  size_t* attrsIdxs;           ///< Array of \p numAttrs indices of the first copy each attribute
                               ///< applies to. Cannot be updated in an instantiated graph.
  size_t numAttrs;             ///< Size of \p attrs and \p attrsIdxs. Cannot be updated in an
                               ///< instantiated graph.
  hipExecutionCtx_t ctx;       ///< Preferred execution context for the copies. Must be NULL.
} hipMemcpyBatchNodeParams;

/**
 * @brief Extended batch memcpy node params: the arguments of #hipExtMemcpyBatchAsync, as a node.
 * The node deep-copies every array, so the caller's storage need not outlive the call. Add, update
 * and replace the node with #hipGraphAddNode, #hipGraphNodeSetParams, #hipGraphExecNodeSetParams
 * and #hipGraphExecUpdate.
 *
 * As with #hipExtMemcpyBatchAsync, the copies are unordered with respect to each other unless an
 * entry waits, and the signals are applied on every launch of the graph. Every copy must run on
 * the device of the stream the graph is launched on, and host-to-host copies are rejected with
 * #hipErrorNotSupported, because neither can be expressed as work on a single graph node. An
 * instantiated node keeps its count; everything else may be updated.
 */
typedef struct hipExtMemcpyBatchNodeParams {
  void** dsts;                    ///< Array of \p count destination pointers.
  void** srcs;                    ///< Array of \p count source pointers.
  size_t* sizes;                  ///< Array of \p count copy sizes in bytes. None may be zero.
  size_t* sizesDst;               ///< Swap entries: bytes copied from dsts[i] to srcs[i]. See
                                  ///< #hipExtMemcpyBatchAsync. NULL = symmetric.
  hipExtMemcpyWait* waits;        ///< Array of \p count waits, or NULL. See
                                  ///< #hipExtMemcpyBatchAsync.
  hipExtMemcpySignal* signals;    ///< Array of \p count signals, or NULL. See
                                  ///< #hipExtMemcpyBatchAsync.
  size_t count;                   ///< Number of copies in the batch.
  hipExtMemcpyAttributes* attrs;  ///< Array of \p numAttrs attributes, or NULL.
  size_t* attrsIdxs;              ///< Array of \p numAttrs copy indices each attribute starts at.
  size_t numAttrs;                ///< Number of entries in \p attrs and \p attrsIdxs.
} hipExtMemcpyBatchNodeParams;

/**
 * @brief Params for different graph nodes
 */
typedef struct hipGraphNodeParams {
  hipGraphNodeType type;
  int reserved0[3];
  union {
    long long reserved1[29];
    hipKernelNodeParams kernel;
    hipMemcpyNodeParams memcpy;
    hipMemsetParams memset;
    hipHostNodeParams host;
    hipChildGraphNodeParams graph;
    hipEventWaitNodeParams eventWait;
    hipEventRecordNodeParams eventRecord;
    hipExternalSemaphoreSignalNodeParams extSemSignal;
    hipExternalSemaphoreWaitNodeParams extSemWait;
    hipMemAllocNodeParams alloc;
    hipMemFreeNodeParams free;
    hipMemcpyBatchNodeParams memcpyBatch;
    hipExtMemcpyBatchNodeParams extMemcpyBatch;
  };
  long long reserved2;
} hipGraphNodeParams;

/**
 * @brief This port activates when the kernel has finished executing.
 */
#define hipGraphKernelNodePortDefault 0

/**
 * @brief This port activates when all blocks of the kernel have begun execution.
 */
#define hipGraphKernelNodePortLaunchCompletion 2

/**
 * @brief This port activates when all blocks of the kernel have performed
 * hipTriggerProgrammaticLaunchCompletion() or have terminated. It must be used with edge type
 * hipGraphDependencyTypeProgrammatic.
 */
#define hipGraphKernelNodePortProgrammatic 1

typedef enum hipGraphDependencyType {
  hipGraphDependencyTypeDefault = 0,
  hipGraphDependencyTypeProgrammatic = 1
} hipGraphDependencyType;

typedef struct hipGraphEdgeData {
  unsigned char from_port;    ///< This indicates when the dependency is triggered from the upstream
                              ///< node on the edge. The meaning is specfic to the node type. A
                              ///< value of 0 in all cases means full completion of the upstream
                              ///< node, with memory visibility to the downstream node or portion
                              ///< thereof (indicated by to_port). Only kernel nodes define non-zero
                              ///< ports. A kernel node can use the following output port types:
                              ///< hipGraphKernelNodePortDefault,
                              ///< hipGraphKernelNodePortProgrammatic, or
                              ///< hipGraphKernelNodePortLaunchCompletion.
  unsigned char reserved[5];  ///< These bytes are unused and must be zeroed
  unsigned char to_port;      ///< Currently no node types define non-zero ports. This field must be
                              ///< set to zero.
  unsigned char type;         ///< This should be populated with a value from hipGraphDependencyType
} hipGraphEdgeData;

/**
 * @brief Used to specify custom attributes for launching kernels
 */
typedef struct hipLaunchAttribute_st {
  hipLaunchAttributeID id;                     ///< Identifier of the launch attribute
  char pad[8 - sizeof(hipLaunchAttributeID)];  ///< Padding to align the structure to 8 bytes
  union {
    hipLaunchAttributeValue val;    ///< Value associated with the launch attribute
    hipLaunchAttributeValue value;  ///< Value associated with the launch attribute
  };
} hipLaunchAttribute;

/**
 * @brief HIP extensible launch configuration
 */
typedef struct hipLaunchConfig_st {
  dim3 gridDim;               ///< Grid dimensions
  dim3 blockDim;              ///< Block dimensions
  size_t dynamicSmemBytes;    ///< Dynamic shared-memory size per thread block
  hipStream_t stream;         ///< Stream identifier
  hipLaunchAttribute* attrs;  ///< Attributes list
  unsigned int numAttrs;      ///< Number of attributes
} hipLaunchConfig_t;

/**
 * @brief HIP driver extensible launch configuration
 */
typedef struct HIP_LAUNCH_CONFIG_st {
  unsigned int gridDimX;        ///< Grid width in blocks
  unsigned int gridDimY;        ///< Grid height in blocks
  unsigned int gridDimZ;        ///< Grid depth in blocks
  unsigned int blockDimX;       ///< Thread block dimension in X
  unsigned int blockDimY;       ///< Thread block dimension in Y
  unsigned int blockDimZ;       ///< Thread block dimension in Z
  unsigned int sharedMemBytes;  ///< Dynamic shared-memory size in bytes per block
  hipStream_t hStream;          ///< HIP stream identifier
  hipLaunchAttribute* attrs;    ///< Attribute list
  unsigned int numAttrs;        ///< Number of attributes
} HIP_LAUNCH_CONFIG;

/**
 * @brief Struct representing array memory requirements.
 */
typedef struct hipArrayMemoryRequirements {
  size_t alignment;
  size_t size;
} hipArrayMemoryRequirements;

/**
 * @brief Indicates that the layered sparse HIP array or HIP mipmapped array has a single mip tail
 * region for all layers.
 */
#define hipArraySparsePropertiesSingleMipTail 0x1

/**
 * @brief Sparse HIP array and HIP mipmapped array properties.
 */
typedef struct hipArraySparseProperties {
  struct {
    unsigned int width;   ///< Width of sparse tile in elements
    unsigned int height;  ///< Height of sparse tile in elements
    unsigned int depth;   ///< Depth of sparse tile in elements
  } tileExtent;
  unsigned int miptailFirstLevel;  ///< First mip level at which the mip tail begins
  unsigned long long miptailSize;  ///< Total size of the mip tail
  unsigned int flags;              ///< Zero or ::hipArraySparsePropertiesSingleMipTail
  unsigned int reserved[4];        ///< Reserved for future use, must be zero now
} hipArraySparseProperties;

/**
 * @brief Requested handle type for address range.
 */
typedef enum hipMemRangeHandleType {
  hipMemRangeHandleTypeDmaBufFd = 0x1,
  hipMemRangeHandleTypeMax = 0x7fffffff
} hipMemRangeHandleType;

/**
 * @brief Mem Range Flags used in hipMemGetHandleForAddressRange.
 */
typedef enum hipMemRangeFlags {
  hipMemRangeFlagDmaBufMappingTypePcie = 0x1,
  hipMemRangeFlagsMax = 0x7fffffff
} hipMemRangeFlags;

/**
 * @}
 */

/**
 * @defgroup Driver Initialization and Version
 * @{
 * @brief This section describes the initializtion and version functions of HIP runtime API.
 */
/**
 * @brief Explicitly initializes the HIP runtime.
 *
 * @param [in] flags Initialization flag, should be zero.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * Most HIP APIs implicitly initialize the HIP runtime.
 * This API provides control over the timing of the initialization.
 *
 * @note Applications that use fork() should not initialize the HIP runtime before the fork when the
 * child process will continue executing HIP code without an immediate exec(). Instead, the parent
 * and child processes should initialize HIP independently after fork(). Inheriting HIP runtime
 * state across fork() may lead to undefined behavior or initialization failures.
 */
hipError_t hipInit(unsigned int flags);

/**
 * @brief Returns the approximate HIP driver version.
 *
 * @param [out] driverVersion driver version
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * HIP driver version shows up in the format:
 * HIP_VERSION_MAJOR * 10000000 + HIP_VERSION_MINOR * 100000 + HIP_VERSION_PATCH.
 *
 * @warning The HIP driver version does not correspond to an exact CUDA driver revision. On AMD
 * platform, the API returns the HIP driver version, while on NVIDIA platform, it calls the
 * corresponding CUDA runtime API and returns the CUDA driver version. There is no
 * mapping/correlation between HIP driver version and CUDA driver version.
 *
 * @see hipRuntimeGetVersion
 */
hipError_t hipDriverGetVersion(int* driverVersion);

/**
 * @brief Returns the approximate HIP Runtime version.
 *
 * @param [out] runtimeVersion HIP runtime version
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * @warning The version definition of HIP runtime is different from CUDA. On AMD platform, the
 * function returns HIP runtime version, while on NVIDIA platform, it returns CUDA runtime version.
 * And there is no mapping/correlation between HIP version and CUDA version.
 *
 * @see hipDriverGetVersion
 */
hipError_t hipRuntimeGetVersion(int* runtimeVersion);

/**
 * @brief Returns a handle to a compute device
 *
 * @param [out] device Handle of device
 * @param [in] ordinal Device ordinal
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDevice
 */
hipError_t hipDeviceGet(hipDevice_t* device, int ordinal);

/**
 * @brief Returns the compute capability of the device
 *
 * @param [out] major Major compute capability version number
 * @param [out] minor Minor compute capability version number
 * @param [in] device Device ordinal
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDevice
 */
hipError_t hipDeviceComputeCapability(int* major, int* minor, hipDevice_t device);

/**
 * @brief Returns an identifer string for the device.
 *
 * @param [out] name String of the device name
 * @param [in] len Maximum length of string to store in device name
 * @param [in] device Device ordinal
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDevice
 */
hipError_t hipDeviceGetName(char* name, int len, hipDevice_t device);

/**
 * @brief Returns an UUID for the device.[BETA]
 *
 * @param [out] uuid UUID for the device
 * @param [in] device device ordinal
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDevice
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorDeinitialized
 *
 * @warning This API is marked as Beta. While this feature is complete, it can change and might have
 * outstanding issues.
 */
hipError_t hipDeviceGetUuid(hipUUID* uuid, hipDevice_t device);

/**
 * @brief Returns an LUID and device node mask for the device.
 *
 * @param [out] luid Returned 8-byte locally unique identifier for the device
 * @param [out] deviceNodeMask Returned device node mask
 * @param [in] device Device ordinal
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDevice
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorDeinitialized
 * @retval #hipErrorNotSupported
 *
 * Returns identifying information (@p luid and @p deviceNodeMask) that allows the device to be
 * matched with graphics APIs. The LUID is only valid on Windows; on other platforms this function
 * returns #hipErrorNotSupported and does not modify @p luid or @p deviceNodeMask.
 */
hipError_t hipDeviceGetLuid(char* luid, unsigned int* deviceNodeMask, hipDevice_t device);

/**
 * @brief Returns a value for attribute of link between two devices
 *
 * @param [out] value Pointer of the value for the attrubute
 * @param [in] attr enum of hipDeviceP2PAttr to query
 * @param [in] srcDevice The source device of the link
 * @param [in] dstDevice The destination device of the link
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDevice
 */
hipError_t hipDeviceGetP2PAttribute(int* value, hipDeviceP2PAttr attr, int srcDevice,
                                    int dstDevice);

/**
 * @brief Returns a PCI Bus Id string for the device, overloaded to take int device ID.
 *
 * @param [out] pciBusId The string of PCI Bus Id format for the device
 * @param [in] len Maximum length of string
 * @param [in] device The device ordinal
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDevice
 */
hipError_t hipDeviceGetPCIBusId(char* pciBusId, int len, int device);

/**
 * @brief Returns a handle to a compute device.
 *
 * @param [out] device The handle of the device
 * @param [in] pciBusId The string of PCI Bus Id for the device
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDevice
 * @retval #hipErrorInvalidValue
 */
hipError_t hipDeviceGetByPCIBusId(int* device, const char* pciBusId);

/**
 * @brief Returns the total amount of memory on the device.
 *
 * @param [out] bytes The size of memory in bytes, on the device
 * @param [in] device The ordinal of the device
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDevice
 */
hipError_t hipDeviceTotalMem(size_t* bytes, hipDevice_t device);

/**
 * @}
 */

/**
 * @defgroup Device Device Management
 * @{
 * @brief This section describes the device management functions of HIP runtime API.
 */
/**
 * @brief Waits on all active streams on current device
 *
 * @retval #hipSuccess
 *
 * When this command is invoked, the host thread gets blocked until all the commands associated
 * with streams associated with the device. HIP does not support multiple blocking modes (yet!).
 *
 * @see hipSetDevice, hipDeviceReset
 */
hipError_t hipDeviceSynchronize(void);

/**
 * @brief The state of current device is discarded and updated to a fresh state.
 *
 * @retval #hipSuccess
 *
 * Calling this function deletes all streams created, memory allocated, kernels running, events
 * created. Make sure that no other thread is using the device or streams, memory, kernels, events
 * associated with the current device.
 *
 * @see hipDeviceSynchronize
 */
hipError_t hipDeviceReset(void);

/**
 * @brief Set default device to be used for subsequent hip API calls from this thread.
 *
 * @param [in] deviceId Valid device in range 0...hipGetDeviceCount().
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDevice
 * @retval #hipErrorNoDevice
 *
 * Sets @p device as the default device for the calling host thread.  Valid device id's are 0...
 * (hipGetDeviceCount()-1).
 *
 * Many HIP APIs implicitly use the "default device" :
 *
 * - Any device memory subsequently allocated from this host thread (using hipMalloc) will be
 * allocated on device.
 * - Any streams or events created from this host thread will be associated with device.
 * - Any kernels launched from this host thread (using hipLaunchKernel) will be executed on device
 * (unless a specific stream is specified, in which case the device associated with that stream will
 * be used).
 *
 * This function may be called from any host thread.  Multiple host threads may use the same device.
 * This function does no synchronization with the previous or new device, and has very little
 * runtime overhead. Applications can use hipSetDevice to quickly switch the default device before
 * making a HIP runtime call which uses the default device.
 *
 * The default device is stored in thread-local-storage for each thread.
 * Thread-pool implementations may inherit the default device of the previous thread.  A good
 * practice is to always call hipSetDevice at the start of HIP coding sequency to establish a known
 * standard device.
 *
 * @see #hipGetDevice, #hipGetDeviceCount
 */
hipError_t hipSetDevice(int deviceId);

/**
 * @brief Set a list of devices that can be used.
 *
 * @param [in] device_arr List of devices to try
 * @param [in] len Number of devices in specified list
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDevice
 * @retval #hipErrorInvalidValue
 *
 * @see #hipGetDevice, #hipGetDeviceCount, #hipSetDevice, hipGetDeviceProperties,
 * #hipSetDeviceFlags, hipChooseDevice
 */
hipError_t hipSetValidDevices(int* device_arr, int len);

/**
 * @brief Return the default device id for the calling host thread.
 *
 * @param [out] deviceId *device is written with the default device
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDevice
 * @retval #hipErrorInvalidValue
 *
 * HIP maintains an default device for each thread using thread-local-storage.
 * This device is used implicitly for HIP runtime APIs called by this thread.
 * hipGetDevice returns in * @p device the default device for the calling host thread.
 *
 * @see hipSetDevice, hipGetDevicesizeBytes
 */
hipError_t hipGetDevice(int* deviceId);

/**
 * @brief Return number of compute-capable devices.
 *
 * @param [out] count Returns number of compute-capable devices.
 *
 * @retval #hipSuccess
 * @retval #hipErrorNoDevice
 *
 * Returns in @p *count the number of devices that have ability to run compute commands.  If there
 * are no such devices, then @ref hipGetDeviceCount will return #hipErrorNoDevice. If 1 or more
 * devices can be found, then hipGetDeviceCount returns #hipSuccess.
 */
hipError_t hipGetDeviceCount(int* count);

/**
 * @brief Query for a specific device attribute.
 *
 * @param [out] pi pointer to value to return
 * @param [in] attr attribute to query
 * @param [in] deviceId which device to query for information
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDevice
 * @retval #hipErrorInvalidValue
 */
hipError_t hipDeviceGetAttribute(int* pi, hipDeviceAttribute_t attr, int deviceId);

/**
 * @brief Blocks until remote writes are visible to the specified scope
 *
 * @param [in] target The target of the operation, see #hipFlushGPUDirectRDMAWritesTarget
 * @param [in] scope The scope of the operation, see #hipFlushGPUDirectRDMAWritesScope
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 *
 * Blocks until GPUDirect RDMA writes to the target device, issued by a third-party device
 * such as an RDMA-capable NIC, are visible to the specified scope. This is a host-ordered
 * visibility barrier on inbound remote writes; it does not synchronize with any stream or
 * kernel.
 *
 * If @p scope is at or within the scope reported by
 * #hipDeviceAttributeGPUDirectRDMAWritesOrdering, the writes are already ordered by the
 * hardware and the call is a no-op.
 *
 * Support is reported by #hipDeviceAttributeGPUDirectRDMAFlushWritesOptions. The call
 * returns #hipErrorNotSupported when that bitmask does not contain
 * #hipFlushGPUDirectRDMAWritesOptionHost.
 */
hipError_t hipDeviceFlushGPUDirectRDMAWrites(enum hipFlushGPUDirectRDMAWritesTarget target,
                                             enum hipFlushGPUDirectRDMAWritesScope scope);

/**
 * @brief Returns whether the device supports an execution affinity type, and the device's
 * CU-masking granularity.
 *
 * @param [out] pi Set to 1 if @p type is supported, 0 otherwise.
 * @param [in] type The ::hipExecAffinityType to query.
 * @param [in] dev The device ordinal to query.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidDevice
 *
 * For #hipExecAffinityTypeCUCount, @p pi is always set to 1.
 *
 * For #hipExtExecAffinityTypeGranularityCU and #hipExtExecAffinityTypeGranularityWGP,
 * @p pi reports the granularity the runtime will actually apply to a CU mask on this
 * device, so exactly one of the two is reported as supported and the other as
 * unsupported. This is an effective runtime property rather than a fixed hardware one:
 * WGP granularity is used on gfx10 through gfx12.4 and is controlled by the
 * GPU_ENABLE_WGP_MODE environment variable, which defaults to 1. Setting
 * GPU_ENABLE_WGP_MODE=0 makes those devices report CU granularity instead. gfx9 and
 * gfx12.5 and later always report CU granularity, regardless of that variable.
 */
hipError_t hipDeviceGetExecAffinitySupport(int* pi, hipExecAffinityType type, hipDevice_t dev);

/**
 * @brief Returns the default memory pool of the specified device
 *
 * @param [out] mem_pool Default memory pool to return
 * @param [in] device Device index for query the default memory pool
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDevice
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 *
 * @warning This API is marked as Beta. While this feature is complete, it can change and might have
 * outstanding issues.
 *
 * @see hipDeviceGetDefaultMemPool, hipMallocAsync, hipMemPoolTrimTo, hipMemPoolGetAttribute,
 * hipDeviceSetMemPool, hipMemPoolSetAttribute, hipMemPoolSetAccess, hipMemPoolGetAccess
 */
hipError_t hipDeviceGetDefaultMemPool(hipMemPool_t* mem_pool, int device);

/**
 * @brief Sets the current memory pool of a device
 *
 * @param [in] device Device index for the update
 * @param [in] mem_pool Memory pool for update as the current on the specified device
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidDevice
 * @retval #hipErrorNotSupported
 *
 * The memory pool must be local to the specified device.
 * @p hipMallocAsync allocates from the current mempool of the provided stream's device.
 * By default, a device's current memory pool is its default memory pool.
 *
 * @note Use @p hipMallocFromPoolAsync for asynchronous memory allocations from a device different
 * than the one the stream runs on.
 *
 * @warning This API is marked as Beta. While this feature is complete, it can change and might have
 * outstanding issues.
 *
 * @see hipDeviceGetDefaultMemPool, hipMallocAsync, hipMemPoolTrimTo, hipMemPoolGetAttribute,
 * hipDeviceSetMemPool, hipMemPoolSetAttribute, hipMemPoolSetAccess, hipMemPoolGetAccess
 */
hipError_t hipDeviceSetMemPool(int device, hipMemPool_t mem_pool);

/**
 * @brief Gets the current memory pool for the specified device
 *
 * @param [out] mem_pool Current memory pool on the specified device
 * @param [in] device Device index to query the current memory pool
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 *
 * Returns the last pool provided to @p hipDeviceSetMemPool for this device
 * or the device's default memory pool if @p hipDeviceSetMemPool has never been called.
 * By default the current mempool is the default mempool for a device,
 * otherwise the returned pool must have been set with @p hipDeviceSetMemPool.
 *
 * @warning This API is marked as Beta. While this feature is complete, it can change and might have
 * outstanding issues.
 *
 * @see hipDeviceGetDefaultMemPool, hipMallocAsync, hipMemPoolTrimTo, hipMemPoolGetAttribute,
 * hipDeviceSetMemPool, hipMemPoolSetAttribute, hipMemPoolSetAccess, hipMemPoolGetAccess
 */
hipError_t hipDeviceGetMemPool(hipMemPool_t* mem_pool, int device);

#if HIP_TARGET_API_VERSION >= 600
hipError_t hipGetDevicePropertiesR0600(hipDeviceProp_tR0600* prop, int deviceId);

/**
 * @brief Returns device properties.
 *
 * @param [out] prop written with device properties
 * @param [in] deviceId which device to query for information
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDevice
 *
 * Populates hipGetDeviceProperties with information for the specified device.
 *
 * @bug HIP-Clang always returns 0 for maxThreadsPerMultiProcessor
 *
 * @bug HIP-Clang always returns 0 for regsPerBlock
 *
 * @bug HIP-Clang always returns 0 for l2CacheSize
 */
static inline hipError_t hipGetDeviceProperties(hipDeviceProp_t* prop, int deviceId) {
  return hipGetDevicePropertiesR0600(prop, deviceId);
}
#endif

/**
 * @brief Gets the maximum width for 1D linear textures on the specified device
 *
 * @param [out] max_width Maximum width, in elements, of 1D linear textures that the device can
 * support
 * @param [in] desc Requested channel format
 * @param [in] device Device index to query for maximum 1D texture width
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidDevice
 *
 * This function queries the maximum width, in elements, of 1D linear textures that can be allocated
 * on the specified device. The maximum width depends on the texture element size and the hardware
 * limitations of the device.
 *
 * @see hipDeviceGetAttribute, hipMalloc, hipTexRefSetAddressMode
 */
hipError_t hipDeviceGetTexture1DLinearMaxWidth(size_t* max_width, const hipChannelFormatDesc* desc,
                                               int device);

/**
 * @brief Set L1/Shared cache partition.
 *
 * @param [in] cacheConfig Cache configuration
 *
 * @retval #hipSuccess
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorInvalidValue
 *
 * Note: On AMD devices with a configurable LDS carveout, this is a hint used for kernels without a
 * per-function preference. It is ignored on devices whose carveout is fixed.
 */
hipError_t hipDeviceSetCacheConfig(hipFuncCache_t cacheConfig);

/**
 * @brief Get Cache configuration for a specific Device
 *
 * @param [out] cacheConfig Pointer of cache configuration
 *
 * @retval #hipSuccess
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorInvalidValue
 *
 * @note Returns the value set by hipDeviceSetCacheConfig() on AMD devices with a configurable LDS
 * carveout, and hipFuncCachePreferNone on devices whose carveout is fixed.
 */
hipError_t hipDeviceGetCacheConfig(hipFuncCache_t* cacheConfig);

/**
 * @brief Gets resource limits of current device
 *
 * @param [out] pValue Returns the size of the limit in bytes
 * @param [in] limit The limit to query
 *
 * @retval #hipSuccess
 * @retval #hipErrorUnsupportedLimit
 * @retval #hipErrorInvalidValue
 *
 * The function queries the size of limit value, as required by the input enum value hipLimit_t,
 * which can be either #hipLimitStackSize, #hipLimitMallocHeapSize, or
 * #hipLimitPersistingL2CacheSize. Any other input as default, the function will return
 * #hipErrorUnsupportedLimit.
 */
hipError_t hipDeviceGetLimit(size_t* pValue, enum hipLimit_t limit);

/**
 * @brief Sets resource limits of current device.
 *
 * @param [in] limit Enum of hipLimit_t to set
 * @param [in] value The size of limit value in bytes
 *
 * @retval #hipSuccess
 * @retval #hipErrorUnsupportedLimit
 * @retval #hipErrorInvalidValue
 *
 * As the input enum limit,
 * #hipLimitStackSize sets the limit value of the stack size on the current GPU device, per thread.
 * The limit size can get via hipDeviceGetLimit. The size is in units of 256 dwords, up to the limit
 * (128K - 16).
 *
 * #hipLimitMallocHeapSize sets the limit value of the heap used by the malloc()/free()
 * calls. For limit size, use the #hipDeviceGetLimit API.
 *
 * #hipLimitPersistingL2CacheSize sets the persisting L2 cache size in bytes for the current device.
 * The value must not exceed hipDeviceProp_t::persistingL2CacheMaxSize. Applications should verify
 * that persistingL2CacheMaxSize is greater than 0 before using this limit.
 *
 * Any other input as default, the funtion will return hipErrorUnsupportedLimit.
 */
hipError_t hipDeviceSetLimit(enum hipLimit_t limit, size_t value);

/**
 * @brief Returns bank width of shared memory for current device
 *
 * @param [out] pConfig The pointer of the bank width for shared memory
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotInitialized
 *
 * Note: AMD devices and some Nvidia GPUS do not support shared cache banking, and the hint is
 * ignored on those architectures.
 */
hipError_t hipDeviceGetSharedMemConfig(hipSharedMemConfig* pConfig);

/**
 * @brief Gets the flags set for current device
 *
 * @param [out] flags Pointer of the flags
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDevice
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGetDeviceFlags(unsigned int* flags);

/**
 * @brief The bank width of shared memory on current device is set
 *
 * @param [in] config Configuration for the bank width of shared memory
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotInitialized
 *
 * Note: AMD devices and some Nvidia GPUS do not support shared cache banking, and the hint is
 * ignored on those architectures.
 */
hipError_t hipDeviceSetSharedMemConfig(hipSharedMemConfig config);

/**
 * @brief The current device behavior is changed according to the flags passed.
 *
 * @param [in] flags Flag to set on the current device
 *
 * @retval #hipSuccess
 * @retval #hipErrorNoDevice
 * @retval #hipErrorInvalidDevice
 * @retval #hipErrorSetOnActiveProcess
 *
 * The schedule flags impact how HIP waits for the completion of a command running on a device.
 *
 * #hipDeviceScheduleSpin         : HIP runtime will actively spin in the thread which submitted
 * the work until the command completes.  This offers the lowest latency, but will consume a CPU
 * core and may increase power.
 *
 * #hipDeviceScheduleYield        : The HIP runtime will yield the CPU to system so that other
 * tasks can use it. This may increase latency to detect the completion but will consume less
 * power and is friendlier to other tasks in the system.
 *
 * #hipDeviceScheduleBlockingSync : On ROCm platform, this is a synonym for hipDeviceScheduleYield.
 *
 * #hipDeviceScheduleAuto         : This is the default value if the input 'flags' is zero.
 * Uses a heuristic to select between Spin and Yield modes. If the number of HIP contexts is
 * greater than the number of logical processors in the system, uses Spin scheduling, otherwise
 * uses Yield scheduling.
 *
 * #hipDeviceMapHost              : Allows mapping host memory. On ROCm, this is always allowed and
 * the flag is ignored.
 *
 * #hipDeviceLmemResizeToMax      : This flag is silently ignored on ROCm.
 */
hipError_t hipSetDeviceFlags(unsigned flags);

#if HIP_TARGET_API_VERSION >= 600
hipError_t hipChooseDeviceR0600(int* device, const hipDeviceProp_tR0600* prop);

/**
 * @brief Device which matches hipDeviceProp_t is returned
 *
 * @param [out] device Pointer of the device
 * @param [in] prop Pointer of the properties
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
static inline hipError_t hipChooseDevice(int* device, const hipDeviceProp_t* prop) {
  return hipChooseDeviceR0600(device, prop);
}
#endif

/**
 * @brief Initialize the specified device to be used for GPU executions.
 *
 * @param [in] device Ordinal of the device to initialize.
 * @param [in] deviceFlags Scheduling/context flags to apply to the device. Uses the same values as
 * hipSetDeviceFlags (e.g. #hipDeviceScheduleSpin, #hipDeviceScheduleYield,
 * #hipDeviceScheduleBlockingSync, #hipDeviceScheduleAuto). Only honored when @p flags is
 * #hipInitDeviceFlagsAreValid.
 * @param [in] flags Must be either 0 or #hipInitDeviceFlagsAreValid. When
 * #hipInitDeviceFlagsAreValid, @p deviceFlags are applied to the device; when 0, @p deviceFlags are
 * ignored.
 *
 * @retval #hipSuccess
 * @retval #hipErrorNoDevice
 * @retval #hipErrorInvalidDevice
 * @retval #hipErrorInvalidValue
 *
 * Initializes the runtime state for the requested device. Unlike hipSetDevice, this API
 * does NOT make the device current for the calling thread. On the ROCm platform the primary
 * context of every device is created eagerly during runtime initialization, so this call mainly
 * validates the device, applies the requested flags, and ensures the device's default stream is
 * created.
 *
 * @see hipSetDevice, hipSetDeviceFlags
 */
hipError_t hipInitDevice(int device, unsigned int deviceFlags, unsigned int flags);

/**
 * @brief Returns the link type and hop count between two devices
 *
 * @param [in] device1 Ordinal for device1
 * @param [in] device2 Ordinal for device2
 * @param [out] linktype Returns the link type (See hsa_amd_link_info_type_t) between the two
 * devices
 * @param [out] hopcount Returns the hop count between the two devices
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * Queries and returns the HSA link type and the hop count between the two specified devices.
 */
hipError_t hipExtGetLinkTypeAndHopCount(int device1, int device2, uint32_t* linktype,
                                        uint32_t* hopcount);

/**
 * @brief Gets an interprocess memory handle for an existing device memory allocation
 *
 * @param handle - Pointer to user allocated hipIpcMemHandle to return the handle in.
 * @param devPtr - Base pointer to previously allocated device memory
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidHandle
 * @retval #hipErrorOutOfMemory
 * @retval #hipErrorMapFailed
 *
 * Takes a pointer to the base of an existing device memory allocation created
 * with hipMalloc and exports it for use in another process. This is a
 * lightweight operation and may be called multiple times on an allocation
 * without adverse effects.
 *
 * If a region of memory is freed with hipFree and a subsequent call
 * to hipMalloc returns memory with the same device address,
 * hipIpcGetMemHandle will return a unique handle for the
 * new memory.
 *
 * @note This IPC memory related feature API on Windows may behave differently from Linux.
 */
hipError_t hipIpcGetMemHandle(hipIpcMemHandle_t* handle, void* devPtr);

/**
 * @brief Opens an interprocess memory handle exported from another process and returns a device
 * pointer usable in the local process.
 *
 * @param devPtr - Returned device pointer
 * @param handle - hipIpcMemHandle to open
 * @param flags - Flags for this operation. Must be specified as hipIpcMemLazyEnablePeerAccess
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidContext
 * @retval #hipErrorInvalidDevicePointer
 *
 * Maps memory exported from another process with hipIpcGetMemHandle into
 * the current device address space. For contexts on different devices
 * hipIpcOpenMemHandle can attempt to enable peer access between the
 * devices as if the user called hipDeviceEnablePeerAccess. This behavior is
 * controlled by the hipIpcMemLazyEnablePeerAccess flag.
 * hipDeviceCanAccessPeer can determine if a mapping is possible.
 *
 * Contexts that may open hipIpcMemHandles are restricted in the following way.
 * hipIpcMemHandles from each device in a given process may only be opened
 * by one context per device per other process.
 *
 * Memory returned from hipIpcOpenMemHandle must be freed with
 * hipIpcCloseMemHandle.
 *
 * Calling hipFree on an exported memory region before calling
 * hipIpcCloseMemHandle in the importing context will result in undefined
 * behavior.
 *
 * @note During multiple processes, using the same memory handle opened by the current context,
 * there is no guarantee that the same device poiter will be returned in @p *devPtr. This is
 * diffrent from CUDA.
 *
 * @note This IPC memory related feature API on Windows may behave differently from Linux.
 */
hipError_t hipIpcOpenMemHandle(void** devPtr, hipIpcMemHandle_t handle, unsigned int flags);

/**
 * @brief Close memory mapped with hipIpcOpenMemHandle
 *
 * @param devPtr - Device pointer returned by hipIpcOpenMemHandle
 *
 * @retval #hipSuccess
 * @retval #hipErrorMapFailed
 * @retval #hipErrorInvalidHandle
 *
 * Unmaps memory returnd by hipIpcOpenMemHandle. The original allocation
 * in the exporting process as well as imported mappings in other processes
 * will be unaffected.
 *
 * Any resources used to enable peer access will be freed if this is the
 * last mapping using them.
 *
 * @note This IPC memory related feature API on Windows may behave differently from Linux.
 */
hipError_t hipIpcCloseMemHandle(void* devPtr);

/**
 * @brief Gets an opaque interprocess handle for an event.
 *
 * @param [out] handle Pointer to hipIpcEventHandle to return the opaque event handle
 * @param [in] event Event allocated with hipEventInterprocess and hipEventDisableTiming flags
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidConfiguration
 * @retval #hipErrorInvalidValue
 *
 * This opaque handle may be copied into other processes and opened with hipIpcOpenEventHandle.
 * Then hipEventRecord, hipEventSynchronize, hipStreamWaitEvent and hipEventQuery may be used in
 * either process. Operations on the imported event after the exported event has been freed with
 * hipEventDestroy will result in undefined behavior.
 *
 * @note This IPC event related feature API is currently applicable on Linux.
 */
hipError_t hipIpcGetEventHandle(hipIpcEventHandle_t* handle, hipEvent_t event);

/**
 * @brief Opens an interprocess event handles.
 *
 * @param [out] event Pointer to hipEvent_t to return the event
 * @param [in] handle The opaque interprocess handle to open
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidContext
 *
 * Opens an interprocess event handle exported from another process with hipIpcGetEventHandle. The
 * returned hipEvent_t behaves like a locally created event with the hipEventDisableTiming flag
 * specified. This event need be freed with hipEventDestroy. Operations on the imported event after
 * the exported event has been freed with hipEventDestroy will result in undefined behavior. If the
 * function is called within the same process where handle is returned by hipIpcGetEventHandle, it
 * will return hipErrorInvalidContext.
 *
 * @note This IPC event related feature API is currently applicable on Linux.
 */
hipError_t hipIpcOpenEventHandle(hipEvent_t* event, hipIpcEventHandle_t handle);

/**
 * @}
 */

/**
 * @defgroup Execution Execution Control
 * @{
 * @brief This section describes the execution control functions of HIP runtime API.
 */
/**
 * @brief Set attribute for a specific function
 *
 * @param [in] func Pointer of the function
 * @param [in] attr Attribute to set
 * @param [in] value Value to set
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDeviceFunction
 * @retval #hipErrorInvalidValue
 *
 * Note: AMD devices and some Nvidia GPUS do not support shared cache banking, and the hint is
 * ignored on those architectures.
 */
hipError_t hipFuncSetAttribute(const void* func, hipFuncAttribute attr, int value);

/**
 * @brief Set attribute for a specific kernel
 *
 * @param [in] attrib Attribute to set
 * @param [in] value Value to set
 * @param [in] kernel Kernel to set attribute for
 * @param [in] dev Device kernel execute on
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidHandle
 * @retval #hipErrorInvalidDevice
 * @retval #hipErrorInvalidDeviceFunction
 * @retval #hipErrorMissingConfiguration
 *
 * @note AMD devices and some Nvidia GPUS do not support reconfigurable cache. This hint is ignored
 * on those architectures.
 */
hipError_t hipKernelSetAttribute(hipFunction_attribute attrib, int value, hipKernel_t kernel,
                                 hipDevice_t dev);

/**
 * @brief Set a device-wide attribute for a kernel on a specific device.
 *
 * @param [in] kernel Kernel to set the attribute for
 * @param [in] attr Attribute to set
 * @param [in] value Value to set
 * @param [in] device Device ordinal on which to set the attribute
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidResourceHandle
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidDevice
 * @retval #hipErrorInvalidDeviceFunction
 *
 * Sets @p attr for @p kernel on @p device without requiring @p device to be
 * current. Supported attributes are #hipFuncAttributeMaxDynamicSharedMemorySize,
 * #hipFuncAttributePreferredSharedMemoryCarveout,
 * #hipFuncAttributeRequiredClusterWidth,
 * #hipFuncAttributeRequiredClusterHeight,
 * #hipFuncAttributeRequiredClusterDepth,
 * #hipFuncAttributeNonPortableClusterSizeAllowed, and
 * #hipFuncAttributeClusterSchedulingPolicyPreference.
 *
 * Attributes set with #hipFuncSetAttribute override values set by this function
 * for the corresponding device, regardless of call order.
 *
 * @note On AMD devices, non-portable cluster size and cluster scheduling policy are stored for
 * readback but may not affect dispatch.
 */
hipError_t hipKernelSetAttributeForDevice(hipKernel_t kernel, hipFuncAttribute attr, int value,
                                          int device);

/**
 * @brief Function will be extracted for specific kernel
 *
 * @param [out] pFunc Pointer to function handle for the kernel
 * @param [in] kernel kernel to get handle for
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotFound
 */
hipError_t hipKernelGetFunction(hipFunction_t* pFunc, hipKernel_t kernel);

/**
 * @brief Sets the preferred carveout setting for the specific kernel on a device
 *
 * @param [in] kernel The kernel whose carveout will be specified
 * @param [in] config The enumeration specifying the L1/shared memory split
 * @param [in] device The device where change the carveout for the specific kernel
 *
 * @retval #hipErrorInvalidResourceHandle
 * @retval #hipErrorInvalidDevice
 * @retval #hipErrorInvalidDeviceFunction
 * @retval #hipErrorMissingConfiguration
 * @retval #hipErrorInvalidValue
 *
 * On devices that allow setting a L1/shared memory split, this function allows to specify a
 * preference:
 * - hipFuncCachePreferNone no preference for shared memory or L1 (default)
 * - hipFuncCachePreferShared prefer larger shared memory and smaller L1 cache
 * - hipFuncCachePreferL1 prefer larger L1 cache and smaller shared memory
 * - hipFuncCachePreferEqual prefer equal size L1 cache and shared memory
 * This is only a hint and the underlying driver might not honor the setting. Additionally,
 * a call to hipFuncSetCacheConfig(), referring to the same symbol and device, would override the
 * value passed here, regardless of the relative execution order between the calls.
 *
 * hipKernelSetAttributeForDevice() can also be used to set a L1/shared memory split preference,
 * in a more fine grained fashion. All AMD devices that support setting the carveout support this
 * function too.
 *
 * As not all Nvidia devices allow setting a fine grained (numeric percentage) carveout
 * value, when having a mixture of devices, where some support and others do not support numeric
 * carveouts, hipKernelSetCacheConfig could be use to establish a baseline.
 *
 * The call does nothing on devices whose carveout is fixed.
 *
 * @see hipKernelSetAttributeForDevice
 */
hipError_t hipKernelSetCacheConfig(hipKernel_t kernel, hipFuncCache_t config, hipDevice_t device);

/**
 * @brief Set Cache configuration for a specific function
 *
 * @param [in] func Pointer of the function.
 * @param [in] config Configuration to set.
 *
 * @retval #hipSuccess
 * @retval #hipErrorNotInitialized
 *
 * @note AMD devices and some Nvidia GPUS do not support reconfigurable cache. This hint is ignored
 * on those architectures.
 */
hipError_t hipFuncSetCacheConfig(const void* func, hipFuncCache_t config);

/**
 * @brief Set shared memory configuation for a specific function
 *
 * @param [in] func Pointer of the function
 * @param [in] config Configuration
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDeviceFunction
 * @retval #hipErrorInvalidValue
 *
 * Note: AMD devices and some Nvidia GPUS do not support shared cache banking, and the hint is
 * ignored on those architectures.
 */
hipError_t hipFuncSetSharedMemConfig(const void* func, hipSharedMemConfig config);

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
 * @brief Launches kernel with parameters and shared memory on stream with arguments passed to
 * kernel params or extra arguments. [Deprecated]
 *
 * @warning This API is deprecated: use hipExtModuleLaunchKernel instead.
 */
HIP_DEPRECATED("use hipExtModuleLaunchKernel instead")
hipError_t hipHccModuleLaunchKernel(hipFunction_t f, uint32_t globalWorkSizeX,
                                    uint32_t globalWorkSizeY, uint32_t globalWorkSizeZ,
                                    uint32_t localWorkSizeX, uint32_t localWorkSizeY,
                                    uint32_t localWorkSizeZ, size_t sharedMemBytes,
                                    hipStream_t hStream, void** kernelParams, void** extra,
                                    hipEvent_t startEvent __dparm(NULL),
                                    hipEvent_t stopEvent __dparm(NULL));

/**
 * @}
 */

/**
 * @defgroup Error Error Handling
 * @{
 * @brief This section describes the error handling functions of HIP runtime API.
 */
/**
 * @brief Return last error returned by any HIP runtime API call and resets the stored error code to
 * #hipSuccess
 *
 * @returns return code from last HIP called from the active host thread
 *
 * Returns the last error that has been returned by any of the runtime calls in the same host
 * thread, and then resets the saved error to #hipSuccess.
 *
 * @see hipGetErrorString, hipGetLastError, hipPeakAtLastError, hipError_t
 */
hipError_t hipGetLastError(void);

/**
 * @brief Return last error returned by any HIP runtime API call and resets the stored error code to
 * #hipSuccess
 *
 * @returns return code from last HIP called from the active host thread
 *
 * Returns the last error that has been returned by any of the runtime calls in the same host
 * thread, and then resets the saved error to #hipSuccess.
 *
 * @see hipGetErrorString, hipGetLastError, hipPeakAtLastError, hipError_t
 */
hipError_t hipExtGetLastError(void);

/**
 * @brief Return last error returned by any HIP runtime API call.
 *
 * @retval #hipSuccess
 *
 * Returns the last error that has been returned by any of the runtime calls in the same host
 * thread. Unlike hipGetLastError, this function does not reset the saved error code.
 *
 * @see hipGetErrorString, hipGetLastError, hipPeakAtLastError, hipError_t
 */
hipError_t hipPeekAtLastError(void);

/**
 * @brief Return hip error as text string form.
 *
 * @param hip_error Error code to convert to name.
 *
 * @returns const char pointer to the NULL-terminated error name
 *
 * @see hipGetErrorString, hipGetLastError, hipPeakAtLastError, hipError_t
 */
const char* hipGetErrorName(hipError_t hip_error);

/**
 * @brief Return handy text string message to explain the error which occurred
 *
 * @param hipError Error code to convert to string.
 *
 * @returns const char pointer to the NULL-terminated error string
 *
 * @see hipGetErrorName, hipGetLastError, hipPeakAtLastError, hipError_t
 */
const char* hipGetErrorString(hipError_t hipError);

/**
 * @brief Return hip error as text string form.
 *
 * @param [in] hipError Error code to convert to string.
 * @param [out] errorString char pointer to the NULL-terminated error string
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * @see hipGetErrorName, hipGetLastError, hipPeakAtLastError, hipError_t
 */
hipError_t hipDrvGetErrorName(hipError_t hipError, const char** errorString);

/**
 * @brief Return handy text string message to explain the error which occurred
 *
 * @param [in] hipError Error code to convert to string.
 * @param [out] errorString char pointer to the NULL-terminated error string
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * @see hipGetErrorName, hipGetLastError, hipPeakAtLastError, hipError_t
 */
hipError_t hipDrvGetErrorString(hipError_t hipError, const char** errorString);

/**
 * @}
 */

/**
 * @defgroup Stream Stream Management
 * @{
 * This section describes the stream management functions of HIP runtime API.
 * The following Stream APIs are not (yet) supported in HIP:
 * - hipStreamAttachMemAsync is a nop
 * - hipDeviceGetStreamPriorityRange returns #hipSuccess
 */
/**
 * @brief Creates an asynchronous stream.
 *
 * @param [out] stream Valid pointer to hipStream_t. This function writes the memory with the newly
 * created stream.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * Creates a new asynchronous stream with its associated current device. The @p stream returns an
 * opaque handle that can be used to reference the newly created stream in subsequent hipStream*
 * commands. The stream is allocated on the heap and will remain allocated even if the handle goes
 * out-of-scope. To release the memory used by the stream, the application must call
 * hipStreamDestroy.
 *
 * @see hipStreamCreateWithFlags, hipStreamCreateWithPriority, hipStreamSynchronize,
 * hipStreamWaitEvent, hipStreamDestroy
 */
hipError_t hipStreamCreate(hipStream_t* stream);

/**
 * @brief Creates an asynchronous stream with flag.
 *
 * @param [out] stream Pointer to new stream
 * @param [in] flags Parameters to control stream creation
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * Creates a new asynchronous stream with its associated current device. @p stream returns an
 * opaque handle that can be used to reference the newly created stream in subsequent hipStream*
 * commands. The stream is allocated on the heap and will remain allocated even if the handle
 * goes out-of-scope. To release the memory used by the stream, application must call
 * hipStreamDestroy.
 *
 * The @p flags parameter controls behavior of the stream. The valid values are #hipStreamDefault
 * and #hipStreamNonBlocking.
 *
 * @see hipStreamCreate, hipStreamCreateWithPriority, hipStreamSynchronize, hipStreamWaitEvent,
 * hipStreamDestroy.
 */
hipError_t hipStreamCreateWithFlags(hipStream_t* stream, unsigned int flags);

/**
 * @brief Creates an asynchronous stream with the specified priority.
 *
 * @param [out] stream Pointer to new stream
 * @param [in] flags Parameters to control stream creation
 * @param [in] priority Priority of the stream. Lower numbers represent higher priorities. Stream
 * priority is disabled at this time.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * Creates a new asynchronous stream with the specified priority, with its associated current
 * device.
 * @p stream returns an opaque handle that can be used to reference the newly created stream in
 * subsequent hipStream* commands. The stream is allocated on the heap and will remain allocated
 * even if the handle goes out-of-scope. To release the memory used by the stream, application must
 * call hipStreamDestroy.
 *
 * The @p flags parameter controls behavior of the stream. The valid values are #hipStreamDefault
 * and #hipStreamNonBlocking.
 *
 * @warning Stream priority is currently disabled to avoid queue-priority-related issues in KFD.
 *
 * @see hipStreamCreate, hipStreamSynchronize, hipStreamWaitEvent, hipStreamDestroy
 */
hipError_t hipStreamCreateWithPriority(hipStream_t* stream, unsigned int flags, int priority);

/**
 * @brief Returns numerical values that correspond to the least and greatest stream priority.
 *
 * @param [in,out] leastPriority Pointer in which a value corresponding to least priority is
 * returned.
 * @param [in,out] greatestPriority Pointer in which a value corresponding to greatest priority.
 * Stream priority is disabled at this time.
 *
 * @retval #hipSuccess
 *
 * Returns in *leastPriority and *greatestPriority the numerical values that correspond to the
 * least and greatest stream priority respectively. Stream priorities follow a convention where
 * lower numbers imply greater priorities. The range of meaningful stream priorities is given by
 * [*leastPriority,*greatestPriority]. If the user attempts to create a stream with a priority
 * value that is outside the meaningful range as specified by this API, the priority is
 * automatically clamped to within the valid range.
 *
 * @warning Stream priority is currently disabled to avoid queue-priority-related issues in KFD.
 */
hipError_t hipDeviceGetStreamPriorityRange(int* leastPriority, int* greatestPriority);

/**
 * @brief Destroys the specified stream.
 *
 * @param [in] stream Stream identifier
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidHandle
 *
 * Destroys the specified stream.
 *
 * If commands are still executing on the specified stream, some may complete execution before the
 * queue is deleted.
 *
 * The queue may be destroyed while some commands are still inflight, or may wait for all commands
 * queued to the stream before destroying it.
 *
 * @see hipStreamCreate, hipStreamCreateWithFlags, hipStreamCreateWithPriority, hipStreamQuery,
 * hipStreamWaitEvent, hipStreamSynchronize
 */
hipError_t hipStreamDestroy(hipStream_t stream);

/**
 * @brief Returns #hipSuccess if all of the operations in the specified @p stream have completed, or
 * #hipErrorNotReady if not.
 *
 * @param [in] stream Stream to query
 *
 * @retval #hipSuccess
 * @retval #hipErrorNotReady
 * @retval #hipErrorInvalidHandle
 *
 * This is thread-safe and returns a snapshot of the current state of the queue.  However, if other
 * host threads are sending work to the stream, the status may change immediately after the function
 * is called.  It is typically used for debug.
 *
 * @see hipStreamCreate, hipStreamCreateWithFlags, hipStreamCreateWithPriority, hipStreamWaitEvent,
 * hipStreamSynchronize, hipStreamDestroy
 */
hipError_t hipStreamQuery(hipStream_t stream);

/**
 * @brief Waits for all commands in the stream to complete.
 *
 * @param [in] stream Stream identifier.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidHandle
 *
 * This command is host-synchronous : the host will block until all operations on the specified
 * stream with its associated device are completed. On multiple device systems, the @p stream is
 * associated with its device, no need to call hipSetDevice before this API.
 *
 * This command follows standard null-stream semantics. Specifying the null stream will cause the
 * command to wait for other streams on the same device to complete all pending operations.
 *
 * This command honors the #hipDeviceScheduleBlockingSync flag, which controls whether the wait is
 * active or blocking.
 *
 * @see hipStreamCreate, hipStreamCreateWithFlags, hipStreamCreateWithPriority, hipStreamWaitEvent,
 * hipStreamDestroy
 */
hipError_t hipStreamSynchronize(hipStream_t stream);

/**
 * @brief Makes the specified compute stream wait for the specified event
 *
 * @param [in] stream Stream to make wait
 * @param [in] event Event to wait on
 * @param [in] flags Parameters to control the operation
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidHandle
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorStreamCaptureInvalidated
 * @retval #hipErrorStreamCaptureMerge
 * @retval #hipErrorStreamCaptureIsolation
 *
 * This function inserts a wait operation into the specified stream.
 * All future work submitted to @p stream will wait until @p event reports completion before
 * beginning execution.
 *
 * The wait captures the state of @p event at the time of this call. A subsequent
 * hipEventRecord() on the same event does not modify or extend a wait already enqueued:
 * the pending wait still completes when the work of the earlier record completes.
 *
 * @p event may have been recorded on a different device than @p stream. The synchronization
 * is enforced on the GPU without blocking the host.
 *
 * This function uses standard default stream semantics. When @p stream is the legacy default
 * stream (@p hipStreamLegacy, or NULL when the per-thread default stream is not enabled), the
 * wait is inserted after all prior work on every blocking stream of the same device has been
 * observed, and all subsequent work on those blocking streams waits for the wait to complete.
 * When @p stream is the per-thread default stream (@p hipStreamPerThread, or NULL or
 * @p hipStreamLegacy when the per-thread default stream is enabled), the wait applies only
 * to that per-thread stream. It still synchronizes bidirectionally with the legacy default
 * stream, but does not synchronize with other user-created blocking streams on the device.
 *
 * Flags include:
 *   hipEventWaitDefault: Default event creation flag.
 *   hipEventWaitExternal: Wait is captured in the graph as an external event node when
 *                           performing stream capture
 *
 * @see hipStreamCreate, hipStreamCreateWithFlags, hipStreamCreateWithPriority,
 * hipStreamSynchronize, hipStreamDestroy
 */
hipError_t hipStreamWaitEvent(hipStream_t stream, hipEvent_t event, unsigned int flags __dparm(0));

/**
 * @brief Returns flags associated with this stream.
 *
 * @param [in] stream Stream to be queried
 * @param [in,out] flags Pointer to an unsigned integer in which the stream's flags are returned
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidHandle
 *
 * @see hipStreamCreateWithFlags
 */
hipError_t hipStreamGetFlags(hipStream_t stream, unsigned int* flags);

/**
 * @brief Queries the Id of a stream.
 *
 * @param [in] stream Stream to be queried
 * @param [in,out] streamId Pointer to an unsigned long long in which the stream's id is returned
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidHandle
 *
 * @see hipStreamCreateWithFlags, hipStreamGetFlags, hipStreamCreateWithPriority,
 * hipStreamGetPriority
 */
hipError_t hipStreamGetId(hipStream_t stream, unsigned long long* streamId);

/**
 * @brief Queries the priority of a stream.
 *
 * @param [in] stream Stream to be queried
 * @param [in,out] priority Pointer to an unsigned integer in which the stream's priority is
 * returned
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidHandle
 *
 * @warning Stream priority is currently disabled by default to avoid queue-priority-related issues
 * in KFD.
 *
 * @see hipStreamCreateWithPriority
 */
hipError_t hipStreamGetPriority(hipStream_t stream, int* priority);

/**
 * @brief Gets the device associated with the stream.
 *
 * @param [in] stream Stream to be queried
 * @param [out] device Device associated with the stream
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorContextIsDestroyed
 * @retval #hipErrorInvalidHandle
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorDeinitialized
 * @retval #hipErrorInvalidContext
 *
 * @see hipStreamCreate, hipStreamDestroy, hipDeviceGetStreamPriorityRange
 */
hipError_t hipStreamGetDevice(hipStream_t stream, hipDevice_t* device);

/**
 * @brief Creates an asynchronous stream with the specified CU mask.
 *
 * @param [out] stream Pointer to new stream
 * @param [in] cuMaskSize Size of CU mask bit array passed in.
 * @param [in] cuMask Bit-vector representing the CU mask. Each active bit represents using one CU.
 * The first 32 bits represent the first 32 CUs, and so on. If its size is greater than physical CU
 * number (i.e., multiProcessorCount member of hipDeviceProp_t), the extra elements are ignored. It
 * is user's responsibility to make sure the input is meaningful.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidHandle
 * @retval #hipErrorInvalidValue
 *
 * Creates  a new asynchronous stream with the specified CU mask.  @p stream returns an opaque
 * handle that can be used to reference the newly created stream in subsequent hipStream* commands.
 * The stream is allocated on the heap and will remain allocated even if the handle goes
 * out-of-scope. To release the memory used by the stream, application must call hipStreamDestroy.
 *
 * @see hipStreamCreate, hipStreamSynchronize, hipStreamWaitEvent, hipStreamDestroy
 */
hipError_t hipExtStreamCreateWithCUMask(hipStream_t* stream, uint32_t cuMaskSize,
                                        const uint32_t* cuMask);

/**
 * @brief Gets CU mask associated with an asynchronous stream
 *
 * @param [in] stream Stream to be queried
 * @param [in] cuMaskSize Number of the block of memories (uint32_t *) allocated by user
 * @param [out] cuMask Pointer to a pre-allocated block of memories (uint32_t *) in which the
 * stream's CU mask is returned. The CU mask is returned in a chunck of 32 bits where each active
 * bit represents one active CU.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidHandle
 * @retval #hipErrorInvalidValue
 *
 * @see hipStreamCreate, hipStreamSynchronize, hipStreamWaitEvent, hipStreamDestroy
 */
hipError_t hipExtStreamGetCUMask(hipStream_t stream, uint32_t cuMaskSize, uint32_t* cuMask);

/**
 * @brief Stream CallBack struct
 */
typedef void (*hipStreamCallback_t)(hipStream_t stream, hipError_t status, void* userData);

/**
 * @brief Adds a callback to be called on the host after all currently enqueued items in the stream
 * have completed. For each hipStreamAddCallback call, a callback will be executed exactly once. The
 * callback will block later work in the stream until it is finished.
 *
 * @param [in] stream - Stream to add callback to
 * @param [in] callback - The function to call once preceding stream operations are complete
 * @param [in] userData - User specified data to be passed to the callback function
 * @param [in] flags - Reserved for future use, must be 0
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidHandle
 * @retval #hipErrorNotSupported
 *
 * @see hipStreamCreate, hipStreamCreateWithFlags, hipStreamQuery, hipStreamSynchronize,
 * hipStreamWaitEvent, hipStreamDestroy, hipStreamCreateWithPriority
 */
hipError_t hipStreamAddCallback(hipStream_t stream, hipStreamCallback_t callback, void* userData,
                                unsigned int flags);

/**
 * @brief Sets stream attribute. Updated attribute is applied to work submitted to the stream.
 *
 * @param [in] stream - Stream to set attributes to
 * @param [in] attr - Attribute ID for the attribute to set
 * @param [in] value - Attribute value for the attribute to set
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidResourceHandle
 */
hipError_t hipStreamSetAttribute(hipStream_t stream, hipStreamAttrID attr,
                                 const hipStreamAttrValue* value);

/**
 * @brief queries stream attribute.
 *
 * @param [in] stream - Stream to get attributes from
 * @param [in] attr - Attribute ID for the attribute to query
 * @param [out] value_out - Attribute value output
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidResourceHandle
 */
hipError_t hipStreamGetAttribute(hipStream_t stream, hipStreamAttrID attr,
                                 hipStreamAttrValue* value_out);

/**
 * @brief Copies attributes from source stream to destination stream.
 *
 * @param [in] dst - Destination stream
 * @param [in] src - Source stream
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipStreamCopyAttributes(hipStream_t dst, hipStream_t src);

/**
 * @}
 */

/**
 * @defgroup StreamM Stream Memory Operations
 * @{
 * @brief This section describes Stream Memory Wait and Write functions of HIP runtime API.
 */
/**
 * @brief Enqueues a wait command to the stream.[BETA]
 *
 * @param [in] stream - Stream identifier
 * @param [in] ptr - Pointer to memory object allocated using #hipMallocSignalMemory flag
 * @param [in] value - Value to be used in compare operation
 * @param [in] flags - Defines the compare operation, supported values are #hipStreamWaitValueGte
 * #hipStreamWaitValueEq, #hipStreamWaitValueAnd and #hipStreamWaitValueNor
 * @param [in] mask - Mask to be applied on value at memory before it is compared with value,
 * default value is set to enable every bit
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * Enqueues a wait command to the stream, all operations enqueued  on this stream after this, will
 * not execute until the defined wait condition is true.
 *
 * #hipStreamWaitValueGte: waits until *ptr&mask >= value
 *
 * #hipStreamWaitValueEq : waits until *ptr&mask == value
 *
 * #hipStreamWaitValueAnd: waits until ((*ptr&mask) & value) != 0
 *
 * #hipStreamWaitValueNor: waits until ~((*ptr&mask) | (value&mask)) != 0
 *
 * @note when using #hipStreamWaitValueNor, mask is applied on both 'value' and '*ptr'.
 *
 * @note Support for #hipStreamWaitValue32 can be queried using 'hipDeviceGetAttribute()' and
 * 'hipDeviceAttributeCanUseStreamWaitValue' flag.
 *
 * @warning This API is marked as Beta. While this feature is complete, it can change and might have
 * outstanding issues.
 *
 * @see hipExtMallocWithFlags, hipFree, hipStreamWaitValue64, hipStreamWriteValue64,
 * hipStreamWriteValue32, hipDeviceGetAttribute
 */
hipError_t hipStreamWaitValue32(hipStream_t stream, void* ptr, uint32_t value, unsigned int flags,
                                uint32_t mask __dparm(0xFFFFFFFF));

/**
 * @brief Enqueues a wait command to the stream.[BETA]
 *
 * @param [in] stream - Stream identifier
 * @param [in] ptr - Pointer to memory object allocated using 'hipMallocSignalMemory' flag
 * @param [in] value - Value to be used in compare operation
 * @param [in] flags - Defines the compare operation, supported values are #hipStreamWaitValueGte
 * #hipStreamWaitValueEq, #hipStreamWaitValueAnd and #hipStreamWaitValueNor.
 * @param [in] mask - Mask to be applied on value at memory before it is compared with value default
 * value is set to enable every bit
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * Enqueues a wait command to the stream, all operations enqueued  on this stream after this, will
 * not execute until the defined wait condition is true.
 *
 * #hipStreamWaitValueGte: waits until *ptr&mask >= value
 *
 * #hipStreamWaitValueEq : waits until *ptr&mask == value
 *
 * #hipStreamWaitValueAnd: waits until ((*ptr&mask) & value) != 0
 *
 * #hipStreamWaitValueNor: waits until ~((*ptr&mask) | (value&mask)) != 0
 *
 * @note when using #hipStreamWaitValueNor, mask is applied on both 'value' and '*ptr'.
 *
 * @note Support for hipStreamWaitValue64 can be queried using 'hipDeviceGetAttribute()' and
 * 'hipDeviceAttributeCanUseStreamWaitValue' flag.
 *
 * @warning This API is marked as Beta. While this feature is complete, it can change and might have
 * outstanding issues.
 *
 * @see hipExtMallocWithFlags, hipFree, hipStreamWaitValue32, hipStreamWriteValue64,
 * hipStreamWriteValue32, hipDeviceGetAttribute
 */
hipError_t hipStreamWaitValue64(hipStream_t stream, void* ptr, uint64_t value, unsigned int flags,
                                uint64_t mask __dparm(0xFFFFFFFFFFFFFFFF));

/**
 * @brief Enqueues a write command to the stream.[BETA]
 *
 * @param [in] stream - Stream identifier
 * @param [in] ptr - Pointer to a GPU accessible memory object
 * @param [in] value - Value to be written
 * @param [in] flags - reserved, ignored for now, will be used in future releases
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * Enqueues a write command to the stream, write operation is performed after all earlier commands
 * on this stream have completed the execution.
 *
 * @warning This API is marked as Beta. While this feature is complete, it can change and might have
 * outstanding issues.
 *
 * @see hipExtMallocWithFlags, hipFree, hipStreamWriteValue32, hipStreamWaitValue32,
 * hipStreamWaitValue64
 */
hipError_t hipStreamWriteValue32(hipStream_t stream, void* ptr, uint32_t value, unsigned int flags);

/**
 * @brief Enqueues a write command to the stream.[BETA]
 *
 * @param [in] stream - Stream identifier
 * @param [in] ptr - Pointer to a GPU accessible memory object
 * @param [in] value - Value to be written
 * @param [in] flags - reserved, ignored for now, will be used in future releases
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * Enqueues a write command to the stream, write operation is performed after all earlier commands
 * on this stream have completed the execution.
 *
 * @warning This API is marked as Beta. While this feature is complete, it can change and might have
 * outstanding issues.
 *
 * @see hipExtMallocWithFlags, hipFree, hipStreamWriteValue32, hipStreamWaitValue32,
 * hipStreamWaitValue64
 */
hipError_t hipStreamWriteValue64(hipStream_t stream, void* ptr, uint64_t value, unsigned int flags);

/**
 * @brief Enqueues an array of stream memory operations in the stream.[BETA]
 *
 * @param [in] stream - Stream identifier
 * @param [in] count - The number of operations in the array. Must be less than 256
 * @param [in] paramArray - The types and parameters of the individual operations.
 * @param [in] flags - Reserved for future expansion; must be 0.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * Batch operations to synchronize the stream via memory operations.
 *
 * @warning This API is marked as beta, meaning, while this is feature complete, it is still open to
 * changes and may have outstanding issues.
 *
 * @see hipStreamWriteValue32, hipStreamWaitValue32, hipStreamWaitValue64. hipStreamWriteValue64
 */
hipError_t hipStreamBatchMemOp(hipStream_t stream, unsigned int count,
                               hipStreamBatchMemOpParams* paramArray, unsigned int flags);

/**
 * @brief Creates a batch memory operation node and adds it to a graph.[BETA]
 *
 * @param [out] phGraphNode - Returns the newly created node
 * @param [in] hGraph - Graph to which to add the node
 * @param [in] dependencies - Dependencies of the node
 * @param [in] numDependencies - Number of dependencies
 * @param [in] nodeParams - Parameters for the node
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * @warning This API is marked as beta, meaning, while this is feature complete, it is still open to
 * changes and may have outstanding issues.
 *
 * @see hipStreamWriteValue32, hipStreamWaitValue32, hipStreamWaitValue64. hipStreamWriteValue64,
 * hipStreamBatchMemOp
 */
hipError_t hipGraphAddBatchMemOpNode(hipGraphNode_t* phGraphNode, hipGraph_t hGraph,
                                     const hipGraphNode_t* dependencies, size_t numDependencies,
                                     const hipBatchMemOpNodeParams* nodeParams);

/**
 * @brief Returns a batch mem op node's parameters.[BETA]
 *
 * @param [in] hNode - Node to get the parameters for
 * @param [in] nodeParams_out - Pointer to return the parameters
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * Returns the parameters of batch mem op node hNode in nodeParams_out.
 * The paramArray returned in nodeParams_out is owned by the node.
 * This memory remains valid until the node is destroyed or its parameters are modified,
 * and should not be modified directly.
 *
 * @warning This API is marked as beta, meaning, while this is feature complete, it is still open to
 * changes and may have outstanding issues.
 *
 * @see hipStreamWriteValue32, hipStreamWaitValue32, hipStreamWaitValue64. hipStreamWriteValue64.
 * hipGraphBatchMemOpNodeSetParams
 */
hipError_t hipGraphBatchMemOpNodeGetParams(hipGraphNode_t hNode,
                                           hipBatchMemOpNodeParams* nodeParams_out);

/**
 * @brief Sets the batch mem op node's parameters.[BETA]
 *
 * @param [in] hNode - Node to set the parameters for
 * @param [in] nodeParams - Parameters to copy
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * Sets the parameters of batch mem op node hNode to nodeParams.
 *
 * @warning This API is marked as beta, meaning, while this is feature complete, it is still open to
 * changes and may have outstanding issues.
 *
 * @see hipStreamWriteValue32, hipStreamWaitValue32, hipStreamWaitValue64. hipStreamWriteValue64,
 * hipGraphBatchMemOpNodeGetParams
 */
hipError_t hipGraphBatchMemOpNodeSetParams(hipGraphNode_t hNode,
                                           hipBatchMemOpNodeParams* nodeParams);

/**
 * @brief Sets the parameters for a batch mem op node in the given graphExec.[BETA]
 *
 * @param [in] hGraphExec - The executable graph in which to set the specified node
 * @param [in] hNode - Batch mem op node from the graph from which graphExec was instantiated
 * @param [in] nodeParams - Updated Parameters to set
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * Sets the parameters of a batch mem op node in an executable graph hGraphExec.
 * The node is identified by the corresponding node hNode in the non-executable graph,
 * from which the executable graph was instantiated.
 *
 * @warning This API is marked as beta, meaning, while this is feature complete, it is still open to
 * changes and may have outstanding issues.
 *
 * @see hipStreamWriteValue32, hipStreamWaitValue32, hipStreamWaitValue64. hipStreamWriteValue64,
 * hipStreamBatchMemOp
 */
hipError_t hipGraphExecBatchMemOpNodeSetParams(hipGraphExec_t hGraphExec, hipGraphNode_t hNode,
                                               const hipBatchMemOpNodeParams* nodeParams);

/**
 * @}
 */

/**
 * @defgroup Event Event Management
 * @{
 * @brief This section describes the event management functions of HIP runtime API.
 */
/**
 * @brief Create an event with the specified flags
 *
 * @param [out] event Returns the newly created event.
 * @param [in] flags Flags to control event behavior. Valid values are #hipEventDefault,
 * #hipEventBlockingSync, #hipEventDisableTiming, #hipEventInterprocess #hipEventDefault : Default
 * flag. The event will use active synchronization and will support timing. Blocking synchronization
 * provides lowest possible latency at the expense of dedicating a CPU to poll on the event.
 * #hipEventBlockingSync : The event will use blocking synchronization : if hipEventSynchronize is
 * called on this event, the thread will block until the event completes. This can increase latency
 * for the synchroniation but can result in lower power and more resources for other CPU threads.
 * #hipEventDisableTiming : Disable recording of timing information. Events created with this flag
 * would not record profiling data and provide best performance if used for synchronization.
 * #hipEventInterprocess : The event can be used as an interprocess event. hipEventDisableTiming
 * flag also must be set when hipEventInterprocess flag is set. #hipEventDisableSystemFence :
 * Disable acquire and release system scope fence. This may improve performance but device memory
 * may not be visible to the host and other devices if this flag is set.
 *
 * @retval #hipSuccess
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorLaunchFailure
 * @retval #hipErrorOutOfMemory
 *
 * @see hipEventCreate, hipEventSynchronize, hipEventDestroy, hipEventElapsedTime
 */
hipError_t hipEventCreateWithFlags(hipEvent_t* event, unsigned flags);

/**
 * @brief Create an event
 *
 * @param [out] event Returns the newly created event.
 *
 * @retval #hipSuccess
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorLaunchFailure
 * @retval #hipErrorOutOfMemory
 *
 * @see hipEventCreateWithFlags, hipEventRecord, hipEventQuery, hipEventSynchronize,
 * hipEventDestroy, hipEventElapsedTime
 */
hipError_t hipEventCreate(hipEvent_t* event);

/**
 * @brief Record an event in the specified stream.
 *
 * @param [in] event event to record.
 * @param [in] stream stream in which to record event.
 * @param [in] flags parameter for operations
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorInvalidHandle
 * @retval #hipErrorLaunchFailure
 *
 * hipEventQuery() or hipEventSynchronize() must be used to determine when the event
 * transitions from "recording" (after hipEventRecord() is called) to "recorded"
 * (when timestamps are set, if requested).
 *
 * Events which are recorded in a non-NULL stream will transition to
 * from recording to "recorded" state when they reach the head of
 * the specified stream, after all previous
 * commands in that stream have completed executing.
 *
 * Flags include:
 *   hipEventRecordDefault: Default event creation flag.
 *   hipEventRecordExternal: Event is captured in the graph as an external event node when
 *                           performing stream capture
 *
 * This function can be called multiple times on the same event and will overwrite the previously
 * captured state. The event then refers to the new record. Any hipStreamWaitEvent() calls
 * enqueued after this call will wait on the new record. Calls to hipStreamWaitEvent() that were
 * already enqueued before this call are not affected and will complete when the earlier record
 * completes.
 *
 * If this function is called on an event whose previous record has not yet completed, the new
 * record replaces the previous one. Timing data from hipEventElapsedTime() may be undefined if
 * the previous record has not completed when this function is called.
 *
 * @note If this function is not called before use hipEventQuery() or hipEventSynchronize(),
 * #hipSuccess is returned, meaning no pending event in the stream.
 *
 * @see hipEventCreate, hipEventCreateWithFlags, hipEventQuery, hipEventSynchronize,
 * hipEventDestroy, hipEventElapsedTime
 */
hipError_t hipEventRecordWithFlags(hipEvent_t event, hipStream_t stream __dparm(0),
                                   unsigned int flags __dparm(0));

/**
 * @brief Record an event in the specified stream.
 *
 * @param [in] event event to record.
 * @param [in] stream stream in which to record event.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorInvalidHandle
 * @retval #hipErrorLaunchFailure
 *
 * hipEventQuery() or hipEventSynchronize() must be used to determine when the event
 * transitions from "recording" (after hipEventRecord() is called) to "recorded"
 * (when timestamps are set, if requested).
 *
 * Events which are recorded in a non-NULL stream will transition to
 * from recording to "recorded" state when they reach the head of
 * the specified stream, after all previous
 * commands in that stream have completed executing.
 *
 * This function can be called multiple times on the same event and will overwrite the previously
 * captured state. The event then refers to the new record. Any hipStreamWaitEvent() calls
 * enqueued after this call will wait on the new record. Calls to hipStreamWaitEvent() that were
 * already enqueued before this call are not affected and will complete when the earlier record
 * completes.
 *
 * If this function is called on an event whose previous record has not yet completed, the new
 * record replaces the previous one. Timing data from hipEventElapsedTime() may be undefined if
 * the previous record has not completed when this function is called.
 *
 * @note If this function is not called before use hipEventQuery() or hipEventSynchronize(),
 * #hipSuccess is returned, meaning no pending event in the stream.
 *
 * @see hipEventCreate, hipEventCreateWithFlags, hipEventQuery, hipEventSynchronize,
 * hipEventDestroy, hipEventElapsedTime
 */
hipError_t hipEventRecord(hipEvent_t event, hipStream_t stream __dparm(NULL));

/**
 * @brief Destroy the specified event.
 *
 * @param [in] event Event to destroy.
 *
 * @retval #hipSuccess
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorLaunchFailure
 *
 *  @p hipEventDestroy returns immediately. An event may be destroyed before it is complete
 * (i.e., before all work preceding the last hipEventRecord() has finished). Associated resources
 * are automatically released asynchronously at completion. Any hipStreamWaitEvent() waits that
 * were already enqueued on other streams or devices before the event is destroyed will still
 * complete correctly when the recorded work finishes; destroying the event does not break or
 * cancel those pending waits.
 *
 * @see hipEventCreate, hipEventCreateWithFlags, hipEventQuery, hipEventSynchronize, hipEventRecord,
 * hipEventElapsedTime
 */
hipError_t hipEventDestroy(hipEvent_t event);

/**
 * @brief Wait for an event to complete.
 *
 * @param [in] event Event on which to wait.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorInvalidHandle
 * @retval #hipErrorLaunchFailure
 *
 *  This function will block until the event is ready, waiting for all previous work in the stream
 * specified when event was recorded with hipEventRecord().
 *
 *  If hipEventRecord() has not been called on @p event, this function returns #hipSuccess when no
 *  event is captured.
 *
 * @see hipEventCreate, hipEventCreateWithFlags, hipEventQuery, hipEventDestroy, hipEventRecord,
 * hipEventElapsedTime
 */
hipError_t hipEventSynchronize(hipEvent_t event);

/**
 * @brief Return the elapsed time between two events.
 *
 * @param [out] ms : Return time between start and stop in ms.
 * @param [in] start : Start event.
 * @param [in] stop : Stop event.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotReady
 * @retval #hipErrorInvalidHandle
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorLaunchFailure
 *
 * Computes the elapsed time between two events. Time is computed in ms, with
 * a resolution of approximately 1 us.
 *
 * Events which are recorded in a NULL stream will block until all commands
 * on all other streams complete execution, and then record the timestamp.
 *
 * Events which are recorded in a non-NULL stream will record their timestamp
 * when they reach the head of the specified stream, after all previous
 * commands in that stream have completed executing.  Thus the time that
 * the event recorded may be significantly after the host calls hipEventRecord().
 *
 * If hipEventRecord() has not been called on either event, then #hipErrorInvalidHandle is
 * returned. If hipEventRecord() has been called on both events, but the timestamp has not yet been
 * recorded on one or both events (that is, hipEventQuery() would return #hipErrorNotReady on at
 * least one of the events), then #hipErrorNotReady is returned.
 *
 * @note On the AMD ROCm backend, event timestamps are obtained from GPU hardware profiling counters
 * via the HSA runtime (@c hsa_amd_profiling_get_dispatch_time). As a result, the elapsed time
 * reported by @ref hipEventElapsedTime reflects the actual GPU execution interval between the two
 * recorded events, regardless of when @ref hipEventSynchronize or @ref hipEventElapsedTime is
 * called on the host. Delaying synchronization until after GPU execution has completed does not
 * increase the reported elapsed time. For more detailed per-dispatch kernel timing analysis,
 * consider using rocprofv3 kernel traces.
 *
 * @see hipEventCreate, hipEventCreateWithFlags, hipEventQuery, hipEventDestroy, hipEventRecord,
 * hipEventSynchronize
 */
hipError_t hipEventElapsedTime(float* ms, hipEvent_t start, hipEvent_t stop);

/**
 * @brief Query event status
 *
 * @param [in] event Event to query.
 *
 * @retval #hipSuccess
 * @retval #hipErrorNotReady
 * @retval #hipErrorInvalidHandle
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorLaunchFailure
 *
 * Query the status of the specified event.  This function will return #hipSuccess if all
 * commands in the appropriate stream (specified to hipEventRecord()) have completed.  If any
 * execution has not completed, then #hipErrorNotReady is returned.
 *
 * @note This API returns #hipSuccess, if hipEventRecord() is not called before this API.
 *
 * @see hipEventCreate, hipEventCreateWithFlags, hipEventRecord, hipEventDestroy,
 * hipEventSynchronize, hipEventElapsedTime
 */
hipError_t hipEventQuery(hipEvent_t event);

/**
 * @}
 */

/**
 * @defgroup Memory Memory Management
 * @{
 * This section describes the memory management functions of HIP runtime API.
 * The following CUDA APIs are not currently supported:
 * - cudaMalloc3D
 * - cudaMalloc3DArray
 * - TODO - more 2D, 3D, array APIs here.
 */
/**
 * @brief Sets information on the specified pointer.[BETA]
 *
 * @param [in] value Sets pointer attribute value
 * @param [in] attribute Attribute to set
 * @param [in] ptr Pointer to set attributes for
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDevice
 * @retval #hipErrorInvalidValue
 *
 * @warning This API is marked as Beta. While this feature is complete, it can change and might have
 * outstanding issues.
 */
hipError_t hipPointerSetAttribute(const void* value, hipPointer_attribute attribute,
                                  hipDeviceptr_t ptr);

/**
 * @brief Returns attributes for the specified pointer
 *
 * @param [out] attributes attributes for the specified pointer
 * @param [in] ptr pointer to get attributes for
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDevice
 * @retval #hipErrorInvalidValue
 *
 * The output parameter 'attributes' has a member named 'type' that describes what memory the
 * pointer is associated with, such as device memory, host memory, managed memory, and others.
 * Otherwise, the API cannot handle the pointer and returns #hipErrorInvalidValue.
 *
 * @note The unrecognized memory type is unsupported to keep the HIP functionality backward
 * compatibility due to #hipMemoryType enum values.
 *
 * @note The current behavior of this HIP API corresponds to the CUDA API before version 11.0.
 *
 * @see hipPointerGetAttribute
 */
hipError_t hipPointerGetAttributes(hipPointerAttribute_t* attributes, const void* ptr);

/**
 * @brief Returns information about the specified pointer.[BETA]
 *
 * @param [in,out] data Returned pointer attribute value
 * @param [in] attribute Attribute to query for
 * @param [in] ptr Pointer to get attributes for
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDevice
 * @retval #hipErrorInvalidValue
 *
 * @warning This API is marked as Beta. While this feature is complete, it can change and might have
 * outstanding issues.
 *
 * @see hipPointerGetAttributes
 */
hipError_t hipPointerGetAttribute(void* data, hipPointer_attribute attribute, hipDeviceptr_t ptr);

/**
 * @brief Returns information about the specified pointer.[BETA]
 *
 * @param [in] numAttributes number of attributes to query for
 * @param [in] attributes attributes to query for
 * @param [in,out] data a two-dimensional containing pointers to memory locations where the result
 * of each attribute query will be written to
 * @param [in] ptr pointer to get attributes for
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDevice
 * @retval #hipErrorInvalidValue
 *
 * @warning This API is marked as Beta. While this feature is complete, it can change and might have
 * outstanding issues.
 *
 * @see hipPointerGetAttribute
 */
hipError_t hipDrvPointerGetAttributes(unsigned int numAttributes, hipPointer_attribute* attributes,
                                      void** data, hipDeviceptr_t ptr);

/**
 * @defgroup External External Resource Interoperability
 * @{
 * @brief This section describes the external resource interoperability functions of HIP runtime
 * API.
 */
/**
 * @brief Imports an external semaphore.
 *
 * @param [out] extSem_out External semaphores to be waited on
 * @param [in] semHandleDesc Semaphore import handle descriptor
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDevice
 * @retval #hipErrorInvalidValue
 *
 * @note This API is currently not supported on Linux.
 */
hipError_t hipImportExternalSemaphore(hipExternalSemaphore_t* extSem_out,
                                      const hipExternalSemaphoreHandleDesc* semHandleDesc);

/**
 * @brief Signals a set of external semaphore objects.
 *
 * @param [in] extSemArray External semaphores to be waited on
 * @param [in] paramsArray Array of semaphore parameters
 * @param [in] numExtSems Number of semaphores to wait on
 * @param [in] stream Stream to enqueue the wait operations in
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDevice
 * @retval #hipErrorInvalidValue
 *
 * @note This API is currently not supported on Linux.
 */
hipError_t hipSignalExternalSemaphoresAsync(const hipExternalSemaphore_t* extSemArray,
                                            const hipExternalSemaphoreSignalParams* paramsArray,
                                            unsigned int numExtSems, hipStream_t stream);

/**
 * @brief Waits on a set of external semaphore objects
 *
 * @param [in] extSemArray External semaphores to be waited on
 * @param [in] paramsArray Array of semaphore parameters
 * @param [in] numExtSems Number of semaphores to wait on
 * @param [in] stream Stream to enqueue the wait operations in
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDevice
 * @retval #hipErrorInvalidValue
 *
 * @note This API is currently not supported on Linux.
 */
hipError_t hipWaitExternalSemaphoresAsync(const hipExternalSemaphore_t* extSemArray,
                                          const hipExternalSemaphoreWaitParams* paramsArray,
                                          unsigned int numExtSems, hipStream_t stream);

/**
 * @brief Destroys an external semaphore object and releases any references to the underlying
 * resource. Any outstanding signals or waits must have completed before the semaphore is destroyed.
 *
 * @param [in] extSem handle to an external memory object
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDevice
 * @retval #hipErrorInvalidValue
 *
 * @note This API is currently not supported on Linux.
 */
hipError_t hipDestroyExternalSemaphore(hipExternalSemaphore_t extSem);

/**
 * @brief Imports an external memory object.
 *
 * @param [out] extMem_out Returned handle to an external memory object
 * @param [in] memHandleDesc Memory import handle descriptor
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDevice
 * @retval #hipErrorInvalidValue
 */
hipError_t hipImportExternalMemory(hipExternalMemory_t* extMem_out,
                                   const hipExternalMemoryHandleDesc* memHandleDesc);

/**
 * @brief Maps a buffer onto an imported memory object.
 *
 * @param [out] devPtr Returned device pointer to buffer
 * @param [in] extMem Handle to external memory object
 * @param [in] bufferDesc Buffer descriptor
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDevice
 * @retval #hipErrorInvalidValue
 */
hipError_t hipExternalMemoryGetMappedBuffer(void** devPtr, hipExternalMemory_t extMem,
                                            const hipExternalMemoryBufferDesc* bufferDesc);

/**
 * @brief Destroys an external memory object.
 *
 * @param [in] extMem External memory object to be destroyed
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDevice
 * @retval #hipErrorInvalidValue
 */
hipError_t hipDestroyExternalMemory(hipExternalMemory_t extMem);

/**
 * @brief Maps a mipmapped array onto an external memory object.
 *
 * @param [out] mipmap mipmapped array to return
 * @param [in] extMem external memory object handle
 * @param [in] mipmapDesc external mipmapped array descriptor
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidResourceHandle
 *
 * Returned mipmapped array must be freed using hipFreeMipmappedArray.
 *
 * @see hipImportExternalMemory, hipDestroyExternalMemory, hipExternalMemoryGetMappedBuffer,
 * hipFreeMipmappedArray
 */
hipError_t hipExternalMemoryGetMappedMipmappedArray(
    hipMipmappedArray_t* mipmap, hipExternalMemory_t extMem,
    const hipExternalMemoryMipmappedArrayDesc* mipmapDesc);

/**
 * @}
 */

/**
 * @brief Allocate memory on the default accelerator
 *
 * @param [out] ptr Pointer to the allocated memory
 * @param [in] size Requested memory size
 *
 * @retval #hipSuccess
 * @retval #hipErrorOutOfMemory
 * @retval #hipErrorInvalidValue bad context, null *ptr
 *
 * If size is 0, no memory is allocated, *ptr returns nullptr, and hipSuccess is returned.
 *
 * @see hipMallocPitch, hipFree, hipMallocArray, hipFreeArray, hipMalloc3D, hipMalloc3DArray,
 * hipHostFree, hipHostMalloc
 */
hipError_t hipMalloc(void** ptr, size_t size);

/**
 * @brief Allocate memory on the default accelerator
 *
 * @param [out] ptr Pointer to the allocated memory
 * @param [in] sizeBytes Requested memory size
 * @param [in] flags Type of memory allocation
 *
 * @retval #hipSuccess
 * @retval #hipErrorOutOfMemory
 * @retval #hipErrorInvalidValue bad context, null *ptr
 *
 * If requested memory size is 0, no memory is allocated, *ptr returns nullptr, and #hipSuccess
 * is returned.
 *
 * The memory allocation flag should be either #hipDeviceMallocDefault,
 * #hipDeviceMallocFinegrained, #hipDeviceMallocUncached, or #hipMallocSignalMemory.
 * If the flag is any other value, the API returns #hipErrorInvalidValue.
 *
 * @see hipMallocPitch, hipFree, hipMallocArray, hipFreeArray, hipMalloc3D, hipMalloc3DArray,
 * hipHostFree, hiHostMalloc
 */
hipError_t hipExtMallocWithFlags(void** ptr, size_t sizeBytes, unsigned int flags);

/**
 * @defgroup MemoryD Memory Management [Deprecated]
 * @{
 * @brief This section describes the deprecated memory management functions of HIP runtime API.
 *
 * @ingroup Memory
 */
/**
 * @brief Allocate pinned host memory [Deprecated]
 *
 * @param [out] ptr Pointer to the allocated host pinned memory
 * @param [in] size Requested memory size
 *
 * @retval #hipSuccess
 * @retval #hipErrorOutOfMemory
 *
 * If size is 0, no memory is allocated, *ptr returns nullptr, and hipSuccess is returned.
 *
 * @warning This API is deprecated: use hipHostMalloc instead.
 */
HIP_DEPRECATED("use hipHostMalloc instead")
hipError_t hipMallocHost(void** ptr, size_t size);

/**
 * @brief Allocate pinned host memory [Deprecated]
 *
 * @param [out] ptr Pointer to the allocated host pinned memory
 * @param [in] size Requested memory size
 *
 * @retval #hipSuccess
 * @retval #hipErrorOutOfMemory
 *
 * If size is 0, no memory is allocated, *ptr returns nullptr, and hipSuccess is returned.
 *
 * @warning This API is deprecated: use hipHostMalloc instead.
 */
HIP_DEPRECATED("use hipHostMalloc instead")
hipError_t hipMemAllocHost(void** ptr, size_t size);

/**
 * @}
 */

/**
 * @brief Allocates device accessible page locked (pinned) host memory
 *
 * @param [out] ptr Pointer to the allocated host pinned memory
 * @param [in] size Requested memory size in bytes If size is 0, no memory is allocated, *ptr
 * returns nullptr, and hipSuccess is returned.
 * @param [in] flags Type of host memory allocation. See the description of flags in
 * hipSetDeviceFlags.
 *
 * @retval #hipSuccess
 * @retval #hipErrorOutOfMemory
 *
 * This API allocates pinned host memory which is mapped into the address space of all GPUs
 * in the system, the memory can be accessed directly by the GPU device, and can be read or
 * written with much higher bandwidth than pageable memory obtained with functions such as
 * malloc().
 *
 * Using the pinned host memory, applications can implement faster data transfers for HostToDevice
 * and DeviceToHost. The runtime tracks the hipHostMalloc allocations and can avoid some of the
 * setup required for regular unpinned memory.
 *
 * When the memory accesses are infrequent, zero-copy memory can be a good choice, for coherent
 * allocation. GPU can directly access the host memory over the CPU/GPU interconnect, without need
 * to copy the data.
 *
 * Currently the allocation granularity is 4KB for the API.
 *
 * Developers need to choose proper allocation flag with consideration of synchronization.
 *
 * If no input for flags, it will be the default pinned memory allocation on the host.
 *
 * @see hipSetDeviceFlags, hiptHostFree
 */
hipError_t hipHostMalloc(void** ptr, size_t size, unsigned int flags);

/**
 * @defgroup MemoryM Managed Memory
 * @{
 * @brief This section describes the managed memory management functions of HIP runtime API.
 *
 * @note The managed memory management APIs are implemented on Linux, under developement on Windows.
 *
 * @ingroup Memory
 */
/**
 * @brief Allocates memory that will be automatically managed by HIP.
 *
 * @param [out] dev_ptr - pointer to allocated device memory
 * @param [in] size - requested allocation size in bytes, it should be granularity of 4KB
 * @param [in] flags - must be either hipMemAttachGlobal or hipMemAttachHost (defaults to
 * hipMemAttachGlobal)
 *
 * @retval #hipSuccess
 * @retval #hipErrorMemoryAllocation
 * @retval #hipErrorNotSupported
 * @retval #hipErrorInvalidValue
 *
 * This API is used for managed memory, allows data be shared and accessible to both CPU and
 * GPU using a single pointer.
 *
 * The API returns the allocation pointer, managed by HMM, can be used further to execute kernels
 * on device and fetch data between the host and device as needed.
 *
 * If HMM is not supported, the function behaves the same as @p hipMallocHost .
 *
 * @note It is recommend to do the capability check before call this API.
 */
hipError_t hipMallocManaged(void** dev_ptr, size_t size,
                            unsigned int flags __dparm(hipMemAttachGlobal));

/**
 * @brief Prefetches memory to the specified destination device using HIP.
 *
 * @param [in] dev_ptr pointer to be prefetched
 * @param [in] count size in bytes for prefetching
 * @param [in] device destination device to prefetch to
 * @param [in] stream stream to enqueue prefetch operation
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * @note This API is implemented on Linux and is under development on Microsoft Windows.
 */
hipError_t hipMemPrefetchAsync(const void* dev_ptr, size_t count, int device,
                               hipStream_t stream __dparm(0));

/**
 * @brief Prefetches memory to the specified destination device using HIP.
 *
 * @param [in] dev_ptr pointer to be prefetched
 * @param [in] count size in bytes for prefetching
 * @param [in] location destination location to prefetch to
 * @param [in] flags flags for future use, must be zero now.
 * @param [in] stream stream to enqueue prefetch operation
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * @note This API is implemented on Linux and is under development on Microsoft Windows.
 */
hipError_t hipMemPrefetchAsync_v2(const void* dev_ptr, size_t count, hipMemLocation location,
                                  unsigned int flags, hipStream_t stream __dparm(0));

/**
 * @brief Prefetches a batch of memory ranges to the specified locations using HIP.
 *
 * @param [in] dev_ptrs pointers to the memory ranges to prefetch
 * @param [in] sizes sizes in bytes of the memory ranges to prefetch
 * @param [in] count number of memory ranges to prefetch
 * @param [in] prefetch_locs locations to prefetch the memory ranges to
 * @param [in] prefetch_loc_idxs indices of the memory ranges to prefetch
 * @param [in] num_prefetch_locs number of locations to prefetch
 * @param [in] flags flags for future use, must be zero now.
 * @param [in] stream stream to enqueue the prefetch operation
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * @note This API is implemented on Linux and is under development on Microsoft Windows.
 */
hipError_t hipMemPrefetchBatchAsync(void** dev_ptrs, size_t* sizes, size_t count,
                                    hipMemLocation* prefetch_locs, size_t* prefetch_loc_idxs,
                                    size_t num_prefetch_locs, unsigned long long flags,
                                    hipStream_t stream);

/**
 * @brief Discards a batch of memory ranges asynchronously.
 *
 * @param [in] dev_ptrs pointers to the memory ranges to discard
 * @param [in] sizes sizes in bytes of the memory ranges to discard
 * @param [in] count number of memory ranges to discard
 * @param [in] flags flags for future use, must be zero now.
 * @param [in] stream stream to enqueue the discard operation
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 *
 * @note All memory ranges must be managed memory allocated via hipMallocManaged or system-allocated
 * memory (if device supports pageable memory access).
 *
 * @note This API is implemented on Linux and requires XNACK to be enabled.
 *
 * @note This API is marked as beta, meaning, while this is feature complete, it is still open to
 * changes and may have outstanding issues.
 *
 * @warning Reading from a discarded range without first writing or prefetching to it will return an
 * indeterminate value.
 *
 * @warning Concurrent reads, writes, or prefetches to discarded ranges result in undefined
 * behavior.
 *
 * @see hipMemPrefetchBatchAsync, hipMallocManaged
 */
hipError_t hipMemDiscardBatchAsync(void** dev_ptrs, size_t* sizes, size_t count,
                                   unsigned long long flags, hipStream_t stream);

/**
 * @brief Discards a batch of memory ranges asynchronously (driver API variant).
 *
 * @param [in] dptrs pointers to the memory ranges to discard
 * @param [in] sizes sizes in bytes of the memory ranges to discard
 * @param [in] count number of memory ranges to discard
 * @param [in] flags flags for future use, must be zero now.
 * @param [in] stream stream to enqueue the discard operation
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 *
 * @note This is the driver API variant that uses hipDeviceptr_t instead of void*. Both
 * hipMemDiscardBatchAsync and hipDrvMemDiscardBatchAsync use the same internal implementation.
 *
 * @warning Reading from a discarded range without first writing or prefetching to it will return an
 * indeterminate value.
 *
 * @see hipMemDiscardBatchAsync, hipMemPrefetchBatchAsync, hipMallocManaged
 */
hipError_t hipDrvMemDiscardBatchAsync(hipDeviceptr_t* dptrs, size_t* sizes, size_t count,
                                      unsigned long long flags, hipStream_t stream);

/**
 * @brief Discards and prefetches a batch of memory ranges asynchronously.
 *
 * @param [in] dptrs pointers to the memory ranges
 * @param [in] sizes sizes in bytes of the memory ranges
 * @param [in] count number of memory ranges
 * @param [in] prefetchLocs array of target locations for prefetching
 * @param [in] prefetchLocIdxs indices mapping each range to a prefetch location
 * @param [in] numPrefetchLocs number of unique prefetch locations
 * @param [in] flags flags for future use, must be zero now.
 * @param [in] stream stream to enqueue the operation
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 *
 * Semantically equivalent to calling @p hipMemDiscardBatchAsync followed by
 * @p hipMemPrefetchBatchAsync, but combines both operations into a single
 * command submission for reduced overhead.
 *
 * @note All memory ranges must be managed memory allocated via hipMallocManaged or system-allocated
 * memory (if device supports pageable memory access).
 *
 * @note This API is implemented on Linux and requires XNACK to be enabled.
 *
 * @note This API is marked as beta, meaning, while this is feature complete, it is still open to
 * changes and may have outstanding issues.
 *
 * @warning Reading from a discarded range without first writing or prefetching to it will return an
 * indeterminate value.
 *
 * @see hipMemDiscardBatchAsync, hipMemPrefetchBatchAsync, hipMallocManaged
 */
hipError_t hipMemDiscardAndPrefetchBatchAsync(void** dptrs, size_t* sizes, size_t count,
                                              hipMemLocation* prefetchLocs, size_t* prefetchLocIdxs,
                                              size_t numPrefetchLocs, unsigned long long flags,
                                              hipStream_t stream);

/**
 * @brief Discards and prefetches a batch of memory ranges asynchronously (driver API variant).
 *
 * @param [in] dptrs pointers to the memory ranges
 * @param [in] sizes sizes in bytes of the memory ranges
 * @param [in] count number of memory ranges
 * @param [in] prefetchLocs array of target locations for prefetching
 * @param [in] prefetchLocIdxs indices mapping each range to a prefetch location
 * @param [in] numPrefetchLocs number of unique prefetch locations
 * @param [in] flags flags for future use, must be zero now.
 * @param [in] stream stream to enqueue the operation
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 *
 * @note This is the driver API variant that uses hipDeviceptr_t instead of void*.
 *
 * @see hipMemDiscardAndPrefetchBatchAsync, hipMemDiscardBatchAsync, hipMemPrefetchBatchAsync
 */
hipError_t hipDrvMemDiscardAndPrefetchBatchAsync(hipDeviceptr_t* dptrs, size_t* sizes, size_t count,
                                                 hipMemLocation* prefetchLocs,
                                                 size_t* prefetchLocIdxs, size_t numPrefetchLocs,
                                                 unsigned long long flags, hipStream_t stream);

#if (HIP_TARGET_API_VERSION >= 700 && HIP_TARGET_API_VERSION < 800) || defined(HIP_ABI_IMPL)
/**
 * @brief Advise about the usage of a given memory range to HIP.
 *
 * @param [in] dev_ptr pointer to memory to set the advice for
 * @param [in] count size in bytes of the memory range, it should be CPU page size alligned.
 * @param [in] advice advice to be applied for the specified memory range
 * @param [in] location location to apply the advice for
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * This HIP API advises about the usage to be applied on unified memory allocation in the
 * range starting from the pointer address devPtr, with the size of count bytes.
 * The memory range must refer to managed memory allocated via the API hipMallocManaged, and the
 * range will be handled with proper round down and round up respectively in the driver to
 * be aligned to CPU page size, the same way as corresponding CUDA API behaves in CUDA version 8.0
 * and afterwards.
 *
 * @note This API is implemented on Linux and is under development on Microsoft Windows.
 */
hipError_t hipMemAdvise_v2(const void* dev_ptr, size_t count, hipMemoryAdvise advice,
                           hipMemLocation location);
#endif

#if HIP_TARGET_API_VERSION < 800 || defined(HIP_ABI_IMPL)
/**
 * @brief Advise about the usage of a given memory range to HIP.
 *
 * @param [in] dev_ptr pointer to memory to set the advice for
 * @param [in] count size in bytes of the memory range, it should be CPU page size alligned.
 * @param [in] advice advice to be applied for the specified memory range
 * @param [in] device device to apply the advice for
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * This HIP API advises about the usage to be applied on unified memory allocation in the
 * range starting from the pointer address devPtr, with the size of count bytes.
 * The memory range must refer to managed memory allocated via the API hipMallocManaged, and the
 * range will be handled with proper round down and round up respectively in the driver to
 * be aligned to CPU page size, the same way as corresponding CUDA API behaves in CUDA version 8.0
 * and afterwards.
 *
 * @note This API is implemented on Linux and is under development on Microsoft Windows.
 */
hipError_t hipMemAdvise(const void* dev_ptr, size_t count, hipMemoryAdvise advice, int device);
#endif

#if HIP_TARGET_API_VERSION >= 800 && !defined(HIP_ABI_IMPL)
hipError_t hipMemAdvise_v2(const void* dev_ptr, size_t count, hipMemoryAdvise advice,
                           hipMemLocation location);

/**
 * @brief Advise about the usage of a given memory range to HIP.
 *
 * @param [in] dev_ptr pointer to memory to set the advice for
 * @param [in] count size in bytes of the memory range, it should be CPU page size alligned.
 * @param [in] advice advice to be applied for the specified memory range
 * @param [in] location location to apply the advice for
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * This HIP API advises about the usage to be applied on unified memory allocation in the
 * range starting from the pointer address devPtr, with the size of count bytes.
 * The memory range must refer to managed memory allocated via the API hipMallocManaged, and the
 * range will be handled with proper round down and round up respectively in the driver to
 * be aligned to CPU page size, the same way as corresponding CUDA API behaves in CUDA version 8.0
 * and afterwards.
 *
 * @note This API is implemented on Linux and is under development on Microsoft Windows.
 *
 * @note Since 7.16, this API is an alias to the old hipMemAdvise_v2 API.
 */
static inline hipError_t hipMemAdvise(const void* dev_ptr, size_t count, hipMemoryAdvise advice,
                                      hipMemLocation location) {
  return hipMemAdvise_v2(dev_ptr, count, advice, location);
}
#endif

/**
 * @brief Query an attribute of a given memory range in HIP.
 *
 * @param [in,out] data a pointer to a memory location where the result of each attribute query will
 * be written to
 * @param [in] data_size the size of data
 * @param [in] attribute the attribute to query
 * @param [in] dev_ptr start of the range to query
 * @param [in] count size of the range to query
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * @note This API is implemented on Linux and is under development on Microsoft Windows.
 */
hipError_t hipMemRangeGetAttribute(void* data, size_t data_size, hipMemRangeAttribute attribute,
                                   const void* dev_ptr, size_t count);

/**
 * @brief Query attributes of a given memory range in HIP.
 *
 * @param [in,out] data a two-dimensional array containing pointers to memory locations where the
 * result of each attribute query will be written to
 * @param [in] data_sizes an array, containing the sizes of each result
 * @param [in] attributes the attribute to query
 * @param [in] num_attributes an array of attributes to query (numAttributes and the number of
 * attributes in this array should match)
 * @param [in] dev_ptr start of the range to query
 * @param [in] count size of the range to query
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * @note This API is implemented on Linux and is under development on Microsoft Windows.
 */
hipError_t hipMemRangeGetAttributes(void** data, size_t* data_sizes,
                                    hipMemRangeAttribute* attributes, size_t num_attributes,
                                    const void* dev_ptr, size_t count);

/**
 * @brief Attach memory to a stream asynchronously in HIP.
 *
 * @param [in] stream - stream in which to enqueue the attach operation
 * @param [in] dev_ptr - pointer to memory (must be a pointer to managed memory or to a valid
 * host-accessible region of system-allocated memory)
 * @param [in] length - length of memory (defaults to zero)
 * @param [in] flags - must be one of hipMemAttachGlobal, hipMemAttachHost or hipMemAttachSingle
 * (defaults to hipMemAttachSingle)
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * @warning This API is under development. Currently it is a no-operation (NOP) function on AMD GPUs
 * and returns #hipSuccess.
 */
hipError_t hipStreamAttachMemAsync(hipStream_t stream, void* dev_ptr, size_t length __dparm(0),
                                   unsigned int flags __dparm(hipMemAttachSingle));

/**
 * @}
 */

/**
 * @defgroup StreamO Stream Ordered Memory Allocator
 * @{
 * @brief This section describes Stream Ordered Memory Allocator functions of HIP runtime API.
 *
 * The asynchronous allocator allows the user to allocate and free in stream order.
 * All asynchronous accesses of the allocation must happen between the stream executions of
 * the allocation and the free. If the memory is accessed outside of the promised stream order,
 * a use before allocation / use after free error  will cause undefined behavior.
 *
 * The allocator is free to reallocate the memory as long as it can guarantee that compliant memory
 * accesses will not overlap temporally. The allocator may refer to internal stream ordering as well
 * as inter-stream dependencies (such as HIP events and null stream dependencies) when establishing
 * the temporal guarantee. The allocator may also insert inter-stream dependencies to establish
 * the temporal guarantee.  Whether or not a device supports the integrated stream ordered memory
 * allocator may be queried by calling @p hipDeviceGetAttribute with the device attribute
 * @p hipDeviceAttributeMemoryPoolsSupported
 *
 * @note APIs in this section are implemented on Linux, under development on Windows.
 *
 * @ingroup Memory
 */
/**
 * @brief Allocates memory with stream ordered semantics
 *
 * @param [out] dev_ptr Returned device pointer of memory allocation
 * @param [in] size Number of bytes to allocate
 * @param [in] stream The stream establishing the stream ordering contract and the memory pool to
 * allocate from
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 * @retval #hipErrorOutOfMemory
 *
 * Inserts a memory allocation operation into @p stream.
 * A pointer to the allocated memory is returned immediately in *dptr.
 * The allocation must not be accessed until the allocation operation completes.
 * The allocation comes from the memory pool associated with the stream's device.
 *
 * @note The default memory pool of a device contains device memory from that device.
 *
 * @note Basic stream ordering allows future work submitted into the same stream to use the
 * allocation. Stream query, stream synchronize, and HIP events can be used to guarantee that the
 * allocation operation completes before work submitted in a separate stream runs.
 *
 * @note During stream capture, this function results in the creation of an allocation node. In this
 * case, the allocation is owned by the graph instead of the memory pool. The memory pool's
 * properties are used to set the node's creation parameters.
 *
 * @warning This API is marked as Beta. While this feature is complete, it can change and might have
 * outstanding issues.
 *
 * @see hipMallocFromPoolAsync, hipFreeAsync, hipMemPoolTrimTo, hipMemPoolGetAttribute,
 * hipDeviceSetMemPool, hipMemPoolSetAttribute, hipMemPoolSetAccess, hipMemPoolGetAccess
 */
hipError_t hipMallocAsync(void** dev_ptr, size_t size, hipStream_t stream);

/**
 * @brief Frees memory with stream ordered semantics
 *
 * @param [in] dev_ptr Pointer to device memory to free
 * @param [in] stream The stream, where the destruciton will occur according to the execution order
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 *
 * Inserts a free operation into @p stream.
 * The allocation must not be used after stream execution reaches the free.
 * After this API returns, accessing the memory from any subsequent work launched on the GPU
 * or querying its pointer attributes results in undefined behavior.
 *
 * @note During stream capture, this function results in the creation of a free node and must
 * therefore be passed the address of a graph allocation.
 *
 * @warning This API is marked as Beta. While this feature is complete, it can change and might have
 * outstanding issues.
 *
 * @see hipMallocFromPoolAsync, hipMallocAsync, hipMemPoolTrimTo, hipMemPoolGetAttribute,
 * hipDeviceSetMemPool, hipMemPoolSetAttribute, hipMemPoolSetAccess, hipMemPoolGetAccess
 */
hipError_t hipFreeAsync(void* dev_ptr, hipStream_t stream);

/**
 * @brief Releases freed memory back to the OS
 *
 * @param [in] mem_pool The memory pool to trim allocations
 * @param [in] min_bytes_to_hold If the pool has less than min_bytes_to_hold reserved, then the
 * TrimTo operation is a no-op. Otherwise the memory pool will contain at least min_bytes_to_hold
 * bytes reserved after the operation.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * Releases memory back to the OS until the pool contains fewer than @p min_bytes_to_keep
 * reserved bytes, or there is no more memory that the allocator can safely release.
 * The allocator cannot release OS allocations that back outstanding asynchronous allocations.
 * The OS allocations may happen at different granularity from the user allocations.
 *
 * @note Allocations that have not been freed count as outstanding.
 *
 * @note Allocations that have been asynchronously freed but whose completion has not been observed
 * on the host (eg. by a synchronize) can count as outstanding.
 *
 * @warning This API is marked as Beta. While this feature is complete, it can change and might have
 * outstanding issues.
 *
 * @see hipMallocFromPoolAsync, hipMallocAsync, hipFreeAsync, hipMemPoolGetAttribute,
 * hipDeviceSetMemPool, hipMemPoolSetAttribute, hipMemPoolSetAccess, hipMemPoolGetAccess
 */
hipError_t hipMemPoolTrimTo(hipMemPool_t mem_pool, size_t min_bytes_to_hold);

/**
 * @brief Sets attributes of a memory pool
 *
 * @param [in] mem_pool The memory pool to modify
 * @param [in] attr The attribute to modify
 * @param [in] value Pointer to the value to assign
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * Supported attributes are:
 * - @p hipMemPoolAttrReleaseThreshold: (value type = cuuint64_t)
 *                                  Amount of reserved memory in bytes to hold onto before trying
 *                                  to release memory back to the OS. When more than the release
 *                                  threshold bytes of memory are held by the memory pool, the
 *                                  allocator will try to release memory back to the OS on the
 *                                  next call to stream, event or context synchronize. (default 0)
 * - @p hipMemPoolReuseFollowEventDependencies: (value type = int)
 *                                  Allow @p hipMallocAsync to use memory asynchronously freed
 *                                  in another stream as long as a stream ordering dependency
 *                                  of the allocating stream on the free action exists.
 *                                  HIP events and null stream interactions can create the required
 *                                  stream ordered dependencies. (default enabled)
 * - @p hipMemPoolReuseAllowOpportunistic: (value type = int)
 *                                  Allow reuse of already completed frees when there is no
 * dependency between the free and allocation. (default enabled)
 * - @p hipMemPoolReuseAllowInternalDependencies: (value type = int)
 *                                  Allow @p hipMallocAsync to insert new stream dependencies
 *                                  in order to establish the stream ordering required to reuse
 *                                  a piece of memory released by @p hipFreeAsync (default enabled).
 *
 * @warning This API is marked as Beta. While this feature is complete, it can change and might have
 * outstanding issues.
 *
 * @see hipMallocFromPoolAsync, hipMallocAsync, hipFreeAsync, hipMemPoolGetAttribute,
 * hipMemPoolTrimTo, hipDeviceSetMemPool, hipMemPoolSetAccess, hipMemPoolGetAccess
 */
hipError_t hipMemPoolSetAttribute(hipMemPool_t mem_pool, hipMemPoolAttr attr, void* value);

/**
 * @brief Gets attributes of a memory pool
 *
 * @param [in] mem_pool The memory pool to get attributes of
 * @param [in] attr The attribute to get
 * @param [in] value Retrieved value
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * Supported attributes are:
 * - @p hipMemPoolAttrReleaseThreshold: (value type = cuuint64_t)
 *                                  Amount of reserved memory in bytes to hold onto before trying
 *                                  to release memory back to the OS. When more than the release
 *                                  threshold bytes of memory are held by the memory pool, the
 *                                  allocator will try to release memory back to the OS on the
 *                                  next call to stream, event or context synchronize. (default 0)
 * - @p hipMemPoolReuseFollowEventDependencies: (value type = int)
 *                                  Allow @p hipMallocAsync to use memory asynchronously freed
 *                                  in another stream as long as a stream ordering dependency
 *                                  of the allocating stream on the free action exists.
 *                                  HIP events and null stream interactions can create the required
 *                                  stream ordered dependencies. (default enabled)
 * - @p hipMemPoolReuseAllowOpportunistic: (value type = int)
 *                                  Allow reuse of already completed frees when there is no
 * dependency between the free and allocation. (default enabled)
 * - @p hipMemPoolReuseAllowInternalDependencies: (value type = int)
 *                                  Allow @p hipMallocAsync to insert new stream dependencies
 *                                  in order to establish the stream ordering required to reuse
 *                                  a piece of memory released by @p hipFreeAsync (default enabled).
 *
 * @warning This API is marked as Beta. While this feature is complete, it can change and might have
 * outstanding issues.
 *
 * @see hipMallocFromPoolAsync, hipMallocAsync, hipFreeAsync, hipMemPoolTrimTo, hipDeviceSetMemPool,
 * hipMemPoolSetAttribute, hipMemPoolSetAccess, hipMemPoolGetAccess
 */
hipError_t hipMemPoolGetAttribute(hipMemPool_t mem_pool, hipMemPoolAttr attr, void* value);

/**
 * @brief Controls visibility of the specified pool between devices
 *
 * @param [in] mem_pool Memory pool for acccess change
 * @param [in] desc_list Array of access descriptors. Each descriptor instructs the access to enable
 * for a single gpu
 * @param [in] count Number of descriptors in the map array.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * @warning This API is marked as Beta. While this feature is complete, it can change and might have
 * outstanding issues.
 *
 * @see hipMallocFromPoolAsync, hipMallocAsync, hipFreeAsync, hipMemPoolGetAttribute,
 * hipMemPoolTrimTo, hipDeviceSetMemPool, hipMemPoolSetAttribute, hipMemPoolGetAccess
 */
hipError_t hipMemPoolSetAccess(hipMemPool_t mem_pool, const hipMemAccessDesc* desc_list,
                               size_t count);

/**
 * @brief Returns the accessibility of a pool from a device
 *
 * @param [out] flags Accessibility of the memory pool from the specified location/device
 * @param [in] mem_pool Memory pool being queried
 * @param [in] location Location/device for memory pool access
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * Returns the accessibility of the pool's memory from the specified location.
 *
 * @warning This API is marked as Beta. While this feature is complete, it can change and might have
 * outstanding issues.
 *
 * @see hipMallocFromPoolAsync, hipMallocAsync, hipFreeAsync, hipMemPoolGetAttribute,
 * hipMemPoolTrimTo, hipDeviceSetMemPool, hipMemPoolSetAttribute, hipMemPoolSetAccess
 */
hipError_t hipMemPoolGetAccess(hipMemAccessFlags* flags, hipMemPool_t mem_pool,
                               hipMemLocation* location);

/**
 * @brief Creates a memory pool
 *
 * @param [out] mem_pool Contains createed memory pool
 * @param [in] pool_props Memory pool properties
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 *
 * Creates a HIP memory pool and returns the handle in @p mem_pool. The @p pool_props determines
 * the properties of the pool such as the backing device and IPC capabilities.
 *
 * By default, the memory pool will be accessible from the device it is allocated on.
 *
 * @note Specifying hipMemHandleTypeNone creates a memory pool that will not support IPC.
 *
 * @warning This API is marked as Beta. While this feature is complete, it can change and might have
 * outstanding issues.
 *
 * @see hipMallocFromPoolAsync, hipMallocAsync, hipFreeAsync, hipMemPoolGetAttribute,
 * hipMemPoolDestroy, hipMemPoolTrimTo, hipDeviceSetMemPool, hipMemPoolSetAttribute,
 * hipMemPoolSetAccess, hipMemPoolGetAccess
 */
hipError_t hipMemPoolCreate(hipMemPool_t* mem_pool, const hipMemPoolProps* pool_props);

/**
 * @brief Destroys the specified memory pool
 *
 * @param [in] mem_pool Memory pool for destruction
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * If any pointers obtained from this pool haven't been freed or
 * the pool has free operations that haven't completed
 * when @p hipMemPoolDestroy is invoked, the function will return immediately and the
 * resources associated with the pool will be released automatically
 * once there are no more outstanding allocations.
 *
 * Destroying the current mempool of a device sets the default mempool of
 * that device as the current mempool for that device.
 *
 * @note A device's default memory pool cannot be destroyed.
 *
 * @warning This API is marked as Beta. While this feature is complete, it can change and might have
 * outstanding issues.
 *
 * @see hipMallocFromPoolAsync, hipMallocAsync, hipFreeAsync, hipMemPoolGetAttribute,
 * hipMemPoolCreate hipMemPoolTrimTo, hipDeviceSetMemPool, hipMemPoolSetAttribute,
 * hipMemPoolSetAccess, hipMemPoolGetAccess
 */
hipError_t hipMemPoolDestroy(hipMemPool_t mem_pool);

/**
 * @brief Allocates memory from a specified pool with stream ordered semantics.
 *
 * @param [out] dev_ptr Returned device pointer
 * @param [in] size Number of bytes to allocate
 * @param [in] mem_pool The pool to allocate from
 * @param [in] stream The stream establishing the stream ordering semantic
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 * @retval #hipErrorOutOfMemory
 *
 * Inserts an allocation operation into @p stream.
 * A pointer to the allocated memory is returned immediately in @p dev_ptr.
 * The allocation must not be accessed until the allocation operation completes.
 * The allocation comes from the specified memory pool.
 *
 * Basic stream ordering allows future work submitted into the same stream to use the allocation.
 * Stream query, stream synchronize, and HIP events can be used to guarantee that the allocation
 * operation completes before work submitted in a separate stream runs.
 *
 * @note The specified memory pool may be from a device different than that of the specified @p
 * stream.
 *
 * @note During stream capture, this function results in the creation of an allocation node. In this
 * case, the allocation is owned by the graph instead of the memory pool. The memory pool's
 * properties are used to set the node's creation parameters.
 *
 * @warning This API is marked as Beta. While this feature is complete, it can change and might have
 * outstanding issues.
 *
 * @see hipMallocAsync, hipFreeAsync, hipMemPoolGetAttribute, hipMemPoolCreate hipMemPoolTrimTo,
 * hipDeviceSetMemPool, hipMemPoolSetAttribute, hipMemPoolSetAccess, hipMemPoolGetAccess,
 */
hipError_t hipMallocFromPoolAsync(void** dev_ptr, size_t size, hipMemPool_t mem_pool,
                                  hipStream_t stream);

/**
 * @brief Exports a memory pool to the requested handle type.
 *
 * @param [out] shared_handle Pointer to the location in which to store the requested handle
 * @param [in] mem_pool Pool to export
 * @param [in] handle_type The type of handle to create
 * @param [in] flags Must be 0
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorOutOfMemory
 *
 * Given an IPC capable mempool, create an OS handle to share the pool with another process.
 * A recipient process can convert the shareable handle into a mempool with @p
 * hipMemPoolImportFromShareableHandle. Individual pointers can then be shared with the @p
 * hipMemPoolExportPointer and @p hipMemPoolImportPointer APIs. The implementation of what the
 * shareable handle is and how it can be transferred is defined by the requested handle type.
 *
 * @note To create an IPC capable mempool, create a mempool with a @p hipMemAllocationHandleType
 * other than @p hipMemHandleTypeNone.
 *
 * @warning This API is marked as Beta. While this feature is complete, it can change and might have
 * outstanding issues.
 *
 * @see hipMemPoolImportFromShareableHandle
 */
hipError_t hipMemPoolExportToShareableHandle(void* shared_handle, hipMemPool_t mem_pool,
                                             hipMemAllocationHandleType handle_type,
                                             unsigned int flags);

/**
 * @brief Imports a memory pool from a shared handle.
 *
 * @param [out] mem_pool Returned memory pool
 * @param [in] shared_handle OS handle of the pool to open
 * @param [in] handle_type The type of handle being imported
 * @param [in] flags Must be 0
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorOutOfMemory
 *
 * Specific allocations can be imported from the imported pool with @p hipMemPoolImportPointer.
 *
 * @note Imported memory pools do not support creating new allocations. As such imported memory
 * pools may not be used in @p hipDeviceSetMemPool or @p hipMallocFromPoolAsync calls.
 *
 * @warning This API is marked as Beta. While this feature is complete, it can change and might have
 * outstanding issues.
 *
 * @see hipMemPoolExportToShareableHandle
 */
hipError_t hipMemPoolImportFromShareableHandle(hipMemPool_t* mem_pool, void* shared_handle,
                                               hipMemAllocationHandleType handle_type,
                                               unsigned int flags);

/**
 * @brief Export data to share a memory pool allocation between processes.
 *
 * @param [out] export_data Returned export data
 * @param [in] dev_ptr Pointer to memory being exported
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorOutOfMemory
 *
 * Constructs @p export_data for sharing a specific allocation from an already shared memory pool.
 * The recipient process can import the allocation with the @p hipMemPoolImportPointer api.
 * The data is not a handle and may be shared through any IPC mechanism.
 *
 * @warning This API is marked as Beta. While this feature is complete, it can change and might have
 * outstanding issues.
 *
 * @see hipMemPoolImportPointer
 */
hipError_t hipMemPoolExportPointer(hipMemPoolPtrExportData* export_data, void* dev_ptr);

/**
 * @brief Import a memory pool allocation from another process.
 *
 * @param [out] dev_ptr Pointer to imported memory
 * @param [in] mem_pool Memory pool from which to import a pointer
 * @param [in] export_data Data specifying the memory to import
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorOutOfMemory
 *
 * Returns in @p dev_ptr a pointer to the imported memory.
 * The imported memory must not be accessed before the allocation operation completes
 * in the exporting process. The imported memory must be freed from all importing processes before
 * being freed in the exporting process. The pointer may be freed with @p hipFree
 * or @p hipFreeAsync. If @p hipFreeAsync is used, the free must be completed
 * on the importing process before the free operation on the exporting process.
 *
 * @note The @p hipFreeAsync api may be used in the exporting process before the @p hipFreeAsync
 * operation completes in its stream as long as the @p hipFreeAsync in the exporting process
 * specifies a stream with a stream dependency on the importing process's @p hipFreeAsync.
 *
 * @warning This API is marked as Beta. While this feature is complete, it can change and might have
 * outstanding issues.
 *
 * @see hipMemPoolExportPointer
 */
hipError_t hipMemPoolImportPointer(void** dev_ptr, hipMemPool_t mem_pool,
                                   hipMemPoolPtrExportData* export_data);

/**
 * @brief Sets memory pool for memory location and allocation type.
 *
 * @param [in] location location type to set the memory pool, currently only
 * hipMemLocationTypeDevice is supported
 * @param [in] type allocation type for which to set the default memory pool, currently only
 * hipMemAllocationTypePinned & hipMemAllocationTypeManaged are supported
 * @param [in] pool memory pool to set
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipMemSetMemPool(hipMemLocation* location, hipMemAllocationType type, hipMemPool_t pool);

/**
 * @brief Retrieves memory pool for a given memory location and allocation type.
 *
 * @param [out] pool returns memory pool to retrieve.
 * @param [in] location location type to get the memory pool, currently only
 * hipMemLocationTypeDevice is supported
 * @param [in] type allocation type for which to get the default memory pool, currently only
 * hipMemAllocationTypePinned & hipMemAllocationTypeManaged are supported
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipMemGetMemPool(hipMemPool_t* pool, hipMemLocation* location,
                            hipMemAllocationType type);

/**
 * @brief Returns the default memory pool for a given location and allocation type
 *
 * @param [out] memPool Returned memory pool
 * @param [in] location location type for which to get the default memory pool, currently only
 * hipMemLocationTypeDevice is supported
 * @param [in] type allocation type for which to get the default memory pool, currently only
 * hipMemAllocationTypePinned & hipMemAllocationTypeManaged are supported
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipMemGetDefaultMemPool(hipMemPool_t* memPool, hipMemLocation* location,
                                   hipMemAllocationType type);

/**
 * @}
 */

/**
 * @brief Allocate device accessible page locked host memory
 *
 * @param [out] ptr Pointer to the allocated host pinned memory
 * @param [in] size Requested memory size in bytes
 * @param [in] flags Type of host memory allocation see below
 *
 * @retval #hipSuccess
 * @retval #hipErrorOutOfMemory
 * @retval #hipErrorInvalidValue
 *
 * If size is 0, no memory is allocated, *ptr returns nullptr, and hipSuccess is returned.
 *
 * Flags:
 * - #hipHostAllocDefault   Default pinned memory allocation on the host.
 * - #hipHostAllocPortable  Memory is considered allocated by all contexts.
 * - #hipHostAllocMapped    Map the allocation into the address space for the current device.
 * - #hipHostAllocWriteCombined  Allocates the memory as write-combined.
 * - #hipHostAllocUncached  Allocate the host memory on extended fine grained access system
 *                          memory pool
 */
hipError_t hipHostAlloc(void** ptr, size_t size, unsigned int flags);

/**
 * @brief Get Device pointer from Host Pointer allocated through hipHostMalloc
 *
 * @param [out] devPtr Device Pointer mapped to passed host pointer
 * @param [in] hstPtr Host Pointer allocated through hipHostMalloc
 * @param [in] flags Flags to be passed for extension
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorOutOfMemory
 *
 * @see hipSetDeviceFlags, hipHostMalloc
 */
hipError_t hipHostGetDevicePointer(void** devPtr, void* hstPtr, unsigned int flags);

/**
 * @brief Return flags associated with host pointer
 *
 * @param [out] flagsPtr Memory location to store flags
 * @param [in] hostPtr Host Pointer allocated through hipHostMalloc
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * @see hipHostMalloc
 */
hipError_t hipHostGetFlags(unsigned int* flagsPtr, void* hostPtr);

/**
 * @brief Register host memory so it can be accessed from the current device.
 *
 * @param [in] hostPtr Pointer to host memory to be registered.
 * @param [in] sizeBytes Size of the host memory
 * @param [in] flags See below.
 *
 * @retval #hipSuccess
 * @retval #hipErrorOutOfMemory
 *
 *  Flags:
 *  - #hipHostRegisterDefault   Memory is Mapped and Portable
 *  - #hipHostRegisterPortable  Memory is considered registered by all contexts.  HIP only supports
 * one context so this is always assumed true.
 *  - #hipHostRegisterMapped    Map the allocation into the address space for the current device.
 * The device pointer can be obtained with #hipHostGetDevicePointer.
 *  - #hipExtHostRegisterUncached  Map the host memory onto extended fine grained access system
 * memory pool.
 *
 *  After registering the memory, use #hipHostGetDevicePointer to obtain the mapped device pointer.
 *  On many systems, the mapped device pointer will have a different value than the mapped host
 * pointer.  Applications must use the device pointer in device code, and the host pointer in host
 * code.
 *
 *  On some systems, registered memory is pinned.  On some systems, registered memory may not be
 * actually be pinned but uses OS or hardware facilities to all GPU access to the host memory.
 *
 *  Developers are strongly encouraged to register memory blocks which are aligned to the host
 * cache-line size. (typically 64-bytes but can be obtains from the CPUID instruction).
 *
 *  If registering non-aligned pointers, the application must take care when register pointers from
 * the same cache line on different devices.  HIP's coarse-grained synchronization model does not
 * guarantee correct results if different devices write to different parts of the same cache block -
 * typically one of the writes will "win" and overwrite data from the other registered memory
 * region.
 *
 * Unregistering large pinned allocations through hipHostUnregister, or
 * during process termination, requires synchronous kernel-level page-table
 * cleanup and unmapping. This operation can incur significant delays and
 * may trigger kernel CPU soft-lockup warnings.
 *
 * For large shared-memory workloads, use Shared Virtual Memory (SVM) via
 * hipMallocManaged or Heterogeneous Memory Management (HMM)-based memory
 * management instead.
 *
 * @warning Avoid registering very large host memory allocations (for example, multi-gigabyte
 * buffers such as LLM KV caches) with hipHostRegister.
 *
 * @see hipHostUnregister, hipHostGetFlags, hipHostGetDevicePointer
 */
hipError_t hipHostRegister(void* hostPtr, size_t sizeBytes, unsigned int flags);

/**
 * @brief Un-register host pointer
 *
 * @param [in] hostPtr Host pointer previously registered with #hipHostRegister
 *
 * @returns Error code
 *
 * @see hipHostRegister
 */
hipError_t hipHostUnregister(void* hostPtr);

/**
 * @brief Allocates at least width (in bytes) * height bytes of linear memory Padding may occur to
 * ensure alighnment requirements are met for the given row The change in width size due to padding
 * will be returned in *pitch. Currently the alignment is set to 128 bytes
 *
 * @param [out] ptr Pointer to the allocated device memory
 * @param [out] pitch Pitch for allocation (in bytes)
 * @param [in] width Requested pitched allocation width (in bytes)
 * @param [in] height Requested pitched allocation height
 *
 * @returns Error code
 *
 * If size is 0, no memory is allocated, *ptr returns nullptr, and hipSuccess is returned.
 *
 * @see hipMalloc, hipFree, hipMallocArray, hipFreeArray, hipHostFree, hipMalloc3D,
 * hipMalloc3DArray, hipHostMalloc
 */
hipError_t hipMallocPitch(void** ptr, size_t* pitch, size_t width, size_t height);

/**
 * @brief  Allocates at least width (in bytes) * height bytes of linear memory
 *  Padding may occur to ensure alighnment requirements are met for the given row
 *  The change in width size due to padding will be returned in *pitch.
 *  Currently the alignment is set to 128 bytes
 *
 * @param [out] dptr Pointer to the allocated device memory
 * @param [out] pitch Pitch for allocation (in bytes)
 * @param [in] widthInBytes Requested pitched allocation width (in bytes)
 * @param [in] height Requested pitched allocation height
 * @param [in] elementSizeBytes The size of element bytes, should be 4, 8 or 16
 *
 * @returns Error code
 *
 *  If size is 0, no memory is allocated, *ptr returns nullptr, and hipSuccess is returned.
 *  The intended usage of pitch is as a separate parameter of the allocation, used to compute
 * addresses within the 2D array. Given the row and column of an array element of type T, the
 * address is computed as: T* pElement = (T*)((char*)BaseAddress + Row * Pitch) + Column;
 *
 * @see hipMalloc, hipFree, hipMallocArray, hipFreeArray, hipHostFree, hipMalloc3D,
 * hipMalloc3DArray, hipHostMalloc
 */
hipError_t hipMemAllocPitch(hipDeviceptr_t* dptr, size_t* pitch, size_t widthInBytes, size_t height,
                            unsigned int elementSizeBytes);

/**
 * @brief Free memory allocated by the HIP-Clang hip memory allocation API. This API performs an
 * implicit hipDeviceSynchronize() call. If pointer is NULL, the hip runtime is initialized and
 * hipSuccess is returned.
 *
 * @param [in] ptr Pointer to memory to be freed
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDevicePointer pointer is invalid, including host pointers allocated with
 * hipHostMalloc
 *
 * @see hipMalloc, hipMallocPitch, hipMallocArray, hipFreeArray, hipHostFree, hipMalloc3D,
 * hipMalloc3DArray, hipHostMalloc
 */
hipError_t hipFree(void* ptr);

/**
 * @brief Frees page-locked memory This API performs an implicit hipDeviceSynchronize() call. If
 * pointer is NULL, the hip runtime is initialized and hipSuccess is returned.
 *
 * @param [in] ptr Pointer to memory to be freed
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue pointer is invalid, including device pointers allocated with
 * hipMalloc
 */
hipError_t hipFreeHost(void* ptr);

/**
 * @brief Free memory allocated by the HIP-Clang hip host memory allocation API This API performs an
 * implicit hipDeviceSynchronize() call. If pointer is NULL, the hip runtime is initialized and
 * hipSuccess is returned.
 *
 * @param [in] ptr Pointer to memory to be freed
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue pointer is invalid, including device pointers allocated with
 * hipMalloc
 *
 * @see hipMalloc, hipMallocPitch, hipFree, hipMallocArray, hipFreeArray, hipMalloc3D,
 * hipMalloc3DArray, hipHostMalloc
 *
 * @ingroup MemoryD
 */
hipError_t hipHostFree(void* ptr);

/**
 * @brief Copy data from src to dst.
 *
 * @param [out] dst Data being copy to
 * @param [in] src Data being copy from
 * @param [in] sizeBytes Data size in bytes
 * @param [in] kind Kind of transfer
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorUnknown
 *
 *  It supports memory from host to device,
 *  device to host, device to device and host to host
 *  The src and dst must not overlap.
 *
 *  For hipMemcpy, the copy is always performed by the current device (set by hipSetDevice).
 *  For multi-gpu or peer-to-peer configurations, it is recommended to set the current device to the
 *  device where the src data is physically located. For optimal peer-to-peer copies, the copy
 * device must be able to access the src and dst pointers (by calling hipDeviceEnablePeerAccess with
 * copy agent as the current device and src/dst as the peerDevice argument.  if this is not done,
 * the hipMemcpy will still work, but will perform the copy using a staging buffer on the host.
 *  Calling hipMemcpy with dst and src pointers that do not match the hipMemcpyKind results in
 *  undefined behavior.
 *
 * @see hipArrayCreate, hipArrayDestroy, hipArrayGetDescriptor, hipMemAlloc, hipMemAllocHost,
 * hipMemAllocPitch, hipMemcpy2D, hipMemcpy2DAsync, hipMemcpy2DUnaligned, hipMemcpyAtoA,
 * hipMemcpyAtoD, hipMemcpyAtoH, hipMemcpyAtoHAsync, hipMemcpyDtoA, hipMemcpyDtoD,
 * hipMemcpyDtoDAsync, hipMemcpyDtoH, hipMemcpyDtoHAsync, hipMemcpyHtoA, hipMemcpyHtoAAsync,
 * hipMemcpyHtoDAsync, hipMemFree, hipMemFreeHost, hipMemGetAddressRange, hipMemGetInfo,
 * hipMemHostAlloc, hipMemHostGetDevicePointer
 */
hipError_t hipMemcpy(void* dst, const void* src, size_t sizeBytes, hipMemcpyKind kind);

/**
 * @brief Memory copy on the stream. It allows single or multiple devices to do memory copy on
 * single or multiple streams. The operation is akin to hipMemcpyAsync + hipStreamSynchronize. Since
 * it is a sync API, it is not allowed during graph capture.
 *
 * @param [out] dst Data being copy to
 * @param [in] src Data being copy from
 * @param [in] sizeBytes Data size in bytes
 * @param [in] kind Kind of transfer
 * @param [in] stream Valid stream
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorUnknown
 * @retval #hipErrorContextIsDestroyed
 *
 * @see hipMemcpy, hipStreamCreate, hipStreamSynchronize, hipStreamDestroy, hipSetDevice,
 * hipLaunchKernelGGL
 */
hipError_t hipMemcpyWithStream(void* dst, const void* src, size_t sizeBytes, hipMemcpyKind kind,
                               hipStream_t stream);

/**
 * @brief Copy data from Host to Device
 *
 * @param [out] dst Data being copy to
 * @param [in] src Data being copy from
 * @param [in] sizeBytes Data size in bytes
 *
 * @retval #hipSuccess
 * @retval #hipErrorDeinitialized
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorInvalidContext
 * @retval #hipErrorInvalidValue
 *
 * @see hipArrayCreate, hipArrayDestroy, hipArrayGetDescriptor, hipMemAlloc, hipMemAllocHost,
 * hipMemAllocPitch, hipMemcpy2D, hipMemcpy2DAsync, hipMemcpy2DUnaligned, hipMemcpyAtoA,
 * hipMemcpyAtoD, hipMemcpyAtoH, hipMemcpyAtoHAsync, hipMemcpyDtoA, hipMemcpyDtoD,
 * hipMemcpyDtoDAsync, hipMemcpyDtoH, hipMemcpyDtoHAsync, hipMemcpyHtoA, hipMemcpyHtoAAsync,
 * hipMemcpyHtoDAsync, hipMemFree, hipMemFreeHost, hipMemGetAddressRange, hipMemGetInfo,
 * hipMemHostAlloc, hipMemHostGetDevicePointer
 */
hipError_t hipMemcpyHtoD(hipDeviceptr_t dst, const void* src, size_t sizeBytes);

/**
 * @brief Copy data from Device to Host
 *
 * @param [out] dst Data being copy to
 * @param [in] src Data being copy from
 * @param [in] sizeBytes Data size in bytes
 *
 * @retval #hipSuccess
 * @retval #hipErrorDeinitialized
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorInvalidContext
 * @retval #hipErrorInvalidValue
 *
 * @see hipArrayCreate, hipArrayDestroy, hipArrayGetDescriptor, hipMemAlloc, hipMemAllocHost,
 * hipMemAllocPitch, hipMemcpy2D, hipMemcpy2DAsync, hipMemcpy2DUnaligned, hipMemcpyAtoA,
 * hipMemcpyAtoD, hipMemcpyAtoH, hipMemcpyAtoHAsync, hipMemcpyDtoA, hipMemcpyDtoD,
 * hipMemcpyDtoDAsync, hipMemcpyDtoH, hipMemcpyDtoHAsync, hipMemcpyHtoA, hipMemcpyHtoAAsync,
 * hipMemcpyHtoDAsync, hipMemFree, hipMemFreeHost, hipMemGetAddressRange, hipMemGetInfo,
 * hipMemHostAlloc, hipMemHostGetDevicePointer
 */
hipError_t hipMemcpyDtoH(void* dst, hipDeviceptr_t src, size_t sizeBytes);

/**
 * @brief Copy data from Device to Device
 *
 * @param [out] dst Data being copy to
 * @param [in] src Data being copy from
 * @param [in] sizeBytes Data size in bytes
 *
 * @retval #hipSuccess
 * @retval #hipErrorDeinitialized
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorInvalidContext
 * @retval #hipErrorInvalidValue
 *
 * @see hipArrayCreate, hipArrayDestroy, hipArrayGetDescriptor, hipMemAlloc, hipMemAllocHost,
 * hipMemAllocPitch, hipMemcpy2D, hipMemcpy2DAsync, hipMemcpy2DUnaligned, hipMemcpyAtoA,
 * hipMemcpyAtoD, hipMemcpyAtoH, hipMemcpyAtoHAsync, hipMemcpyDtoA, hipMemcpyDtoD,
 * hipMemcpyDtoDAsync, hipMemcpyDtoH, hipMemcpyDtoHAsync, hipMemcpyHtoA, hipMemcpyHtoAAsync,
 * hipMemcpyHtoDAsync, hipMemFree, hipMemFreeHost, hipMemGetAddressRange, hipMemGetInfo,
 * hipMemHostAlloc, hipMemHostGetDevicePointer
 */
hipError_t hipMemcpyDtoD(hipDeviceptr_t dst, hipDeviceptr_t src, size_t sizeBytes);

/**
 * @brief Copies from one 1D array to device memory.
 *
 * @param [out] dstDevice Destination device pointer
 * @param [in] srcArray Source array
 * @param [in] srcOffset Offset in bytes of source array
 * @param [in] ByteCount Size of memory copy in bytes
 *
 * @retval #hipSuccess
 * @retval #hipErrorDeinitialized
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorInvalidContext
 * @retval #hipErrorInvalidValue
 *
 * @see hipArrayCreate, hipArrayDestroy, hipArrayGetDescriptor, hipMemAlloc, hipMemAllocHost,
 * hipMemAllocPitch, hipMemcpy2D, hipMemcpy2DAsync, hipMemcpy2DUnaligned, hipMemcpyAtoA,
 * hipMemcpyAtoD, hipMemcpyAtoH, hipMemcpyAtoHAsync, hipMemcpyDtoA, hipMemcpyDtoD,
 * hipMemcpyDtoDAsync, hipMemcpyDtoH, hipMemcpyDtoHAsync, hipMemcpyHtoA, hipMemcpyHtoAAsync,
 * hipMemcpyHtoDAsync, hipMemFree, hipMemFreeHost, hipMemGetAddressRange, hipMemGetInfo,
 * hipMemHostAlloc, hipMemHostGetDevicePointer
 */
hipError_t hipMemcpyAtoD(hipDeviceptr_t dstDevice, hipArray_t srcArray, size_t srcOffset,
                         size_t ByteCount);

/**
 * @brief Copies from device memory to a 1D array.
 *
 * @param [out] dstArray Destination array
 * @param [in] dstOffset Offset in bytes of destination array
 * @param [in] srcDevice Source device pointer
 * @param [in] ByteCount Size of memory copy in bytes
 *
 * @retval #hipSuccess
 * @retval #hipErrorDeinitialized
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorInvalidContext
 * @retval #hipErrorInvalidValue
 *
 * @see hipArrayCreate, hipArrayDestroy, hipArrayGetDescriptor, hipMemAlloc, hipMemAllocHost,
 * hipMemAllocPitch, hipMemcpy2D, hipMemcpy2DAsync, hipMemcpy2DUnaligned, hipMemcpyAtoA,
 * hipMemcpyAtoD, hipMemcpyAtoH, hipMemcpyAtoHAsync, hipMemcpyDtoA, hipMemcpyDtoD,
 * hipMemcpyDtoDAsync, hipMemcpyDtoH, hipMemcpyDtoHAsync, hipMemcpyHtoA, hipMemcpyHtoAAsync,
 * hipMemcpyHtoDAsync, hipMemFree, hipMemFreeHost, hipMemGetAddressRange, hipMemGetInfo,
 * hipMemHostAlloc, hipMemHostGetDevicePointer
 */
hipError_t hipMemcpyDtoA(hipArray_t dstArray, size_t dstOffset, hipDeviceptr_t srcDevice,
                         size_t ByteCount);

/**
 * @brief Copies from one 1D array to another.
 *
 * @param [out] dstArray Destination array
 * @param [in] dstOffset Offset in bytes of destination array
 * @param [in] srcArray Source array
 * @param [in] srcOffset Offset in bytes of source array
 * @param [in] ByteCount Size of memory copy in bytes
 *
 * @retval #hipSuccess
 * @retval #hipErrorDeinitialized
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorInvalidContext
 * @retval #hipErrorInvalidValue
 *
 * @see hipArrayCreate, hipArrayDestroy, hipArrayGetDescriptor, hipMemAlloc, hipMemAllocHost,
 * hipMemAllocPitch, hipMemcpy2D, hipMemcpy2DAsync, hipMemcpy2DUnaligned, hipMemcpyAtoA,
 * hipMemcpyAtoD, hipMemcpyAtoH, hipMemcpyAtoHAsync, hipMemcpyDtoA, hipMemcpyDtoD,
 * hipMemcpyDtoDAsync, hipMemcpyDtoH, hipMemcpyDtoHAsync, hipMemcpyHtoA, hipMemcpyHtoAAsync,
 * hipMemcpyHtoDAsync, hipMemFree, hipMemFreeHost, hipMemGetAddressRange, hipMemGetInfo,
 * hipMemHostAlloc, hipMemHostGetDevicePointer
 */
hipError_t hipMemcpyAtoA(hipArray_t dstArray, size_t dstOffset, hipArray_t srcArray,
                         size_t srcOffset, size_t ByteCount);

/**
 * @brief Copy data from Host to Device asynchronously
 *
 * @param [out] dst Data being copy to
 * @param [in] src Data being copy from
 * @param [in] sizeBytes Data size in bytes
 * @param [in] stream Stream identifier
 *
 * @retval #hipSuccess
 * @retval #hipErrorDeinitialized
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorInvalidContext
 * @retval #hipErrorInvalidValue
 *
 * @see hipArrayCreate, hipArrayDestroy, hipArrayGetDescriptor, hipMemAlloc, hipMemAllocHost,
 * hipMemAllocPitch, hipMemcpy2D, hipMemcpy2DAsync, hipMemcpy2DUnaligned, hipMemcpyAtoA,
 * hipMemcpyAtoD, hipMemcpyAtoH, hipMemcpyAtoHAsync, hipMemcpyDtoA, hipMemcpyDtoD,
 * hipMemcpyDtoDAsync, hipMemcpyDtoH, hipMemcpyDtoHAsync, hipMemcpyHtoA, hipMemcpyHtoAAsync,
 * hipMemcpyHtoDAsync, hipMemFree, hipMemFreeHost, hipMemGetAddressRange, hipMemGetInfo,
 * hipMemHostAlloc, hipMemHostGetDevicePointer
 */
hipError_t hipMemcpyHtoDAsync(hipDeviceptr_t dst, const void* src, size_t sizeBytes,
                              hipStream_t stream);

/**
 * @brief Copy data from Device to Host asynchronously
 *
 * @param [out] dst Data being copy to
 * @param [in] src Data being copy from
 * @param [in] sizeBytes Data size in bytes
 * @param [in] stream Stream identifier
 *
 * @retval #hipSuccess
 * @retval #hipErrorDeinitialized
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorInvalidContext
 * @retval #hipErrorInvalidValue
 *
 * @see hipArrayCreate, hipArrayDestroy, hipArrayGetDescriptor, hipMemAlloc, hipMemAllocHost,
 * hipMemAllocPitch, hipMemcpy2D, hipMemcpy2DAsync, hipMemcpy2DUnaligned, hipMemcpyAtoA,
 * hipMemcpyAtoD, hipMemcpyAtoH, hipMemcpyAtoHAsync, hipMemcpyDtoA, hipMemcpyDtoD,
 * hipMemcpyDtoDAsync, hipMemcpyDtoH, hipMemcpyDtoHAsync, hipMemcpyHtoA, hipMemcpyHtoAAsync,
 * hipMemcpyHtoDAsync, hipMemFree, hipMemFreeHost, hipMemGetAddressRange, hipMemGetInfo,
 * hipMemHostAlloc, hipMemHostGetDevicePointer
 */
hipError_t hipMemcpyDtoHAsync(void* dst, hipDeviceptr_t src, size_t sizeBytes, hipStream_t stream);

/**
 * @brief Copy data from Device to Device asynchronously
 *
 * @param [out] dst Data being copy to
 * @param [in] src Data being copy from
 * @param [in] sizeBytes Data size in bytes
 * @param [in] stream Stream identifier
 *
 * @retval #hipSuccess
 * @retval #hipErrorDeinitialized
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorInvalidContext
 * @retval #hipErrorInvalidValue
 *
 * @see hipArrayCreate, hipArrayDestroy, hipArrayGetDescriptor, hipMemAlloc, hipMemAllocHost,
 * hipMemAllocPitch, hipMemcpy2D, hipMemcpy2DAsync, hipMemcpy2DUnaligned, hipMemcpyAtoA,
 * hipMemcpyAtoD, hipMemcpyAtoH, hipMemcpyAtoHAsync, hipMemcpyDtoA, hipMemcpyDtoD,
 * hipMemcpyDtoDAsync, hipMemcpyDtoH, hipMemcpyDtoHAsync, hipMemcpyHtoA, hipMemcpyHtoAAsync,
 * hipMemcpyHtoDAsync, hipMemFree, hipMemFreeHost, hipMemGetAddressRange, hipMemGetInfo,
 * hipMemHostAlloc, hipMemHostGetDevicePointer
 */
hipError_t hipMemcpyDtoDAsync(hipDeviceptr_t dst, hipDeviceptr_t src, size_t sizeBytes,
                              hipStream_t stream);

/**
 * @brief Copies from one 1D array to host memory.
 *
 * @param [out] dstHost Destination pointer
 * @param [in] srcArray Source array
 * @param [in] srcOffset Offset in bytes of source array
 * @param [in] ByteCount Size of memory copy in bytes
 * @param [in] stream Stream identifier
 *
 * @retval #hipSuccess
 * @retval #hipErrorDeinitialized
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorInvalidContext
 * @retval #hipErrorInvalidValue
 *
 * @see hipArrayCreate, hipArrayDestroy, hipArrayGetDescriptor, hipMemAlloc, hipMemAllocHost,
 * hipMemAllocPitch, hipMemcpy2D, hipMemcpy2DAsync, hipMemcpy2DUnaligned, hipMemcpyAtoA,
 * hipMemcpyAtoD, hipMemcpyAtoH, hipMemcpyAtoHAsync, hipMemcpyDtoA, hipMemcpyDtoD,
 * hipMemcpyDtoDAsync, hipMemcpyDtoH, hipMemcpyDtoHAsync, hipMemcpyHtoA, hipMemcpyHtoAAsync,
 * hipMemcpyHtoDAsync, hipMemFree, hipMemFreeHost, hipMemGetAddressRange, hipMemGetInfo,
 * hipMemHostAlloc, hipMemHostGetDevicePointer
 */
hipError_t hipMemcpyAtoHAsync(void* dstHost, hipArray_t srcArray, size_t srcOffset,
                              size_t ByteCount, hipStream_t stream);

/**
 * @brief Copies from host memory to a 1D array.
 *
 * @param [out] dstArray Destination array
 * @param [in] dstOffset Offset in bytes of destination array
 * @param [in] srcHost Source host pointer
 * @param [in] ByteCount Size of memory copy in bytes
 * @param [in] stream Stream identifier
 *
 * @retval #hipSuccess
 * @retval #hipErrorDeinitialized
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorInvalidContext
 * @retval #hipErrorInvalidValue
 *
 * @see hipArrayCreate, hipArrayDestroy, hipArrayGetDescriptor, hipMemAlloc, hipMemAllocHost,
 * hipMemAllocPitch, hipMemcpy2D, hipMemcpy2DAsync, hipMemcpy2DUnaligned, hipMemcpyAtoA,
 * hipMemcpyAtoD, hipMemcpyAtoH, hipMemcpyAtoHAsync, hipMemcpyDtoA, hipMemcpyDtoD,
 * hipMemcpyDtoDAsync, hipMemcpyDtoH, hipMemcpyDtoHAsync, hipMemcpyHtoA, hipMemcpyHtoAAsync,
 * hipMemcpyHtoDAsync, hipMemFree, hipMemFreeHost, hipMemGetAddressRange, hipMemGetInfo,
 * hipMemHostAlloc, hipMemHostGetDevicePointer
 */
hipError_t hipMemcpyHtoAAsync(hipArray_t dstArray, size_t dstOffset, const void* srcHost,
                              size_t ByteCount, hipStream_t stream);

/**
 * @brief Returns a global pointer from a module.
 *
 * @param [out] dptr Returns global device pointer
 * @param [out] bytes Returns global size in bytes
 * @param [in] hmod Module to retrieve global from
 * @param [in] name Name of global to retrieve
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotFound
 * @retval #hipErrorInvalidContext
 *
 *  Returns in *dptr and *bytes the pointer and size of the global of name name located in module
 * hmod. If no variable of that name exists, it returns hipErrorNotFound. A registered
 * `__device__` global that the compiler dropped from the loaded code object is also reported as
 * hipErrorNotFound (the runtime no longer aborts). Both parameters dptr and bytes are optional.
 * If one of them is NULL, it is ignored and hipSuccess is returned.
 *
 * @ingroup Module
 */
hipError_t hipModuleGetGlobal(hipDeviceptr_t* dptr, size_t* bytes, hipModule_t hmod,
                              const char* name);

/**
 * @brief Gets device pointer associated with symbol on the device.
 *
 * @param [out] devPtr pointer to the device associated the symbole
 * @param [in] symbol pointer to the symbole of the device
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidSymbol
 */
hipError_t hipGetSymbolAddress(void** devPtr, const void* symbol);

/**
 * @brief Gets the size of the given symbol on the device.
 *
 * @param [out] size pointer to the size
 * @param [in] symbol pointer to the device symbole
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGetSymbolSize(size_t* size, const void* symbol);

/**
 * @brief Gets the pointer of requested HIP driver function.
 *
 * @param [in] symbol The Symbol name of the driver function to request.
 * @param [out] pfn Output pointer to the requested driver function.
 * @param [in] hipVersion The HIP version for the requested driver function symbol. HIP version is
 * defined as 100*version_major + version_minor. For example, in HIP 6.1, the hipversion is 601, for
 * the symbol function "hipGetDeviceProperties", the specified hipVersion 601 is greater or equal to
 * the version 600, the symbol function will be handle properly as backend compatible function.
 * @param [in] flags Currently only default flag is suppported.
 * @param [out] symbolStatus Optional enumeration for returned status of searching for symbol driver
 * function based on the input hipVersion.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * Returns hipSuccess if the returned pfn is addressed to the pointer of found driver function.
 */
hipError_t hipGetProcAddress(const char* symbol, void** pfn, int hipVersion, uint64_t flags,
                             hipDriverProcAddressQueryResult* symbolStatus);

/**
 * @brief Copies data to the given symbol on the device. Symbol HIP APIs allow a kernel to define a
 * device-side data symbol which can be accessed on the host side. The symbol can be in __constant
 * or device space. Note that the symbol name needs to be encased in the HIP_SYMBOL macro. This also
 * applies to hipMemcpyFromSymbol, hipGetSymbolAddress, and hipGetSymbolSize. For detailed usage,
 * see the <a
 * href="https://rocm.docs.amd.com/projects/HIP/en/latest/how-to/hip_porting_guide.html#memcpytosymbol">memcpyToSymbol
 * example</a> in the HIP Porting Guide.
 *
 * @param [out] symbol pointer to the device symbole
 * @param [in] src pointer to the source address
 * @param [in] sizeBytes size in bytes to copy
 * @param [in] offset offset in bytes from start of symbole
 * @param [in] kind type of memory transfer
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipMemcpyToSymbol(const void* symbol, const void* src, size_t sizeBytes,
                             size_t offset __dparm(0),
                             hipMemcpyKind kind __dparm(hipMemcpyHostToDevice));

/**
 * @brief Copies data to the given symbol on the device asynchronously.
 *
 * @param [out] symbol pointer to the device symbole
 * @param [in] src pointer to the source address
 * @param [in] sizeBytes size in bytes to copy
 * @param [in] offset offset in bytes from start of symbole
 * @param [in] kind type of memory transfer
 * @param [in] stream stream identifier
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipMemcpyToSymbolAsync(const void* symbol, const void* src, size_t sizeBytes,
                                  size_t offset, hipMemcpyKind kind, hipStream_t stream __dparm(0));

/**
 * @brief Copies data from the given symbol on the device.
 *
 * @param [out] dst Returns pointer to destinition memory address
 * @param [in] symbol Pointer to the symbole address on the device
 * @param [in] sizeBytes Size in bytes to copy
 * @param [in] offset Offset in bytes from the start of symbole
 * @param [in] kind Type of memory transfer
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipMemcpyFromSymbol(void* dst, const void* symbol, size_t sizeBytes,
                               size_t offset __dparm(0),
                               hipMemcpyKind kind __dparm(hipMemcpyDeviceToHost));

/**
 * @brief Copies data from the given symbol on the device asynchronously.
 *
 * @param [out] dst Returns pointer to destinition memory address
 * @param [in] symbol pointer to the symbole address on the device
 * @param [in] sizeBytes size in bytes to copy
 * @param [in] offset offset in bytes from the start of symbole
 * @param [in] kind type of memory transfer
 * @param [in] stream stream identifier
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipMemcpyFromSymbolAsync(void* dst, const void* symbol, size_t sizeBytes, size_t offset,
                                    hipMemcpyKind kind, hipStream_t stream __dparm(0));

/**
 * @brief Copies data from src to dst asynchronously.
 *
 * @param [out] dst Data being copy to
 * @param [in] src Data being copy from
 * @param [in] sizeBytes Data size in bytes
 * @param [in] kind Type of memory transfer
 * @param [in] stream Stream identifier
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorUnknown
 *
 *  The copy is always performed by the device associated with the specified stream.
 *
 *  For multi-gpu or peer-to-peer configurations, it is recommended to use a stream which is
 * attached to the device where the src data is physically located.
 *  For optimal peer-to-peer copies, the copy device must be able to access the src and dst
 * pointers (by calling hipDeviceEnablePeerAccess) with copy agent as the current device and
 * src/dest as the peerDevice argument. If enabling device peer access is not done, the memory copy
 * will still work, but will perform the copy using a staging buffer on the host.
 *
 * @note For transfers between device memory and pageable (not pinned) host memory, the function
 * might be synchronous with respect to the host. If pageable memory must first be staged to pinned
 * memory, the runtime may synchronize with the stream and stage the copy into pinned memory. For
 * asynchronous transfers, use hipHostMalloc to allocate the host memory.
 *
 * @see hipMemcpy, hipMemcpy2D, hipMemcpyToArray, hipMemcpy2DToArray, hipMemcpyFromArray,
 * hipMemcpy2DFromArray, hipMemcpyArrayToArray, hipMemcpy2DArrayToArray, hipMemcpyToSymbol,
 * hipMemcpyFromSymbol, hipMemcpy2DAsync, hipMemcpyToArrayAsync, hipMemcpy2DToArrayAsync,
 * hipMemcpyFromArrayAsync, hipMemcpy2DFromArrayAsync, hipMemcpyToSymbolAsync,
 * hipMemcpyFromSymbolAsync
 */
hipError_t hipMemcpyAsync(void* dst, const void* src, size_t sizeBytes, hipMemcpyKind kind,
                          hipStream_t stream __dparm(0));

/**
 * @brief Fills the first sizeBytes bytes of the memory area pointed to by dest with the constant
 * byte value value.
 *
 * @param [out] dst Data being filled
 * @param [in] value Value to be set
 * @param [in] sizeBytes Data size in bytes
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotInitialized
 */
hipError_t hipMemset(void* dst, int value, size_t sizeBytes);

/**
 * @brief Fills the first sizeBytes bytes of the memory area pointed to by dest with the constant
 * byte value value.
 *
 * @param [out] dest Data ptr to be filled
 * @param [in] value Value to be set
 * @param [in] count Number of values to be set
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotInitialized
 */
hipError_t hipMemsetD8(hipDeviceptr_t dest, unsigned char value, size_t count);

/**
 * @brief Fills the first sizeBytes bytes of the memory area pointed to by dest with the constant
 * byte value value.
 *
 * @param [out] dest Data ptr to be filled
 * @param [in] value Constant value to be set
 * @param [in] count Number of values to be set
 * @param [in] stream Stream identifier
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotInitialized
 *
 * hipMemsetD8Async() is asynchronous with respect to the host, so the call may return before the
 * memset is complete. The operation can optionally be associated to a stream by passing a non-zero
 * stream argument. If stream is non-zero, the operation may overlap with operations in other
 * streams.
 */
hipError_t hipMemsetD8Async(hipDeviceptr_t dest, unsigned char value, size_t count,
                            hipStream_t stream __dparm(0));

/**
 * @brief Fills the first sizeBytes bytes of the memory area pointed to by dest with the constant
 * short value value.
 *
 * @param [out] dest Data ptr to be filled
 * @param [in] value Constant value to be set
 * @param [in] count Number of values to be set
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotInitialized
 */
hipError_t hipMemsetD16(hipDeviceptr_t dest, unsigned short value, size_t count);

/**
 * @brief Fills the first sizeBytes bytes of the memory area pointed to by dest with the constant
 * short value value.
 *
 * @param [out] dest Data ptr to be filled
 * @param [in] value Constant value to be set
 * @param [in] count Number of values to be set
 * @param [in] stream Stream identifier
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotInitialized
 *
 * hipMemsetD16Async() is asynchronous with respect to the host, so the call may return before the
 * memset is complete. The operation can optionally be associated to a stream by passing a non-zero
 * stream argument. If stream is non-zero, the operation may overlap with operations in other
 * streams.
 */
hipError_t hipMemsetD16Async(hipDeviceptr_t dest, unsigned short value, size_t count,
                             hipStream_t stream __dparm(0));

/**
 * @brief Fills the memory area pointed to by dest with the constant integer value for specified
 * number of times.
 *
 * @param [out] dest Data being filled
 * @param [in] value Constant value to be set
 * @param [in] count Number of values to be set
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotInitialized
 */
hipError_t hipMemsetD32(hipDeviceptr_t dest, int value, size_t count);

/**
 * @brief Fills the first sizeBytes bytes of the memory area pointed to by dev with the constant
 * byte value value.
 *
 * @param [out] dst Pointer to device memory
 * @param [in] value Value to set for each byte of specified memory
 * @param [in] sizeBytes Size in bytes to set
 * @param [in] stream Stream identifier
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * hipMemsetAsync() is asynchronous with respect to the host, so the call may return before the
 * memset is complete. The operation can optionally be associated to a stream by passing a non-zero
 * stream argument. If stream is non-zero, the operation may overlap with operations in other
 * streams.
 */
hipError_t hipMemsetAsync(void* dst, int value, size_t sizeBytes, hipStream_t stream __dparm(0));

/**
 * @brief Fills the memory area pointed to by dev with the constant integer value for specified
 * number of times.
 *
 * @param [out] dst Pointer to device memory
 * @param [in] value Value to set for each byte of specified memory
 * @param [in] count Number of values to be set
 * @param [in] stream Stream identifier
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 *  hipMemsetD32Async() is asynchronous with respect to the host, so the call may return before the
 * memset is complete. The operation can optionally be associated to a stream by passing a non-zero
 * stream argument. If stream is non-zero, the operation may overlap with operations in other
 * streams.
 */
hipError_t hipMemsetD32Async(hipDeviceptr_t dst, int value, size_t count,
                             hipStream_t stream __dparm(0));

/**
 * @brief Fills the memory area pointed to by dst with the constant value.
 *
 * @param [out] dst Pointer to 2D device memory
 * @param [in] pitch Pitch size in bytes of 2D device memory, unused if height equals 1
 * @param [in] value Constant value to set for each byte of specified memory
 * @param [in] width Width size in bytes in 2D memory
 * @param [in] height Height size in bytes in 2D memory
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipMemset2D(void* dst, size_t pitch, int value, size_t width, size_t height);

/**
 * @brief Fills asynchronously the memory area pointed to by dst with the constant value.
 *
 * @param [in] dst Pointer to 2D device memory
 * @param [in] pitch Pitch size in bytes of 2D device memory, unused if height equals 1
 * @param [in] value Value to set for each byte of specified memory
 * @param [in] width Width size in bytes in 2D memory
 * @param [in] height Height size in bytes in 2D memory
 * @param [in] stream Stream identifier
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipMemset2DAsync(void* dst, size_t pitch, int value, size_t width, size_t height,
                            hipStream_t stream __dparm(0));

/**
 * @brief Fills synchronously the memory area pointed to by pitchedDevPtr with the constant value.
 *
 * @param [in] pitchedDevPtr Pointer to pitched device memory
 * @param [in] value Value to set for each byte of specified memory
 * @param [in] extent Size parameters for width field in bytes in device memory
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipMemset3D(hipPitchedPtr pitchedDevPtr, int value, hipExtent extent);

/**
 * @brief Fills asynchronously the memory area pointed to by pitchedDevPtr with the constant value.
 *
 * @param [in] pitchedDevPtr Pointer to pitched device memory
 * @param [in] value Value to set for each byte of specified memory
 * @param [in] extent Size parameters for width field in bytes in device memory
 * @param [in] stream Stream identifier
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipMemset3DAsync(hipPitchedPtr pitchedDevPtr, int value, hipExtent extent,
                            hipStream_t stream __dparm(0));

/**
 * @brief Fills 2D memory range of 'width' 8-bit values synchronously to the specified char value.
 * Height specifies numbers of rows to set and dstPitch speicifies the number of bytes between each
 * row.
 *
 * @param [in] dst Pointer to device memory
 * @param [in] dstPitch Pitch of dst device pointer
 * @param [in] value value to set
 * @param [in] width Width of row
 * @param [in] height Number of rows
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipMemsetD2D8(hipDeviceptr_t dst, size_t dstPitch, unsigned char value, size_t width,
                         size_t height);

/**
 * @brief Fills 2D memory range of 'width' 8-bit values asynchronously to the specified char value.
 * Height specifies numbers of rows to set and dstPitch speicifies the number of bytes between each
 * row.
 *
 * @param [in] dst Pointer to device memory
 * @param [in] dstPitch Pitch of dst device pointer
 * @param [in] value value to set
 * @param [in] width Width of row
 * @param [in] height Number of rows
 * @param [in] stream Stream Identifier
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipMemsetD2D8Async(hipDeviceptr_t dst, size_t dstPitch, unsigned char value,
                              size_t width, size_t height, hipStream_t stream __dparm(0));

/**
 * @brief Fills 2D memory range of 'width' 16-bit values synchronously to the specified short value.
 * Height specifies numbers of rows to set and dstPitch speicifies the number of bytes between each
 * row.
 *
 * @param [in] dst Pointer to device memory, aligned to 2 bytes except for one row on AMD
 * @param [in] dstPitch Pitch in bytes, at least 2 * width for a nonempty fill. Must be a multiple
 * of 2 except for one row on AMD.
 * @param [in] value value to set
 * @param [in] width Number of 16-bit elements to set in each row
 * @param [in] height Number of rows
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipMemsetD2D16(hipDeviceptr_t dst, size_t dstPitch, unsigned short value, size_t width,
                          size_t height);

/**
 * @brief Fills 2D memory range of 'width' 16-bit values asynchronously to the specified short
 * value. Height specifies numbers of rows to set and dstPitch speicifies the number of bytes
 * between each row.
 *
 * @param [in] dst Pointer to device memory, aligned to 2 bytes except for one row on AMD
 * @param [in] dstPitch Pitch in bytes, at least 2 * width for a nonempty fill. Must be a multiple
 * of 2 except for one row on AMD.
 * @param [in] value value to set
 * @param [in] width Number of 16-bit elements to set in each row
 * @param [in] height Number of rows
 * @param [in] stream Stream Identifier
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipMemsetD2D16Async(hipDeviceptr_t dst, size_t dstPitch, unsigned short value,
                               size_t width, size_t height, hipStream_t stream __dparm(0));

/**
 * @brief Fills 2D memory range of 'width' 32-bit values synchronously to the specified int value.
 * Height specifies numbers of rows to set and dstPitch speicifies the number of bytes between each
 * row.
 *
 * @param [in] dst Pointer to device memory, aligned to 4 bytes except for one row on AMD
 * @param [in] dstPitch Pitch in bytes, at least 4 * width for a nonempty fill. Must be a multiple
 * of 4 except for one row on AMD.
 * @param [in] value value to set
 * @param [in] width Number of 32-bit elements to set in each row
 * @param [in] height Number of rows
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipMemsetD2D32(hipDeviceptr_t dst, size_t dstPitch, unsigned int value, size_t width,
                          size_t height);

/**
 * @brief Fills 2D memory range of 'width' 32-bit values asynchronously to the specified int value.
 * Height specifies numbers of rows to set and dstPitch speicifies the number of bytes between each
 * row.
 *
 * @param [in] dst Pointer to device memory, aligned to 4 bytes except for one row on AMD
 * @param [in] dstPitch Pitch in bytes, at least 4 * width for a nonempty fill. Must be a multiple
 * of 4 except for one row on AMD.
 * @param [in] value value to set
 * @param [in] width Number of 32-bit elements to set in each row
 * @param [in] height Number of rows
 * @param [in] stream Stream Identifier
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipMemsetD2D32Async(hipDeviceptr_t dst, size_t dstPitch, unsigned int value,
                               size_t width, size_t height, hipStream_t stream __dparm(0));

/**
 * @brief Query memory info.
 *
 * @param [out] free Returns free memory on the current device in bytes
 * @param [out] total Returns total allocatable memory on the current device in bytes
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDevice
 * @retval #hipErrorInvalidValue
 *
 * On ROCM, this function gets the actual free memory left on the current device, so supports
 * the cases while running multi-workload (such as multiple processes, multiple threads, and
 * multiple GPUs).
 *
 * @warning On Windows, the free memory only accounts for memory allocated by this process and may
 * be optimistic.
 */
hipError_t hipMemGetInfo(size_t* free, size_t* total);

/**
 * @brief Get allocated memory size via memory pointer.
 *
 * @param [in] ptr Pointer to allocated memory
 * @param [out] size Returns the allocated memory size in bytes
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * This function gets the allocated shared virtual memory size from memory pointer.
 */
hipError_t hipMemPtrGetInfo(void* ptr, size_t* size);

/**
 * @brief Allocate an array on the device.
 *
 * @param [out] array Pointer to allocated array in device memory
 * @param [in] desc Requested channel format
 * @param [in] width Requested array allocation width
 * @param [in] height Requested array allocation height
 * @param [in] flags Requested properties of allocated array
 *
 * @retval #hipSuccess
 * @retval #hipErrorOutOfMemory
 *
 * @see hipMalloc, hipMallocPitch, hipFree, hipFreeArray, hipHostMalloc, hipHostFree
 */
hipError_t hipMallocArray(hipArray_t* array, const hipChannelFormatDesc* desc, size_t width,
                          size_t height __dparm(0), unsigned int flags __dparm(hipArrayDefault));

/**
 * @brief Create an array memory pointer on the device.
 *
 * @param [out] pHandle Pointer to the array memory
 * @param [in] pAllocateArray Requested array desciptor
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 *
 * @see hipMallocArray, hipArrayDestroy, hipFreeArray
 */
hipError_t hipArrayCreate(hipArray_t* pHandle, const HIP_ARRAY_DESCRIPTOR* pAllocateArray);

/**
 * @brief Destroy an array memory pointer on the device.
 *
 * @param [in] array Pointer to the array memory
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * @see hipArrayCreate, hipArrayDestroy, hipFreeArray
 */
hipError_t hipArrayDestroy(hipArray_t array);

/**
 * @brief Create a 3D array memory pointer on the device.
 *
 * @param [out] array Pointer to the 3D array memory
 * @param [in] pAllocateArray Requested array desciptor
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 *
 * @see hipMallocArray, hipArrayDestroy, hipFreeArray
 */
hipError_t hipArray3DCreate(hipArray_t* array, const HIP_ARRAY3D_DESCRIPTOR* pAllocateArray);

/**
 * @brief Create a 3D memory pointer on the device.
 *
 * @param [out] pitchedDevPtr Pointer to the 3D memory
 * @param [in] extent Requested extent
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 *
 * @see hipMallocPitch, hipMemGetInfo, hipFree
 */
hipError_t hipMalloc3D(hipPitchedPtr* pitchedDevPtr, hipExtent extent);

/**
 * @brief Frees an array on the device.
 *
 * @param [in] array Pointer to array to free
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotInitialized
 *
 * @see hipMalloc, hipMallocPitch, hipFree, hipMallocArray, hipHostMalloc, hipHostFree
 */
hipError_t hipFreeArray(hipArray_t array);

/**
 * @brief Allocate an array on the device.
 *
 * @param [out] array Pointer to allocated array in device memory
 * @param [in] desc Requested channel format
 * @param [in] extent Requested array allocation width, height and depth
 * @param [in] flags Requested properties of allocated array
 *
 * @retval #hipSuccess
 * @retval #hipErrorOutOfMemory
 *
 * @see hipMalloc, hipMallocPitch, hipFree, hipFreeArray, hipHostMalloc, hipHostFree
 */
hipError_t hipMalloc3DArray(hipArray_t* array, const struct hipChannelFormatDesc* desc,
                            struct hipExtent extent, unsigned int flags);

/**
 * @brief Gets info about the specified array
 *
 * @param [out] desc - Returned array type
 * @param [out] extent - Returned array shape. 2D arrays will have depth of zero
 * @param [out] flags - Returned array flags
 * @param [in] array - The HIP array to get info for
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidHandle
 *
 * @see hipArrayGetDescriptor, hipArray3DGetDescriptor
 */
hipError_t hipArrayGetInfo(hipChannelFormatDesc* desc, hipExtent* extent, unsigned int* flags,
                           hipArray_t array);

/**
 * @brief Gets a 1D or 2D array descriptor
 *
 * @param [out] pArrayDescriptor - Returned array descriptor
 * @param [in] array - Array to get descriptor of
 *
 * @retval #hipSuccess
 * @retval #hipErrorDeinitialized
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorInvalidContext
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidHandle
 *
 * @see hipArray3DCreate, hipArray3DGetDescriptor, hipArrayCreate, hipArrayDestroy, hipMemAlloc,
 * hipMemAllocHost, hipMemAllocPitch, hipMemcpy2D, hipMemcpy2DAsync, hipMemcpy2DUnaligned,
 * hipMemcpy3D, hipMemcpy3DAsync, hipMemcpyAtoA, hipMemcpyAtoD, hipMemcpyAtoH, hipMemcpyAtoHAsync,
 * hipMemcpyDtoA, hipMemcpyDtoD, hipMemcpyDtoDAsync, hipMemcpyDtoH, hipMemcpyDtoHAsync,
 * hipMemcpyHtoA, hipMemcpyHtoAAsync, hipMemcpyHtoD, hipMemcpyHtoDAsync, hipMemFree, hipMemFreeHost,
 * hipMemGetAddressRange, hipMemGetInfo, hipMemHostAlloc, hipMemHostGetDevicePointer, hipMemsetD8,
 * hipMemsetD16, hipMemsetD32, hipArrayGetInfo
 */
hipError_t hipArrayGetDescriptor(HIP_ARRAY_DESCRIPTOR* pArrayDescriptor, hipArray_t array);

/**
 * @brief Gets a 3D array descriptor
 *
 * @param [out] pArrayDescriptor - Returned 3D array descriptor
 * @param [in] array - 3D array to get descriptor of
 *
 * @retval #hipSuccess
 * @retval #hipErrorDeinitialized
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorInvalidContext
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidHandle
 * @retval #hipErrorContextIsDestroyed
 *
 * @see hipArray3DCreate, hipArrayCreate, hipArrayDestroy, hipArrayGetDescriptor, hipMemAlloc,
 * hipMemAllocHost, hipMemAllocPitch, hipMemcpy2D, hipMemcpy2DAsync, hipMemcpy2DUnaligned,
 * hipMemcpy3D, hipMemcpy3DAsync, hipMemcpyAtoA, hipMemcpyAtoD, hipMemcpyAtoH, hipMemcpyAtoHAsync,
 * hipMemcpyDtoA, hipMemcpyDtoD, hipMemcpyDtoDAsync, hipMemcpyDtoH, hipMemcpyDtoHAsync,
 * hipMemcpyHtoA, hipMemcpyHtoAAsync, hipMemcpyHtoD, hipMemcpyHtoDAsync, hipMemFree, hipMemFreeHost,
 * hipMemGetAddressRange, hipMemGetInfo, hipMemHostAlloc, hipMemHostGetDevicePointer, hipMemsetD8,
 * hipMemsetD16, hipMemsetD32, hipArrayGetInfo
 */
hipError_t hipArray3DGetDescriptor(HIP_ARRAY3D_DESCRIPTOR* pArrayDescriptor, hipArray_t array);

/**
 * @brief Gets a HIP array plane from a multiplanar HIP array.
 *
 * @param [out] pPlaneArray - pointer to the returned HIP array that represents a single format
 * plane of the input HIP array hArray
 * @param [in] hArray - multiplanar HIP array
 * @param [in] planeIdx - index of the array plane
 *
 * @returns #hipErrorInvalidValue if @p pPlaneArray is nullptr, #hipErrorInvalidHandle if @p hArray
 * is not a valid array. Otherwise #hipErrorNotSupported on AMD devices, or on NVIDIA devices
 * #hipSuccess and the requested plane for a multiplanar array.
 *
 * @note HIP does not implement multiplanar arrays. On AMD devices no array a caller can create has
 * planes, so well-formed calls always report #hipErrorNotSupported. On NVIDIA devices the call
 * forwards to cuArrayGetPlane, which succeeds for an array created as multiplanar through the CUDA
 * driver API.
 *
 * @see hipArrayCreate, hipArray3DCreate, hipArrayDestroy
 */
hipError_t hipArrayGetPlane(hipArray_t* pPlaneArray, hipArray_t hArray, unsigned int planeIdx);

/**
 * @brief Copies data between host and device.
 *
 * @param [out] dst Destination memory address
 * @param [in] dpitch Pitch size in bytes of destination memory
 * @param [in] src Source memory address
 * @param [in] spitch Pitch size in bytes of source memory
 * @param [in] width Width size in bytes of matrix transfer (columns)
 * @param [in] height Height of matrix transfer (rows)
 * @param [in] kind Type of transfer
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidPitchValue
 * @retval #hipErrorInvalidDevicePointer
 * @retval #hipErrorInvalidMemcpyDirection
 *
 * hipMemcpy2D supports memory matrix copy from the pointed area src to the pointed area dst.
 * The copy direction is defined by kind which must be one of #hipMemcpyHostToDevice,
 * #hipMemcpyHostToDevice, #hipMemcpyDeviceToHost #hipMemcpyDeviceToDevice or #hipMemcpyDefault.
 * Device to Device copies don't need to wait for host synchronization.
 * The copy is executed on the default null tream. The src and dst must not overlap.
 * dpitch and spitch are the widths in bytes in memory matrix, width cannot exceed dpitch or
 * spitch.
 *
 * For hipMemcpy2D, the copy is always performed by the current device (set by hipSetDevice).
 * For multi-gpu or peer-to-peer configurations, it is recommended to set the current device to the
 * device where the src data is physically located. For optimal peer-to-peer copies, the copy device
 * must be able to access the src and dst pointers (by calling hipDeviceEnablePeerAccess with copy
 * agent as the current device and src/dst as the peerDevice argument.  if this is not done, the
 * hipMemcpy2D will still work, but will perform the copy using a staging buffer on the host.
 *
 * @warning Calling hipMemcpy2D with dst and src pointers that do not match the hipMemcpyKind
 * results in undefined behavior.
 *
 * @see hipMemcpy, hipMemcpyToArray, hipMemcpy2DToArray, hipMemcpyFromArray, hipMemcpyToSymbol,
 * hipMemcpyAsync
 */
hipError_t hipMemcpy2D(void* dst, size_t dpitch, const void* src, size_t spitch, size_t width,
                       size_t height, hipMemcpyKind kind);

/**
 * @brief Copies memory for 2D arrays.
 *
 * @param [in] pCopy Parameters for the memory copy
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidPitchValue
 * @retval #hipErrorInvalidDevicePointer
 * @retval #hipErrorInvalidMemcpyDirection
 *
 * @see hipMemcpy, hipMemcpy2D, hipMemcpyToArray, hipMemcpy2DToArray, hipMemcpyFromArray,
 * hipMemcpyToSymbol, hipMemcpyAsync
 */
hipError_t hipMemcpyParam2D(const hip_Memcpy2D* pCopy);

/**
 * @brief Copies memory for 2D arrays.
 *
 * @param [in] pCopy Parameters for the memory copy
 * @param [in] stream Stream to use
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidPitchValue
 * @retval #hipErrorInvalidDevicePointer
 * @retval #hipErrorInvalidMemcpyDirection
 *
 * @see hipMemcpy, hipMemcpy2D, hipMemcpyToArray, hipMemcpy2DToArray, hipMemcpyFromArray,
 * hipMemcpyToSymbol, hipMemcpyAsync
 */
hipError_t hipMemcpyParam2DAsync(const hip_Memcpy2D* pCopy, hipStream_t stream __dparm(0));

/**
 * @brief Copies data between host and device asynchronously.
 *
 * @param [out] dst Pointer to destination memory address
 * @param [in] dpitch Pitch size in bytes of destination memory
 * @param [in] src Pointer to source memory address
 * @param [in] spitch Pitch size in bytes of source memory
 * @param [in] width Width of matrix transfer (columns in bytes)
 * @param [in] height Height of matrix transfer (rows)
 * @param [in] kind Type of transfer
 * @param [in] stream Stream to use
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidPitchValue
 * @retval #hipErrorInvalidDevicePointer
 * @retval #hipErrorInvalidMemcpyDirection
 *
 *  hipMemcpy2DAsync supports memory matrix copy from the pointed area src to the pointed area dst.
 * The copy direction is defined by kind which must be one of #hipMemcpyHostToDevice,
 * #hipMemcpyDeviceToHost, #hipMemcpyDeviceToDevice or #hipMemcpyDefault.
 * dpitch and spitch are the widths in bytes for memory matrix corresponds to dst and src.
 * width cannot exceed dpitch or spitch.
 *
 * The copy is always performed by the device associated with the specified stream.
 * The API is asynchronous with respect to the host, so the call may return before the copy is
 * complete. The copy can optionally be excuted in a specific stream by passing a non-zero stream
 * argument, for HostToDevice or DeviceToHost copies, the copy can overlap with operations
 * in other streams.
 *
 * For multi-gpu or peer-to-peer configurations, it is recommended to use a stream which is
 * attached to the device where the src data is physically located.
 *
 * For optimal peer-to-peer copies, the copy device must be able to access the src and dst pointers
 * (by calling hipDeviceEnablePeerAccess) with copy agent as the current device and src/dst as the
 * peerDevice argument. If enabling device peer access is not done, the API will still work, but
 * will perform the copy using a staging buffer on the host.
 *
 * @note If host or dst are not pinned, the memory copy will be performed synchronously. For best
 * performance, use hipHostMalloc to allocate host memory that is transferred asynchronously.
 *
 * @see hipMemcpy, hipMemcpyToArray, hipMemcpy2DToArray, hipMemcpyFromArray, hipMemcpyToSymbol,
 * hipMemcpyAsync
 */
hipError_t hipMemcpy2DAsync(void* dst, size_t dpitch, const void* src, size_t spitch, size_t width,
                            size_t height, hipMemcpyKind kind, hipStream_t stream __dparm(0));

/**
 * @brief Copies data between host and device.
 *
 * @param [out] dst Destination memory address
 * @param [in] wOffset Destination starting X offset
 * @param [in] hOffset Destination starting Y offset
 * @param [in] src Source memory address
 * @param [in] spitch Pitch of source memory
 * @param [in] width Width of matrix transfer (columns in bytes)
 * @param [in] height Height of matrix transfer (rows)
 * @param [in] kind Type of transfer
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidPitchValue
 * @retval #hipErrorInvalidDevicePointer
 * @retval #hipErrorInvalidMemcpyDirection
 *
 * @see hipMemcpy, hipMemcpyToArray, hipMemcpy2D, hipMemcpyFromArray, hipMemcpyToSymbol,
 * hipMemcpyAsync
 */
hipError_t hipMemcpy2DToArray(hipArray_t dst, size_t wOffset, size_t hOffset, const void* src,
                              size_t spitch, size_t width, size_t height, hipMemcpyKind kind);

/**
 * @brief Copies data between host and device.
 *
 * @param [out] dst Destination memory address
 * @param [in] wOffset Destination starting X offset
 * @param [in] hOffset Destination starting Y offset
 * @param [in] src Source memory address
 * @param [in] spitch Pitch of source memory
 * @param [in] width Width of matrix transfer (columns in bytes)
 * @param [in] height Height of matrix transfer (rows)
 * @param [in] kind Type of transfer
 * @param [in] stream Accelerator view which the copy is being enqueued
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidPitchValue
 * @retval #hipErrorInvalidDevicePointer
 * @retval #hipErrorInvalidMemcpyDirection
 *
 * @see hipMemcpy, hipMemcpyToArray, hipMemcpy2D, hipMemcpyFromArray, hipMemcpyToSymbol,
 * hipMemcpyAsync
 */
hipError_t hipMemcpy2DToArrayAsync(hipArray_t dst, size_t wOffset, size_t hOffset, const void* src,
                                   size_t spitch, size_t width, size_t height, hipMemcpyKind kind,
                                   hipStream_t stream __dparm(0));

/**
 * @brief Copies data between host and device.
 *
 * @param [out] dst Destination memory address
 * @param [in] wOffsetDst Destination starting X offset
 * @param [in] hOffsetDst Destination starting Y offset
 * @param [in] src Source memory address
 * @param [in] wOffsetSrc Source starting X offset
 * @param [in] hOffsetSrc Source starting Y offset (columns in bytes)
 * @param [in] width Width of matrix transfer (columns in bytes)
 * @param [in] height Height of matrix transfer (rows)
 * @param [in] kind Type of transfer
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidMemcpyDirection
 *
 * @see hipMemcpy, hipMemcpyToArray, hipMemcpy2D, hipMemcpyFromArray, hipMemcpyToSymbol,
 * hipMemcpyAsync
 */
hipError_t hipMemcpy2DArrayToArray(hipArray_t dst, size_t wOffsetDst, size_t hOffsetDst,
                                   hipArray_const_t src, size_t wOffsetSrc, size_t hOffsetSrc,
                                   size_t width, size_t height, hipMemcpyKind kind);

/**
 * @brief Copies data between host and device [Deprecated]
 *
 * @param [out] dst Destination memory address
 * @param [in] wOffset Destination starting X offset
 * @param [in] hOffset Destination starting Y offset
 * @param [in] src Source memory address
 * @param [in] count size in bytes to copy
 * @param [in] kind Type of transfer
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidPitchValue
 * @retval #hipErrorInvalidDevicePointer
 * @retval #hipErrorInvalidMemcpyDirection
 *
 * @warning This API is deprecated.
 *
 * @see hipMemcpy, hipMemcpy2DToArray, hipMemcpy2D, hipMemcpyFromArray, hipMemcpyToSymbol,
 * hipMemcpyAsync
 *
 * @ingroup MemoryD
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipMemcpyToArray(hipArray_t dst, size_t wOffset, size_t hOffset, const void* src,
                            size_t count, hipMemcpyKind kind);

/**
 * @brief Copies data between host and device [Deprecated]
 *
 * @param [out] dst Destination memory address
 * @param [in] srcArray Source memory address
 * @param [in] wOffset Source starting X offset
 * @param [in] hOffset Source starting Y offset
 * @param [in] count Size in bytes to copy
 * @param [in] kind Type of transfer
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidPitchValue
 * @retval #hipErrorInvalidDevicePointer
 * @retval #hipErrorInvalidMemcpyDirection
 *
 * @warning This API is deprecated.
 *
 * @see hipMemcpy, hipMemcpy2DToArray, hipMemcpy2D, hipMemcpyFromArray, hipMemcpyToSymbol,
 * hipMemcpyAsync
 *
 * @ingroup MemoryD
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipMemcpyFromArray(void* dst, hipArray_const_t srcArray, size_t wOffset, size_t hOffset,
                              size_t count, hipMemcpyKind kind);

/**
 * @brief Copies data between host and device.
 *
 * @param [out] dst Destination memory address
 * @param [in] dpitch Pitch of destination memory
 * @param [in] src Source memory address
 * @param [in] wOffset Source starting X offset
 * @param [in] hOffset Source starting Y offset
 * @param [in] width Width of matrix transfer (columns in bytes)
 * @param [in] height Height of matrix transfer (rows)
 * @param [in] kind Type of transfer
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidPitchValue
 * @retval #hipErrorInvalidDevicePointer
 * @retval #hipErrorInvalidMemcpyDirection
 *
 * @see hipMemcpy, hipMemcpy2DToArray, hipMemcpy2D, hipMemcpyFromArray, hipMemcpyToSymbol,
 * hipMemcpyAsync
 */
hipError_t hipMemcpy2DFromArray(void* dst, size_t dpitch, hipArray_const_t src, size_t wOffset,
                                size_t hOffset, size_t width, size_t height, hipMemcpyKind kind);

/**
 * @brief Copies data between host and device asynchronously.
 *
 * @param [out] dst Destination memory address
 * @param [in] dpitch Pitch of destination memory
 * @param [in] src Source memory address
 * @param [in] wOffset Source starting X offset
 * @param [in] hOffset Source starting Y offset
 * @param [in] width Width of matrix transfer (columns in bytes)
 * @param [in] height Height of matrix transfer (rows)
 * @param [in] kind Type of transfer
 * @param [in] stream Accelerator view which the copy is being enqueued
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidPitchValue
 * @retval #hipErrorInvalidDevicePointer
 * @retval #hipErrorInvalidMemcpyDirection
 *
 * @see hipMemcpy, hipMemcpy2DToArray, hipMemcpy2D, hipMemcpyFromArray, hipMemcpyToSymbol,
 * hipMemcpyAsync
 */
hipError_t hipMemcpy2DFromArrayAsync(void* dst, size_t dpitch, hipArray_const_t src, size_t wOffset,
                                     size_t hOffset, size_t width, size_t height,
                                     hipMemcpyKind kind, hipStream_t stream __dparm(0));

/**
 * @brief Copies data between host and device.
 *
 * @param [out] dst Destination memory address
 * @param [in] srcArray Source array
 * @param [in] srcOffset Offset in bytes of source array
 * @param [in] count Size of memory copy in bytes
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidPitchValue
 * @retval #hipErrorInvalidDevicePointer
 * @retval #hipErrorInvalidMemcpyDirection
 *
 * @see hipMemcpy, hipMemcpy2DToArray, hipMemcpy2D, hipMemcpyFromArray, hipMemcpyToSymbol,
 * hipMemcpyAsync
 */
hipError_t hipMemcpyAtoH(void* dst, hipArray_t srcArray, size_t srcOffset, size_t count);

/**
 * @brief Copies data between host and device.
 *
 * @param [out] dstArray Destination memory address
 * @param [in] dstOffset Offset in bytes of destination array
 * @param [in] srcHost Source host pointer
 * @param [in] count Size of memory copy in bytes
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidPitchValue
 * @retval #hipErrorInvalidDevicePointer
 * @retval #hipErrorInvalidMemcpyDirection
 *
 * @see hipMemcpy, hipMemcpy2DToArray, hipMemcpy2D, hipMemcpyFromArray, hipMemcpyToSymbol,
 * hipMemcpyAsync
 */
hipError_t hipMemcpyHtoA(hipArray_t dstArray, size_t dstOffset, const void* srcHost, size_t count);

/**
 * @brief Copies data between host and device.
 *
 * @param [in] p 3D memory copy parameters
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidPitchValue
 * @retval #hipErrorInvalidDevicePointer
 * @retval #hipErrorInvalidMemcpyDirection
 *
 * @see hipMemcpy, hipMemcpy2DToArray, hipMemcpy2D, hipMemcpyFromArray, hipMemcpyToSymbol,
 * hipMemcpyAsync
 */
hipError_t hipMemcpy3D(const struct hipMemcpy3DParms* p);

/**
 * @brief Copies data between host and device asynchronously.
 *
 * @param [in] p 3D memory copy parameters
 * @param [in] stream Stream to use
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidPitchValue
 * @retval #hipErrorInvalidDevicePointer
 * @retval #hipErrorInvalidMemcpyDirection
 *
 * @see hipMemcpy, hipMemcpy2DToArray, hipMemcpy2D, hipMemcpyFromArray, hipMemcpyToSymbol,
 * hipMemcpyAsync
 */
hipError_t hipMemcpy3DAsync(const struct hipMemcpy3DParms* p, hipStream_t stream __dparm(0));

/**
 * @brief Copies data between host and device.
 *
 * @param [in] pCopy 3D memory copy parameters
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidPitchValue
 * @retval #hipErrorInvalidDevicePointer
 * @retval #hipErrorInvalidMemcpyDirection
 *
 * @see hipMemcpy, hipMemcpy2DToArray, hipMemcpy2D, hipMemcpyFromArray, hipMemcpyToSymbol,
 * hipMemcpyAsync
 */
hipError_t hipDrvMemcpy3D(const HIP_MEMCPY3D* pCopy);

/**
 * @brief Copies data between host and device asynchronously.
 *
 * @param [in] pCopy 3D memory copy parameters
 * @param [in] stream Stream to use
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidPitchValue
 * @retval #hipErrorInvalidDevicePointer
 * @retval #hipErrorInvalidMemcpyDirection
 *
 * @see hipMemcpy, hipMemcpy2DToArray, hipMemcpy2D, hipMemcpyFromArray, hipMemcpyToSymbol,
 * hipMemcpyAsync
 */
hipError_t hipDrvMemcpy3DAsync(const HIP_MEMCPY3D* pCopy, hipStream_t stream);

/**
 * @brief Get information on memory allocations.
 *
 * @param [out] pbase - BAse pointer address
 * @param [out] psize - Size of allocation
 * @param [in] dptr - Device Pointer
 *
 * @retval #hipSuccess
 * @retval #hipErrorNotFound
 *
 * @see hipCtxCreate, hipCtxDestroy, hipCtxGetFlags, hipCtxPopCurrent, hipCtxGetCurrent,
 * hipCtxSetCurrent, hipCtxPushCurrent, hipCtxSetCacheConfig, hipCtxSynchronize, hipCtxGetDevice
 */
hipError_t hipMemGetAddressRange(hipDeviceptr_t* pbase, size_t* psize, hipDeviceptr_t dptr);

/**
 * @brief Perform Batch of 1D copies
 *
 * @param [out] dsts - Array of destination pointers
 * @param [in] srcs - Array of source pointers.
 * @param [in] sizes - Array of sizes for memcpy operations
 * @param [in] count - Size of dsts, srcs and sizes arrays
 * @param [in] attrs - Array of memcpy attributes (not supported)
 * @param [in] attrsIdxs - Array of indices to map attrs to copies (not supported)
 * @param [in] numAttrs - Size of attrs and attrsIdxs arrays (not supported)
 * @param [in] failIdx - Pointer to a location to return failure index inside the batch
 * @param [in] stream - stream used to enqueue operations in.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * On a capturing stream the batch is recorded as a single #hipGraphNodeTypeMemcpyBatch node
 * instead of being performed; see #hipMemcpyBatchNodeParams.
 */
hipError_t hipMemcpyBatchAsync(void** dsts, void** srcs, size_t* sizes, size_t count,
                               hipMemcpyAttributes* attrs, size_t* attrsIdxs, size_t numAttrs,
                               size_t* failIdx, hipStream_t stream __dparm(0));

/**
 * @brief Perform Batch of 1D copies with extended operation support.[BETA]
 *
 * @param [in] dsts - Array of destination pointers.
 * @param [in] srcs - Array of source pointers.
 * @param [in] sizes - Bytes copied from srcs[i] to dsts[i].
 * @param [in] sizesDst - Swap entries: bytes copied from dsts[i] to srcs[i], 0 < sizesDst[i] <=
 * sizes[i]. Must be 0 for non-swap entries. NULL = symmetric.
 * @param [in] waits - Optional array of count waits; copy i starts once waits[i] is satisfied. NULL
 * = no waits.
 * @param [in] signals - Optional array of count signals; signals[i] is applied after copy i
 * completes. NULL = no signals.
 * @param [in] count - Number of copy operations.
 * @param [in] attrs - Array of hipExtMemcpyAttributes.
 * @param [in] attrsIdxs - Array mapping attributes to copy index ranges.
 * @param [in] numAttrs - Number of entries in attrs/attrsIdxs.
 * @param [in] stream - Stream to execute on.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 * @retval #hipErrorInvalidResourceHandle
 *
 * Extended hipMemcpyBatchAsync. The operation and hints for each copy are selected
 * through attrs[i].flags (hipMemcpyFlags). On a capturing stream the batch is recorded as a
 * single #hipGraphNodeTypeExtMemcpyBatch node; see #hipExtMemcpyBatchNodeParams.
 *
 * A wait or signal entry returns #hipErrorInvalidValue if it is malformed (unknown op,
 * nonzero reserved field, NULL or misaligned address, address outside a HIP allocation).
 * It returns #hipErrorNotSupported if the device has no copy-engine waits/signals, for a
 * signal without 64-bit PCIe atomics, for a masked compare spanning both 32-bit halves
 * (including mask 0) without 64-bit polls, for copies that don't run on a copy engine
 * (host-to-host, hipMemcpyFlagExtPreferComputeEngine), and for asymmetric swaps the device
 * splits into two copies.
 *
 * @note A wait may only depend on work enqueued before it, including lower-index entries of the
 * same batch. Waiting on later work can deadlock, because streams and batch entries share
 * copy-engine queues.
 *
 * @warning This API is marked as Beta. While this feature is complete, it can change and might have
 * outstanding issues.
 */
hipError_t hipExtMemcpyBatchAsync(void** dsts, void** srcs, size_t* sizes, size_t* sizesDst,
                                  hipExtMemcpyWait* waits, hipExtMemcpySignal* signals,
                                  size_t count, hipExtMemcpyAttributes* attrs, size_t* attrsIdxs,
                                  size_t numAttrs, hipStream_t stream __dparm(0));

/**
 * @brief Perform Batch of 3D copies
 *
 * @param [in] numOps - Total number of memcpy operations.
 * @param [in] opList - Array of size numOps containing the actual memcpy operations.
 * @param [in] failIdx - Pointer to a location to return the index of the copy where a failure
 * - was encountered.
 * @param [in] flags - Flags for future use, must be zero now.
 * @param [in] stream - The stream to enqueue the operations in.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipMemcpy3DBatchAsync(size_t numOps, struct hipMemcpy3DBatchOp* opList, size_t* failIdx,
                                 unsigned long long flags, hipStream_t stream __dparm(0));

/**
 * @brief Performs asynchronous memory copy operation with the specified attributes.
 *
 * @param [out] dst - Destination memory address. Must not be NULL.
 * @param [in] src - Source memory address. Must not be NULL.
 * @param [in] size - Number of bytes to copy. Must be nonzero.
 * @param [in] attr - Pointer to hipMemcpyAttributes structure. Must not be NULL.
 * @param [in] stream - Stream for the asynchronous operation
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidResourceHandle
 * @retval #hipErrorNotSupported
 *
 * Performs asynchronous memory copy operation where @p dst and @p src are the destination
 * and source pointers respectively. @p size specifies the number of bytes to copy. @p attr
 * specifies the attributes for the copy and @p stream specifies the stream to enqueue the
 * operation in.
 *
 * The @p srcLocHint and @p dstLocHint members of @p attr are ignored when the pointers are not
 * managed memory or memory allocated outside HIP.
 *
 * @see hipMemcpy, hipMemcpyAsync, hipMemcpyBatchAsync, hipMemcpy3DWithAttributesAsync
 */
hipError_t hipMemcpyWithAttributesAsync(void* dst, const void* src, size_t size,
                                        hipMemcpyAttributes* attr, hipStream_t stream __dparm(0));

/**
 * @brief Performs 3D memory copy with attributes asynchronously.
 *
 * @param [in] op - Pointer to hipMemcpy3DBatchOp structure containing copy parameters. Must not be
 * NULL. The width, height and depth components of @p op->extent must not be 0.
 * @param [in] flags - Operation flags. Reserved for future use, must be zero now.
 * @param [in] stream - Stream for asynchronous execution
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidResourceHandle
 * @retval #hipErrorNotSupported
 *
 * Performs the copy operation specified in @p op. @p flags specifies the flags for the copy
 * and @p stream specifies the stream to enqueue the operation in.
 *
 * @see hipMemcpy3DBatchAsync, hipMemcpyWithAttributesAsync
 */
hipError_t hipMemcpy3DWithAttributesAsync(struct hipMemcpy3DBatchOp* op, unsigned long long flags,
                                          hipStream_t stream __dparm(0));

/**
 * @brief Performs 3D memory copies between devices This API is asynchronous with respect to host
 *
 * @param [in] p - Parameters for memory copy
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidDevice
 */
hipError_t hipMemcpy3DPeer(hipMemcpy3DPeerParms* p);

/**
 * @brief Performs 3D memory copies between devices asynchronously
 *
 * @param [in] p - Parameters for memory copy
 * @param [in] stream - Stream to enqueue operation in.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidDevice
 */
hipError_t hipMemcpy3DPeerAsync(hipMemcpy3DPeerParms* p, hipStream_t stream __dparm(0));

/**
 * @brief Returns the memory requirements of a HIP mipmapped array.
 *
 * @param [out] memoryRequirements Pointer to hipArrayMemoryRequirements
 * @param [in] mipmap HIP mipmapped array to get the memory requirements of
 * @param [in] device Device to get the memory requirements for
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * Returns the memory requirements of a HIP mipmapped array in memoryRequirements.
 *
 * The returned value in hipArrayMemoryRequirements::size represents the total size of the HIP
 * mipmapped array. The returned value in hipArrayMemoryRequirements::alignment represents the
 * alignment necessary for mapping the HIP mipmapped array.
 */
hipError_t hipMipmappedArrayGetMemoryRequirements(hipArrayMemoryRequirements* memoryRequirements,
                                                  hipMipmappedArray_t mipmap, hipDevice_t device);

/**
 * @brief Returns the layout properties of a sparse HIP array.
 *
 * @param [out] sparseProperties - Pointer to hipArraySparseProperties
 * @param [in] array - HIP array to get the sparse properties of
 *
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidHandle
 * @retval #hipErrorNotSupported
 *
 * @note Sparse HIP arrays are not currently supported on AMD devices; This function always reports
 * #hipErrorNotSupported for well-formed arguments.
 */
hipError_t hipArrayGetSparseProperties(hipArraySparseProperties* sparseProperties,
                                       hipArray_t array);

/**
 * @brief Returns the memory requirements of a HIP array.
 *
 * @param [out] memoryRequirements Pointer to hipArrayMemoryRequirements
 * @param [in] array HIP array to get the memory requirements of
 * @param [in] device Device to get the memory requirements for
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidHandle
 * @retval #hipErrorInvalidDevice
 * @retval #hipErrorNotSupported
 *
 * Returns the memory requirements of a HIP array in memoryRequirements.
 *
 * The returned value in hipArrayMemoryRequirements::size represents the total size of the HIP
 * array. The returned value in hipArrayMemoryRequirements::alignment represents the alignment
 * necessary for mapping the HIP array.
 *
 * A mipmap level array obtained with hipMipmappedArrayGetLevel or hipGetMipmappedArrayLevel owns
 * no memory of its own, so #hipErrorInvalidValue is returned for it. Use
 * hipMipmappedArrayGetMemoryRequirements on the mipmapped array it belongs to instead.
 *
 * @note Unlike CUDA, HIP has no deferred-mapping array flag, so this query is accepted for any
 * other HIP array. The values describe the memory backing the array on the device it was created
 * on.
 */
hipError_t hipArrayGetMemoryRequirements(hipArrayMemoryRequirements* memoryRequirements,
                                         hipArray_t array, hipDevice_t device);

/**
 * @}
 */

/**
 * @defgroup PeerToPeer PeerToPeer Device Memory Access
 * @{
 * @brief This section describes the PeerToPeer device memory access functions of HIP runtime API.
 */
/**
 * @brief Determines if a device can access a peer device's memory.
 *
 * @param [out] canAccessPeer - Returns the peer access capability (0 or 1)
 * @param [in] deviceId - The device accessing the peer device memory.
 * @param [in] peerDeviceId - Peer device where memory is physically located
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDevice
 *
 * The value of @p canAccessPeer,
 *
 * Returns "1" if the specified @p deviceId is capable of directly accessing memory physically
 * located on @p peerDeviceId,
 *
 * Returns "0" if the specified @p deviceId is not capable of directly accessing memory physically
 * located on @p peerDeviceId.
 *
 * Returns "0" if @p deviceId == @p peerDeviceId, both are valid devices,
 * however, a device is not a peer of itself.
 *
 * Returns #hipErrorInvalidDevice if deviceId or peerDeviceId are not valid devices
 */
hipError_t hipDeviceCanAccessPeer(int* canAccessPeer, int deviceId, int peerDeviceId);

/**
 * @brief Enables direct access to memory allocations on a peer device.
 *
 * @param [in] peerDeviceId - Peer device to enable direct access to from the current device
 * @param [in] flags - Reserved for future use, must be zero
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDevice
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorPeerAccessAlreadyEnabled peer access is already enabled for this device
 *
 * When this API is successful, all memory allocations on peer device will be mapped into the
 * address space of the current device. In addition, any future memory allocation on the
 * peer device will remain accessible from the current device, until the access is disabled using
 * hipDeviceDisablePeerAccess or device is reset using hipDeviceReset.
 */
hipError_t hipDeviceEnablePeerAccess(int peerDeviceId, unsigned int flags);

/**
 * @brief Disables direct access to memory allocations on a peer device.
 *
 * @param [in] peerDeviceId Peer device to disable direct access to
 *
 * @retval #hipSuccess
 * @retval #hipErrorPeerAccessNotEnabled
 *
 * If direct access to memory allocations on peer device has not been enabled yet from the current
 * device, it returns #hipErrorPeerAccessNotEnabled.
 */
hipError_t hipDeviceDisablePeerAccess(int peerDeviceId);

/**
 * @brief Copies memory between two devices.
 *
 * @param [out] dst - Destination device pointer
 * @param [in] dstDeviceId - Destination device
 * @param [in] src - Source device pointer
 * @param [in] srcDeviceId - Source device
 * @param [in] sizeBytes - Size of memory copy in bytes
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidDevice
 */
hipError_t hipMemcpyPeer(void* dst, int dstDeviceId, const void* src, int srcDeviceId,
                         size_t sizeBytes);

/**
 * @brief Copies memory between two devices asynchronously.
 *
 * @param [out] dst - Destination device pointer
 * @param [in] dstDeviceId - Destination device
 * @param [in] src - Source device pointer
 * @param [in] srcDevice - Source device
 * @param [in] sizeBytes - Size of memory copy in bytes
 * @param [in] stream - Stream identifier
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidDevice
 */
hipError_t hipMemcpyPeerAsync(void* dst, int dstDeviceId, const void* src, int srcDevice,
                              size_t sizeBytes, hipStream_t stream __dparm(0));

/**
 * @}
 */

/**
 * @defgroup ExecutionContext Execution Context Management
 * @{
 * @brief This section describes execution context management functions of HIP runtime API.
 */
/**
 * @brief Gets device resource of a given type for a device.
 *
 * @param [in] device - Device to get resource for
 * @param [out] resource - Output device resource pointer
 * @param [in] type - Type of resource to retrieve
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidResourceType
 * @retval #hipErrorInvalidDevice
 */
hipError_t hipDeviceGetDevResource(hipDevice_t device, hipDevResource* resource,
                                   hipDevResourceType type);

/**
 * @brief Splits SM resources into groups containing the specified number of SMs.
 *
 * @param [out] result - Output device resource pointer
 * @param [in] nbGroups - The poiter specifying the number of groups
 * @param [in] input - Valid input SM resource to be split
 * @param [in] remainder - If the input resource cannot be evenly split among nbGroups, the
 * remaining resourced are returned through this parameter.
 * @param [in] flags - Flags specifying partition usage and constraints to apply when splitting the
 * inout resource.
 * @param [in] minCount - Specifies the minimum number of SMs required
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidResourceType
 * @retval #hipErrorInvalidDevice
 * @retval #hipErrorNotSupported
 */
hipError_t hipDevSmResourceSplitByCount(hipDevResource* result, unsigned int* nbGroups,
                                        const hipDevResource* input, hipDevResource* remainder,
                                        unsigned int flags, unsigned int minCount);

/**
 * @brief Splits SM resources into structured groups.
 *
 * @param [out] result - Output device resource pointer
 * @param [in] nbGroups - The poiter specifying the number of groups
 * @param [in] input - Valid input SM resource to be split
 * @param [in] remainder - If the input resource cannot be evenly split among nbGroups, the
 * remaining resourced are returned through this parameter.
 * @param [in] flags - Flags specifying partition usage and constraints to apply when splitting the
 * inout resource.
 * @param [in] groupParams - Describes how the SM resources should be partitioned and assigned to
 * the corresponding result entries.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidResourceType
 * @retval #hipErrorInvalidResourceConfiguration
 * @retval #hipErrorInvalidDevice
 */
hipError_t hipDevSmResourceSplit(hipDevResource* result, unsigned int nbGroups,
                                 const hipDevResource* input, hipDevResource* remainder,
                                 unsigned int flags, hipDevSmResourceGroupParams* groupParams);

/**
 * @brief Generates a resource descriptor from one or more device resources.
 *
 * @param [out] phDesc - Output parameter that receives the generated resource descriptor
 * @param [in] resources - Pointer of device resources to be included in the descriptor
 * @param [in] nbResources - Number of resources specified
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidResourceType
 * @retval #hipErrorInvalidDevice
 */
hipError_t hipDevResourceGenerateDesc(hipDevResourceDesc_t* phDesc, hipDevResource* resources,
                                      unsigned int nbResources);

/**
 * @brief Creates a green context from a resource descriptor.
 *
 * @param [out] ctx - Output parameter that receives the handle to the created green context
 * @param [in] desc - Resource descriptor generated via hipDevResourceGenerateDesc that specifies
 * the set of resources to be used
 * @param [in] device - Device on which the green context is created
 * @param [in] flags - Flags controlling green context creation
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidDevice
 */
hipError_t hipGreenCtxCreate(hipExecutionCtx_t* ctx, hipDevResourceDesc_t desc, int device,
                             unsigned int flags);

/**
 * @brief Destroys an execution context.
 *
 * @param [in] ctx - Execution context to destroy
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipExecutionCtxDestroy(hipExecutionCtx_t ctx);

/**
 * @brief Returns the default execution context for a device.
 *
 * @param [out] ctx - Output pointer for execution context
 * @param [in] device - The device on which to receive the execution context
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidDevice
 * @retval #hipErrorOutOfMemory
 */
hipError_t hipDeviceGetExecutionCtx(hipExecutionCtx_t* ctx, int device);

/**
 * @brief Creates a stream on an execution context with specified flags and priority
 *
 * @param [out] stream - Output pointer of the created stream
 * @param [in] greenctx - Execution context used to create and initialize the stream
 * @param [in] flags - Flags for stream creation
 * @param [in] priority - Stream priority
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorOutOfMemory
 */
hipError_t hipExecutionCtxStreamCreate(hipStream_t* stream, hipExecutionCtx_t greenctx,
                                       unsigned int flags, int priority);

/**
 * @brief Returns the device resource of a given type for an execution context
 *
 * @param [in] ctx - Execution context to get resource for
 * @param [out] resource - Output pointer that receives the structured device resource
 * @param [in] type - Type of device resource
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipExecutionCtxGetDevResource(hipExecutionCtx_t ctx, hipDevResource* resource,
                                         hipDevResourceType type);

/**
 * @brief Returns the device associated with an execution context
 *
 * @param [out] device - Returns device handle for the specified execution context
 * @param [in] ctx - Execution context to obtain the device
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipExecutionCtxGetDevice(int* device, hipExecutionCtx_t ctx);

/**
 * @brief Returns a unique identifier for an execution context
 *
 * @param [in] ctx - Execution context to obtain the ID
 * @param [out] ctxId - Pointer to the context ID
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipExecutionCtxGetId(hipExecutionCtx_t ctx, unsigned long long* ctxId);

/**
 * @brief Returns the device resource of a given type for a stream
 *
 * @param [in] hStream - Stream to get resource for
 * @param [out] resource - Pointer to the structured device resource
 * @param [in] type - Type of resource
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidResourceType
 * @retval #hipErrorInvalidHandle
 */
hipError_t hipStreamGetDevResource(hipStream_t hStream, hipDevResource* resource,
                                   hipDevResourceType type);

/**
 * @brief Records an event on an execution context
 *
 * @param [in] ctx - Execution context to record event for
 * @param [out] event - Event to record
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidHandle
 */
hipError_t hipExecutionCtxRecordEvent(hipExecutionCtx_t ctx, hipEvent_t event);

/**
 * @brief Blocks until all work on an execution context has completed
 *
 * @param [in] ctx - Execution context to synchronize
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidHandle
 */
hipError_t hipExecutionCtxSynchronize(hipExecutionCtx_t ctx);

/**
 * @brief Makes an execution context wait on an event
 *
 * @param [in] ctx - Execution context to wait for
 * @param [in] event - Event to wait on
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidHandle
 */
hipError_t hipExecutionCtxWaitEvent(hipExecutionCtx_t ctx, hipEvent_t event);

/**
 * @}
 */

/**
 * @defgroup Context Context Management [Deprecated]
 * @{
 * @brief This section describes the context management functions of HIP runtime API.
 *
 * On the AMD platform, context management APIs are deprecated as there are better alternate
 * interfaces, such as using hipSetDevice and stream APIs to achieve the required functionality.
 *
 * On the NVIDIA platform, CUDA supports the driver API that defines "Context" and "Devices" as
 * separate entities. Each context contains a single device, which can theoretically have multiple
 * contexts. HIP initially added limited support for these APIs to facilitate easy porting from
 * existing driver codes.
 *
 * These APIs are only for equivalent driver APIs on the NVIDIA platform.
 *
 * @warning
 */
/**
 * @brief Create a context and set it as current/default context [Deprecated]
 *
 * @param [out] ctx Context to create
 * @param [in] flags Context creation flags
 * @param [in] device device handle
 *
 * @retval #hipSuccess
 *
 * @warning This API is deprecated.
 *
 * @see hipCtxDestroy, hipCtxGetFlags, hipCtxPopCurrent, hipCtxGetCurrent, hipCtxPushCurrent,
 * hipCtxSetCacheConfig, hipCtxSynchronize, hipCtxGetDevice
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipCtxCreate(hipCtx_t* ctx, unsigned int flags, hipDevice_t device);

/**
 * @brief Destroy a HIP context [Deprecated]
 *
 * @param [in] ctx Context to destroy
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidContext
 *
 * @warning This API is deprecated.
 *
 * @warning Returns #hipErrorInvalidContext when the context was not created by a prior
 * hipCtxCreate.
 *
 * @see hipCtxCreate, hipCtxGetFlags, hipCtxPopCurrent, hipCtxGetCurrent,hipCtxSetCurrent,
 * hipCtxPushCurrent, hipCtxSetCacheConfig, hipCtxSynchronize , hipCtxGetDevice
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipCtxDestroy(hipCtx_t ctx);

/**
 * @brief Pop the current/default context and return the popped context [Deprecated]
 *
 * @param [out] ctx The current context to pop
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidContext
 *
 * @warning This API is deprecated.
 *
 * @see hipCtxCreate, hipCtxDestroy, hipCtxGetFlags, hipCtxSetCurrent, hipCtxGetCurrent,
 * hipCtxPushCurrent, hipCtxSetCacheConfig, hipCtxSynchronize, hipCtxGetDevice
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipCtxPopCurrent(hipCtx_t* ctx);

/**
 * @brief Push the context to be set as current/ default context [Deprecated]
 *
 * @param [in] ctx The current context to push
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidContext
 *
 * @warning This API is deprecated.
 *
 * @see hipCtxCreate, hipCtxDestroy, hipCtxGetFlags, hipCtxPopCurrent, hipCtxGetCurrent,
 * hipCtxPushCurrent, hipCtxSetCacheConfig, hipCtxSynchronize , hipCtxGetDevice
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipCtxPushCurrent(hipCtx_t ctx);

/**
 * @brief Set the passed context as current/default [Deprecated]
 *
 * @param [in] ctx The context to set as current
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidContext
 *
 * @warning This API is deprecated.
 *
 * @see hipCtxCreate, hipCtxDestroy, hipCtxGetFlags, hipCtxPopCurrent, hipCtxGetCurrent,
 * hipCtxPushCurrent, hipCtxSetCacheConfig, hipCtxSynchronize , hipCtxGetDevice
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipCtxSetCurrent(hipCtx_t ctx);

/**
 * @brief Get the handle of the current/ default context [Deprecated]
 *
 * @param [out] ctx The context to get as current
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidContext
 *
 * @warning This API is deprecated.
 *
 * @see hipCtxCreate, hipCtxDestroy, hipCtxGetDevice, hipCtxGetFlags, hipCtxPopCurrent,
 * hipCtxPushCurrent, hipCtxSetCacheConfig, hipCtxSynchronize, hipCtxGetDevice
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipCtxGetCurrent(hipCtx_t* ctx);

/**
 * @brief Get the handle of the device associated with current/default context [Deprecated]
 *
 * @param [out] device The device from the current context
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidContext
 *
 * @warning This API is deprecated.
 *
 * @see hipCtxCreate, hipCtxDestroy, hipCtxGetFlags, hipCtxPopCurrent, hipCtxGetCurrent,
 * hipCtxPushCurrent, hipCtxSetCacheConfig, hipCtxSynchronize
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipCtxGetDevice(hipDevice_t* device);

/**
 * @brief Returns the approximate HIP api version. [Deprecated]
 *
 * @param [in] ctx Context to check
 * @param [out] apiVersion API version to get
 *
 * @retval #hipSuccess
 *
 * @warning This API is deprecated.
 *
 * @warning The HIP feature set does not correspond to an exact CUDA SDK api revision. This function
 * always set *apiVersion to 4 as an approximation though HIP supports some features which were
 * introduced in later CUDA SDK revisions. HIP apps code should not rely on the api revision number
 * here and should use arch feature flags to test device capabilities or conditional compilation.
 *
 * @see hipCtxCreate, hipCtxDestroy, hipCtxGetDevice, hipCtxGetFlags, hipCtxPopCurrent,
 * hipCtxPushCurrent, hipCtxSetCacheConfig, hipCtxSynchronize, hipCtxGetDevice
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipCtxGetApiVersion(hipCtx_t ctx, unsigned int* apiVersion);

/**
 * @brief Get Cache configuration for a specific function [Deprecated]
 *
 * @param [out] cacheConfig Cache configuration
 *
 * @retval #hipSuccess
 *
 * @warning This API is deprecated.
 *
 * @warning AMD devices and some Nvidia GPUS do not support reconfigurable cache. This hint is
 * ignored on those architectures.
 *
 * @see hipCtxCreate, hipCtxDestroy, hipCtxGetFlags, hipCtxPopCurrent, hipCtxGetCurrent,
 * hipCtxSetCurrent, hipCtxPushCurrent, hipCtxSetCacheConfig, hipCtxSynchronize, hipCtxGetDevice
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipCtxGetCacheConfig(hipFuncCache_t* cacheConfig);

/**
 * @brief Set L1/Shared cache partition [Deprecated]
 *
 * @param [in] cacheConfig Cache configuration to set
 *
 * @retval #hipSuccess
 *
 * @warning This API is deprecated.
 *
 * @warning AMD devices and some Nvidia GPUS do not support reconfigurable cache. This hint is
 * ignored on those architectures.
 *
 * @see hipCtxCreate, hipCtxDestroy, hipCtxGetFlags, hipCtxPopCurrent, hipCtxGetCurrent,
 * hipCtxSetCurrent, hipCtxPushCurrent, hipCtxSetCacheConfig, hipCtxSynchronize, hipCtxGetDevice
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipCtxSetCacheConfig(hipFuncCache_t cacheConfig);

/**
 * @brief Set Shared memory bank configuration [Deprecated]
 *
 * @param [in] config Shared memory configuration to set
 *
 * @retval #hipSuccess
 *
 * @warning This API is deprecated.
 *
 * @warning AMD devices and some Nvidia GPUS do not support shared cache banking, and the hint is
 * ignored on those architectures.
 *
 * @see hipCtxCreate, hipCtxDestroy, hipCtxGetFlags, hipCtxPopCurrent, hipCtxGetCurrent,
 * hipCtxSetCurrent, hipCtxPushCurrent, hipCtxSetCacheConfig, hipCtxSynchronize, hipCtxGetDevice
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipCtxSetSharedMemConfig(hipSharedMemConfig config);

/**
 * @brief Get Shared memory bank configuration [Deprecated]
 *
 * @param [out] pConfig Pointer of shared memory configuration
 *
 * @retval #hipSuccess
 *
 * @warning This API is deprecated.
 *
 * @warning AMD devices and some Nvidia GPUS do not support shared cache banking, and the hint is
 * ignored on those architectures.
 *
 * @see hipCtxCreate, hipCtxDestroy, hipCtxGetFlags, hipCtxPopCurrent, hipCtxGetCurrent,
 * hipCtxSetCurrent, hipCtxPushCurrent, hipCtxSetCacheConfig, hipCtxSynchronize, hipCtxGetDevice
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipCtxGetSharedMemConfig(hipSharedMemConfig* pConfig);

/**
 * @brief Blocks until the default context has completed all preceding requested tasks [Deprecated]
 *
 * @retval #hipSuccess
 *
 * @warning This API is deprecated.
 *
 * @warning This function waits for all streams on the default context to complete execution, and
 * then returns.
 *
 * @see hipCtxCreate, hipCtxDestroy, hipCtxGetFlags, hipCtxPopCurrent, hipCtxGetCurrent,
 * hipCtxSetCurrent, hipCtxPushCurrent, hipCtxSetCacheConfig, hipCtxGetDevice
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipCtxSynchronize(void);

/**
 * @brief Return flags used for creating default context [Deprecated]
 *
 * @param [out] flags Pointer of flags
 *
 * @retval #hipSuccess
 *
 * @warning This API is deprecated.
 *
 * @see hipCtxCreate, hipCtxDestroy, hipCtxPopCurrent, hipCtxGetCurrent, hipCtxGetCurrent,
 * hipCtxSetCurrent, hipCtxPushCurrent, hipCtxSetCacheConfig, hipCtxSynchronize, hipCtxGetDevice
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipCtxGetFlags(unsigned int* flags);

/**
 * @brief Enables direct access to memory allocations in a peer context [Deprecated]
 *
 * @param [in] peerCtx Peer context
 * @param [in] flags flags, need to set as 0
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDevice
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorPeerAccessAlreadyEnabled
 *
 * Memory which already allocated on peer device will be mapped into the address space of the
 * current device.  In addition, all future memory allocations on peerDeviceId will be mapped into
 * the address space of the current device when the memory is allocated. The peer memory remains
 * accessible from the current device until a call to hipDeviceDisablePeerAccess or hipDeviceReset.
 *
 * @warning This API is deprecated.
 *
 * @warning PeerToPeer support is experimental.
 *
 * @see hipCtxCreate, hipCtxDestroy, hipCtxGetFlags, hipCtxPopCurrent, hipCtxGetCurrent,
 * hipCtxSetCurrent, hipCtxPushCurrent, hipCtxSetCacheConfig, hipCtxSynchronize, hipCtxGetDevice
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipCtxEnablePeerAccess(hipCtx_t peerCtx, unsigned int flags);

/**
 * @brief Disable direct access from current context's virtual address space to memory allocations
 * physically located on a peer context.Disables direct access to memory allocations in a peer
 * context and unregisters any registered allocations [Deprecated]
 *
 * @param [in] peerCtx Peer context to be disabled
 *
 * @retval #hipSuccess
 * @retval #hipErrorPeerAccessNotEnabled
 *
 * Returns #hipErrorPeerAccessNotEnabled if direct access to memory on peerDevice has not yet been
 * enabled from the current device.
 *
 * @warning This API is deprecated.
 *
 * @warning PeerToPeer support is experimental.
 *
 * @see hipCtxCreate, hipCtxDestroy, hipCtxGetFlags, hipCtxPopCurrent, hipCtxGetCurrent,
 * hipCtxSetCurrent, hipCtxPushCurrent, hipCtxSetCacheConfig, hipCtxSynchronize, hipCtxGetDevice
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipCtxDisablePeerAccess(hipCtx_t peerCtx);

/**
 * @brief Get the state of the primary context [Deprecated]
 *
 * @param [in] dev Device to get primary context flags for
 * @param [out] flags Pointer to store flags
 * @param [out] active Pointer to store context state; 0 = inactive, 1 = active
 *
 * @retval #hipSuccess
 *
 * @warning This API is deprecated.
 *
 * @see hipCtxCreate, hipCtxDestroy, hipCtxGetFlags, hipCtxPopCurrent, hipCtxGetCurrent,
 * hipCtxSetCurrent, hipCtxPushCurrent, hipCtxSetCacheConfig, hipCtxSynchronize, hipCtxGetDevice
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipDevicePrimaryCtxGetState(hipDevice_t dev, unsigned int* flags, int* active);

/**
 * @brief Release the primary context on the GPU. [Deprecated]
 *
 * @param [in] dev Device which primary context is released
 *
 * @retval #hipSuccess
 *
 * @warning This API is deprecated.
 *
 * @warning This function return #hipSuccess though doesn't release the primaryCtx by design on
 * HIP/HIP-CLANG path.
 *
 * @see hipCtxCreate, hipCtxDestroy, hipCtxGetFlags, hipCtxPopCurrent, hipCtxGetCurrent,
 * hipCtxSetCurrent, hipCtxPushCurrent, hipCtxSetCacheConfig, hipCtxSynchronize, hipCtxGetDevice
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipDevicePrimaryCtxRelease(hipDevice_t dev);

/**
 * @brief Retain the primary context on the GPU [Deprecated]
 *
 * @param [out] pctx Returned context handle of the new context
 * @param [in] dev Device which primary context is released
 *
 * @retval #hipSuccess
 *
 * @warning This API is deprecated.
 *
 * @see hipCtxCreate, hipCtxDestroy, hipCtxGetFlags, hipCtxPopCurrent, hipCtxGetCurrent,
 * hipCtxSetCurrent, hipCtxPushCurrent, hipCtxSetCacheConfig, hipCtxSynchronize, hipCtxGetDevice
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipDevicePrimaryCtxRetain(hipCtx_t* pctx, hipDevice_t dev);

/**
 * @brief Resets the primary context on the GPU [Deprecated]
 *
 * @param [in] dev Device which primary context is reset
 *
 * @retval #hipSuccess
 *
 * @warning This API is deprecated.
 *
 * @see hipCtxCreate, hipCtxDestroy, hipCtxGetFlags, hipCtxPopCurrent, hipCtxGetCurrent,
 * hipCtxSetCurrent, hipCtxPushCurrent, hipCtxSetCacheConfig, hipCtxSynchronize, hipCtxGetDevice
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipDevicePrimaryCtxReset(hipDevice_t dev);

/**
 * @brief Set flags for the primary context [Deprecated]
 *
 * @param [in] dev Device for which the primary context flags are set
 * @param [in] flags New flags for the device
 *
 * @retval #hipSuccess
 * @retval #hipErrorContextAlreadyInUse
 *
 * @warning This API is deprecated.
 *
 * @see hipCtxCreate, hipCtxDestroy, hipCtxGetFlags, hipCtxPopCurrent, hipCtxGetCurrent,
 * hipCtxSetCurrent, hipCtxPushCurrent, hipCtxSetCacheConfig, hipCtxSynchronize, hipCtxGetDevice
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipDevicePrimaryCtxSetFlags(hipDevice_t dev, unsigned int flags);

/**
 * @}
 */

/**
 * @defgroup Module Module Management
 * @{
 * @brief This section describes the module management functions of HIP runtime API.
 */
/**
 * @brief Loads fatbin object
 *
 * @param [out] module Module
 * @param [in] fatbin fatbin to be loaded as a module
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidContext
 * @retval #hipErrorFileNotFound
 * @retval #hipErrorOutOfMemory
 * @retval #hipErrorSharedObjectInitFailed
 * @retval #hipErrorNotInitialized
 */
hipError_t hipModuleLoadFatBinary(hipModule_t* module, const void* fatbin);

/**
 * @brief Loads code object from file into a module the currrent context.
 *
 * @param [out] module Module
 * @param [in] fname Filename of code object to load
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidContext
 * @retval #hipErrorFileNotFound
 * @retval #hipErrorOutOfMemory
 * @retval #hipErrorSharedObjectInitFailed
 * @retval #hipErrorNotInitialized
 *
 * @warning File/memory resources allocated in this function are released only in hipModuleUnload.
 */
hipError_t hipModuleLoad(hipModule_t* module, const char* fname);

/**
 * @brief Frees the module
 *
 * @param [in] module Module to free
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidResourceHandle
 * @retval #hipErrorNotFound
 * @retval #hipErrorNotPermitted
 *
 * The module is freed, and the code objects associated with it are destroyed.
 *
 * @note Returns #hipErrorNotPermitted if @p module was obtained from hipLibraryGetModule(). Such a
 * module is owned by its library and should be released with hipLibraryUnload() instead.
 *
 * @see hipLibraryGetModule, hipLibraryUnload
 */
hipError_t hipModuleUnload(hipModule_t module);

/**
 * @brief Function with kname will be extracted if present in module
 *
 * @param [out] function Pointer to function handle
 * @param [in] module Module to get function from
 * @param [in] kname Pointer to the name of function
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidContext
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorNotFound
 */
hipError_t hipModuleGetFunction(hipFunction_t* function, hipModule_t module, const char* kname);

/**
 * @brief Returns the number of functions within a module.
 *
 * @param [out] count function count from module
 * @param [in] mod Module to get function count from
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidContext
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorNotFound
 */
hipError_t hipModuleGetFunctionCount(unsigned int* count, hipModule_t mod);

/**
 * @brief Returns the function handles within a module.
 *
 * @param [out] functions Buffer where the function handles are returned
 * @param [in] numFunctions Maximum number of function handles to return to the buffer
 * @param [in] mod Module to query from
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidResourceHandle
 * @retval #hipErrorInvalidContext
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorNotFound
 */
hipError_t hipModuleEnumerateFunctions(hipFunction_t* functions, unsigned int numFunctions,
                                       hipModule_t mod);

/**
 * @brief Returns information about a kernel.
 *
 * @param [out] pi Returned attribute value
 * @param [in] attrib Attribute requested
 * @param [in] kernel Kernel to query attribute of
 * @param [in] dev Device to query attribute of
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidHandle
 * @retval #hipErrorInvalidDevice
 * @retval #hipErrorInvalidDeviceFunction
 * @retval #hipErrorMissingConfiguration
 *
 * Returns in *pi the integer value of the attribute attrib for the kernel kernel for the requested
 * device dev. The supported attributes are:
 * - HIP_FUNC_ATTRIBUTE_MAX_THREADS_PER_BLOCK The maximum number of threads per block. This number depends on both the kernel and the requested device.
 * - HIP_FUNC_ATTRIBUTE_SHARED_SIZE_BYTES The size in bytes of statically-allocated shared memory per block required by this kernel. This does not include dynamically-allocated shared memory requested by the user at runtime.
 * - HIP_FUNC_ATTRIBUTE_CONST_SIZE_BYTES The size in bytes of user-allocated constant memory required by this kernel.
 * - HIP_FUNC_ATTRIBUTE_LOCAL_SIZE_BYTES The size in bytes of local memory used by each thread of this kernel.
 * - HIP_FUNC_ATTRIBUTE_NUM_REGS The number of registers used by each thread of this kernel.
 * - HIP_FUNC_ATTRIBUTE_PTX_VERSION The PTX virtual architecture version for which the kernel was compiled. This value is the major PTX version * 10 + the minor PTX version, so a PTX version 1.3 function would return the value 13.
 * - HIP_FUNC_ATTRIBUTE_BINARY_VERSION The binary architecture version for which the kernel was compiled. This value is the major binary version * 10 + the minor binary version, so a binary version 1.3 function would return the value 13.
 * - HIP_FUNC_ATTRIBUTE_MAX_DYNAMIC_SHARED_SIZE_BYTES The maximum size in bytes of dynamically-allocated shared memory.
 * - HIP_FUNC_ATTRIBUTE_CACHE_MODE_CA The attribute to indicate whether the kernel has been compiled with user specified option "-Xptxas --dlcm=ca" set.
 * - HIP_FUNC_ATTRIBUTE_PREFERRED_SHARED_MEMORY_CARVEOUT Preferred shared memory-L1 cache split ratio in percent of total shared memory.
 *
 * @see hipLibraryLoadData, hipLibraryLoadFromFile, hipLibraryUnload, hipKernelSetAttribute,
 * hipLibraryGetKernel, hipLaunchKernel, hipKernelGetFunction, hipLibraryGetModule,
 * hipModuleGetFunction, hipFuncGetAttribute
 */
hipError_t hipKernelGetAttribute(int* pi, hipFunction_attribute attrib, hipKernel_t kernel,
                                 hipDevice_t dev);

/**
 * @brief Load hip Library from inmemory object
 *
 * @param [out] library Output Library
 * @param [in] code In memory object
 * @param [in] jitOptions JIT options, CUDA only
 * @param [in] jitOptionsValues JIT options values, CUDA only
 * @param [in] numJitOptions Number of JIT options
 * @param [in] libraryOptions Library options
 * @param [in] libraryOptionValues Library options values
 * @param [in] numLibraryOptions Number of library options
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipLibraryLoadData(hipLibrary_t* library, const void* code, hipJitOption* jitOptions,
                              void** jitOptionsValues, unsigned int numJitOptions,
                              hipLibraryOption* libraryOptions, void** libraryOptionValues,
                              unsigned int numLibraryOptions);

/**
 * @brief Load hip Library from file
 *
 * @param [out] library Output Library
 * @param [in] fileName file which contains code object
 * @param [in] jitOptions JIT options, CUDA only
 * @param [in] jitOptionsValues JIT options values, CUDA only
 * @param [in] numJitOptions Number of JIT options
 * @param [in] libraryOptions Library options
 * @param [in] libraryOptionValues Library options values
 * @param [in] numLibraryOptions Number of library options
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipLibraryLoadFromFile(hipLibrary_t* library, const char* fileName,
                                  hipJitOption* jitOptions, void** jitOptionsValues,
                                  unsigned int numJitOptions, hipLibraryOption* libraryOptions,
                                  void** libraryOptionValues, unsigned int numLibraryOptions);

/**
 * @brief Unload HIP Library
 *
 * @param [in] library Input created hip library
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipLibraryUnload(hipLibrary_t library);

/**
 * @brief Get Kernel object from library
 *
 * @param [out] pKernel Output kernel object
 * @param [in] library Input hip library
 * @param [in] name kernel name to be searched for
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipLibraryGetKernel(hipKernel_t* pKernel, hipLibrary_t library, const char* name);

/**
 * @brief Get Kernel count in library
 *
 * @param [out] count Count of kernels in library
 * @param [in] library Input created hip library
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipLibraryGetKernelCount(unsigned int* count, hipLibrary_t library);

/**
 * @brief Get device pointer to a `__device__` global variable defined in a library.
 *
 * @param [out] dptr Pointer to receive the device pointer, may be NULL.
 * @param [out] bytes Pointer to receive the size in bytes, may be NULL.
 * @param [in] library Input hip library handle.
 * @param [in] name Name of the global symbol to look up.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidResourceHandle
 * @retval #hipErrorNotFound
 * @retval #hipErrorInvalidSymbol
 *
 * Returns the device pointer and size of the named global symbol within the
 * library's code object. Mirrors CUDA's `cuLibraryGetGlobal` /
 * `cudaLibraryGetGlobal`. Either `dptr` or `bytes` (but not both) may be NULL.
 */
hipError_t hipLibraryGetGlobal(void** dptr, size_t* bytes, hipLibrary_t library, const char* name);

/**
 * @brief Get host pointer to a `__managed__` variable defined in a library.
 *
 * @param [out] dptr Pointer to receive the managed host pointer, may be NULL.
 * @param [out] bytes Pointer to receive the size in bytes, may be NULL.
 * @param [in] library Input hip library handle.
 * @param [in] name Name of the managed symbol to look up.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidResourceHandle
 * @retval #hipErrorNotFound
 *
 * Returns the host-accessible managed pointer and size of the named managed
 * symbol within the library's code object. Mirrors CUDA's
 * `cuLibraryGetManaged` / `cudaLibraryGetManaged`. Either `dptr` or `bytes`
 * (but not both) may be NULL. Returns #hipErrorNotFound if the symbol does
 * not exist or is not a `__managed__` variable.
 */
hipError_t hipLibraryGetManaged(void** dptr, size_t* bytes, hipLibrary_t library, const char* name);

/**
 * @brief Get the module handle backing a library.
 *
 * @param [out] pMod Pointer to receive the module handle.
 * @param [in] library Input hip library handle to retrieve module from.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidResourceHandle
 * @retval #hipErrorNotFound
 *
 * Returns the hipModule_t that @p library was loaded into, so a library can be
 * consumed by the module-based APIs
 *
 * @note The returned module is owned by @p library and stays valid until hipLibraryUnload(). Do not
 * release it with hipModuleUnload(), which returns #hipErrorNotPermitted for such a handle.
 *
 * @see hipLibraryLoadData, hipLibraryLoadFromFile, hipLibraryUnload, hipModuleGetFunction,
 * hipModuleUnload
 */
hipError_t hipLibraryGetModule(hipModule_t* pMod, hipLibrary_t library);

/**
 * @brief Retrieve kernel handles within a library
 *
 * @param [out] kernels Buffer for kernel handles
 * @param [in] numKernels Maximum number of kernel handles to return to buffer
 * @param [in] library Library handle to query from
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipLibraryEnumerateKernels(hipKernel_t* kernels, unsigned int numKernels,
                                      hipLibrary_t library);

/**
 * @brief Returns a Library Handle
 *
 * @param [out] library Returned Library handle
 * @param [in] kernel Kernel to retrieve library Handle
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipKernelGetLibrary(hipLibrary_t* library, hipKernel_t kernel);

/**
 * @brief Returns a Kernel Name
 *
 * @param [out] name Returned Kernel Name
 * @param [in] kernel Kernel handle to retrieve name
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipKernelGetName(const char** name, hipKernel_t kernel);

/**
 * @brief Returns the offset and size of a kernel parameter
 *
 * @param [in] kernel Kernel handle to retrieve parameter info
 * @param [in] paramIndex Index of the parameter
 * @param [out] paramOffset returns the offset of the parameter
 * @param [out] paramSize Optionally returns the size of the parameter
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipKernelGetParamInfo(hipKernel_t kernel, size_t paramIndex, size_t* paramOffset,
                                 size_t* paramSize);

/**
 * @brief Find out attributes for a given function.
 *
 * @param [out] attr Attributes of funtion
 * @param [in] func Pointer to the function handle
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidDeviceFunction
 *
 * @ingroup Execution
 */
hipError_t hipFuncGetAttributes(struct hipFuncAttributes* attr, const void* func);

/**
 * @brief Find out a specific attribute for a given function.
 *
 * @param [out] value Pointer to the value
 * @param [in] attrib Attributes of the given funtion
 * @param [in] hfunc Function to get attributes from
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidDeviceFunction
 *
 * @ingroup Execution
 */
hipError_t hipFuncGetAttribute(int* value, hipFunction_attribute attrib, hipFunction_t hfunc);

/**
 * @brief Gets pointer to device entry function that matches entry function symbolPtr.
 *
 * @param [out] functionPtr Device entry function
 * @param [in] symbolPtr Pointer to device entry function to search for
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDeviceFunction
 */
hipError_t hipGetFuncBySymbol(hipFunction_t* functionPtr, const void* symbolPtr);

/**
 * @brief Gets function pointer of a requested HIP API
 *
 * @param [in] symbol The API base name
 * @param [out] funcPtr Pointer to the requested function
 * @param [in] flags Flags for the search
 * @param [out] driverStatus Optional returned status of the search
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGetDriverEntryPoint(const char* symbol, void** funcPtr, unsigned long long flags,
                                  hipDriverEntryPointQueryResult* driverStatus);

/**
 * @brief returns the handle of the texture reference with the name from the module.
 *
 * @param [out] texRef Pointer of texture reference
 * @param [in] hmod Module
 * @param [in] name Pointer of name of texture reference
 *
 * @retval #hipSuccess
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorNotFound
 * @retval #hipErrorInvalidValue
 */
hipError_t hipModuleGetTexRef(textureReference** texRef, hipModule_t hmod, const char* name);

/**
 * @brief builds module from code object data which resides in host memory.
 *
 * @param [out] module Retuned module
 * @param [in] image The pointer to the location of data
 *
 * @retval #hipSuccess
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorOutOfMemory
 *
 * The "image" is a pointer to the location of code object data. This data can be either
 * a single code object or a fat binary (fatbin), which serves as the entry point for loading and
 * launching device-specific kernel executions.
 *
 * By default, the following command generates a fatbin:
 *
 * "amdclang++ -O3 -c --offload-device-only --offload-arch=<GPU_ARCH> <input_file> -o <output_file>"
 *
 * For more details, refer to:
 * <a
 * href= "https://rocm.docs.amd.com/projects/HIP/en/latest/how-to/kernel_language_cpp_support.html#kernel-compilation">
 * Kernel Compilation</a> in the HIP kernel language C++ support, or
 * <a
 * href="https://rocm.docs.amd.com/projects/HIP/en/latest/how-to/hip_rtc.html">HIP runtime compilation (HIP RTC)</a>.
 */
hipError_t hipModuleLoadData(hipModule_t* module, const void* image);

/**
 * @brief builds module from code object which resides in host memory. Image is pointer to that
 * location. Options are not used. hipModuleLoadData is called.
 *
 * @param [out] module Retuned module
 * @param [in] image The pointer to the location of data
 * @param [in] numOptions Number of options
 * @param [in] options Options for JIT
 * @param [in] optionValues Option values for JIT
 *
 * @retval #hipSuccess
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorOutOfMemory
 */
hipError_t hipModuleLoadDataEx(hipModule_t* module, const void* image, unsigned int numOptions,
                               hipJitOption* options, void** optionValues);

/**
 * @brief Adds bitcode data to be linked with options.
 *
 * @param [in] state hip link state
 * @param [in] type Type of the input data or bitcode
 * @param [in] data Input data which is null terminated
 * @param [in] size Size of the input data
 * @param [in] name Optional name for this input
 * @param [in] numOptions Size of the options
 * @param [in] options Array of options applied to this input
 * @param [in] optionValues Array of option values cast to void*
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidHandle
 * @retval #hipErrorInvalidConfiguration
 *
 * If adding the file fails, it will
 *
 * @see hipError_t
 */
hipError_t hipLinkAddData(hipLinkState_t state, hipJitInputType type, void* data, size_t size,
                          const char* name, unsigned int numOptions, hipJitOption* options,
                          void** optionValues);

/**
 * @brief Adds a file with bitcode to be linked with options.
 *
 * @param [in] state hip link state
 * @param [in] type Type of the input data or bitcode
 * @param [in] path Path to the input file where bitcode is present
 * @param [in] numOptions Size of the options
 * @param [in] options Array of options applied to this input
 * @param [in] optionValues Array of option values cast to void*
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidConfiguration
 *
 * If adding the file fails, it will
 *
 * @see hipError_t
 */
hipError_t hipLinkAddFile(hipLinkState_t state, hipJitInputType type, const char* path,
                          unsigned int numOptions, hipJitOption* options, void** optionValues);

/**
 * @brief Completes the linking of the given program.
 *
 * @param [in] state hip link state
 * @param [out] hipBinOut Upon success, points to the output binary
 * @param [out] sizeOut Size of the binary is stored (optional)
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidConfiguration
 *
 * If adding the data fails, it will
 *
 * @see hipError_t
 */
hipError_t hipLinkComplete(hipLinkState_t state, void** hipBinOut, size_t* sizeOut);

/**
 * @brief Creates a linker instance with options.
 *
 * @param [in] numOptions Number of options
 * @param [in] options Array of options
 * @param [in] optionValues Array of option values cast to void*
 * @param [out] stateOut hip link state created upon success
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidConfiguration
 *
 * @see hipSuccess
 */
hipError_t hipLinkCreate(unsigned int numOptions, hipJitOption* options, void** optionValues,
                         hipLinkState_t* stateOut);

/**
 * @brief Deletes the linker instance.
 *
 * @param [in] state link state instance
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * @see hipSuccess
 */
hipError_t hipLinkDestroy(hipLinkState_t state);

/**
 * @brief launches kernel f with launch parameters and shared memory on stream with arguments passed
 * to kernelparams or extra
 *
 * @param [in] f Kernel to launch.
 * @param [in] gridDimX X grid dimension specified as multiple of blockDimX.
 * @param [in] gridDimY Y grid dimension specified as multiple of blockDimY.
 * @param [in] gridDimZ Z grid dimension specified as multiple of blockDimZ.
 * @param [in] blockDimX X block dimensions specified in work-items
 * @param [in] blockDimY Y grid dimension specified in work-items
 * @param [in] blockDimZ Z grid dimension specified in work-items
 * @param [in] sharedMemBytes Amount of dynamic shared memory to allocate for this kernel. The
 * HIP-Clang compiler provides support for extern shared declarations.
 * @param [in] stream Stream where the kernel should be dispatched. May be 0, in which case th
 * default stream is used with associated synchronization rules.
 * @param [in] kernelParams Kernel parameters to launch
 * @param [in] extra Pointer to kernel arguments. These are passed directly to the kernel and must
 * be in the memory layout and alignment expected by the kernel. All passed arguments must be
 * naturally aligned according to their type. The memory address of each argument should be a
 * multiple of its size in bytes. Please refer to hip_porting_driver_api.md for sample usage.
 *
 * @retval #hipSuccess
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorInvalidValue
 *
 * Please note, HIP does not support kernel launch with total work items defined in dimension with
 * size gridDim x blockDim >= 2^32. So gridDim.x * blockDim.x, gridDim.y * blockDim.y
 * and gridDim.z * blockDim.z are always less than 2^32.
 *
 * @ingroup Execution
 */
hipError_t hipModuleLaunchKernel(hipFunction_t f, unsigned int gridDimX, unsigned int gridDimY,
                                 unsigned int gridDimZ, unsigned int blockDimX,
                                 unsigned int blockDimY, unsigned int blockDimZ,
                                 unsigned int sharedMemBytes, hipStream_t stream,
                                 void** kernelParams, void** extra);

/**
 * @defgroup ModuleCooperativeG Cooperative groups kernel launch of Module management.
 * @{
 * @ingroup Module
 */
/**
 * @brief launches kernel f with launch parameters and shared memory on stream with arguments passed
 * to kernelParams, where thread blocks can cooperate and synchronize as they execute
 *
 * @param [in] f Kernel to launch.
 * @param [in] gridDimX X grid dimension specified as multiple of blockDimX.
 * @param [in] gridDimY Y grid dimension specified as multiple of blockDimY.
 * @param [in] gridDimZ Z grid dimension specified as multiple of blockDimZ.
 * @param [in] blockDimX X block dimension specified in work-items.
 * @param [in] blockDimY Y block dimension specified in work-items.
 * @param [in] blockDimZ Z block dimension specified in work-items.
 * @param [in] sharedMemBytes Amount of dynamic shared memory to allocate for this kernel. The
 * HIP-Clang compiler provides support for extern shared declarations.
 * @param [in] stream Stream where the kernel should be dispatched. May be 0, in which case the
 * default stream is used with associated synchronization rules.
 * @param [in] kernelParams A list of kernel arguments.
 *
 * @retval #hipSuccess
 * @retval #hipErrorDeinitialized
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorInvalidContext
 * @retval #hipErrorInvalidHandle
 * @retval #hipErrorInvalidImage
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidConfiguration
 * @retval #hipErrorLaunchFailure
 * @retval #hipErrorLaunchOutOfResources
 * @retval #hipErrorLaunchTimeOut
 * @retval #hipErrorCooperativeLaunchTooLarge
 * @retval #hipErrorSharedObjectInitFailed
 *
 * Please note, HIP does not support kernel launch with total work items defined in dimension with
 * size \f$ gridDim \cdot blockDim \geq 2^{32} \f$.
 */
hipError_t hipModuleLaunchCooperativeKernel(hipFunction_t f, unsigned int gridDimX,
                                            unsigned int gridDimY, unsigned int gridDimZ,
                                            unsigned int blockDimX, unsigned int blockDimY,
                                            unsigned int blockDimZ, unsigned int sharedMemBytes,
                                            hipStream_t stream, void** kernelParams);

/**
 * @brief Launches kernels on multiple devices where thread blocks can cooperate and synchronize as
 * they execute.
 *
 * @param [in] launchParamsList List of launch parameters, one per device.
 * @param [in] numDevices Size of the launchParamsList array.
 * @param [in] flags Flags to control launch behavior.
 *
 * @retval #hipSuccess
 * @retval #hipErrorDeinitialized
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorInvalidContext
 * @retval #hipErrorInvalidHandle
 * @retval #hipErrorInvalidImage
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidConfiguration
 * @retval #hipErrorInvalidResourceHandle
 * @retval #hipErrorLaunchFailure
 * @retval #hipErrorLaunchOutOfResources
 * @retval #hipErrorLaunchTimeOut
 * @retval #hipErrorCooperativeLaunchTooLarge
 * @retval #hipErrorSharedObjectInitFailed
 */
hipError_t hipModuleLaunchCooperativeKernelMultiDevice(hipFunctionLaunchParams* launchParamsList,
                                                       unsigned int numDevices, unsigned int flags);

/**
 * @brief Launches kernel f with launch parameters and shared memory on stream with arguments passed
 * to kernelparams or extra, where thread blocks can cooperate and synchronize as they execute.
 *
 * @param [in] f - Kernel to launch.
 * @param [in] gridDim - Grid dimensions specified as multiple of blockDim.
 * @param [in] blockDimX - Block dimensions specified in work-items
 * @param [in] kernelParams - Pointer of arguments passed to the kernel. If the kernel has multiple
 * parameters, 'kernelParams' should be array of pointers, each points the corresponding argument.
 * @param [in] sharedMemBytes - Amount of dynamic shared memory to allocate for this kernel. The
 * HIP-Clang compiler provides support for extern shared declarations.
 * @param [in] stream - Stream where the kernel should be dispatched. May be 0, in which case th
 * default stream is used with associated synchronization rules.
 *
 * @retval #hipSuccess
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorCooperativeLaunchTooLarge
 *
 * Please note, HIP does not support kernel launch with total work items defined in dimension with
 * size \f$ gridDim \cdot blockDim \geq 2^{32} \f$.
 */
hipError_t hipLaunchCooperativeKernel(const void* f, dim3 gridDim, dim3 blockDimX,
                                      void** kernelParams, unsigned int sharedMemBytes,
                                      hipStream_t stream);

/**
 * @brief Launches kernels on multiple devices where thread blocks can cooperate and synchronize as
 * they execute.
 *
 * @param [in] launchParamsList List of launch parameters, one per device.
 * @param [in] numDevices Size of the launchParamsList array.
 * @param [in] flags Flags to control launch behavior.
 *
 * @retval #hipSuccess
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorCooperativeLaunchTooLarge
 */
hipError_t hipLaunchCooperativeKernelMultiDevice(hipLaunchParams* launchParamsList, int numDevices,
                                                 unsigned int flags);

/**
 * @}
 */

/**
 * @brief Launches kernels on multiple devices and guarantees all specified kernels are dispatched
 * on respective streams before enqueuing any other work on the specified streams from any other
 * threads
 *
 * @param [in] launchParamsList List of launch parameters, one per device.
 * @param [in] numDevices Size of the launchParamsList array.
 * @param [in] flags Flags to control launch behavior.
 *
 * @retval #hipSuccess
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorInvalidValue
 *
 * @ingroup Execution
 */
hipError_t hipExtLaunchMultiKernelMultiDevice(hipLaunchParams* launchParamsList, int numDevices,
                                              unsigned int flags);

/**
 * @brief Launches a HIP kernel using a generic function pointer and the specified configuration.
 *
 * @param [in] config Pointer to the kernel launch configuration structure.
 * @param [in] fPtr Pointer to the device kernel function.
 * @param [in] args Array of pointers to the kernel arguments.
 *
 * @returns #hipSuccess if the kernel is launched successfully, otherwise an appropriate error code.
 *
 * This function is equivalent to hipLaunchKernelEx but accepts the kernel as a generic function
 * pointer.
 *
 * @ingroup Execution
 */
hipError_t hipLaunchKernelExC(const hipLaunchConfig_t* config, const void* fPtr, void** args);

/**
 * @brief Launches a HIP kernel using the driver API with the specified configuration.
 *
 * @param [in] config Pointer to the kernel launch configuration structure.
 * @param [in] f HIP function object representing the device kernel to be launched.
 * @param [in] params Array of pointers to the kernel parameters.
 * @param [in] extra Array of pointers for additional launch parameters or extra configuration data.
 *
 * @returns #hipSuccess if the kernel is launched successfully, otherwise an appropriate error code.
 *
 * This function dispatches the device kernel represented by a HIP function object.
 * It passes both the kernel parameters and any extra configuration arguments to the kernel launch.
 *
 * @ingroup Execution
 */
hipError_t hipDrvLaunchKernelEx(const HIP_LAUNCH_CONFIG* config, hipFunction_t f, void** params,
                                void** extra);

/**
 * @brief Returns a handle for the address range requested.
 *
 * @param [out] handle Ptr to the handle where the fd or other types will be returned.
 * @param [in] dptr Device ptr for which we get the handle.
 * @param [in] size Size of the address range.
 * @param [in] handleType Type of the handle requested for the address range.
 * @param [in] flags Any flags set regarding the handle requested.
 *
 * @returns #hipSuccess if the kernel is launched successfully, otherwise an appropriate error code.
 *
 * This function returns a handle to a device pointer created using either hipMalloc set of APIs
 * or through hipMemAddressReserve (as long as the ptr is mapped).
 */
hipError_t hipMemGetHandleForAddressRange(void* handle, hipDeviceptr_t dptr, size_t size,
                                          hipMemRangeHandleType handleType,
                                          unsigned long long flags);

/**
 * @}
 */

/**
 * @defgroup Occupancy Occupancy
 * @{
 * @brief This section describes the occupancy functions of HIP runtime API.
 */
/**
 * @brief determine the grid and block sizes to achieves maximum occupancy for a kernel
 *
 * @param [out] gridSize minimum grid size for maximum potential occupancy
 * @param [out] blockSize block size for maximum potential occupancy
 * @param [in] f kernel function for which occupancy is calculated
 * @param [in] dynSharedMemPerBlk dynamic shared memory usage (in bytes) intended for each block
 * @param [in] blockSizeLimit the maximum block size for the kernel, use 0 for no limit
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * Please note, HIP does not support kernel launch with total work items defined in dimension with
 * size gridDim x blockDim >= 2^32.
 */
hipError_t hipModuleOccupancyMaxPotentialBlockSize(int* gridSize, int* blockSize, hipFunction_t f,
                                                   size_t dynSharedMemPerBlk, int blockSizeLimit);

/**
 * @brief determine the grid and block sizes to achieves maximum occupancy for a kernel
 *
 * @param [out] gridSize minimum grid size for maximum potential occupancy
 * @param [out] blockSize block size for maximum potential occupancy
 * @param [in] f kernel function for which occupancy is calculated
 * @param [in] dynSharedMemPerBlk dynamic shared memory usage (in bytes) intended for each block
 * @param [in] blockSizeLimit the maximum block size for the kernel, use 0 for no limit
 * @param [in] flags Extra flags for occupancy calculation (only default supported)
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * Please note, HIP does not support kernel launch with total work items defined in dimension with
 * size gridDim x blockDim >= 2^32.
 */
hipError_t hipModuleOccupancyMaxPotentialBlockSizeWithFlags(int* gridSize, int* blockSize,
                                                            hipFunction_t f,
                                                            size_t dynSharedMemPerBlk,
                                                            int blockSizeLimit, unsigned int flags);

/**
 * @brief Returns occupancy for a device function.
 *
 * @param [out] numBlocks Returned occupancy
 * @param [in] f Kernel function (hipFunction) for which occupancy is calculated
 * @param [in] blockSize Block size the kernel is intended to be launched with
 * @param [in] dynSharedMemPerBlk Dynamic shared memory usage (in bytes) intended for each block
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipModuleOccupancyMaxActiveBlocksPerMultiprocessor(int* numBlocks, hipFunction_t f,
                                                              int blockSize,
                                                              size_t dynSharedMemPerBlk);

/**
 * @brief Returns occupancy for a device function.
 *
 * @param [out] numBlocks Returned occupancy
 * @param [in] f Kernel function(hipFunction_t) for which occupancy is calculated
 * @param [in] blockSize Block size the kernel is intended to be launched with
 * @param [in] dynSharedMemPerBlk Dynamic shared memory usage (in bytes) intended for each block
 * @param [in] flags Extra flags for occupancy calculation (only default supported)
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipModuleOccupancyMaxActiveBlocksPerMultiprocessorWithFlags(int* numBlocks,
                                                                       hipFunction_t f,
                                                                       int blockSize,
                                                                       size_t dynSharedMemPerBlk,
                                                                       unsigned int flags);

/**
 * @brief Returns occupancy for a device function.
 *
 * @param [out] numBlocks Returned occupancy
 * @param [in] f Kernel function for which occupancy is calculated
 * @param [in] blockSize Block size the kernel is intended to be launched with
 * @param [in] dynSharedMemPerBlk Dynamic shared memory usage (in bytes) intended for each block
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDeviceFunction
 * @retval #hipErrorInvalidValue
 */
hipError_t hipOccupancyMaxActiveBlocksPerMultiprocessor(int* numBlocks, const void* f,
                                                        int blockSize, size_t dynSharedMemPerBlk);

/**
 * @brief Returns occupancy for a device function.
 *
 * @param [out] numBlocks Returned occupancy
 * @param [in] f Kernel function for which occupancy is calculated
 * @param [in] blockSize Block size the kernel is intended to be launched with
 * @param [in] dynSharedMemPerBlk Dynamic shared memory usage (in bytes) intended for each block
 * @param [in] flags Extra flags for occupancy calculation (currently ignored)
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDeviceFunction
 * @retval #hipErrorInvalidValue
 */
hipError_t hipOccupancyMaxActiveBlocksPerMultiprocessorWithFlags(
    int* numBlocks, const void* f, int blockSize, size_t dynSharedMemPerBlk,
    unsigned int flags __dparm(hipOccupancyDefault));

/**
 * @brief determine the grid and block sizes to achieves maximum occupancy for a kernel
 *
 * @param [out] gridSize minimum grid size for maximum potential occupancy
 * @param [out] blockSize block size for maximum potential occupancy
 * @param [in] f kernel function for which occupancy is calculated
 * @param [in] dynSharedMemPerBlk dynamic shared memory usage (in bytes) intended for each block
 * @param [in] blockSizeLimit the maximum block size for the kernel, use 0 for no limit
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * Please note, HIP does not support kernel launch with total work items defined in dimension with
 * size gridDim x blockDim >= 2^32.
 */
hipError_t hipOccupancyMaxPotentialBlockSize(int* gridSize, int* blockSize, const void* f,
                                             size_t dynSharedMemPerBlk, int blockSizeLimit);

/**
 * @brief Returns dynamic shared memory available per block when launching numBlocks blocks on SM.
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
 * Returns in \p *dynamicSmemSize the maximum size of dynamic shared memory to allow numBlocks blocks
 * per SM.
 */
hipError_t hipOccupancyAvailableDynamicSMemPerBlock(size_t* dynamicSmemSize, const void* f,
                                                    int numBlocks, int blockSize);

/**
 * @brief determines the amount of active kernel clusters can co-exist at the same time in a device
 *
 * @param [out] numClusters the amount of clusters
 * @param [in] f kernel function for which occupancy is calculated
 * @param [in] config pointer to the kernel launch configuration structure
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDeviceFunction
 * @retval #hipErrorInvalidClusterSize
 * @retval #hipErrorInvalidValue
 */
hipError_t hipOccupancyMaxActiveClusters(int* numClusters, const void* f,
                                         const hipLaunchConfig_t* config);

/**
 * @brief returns the maximum cluster size (in number of blocks) that can run on the device
 *
 * @param [out] clusterSize the maximum cluster size
 * @param [in] f kernel function for which occupancy is calculated
 * @param [in] config pointer to the kernel launch configuration structure
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDeviceFunction
 * @retval #hipErrorInvalidClusterSize
 * @retval #hipErrorInvalidValue
 */
hipError_t hipOccupancyMaxPotentialClusterSize(int* clusterSize, const void* f,
                                               const hipLaunchConfig_t* config);

/**
 * @}
 */

/**
 * @defgroup Profiler Profiler Control [Deprecated]
 * @{
 * @brief This section describes the profiler control functions of HIP runtime API.
 *
 * @warning The cudaProfilerInitialize API format for "configFile" is not supported.
 */
/**
 * @brief Start recording of profiling information When using this API, start the profiler with
 * profiling disabled. (--startdisabled) [Deprecated]
 *
 * @retval #hipErrorNotSupported
 *
 * @warning This API is deprecated: use roctracer/rocTX instead.
 */
HIP_DEPRECATED("use roctracer/rocTX instead")
hipError_t hipProfilerStart(void);

/**
 * @brief Stop recording of profiling information When using this API, start the profiler with
 * profiling disabled. (--startdisabled) [Deprecated]
 *
 * @retval #hipErrorNotSupported
 *
 * @warning This API is deprecated: use roctracer/rocTX instead.
 */
HIP_DEPRECATED("use roctracer/rocTX instead")
hipError_t hipProfilerStop(void);

/**
 * @}
 */

/**
 * @defgroup Clang Launch API to support the triple-chevron syntax
 * @{
 * @brief This section describes the API to support the triple-chevron syntax.
 */
/**
 * @brief Configure a kernel launch.
 *
 * @param [in] gridDim grid dimension specified as multiple of blockDim.
 * @param [in] blockDim block dimensions specified in work-items
 * @param [in] sharedMem Amount of dynamic shared memory to allocate for this kernel. The HIP-Clang
 * compiler provides support for extern shared declarations.
 * @param [in] stream Stream where the kernel should be dispatched. May be 0, in which case the
 * default stream is used with associated synchronization rules.
 *
 * @retval #hipSuccess
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorInvalidValue
 *
 * Please note, HIP does not support kernel launch with total work items defined in dimension with
 * size gridDim x blockDim >= 2^32.
 */
hipError_t hipConfigureCall(dim3 gridDim, dim3 blockDim, size_t sharedMem __dparm(0),
                            hipStream_t stream __dparm(0));

/**
 * @brief Set a kernel argument.
 *
 * @param [in] arg Pointer the argument in host memory.
 * @param [in] size Size of the argument.
 * @param [in] offset Offset of the argument on the argument stack.
 *
 * @retval #hipSuccess
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorInvalidValue
 */
hipError_t hipSetupArgument(const void* arg, size_t size, size_t offset);

/**
 * @brief Launch a kernel.
 *
 * @param [in] func Kernel to launch.
 *
 * @retval #hipSuccess
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorInvalidValue
 */
hipError_t hipLaunchByPtr(const void* func);

/**
 * @brief Push configuration of a kernel launch.
 *
 * @param [in] gridDim grid dimension specified as multiple of blockDim.
 * @param [in] blockDim block dimensions specified in work-items
 * @param [in] sharedMem Amount of dynamic shared memory to allocate for this kernel. The HIP-Clang
 * compiler provides support for extern shared declarations.
 * @param [in] stream Stream where the kernel should be dispatched. May be 0, in which case the
 * default stream is used with associated synchronization rules.
 *
 * @retval #hipSuccess
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorInvalidValue
 *
 * Please note, HIP does not support kernel launch with total work items defined in dimension with
 * size gridDim x blockDim >= 2^32.
 */
hipError_t __hipPushCallConfiguration(dim3 gridDim, dim3 blockDim, size_t sharedMem __dparm(0),
                                      hipStream_t stream __dparm(0));

/**
 * @brief Pop configuration of a kernel launch.
 *
 * @param [out] gridDim grid dimension specified as multiple of blockDim.
 * @param [out] blockDim block dimensions specified in work-items
 * @param [out] sharedMem Amount of dynamic shared memory to allocate for this kernel. The HIP-Clang
 * compiler provides support for extern shared declarations.
 * @param [out] stream Stream where the kernel should be dispatched. May be 0, in which case the
 * default stream is used with associated synchronization rules.
 *
 * @retval #hipSuccess
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorInvalidValue
 *
 * Please note, HIP does not support kernel launch with total work items defined in dimension with
 * size gridDim x blockDim >= 2^32.
 *
 * Please note, HIP does not support kernel launch with total work items defined in dimension with
 * size gridDim x blockDim >= 2^32.
 */
hipError_t __hipPopCallConfiguration(dim3* gridDim, dim3* blockDim, size_t* sharedMem,
                                     hipStream_t* stream);

/**
 * @brief C compliant kernel launch API
 *
 * @param [in] function_address - Kernel stub function pointer.
 * @param [in] numBlocks - Number of blocks.
 * @param [in] dimBlocks - Dimension of a block
 * @param [in] args - Pointer of arguments passed to the kernel. If the kernel has multiple
 * parameters, 'args' should be array of pointers, each points the corresponding argument.
 * @param [in] sharedMemBytes - Amount of dynamic shared memory to allocate for this kernel. The
 * HIP-Clang compiler provides support for extern shared declarations.
 * @param [in] stream - Stream where the kernel should be dispatched. May be 0, in which case th
 * default stream is used with associated synchronization rules.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipLaunchKernel(const void* function_address, dim3 numBlocks, dim3 dimBlocks,
                           void** args, size_t sharedMemBytes __dparm(0),
                           hipStream_t stream __dparm(0));

/**
 * @brief Enqueues a host function call in a stream.
 *
 * @param [in] stream - The stream to enqueue work in.
 * @param [in] fn - The function to call once enqueued preceeding operations are complete.
 * @param [in] userData - User-specified data to be passed to the function.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidResourceHandle
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 *
 * The host function to call in this API will be executed after the preceding operations in
 * the stream are complete. The function is a blocking operation that blocks operations in the
 * stream that follow it, until the function is returned.
 * Event synchronization and internal callback functions make sure enqueued operations will
 * execute in order, in the stream.
 *
 * The host function must not make any HIP API calls. The host function is non-reentrant. It must
 * not perform sychronization with any operation that may depend on other processing execution
 * but is not enqueued to run earlier in the stream.
 *
 * Host functions that are enqueued respectively in different non-blocking streams can run
 * concurrently.
 *
 * @warning This API is marked as beta, meaning, while this is feature complete, it is still open to
 * changes and may have outstanding issues.
 */
hipError_t hipLaunchHostFunc(hipStream_t stream, hipHostFn_t fn, void* userData);

/**
 * @brief Copies memory for 2D arrays.
 *
 * @param pCopy - Parameters for the memory copy
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipDrvMemcpy2DUnaligned(const hip_Memcpy2D* pCopy);

/**
 * @brief Launches kernel from the pointer address, with arguments and shared memory on stream.
 *
 * @param [in] function_address - Pointer to the Kernel to launch.
 * @param [in] numBlocks - Number of blocks.
 * @param [in] dimBlocks - Dimension of a block.
 * @param [in] args - Pointer of arguments passed to the kernel. If the kernel has multiple
 * parameters, 'args' should be array of pointers, each points the corresponding argument.
 * @param [in] sharedMemBytes - Amount of dynamic shared memory to allocate for this kernel.
 * HIP-Clang compiler provides support for extern shared declarations.
 * @param [in] stream - Stream where the kernel should be dispatched. May be 0, in which case the
 * default stream is used with associated synchronization rules.
 * @param [in] startEvent - If non-null, specified event will be updated to track the start time of
 * the kernel launch. The event must be created before calling this API.
 * @param [in] stopEvent - If non-null, specified event will be updated to track the stop time of
 * the kernel launch. The event must be created before calling this API.
 * @param [in] flags - The value of hipExtAnyOrderLaunch, signifies if kernel can be launched in any
 * order.
 *
 * @retval #hipSuccess
 * @retval #hipErrorNotInitialized
 * @retval #hipErrorInvalidValue
 */
hipError_t hipExtLaunchKernel(const void* function_address, dim3 numBlocks, dim3 dimBlocks,
                              void** args, size_t sharedMemBytes, hipStream_t stream,
                              hipEvent_t startEvent, hipEvent_t stopEvent, int flags);

/**
 * @}
 */

/**
 * @defgroup Texture Texture Management
 * @{
 * @brief This section describes the texture management functions of HIP runtime API.
 */
/**
 * @brief Creates a texture object.
 *
 * @param [out] pTexObject pointer to the texture object to create
 * @param [in] pResDesc pointer to resource descriptor
 * @param [in] pTexDesc pointer to texture descriptor
 * @param [in] pResViewDesc pointer to resource view descriptor
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 * @retval #hipErrorOutOfMemory
 *
 * @note 3D linear filter isn't supported on GFX90A boards, on which the API @p
 * hipCreateTextureObject will return hipErrorNotSupported.
 */
hipError_t hipCreateTextureObject(hipTextureObject_t* pTexObject, const hipResourceDesc* pResDesc,
                                  const hipTextureDesc* pTexDesc,
                                  const struct hipResourceViewDesc* pResViewDesc);

/**
 * @brief Destroys a texture object.
 *
 * @param [in] textureObject texture object to destroy
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipDestroyTextureObject(hipTextureObject_t textureObject);

/**
 * @brief Gets the channel descriptor in an array.
 *
 * @param [in] desc pointer to channel format descriptor
 * @param [out] array memory array on the device
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGetChannelDesc(hipChannelFormatDesc* desc, hipArray_const_t array);

/**
 * @brief Gets resource descriptor for the texture object.
 *
 * @param [out] pResDesc pointer to resource descriptor
 * @param [in] textureObject texture object
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGetTextureObjectResourceDesc(hipResourceDesc* pResDesc,
                                           hipTextureObject_t textureObject);

/**
 * @brief Gets resource view descriptor for the texture object.
 *
 * @param [out] pResViewDesc pointer to resource view descriptor
 * @param [in] textureObject texture object
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGetTextureObjectResourceViewDesc(struct hipResourceViewDesc* pResViewDesc,
                                               hipTextureObject_t textureObject);

/**
 * @brief Gets texture descriptor for the texture object.
 *
 * @param [out] pTexDesc pointer to texture descriptor
 * @param [in] textureObject texture object
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGetTextureObjectTextureDesc(hipTextureDesc* pTexDesc,
                                          hipTextureObject_t textureObject);

/**
 * @brief Creates a texture object.
 *
 * @param [out] pTexObject pointer to texture object to create
 * @param [in] pResDesc pointer to resource descriptor
 * @param [in] pTexDesc pointer to texture descriptor
 * @param [in] pResViewDesc pointer to resource view descriptor
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipTexObjectCreate(hipTextureObject_t* pTexObject, const HIP_RESOURCE_DESC* pResDesc,
                              const HIP_TEXTURE_DESC* pTexDesc,
                              const HIP_RESOURCE_VIEW_DESC* pResViewDesc);

/**
 * @brief Destroys a texture object.
 *
 * @param [in] texObject texture object to destroy
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipTexObjectDestroy(hipTextureObject_t texObject);

/**
 * @brief Gets resource descriptor of a texture object.
 *
 * @param [out] pResDesc pointer to resource descriptor
 * @param [in] texObject texture object
 *
 * @retval #hipSuccess
 * @retval #hipErrorNotSupported
 * @retval #hipErrorInvalidValue
 */
hipError_t hipTexObjectGetResourceDesc(HIP_RESOURCE_DESC* pResDesc, hipTextureObject_t texObject);

/**
 * @brief Gets resource view descriptor of a texture object.
 *
 * @param [out] pResViewDesc pointer to resource view descriptor
 * @param [in] texObject texture object
 *
 * @retval #hipSuccess
 * @retval #hipErrorNotSupported
 * @retval #hipErrorInvalidValue
 */
hipError_t hipTexObjectGetResourceViewDesc(HIP_RESOURCE_VIEW_DESC* pResViewDesc,
                                           hipTextureObject_t texObject);

/**
 * @brief Gets texture descriptor of a texture object.
 *
 * @param [out] pTexDesc pointer to texture descriptor
 * @param [in] texObject texture object
 *
 * @retval #hipSuccess
 * @retval #hipErrorNotSupported
 * @retval #hipErrorInvalidValue
 */
hipError_t hipTexObjectGetTextureDesc(HIP_TEXTURE_DESC* pTexDesc, hipTextureObject_t texObject);

/**
 * @brief Allocate a mipmapped array on the device.
 *
 * @param [out] mipmappedArray - Pointer to allocated mipmapped array in device memory
 * @param [in] desc - Requested channel format
 * @param [in] extent - Requested allocation size (width field in elements)
 * @param [in] numLevels - Number of mipmap levels to allocate
 * @param [in] flags - Flags for extensions
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorMemoryAllocation
 *
 * @note This API is implemented on Linux and is under development on Microsoft Windows.
 */
hipError_t hipMallocMipmappedArray(hipMipmappedArray_t* mipmappedArray,
                                   const struct hipChannelFormatDesc* desc, struct hipExtent extent,
                                   unsigned int numLevels, unsigned int flags __dparm(0));

/**
 * @brief Frees a mipmapped array on the device.
 *
 * @param [in] mipmappedArray - Pointer to mipmapped array to free
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * @note This API is implemented on Linux and is under development on Microsoft Windows.
 */
hipError_t hipFreeMipmappedArray(hipMipmappedArray_t mipmappedArray);

/**
 * @brief Gets a mipmap level of a HIP mipmapped array.
 *
 * @param [out] levelArray - Returned mipmap level HIP array
 * @param [in] mipmappedArray - HIP mipmapped array
 * @param [in] level - Mipmap level
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * @note This API is implemented on Linux and is under development on Microsoft Windows.
 */
hipError_t hipGetMipmappedArrayLevel(hipArray_t* levelArray,
                                     hipMipmappedArray_const_t mipmappedArray, unsigned int level);

/**
 * @brief Create a mipmapped array.
 *
 * @param [out] pHandle pointer to mipmapped array
 * @param [in] pMipmappedArrayDesc mipmapped array descriptor
 * @param [in] numMipmapLevels mipmap level
 *
 * @retval #hipSuccess
 * @retval #hipErrorNotSupported
 * @retval #hipErrorInvalidValue
 *
 * @note This API is implemented on Linux and is under development on Microsoft Windows.
 */
hipError_t hipMipmappedArrayCreate(hipMipmappedArray_t* pHandle,
                                   HIP_ARRAY3D_DESCRIPTOR* pMipmappedArrayDesc,
                                   unsigned int numMipmapLevels);

/**
 * @brief Destroy a mipmapped array.
 *
 * @param [out] hMipmappedArray pointer to mipmapped array to destroy
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * @note This API is implemented on Linux and is under development on Microsoft Windows.
 */
hipError_t hipMipmappedArrayDestroy(hipMipmappedArray_t hMipmappedArray);

/**
 * @brief Get a mipmapped array on a mipmapped level.
 *
 * @param [in] pLevelArray Pointer of array
 * @param [out] hMipMappedArray Pointer of mipmapped array on the requested mipmap level
 * @param [out] level Mipmap level
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * @note This API is implemented on Linux and is under development on Microsoft Windows.
 */
hipError_t hipMipmappedArrayGetLevel(hipArray_t* pLevelArray, hipMipmappedArray_t hMipMappedArray,
                                     unsigned int level);

/**
 * @defgroup TextureD Texture Management [Deprecated]
 * @{
 * @brief This section describes the deprecated texture management functions of HIP runtime API.
 *
 * @ingroup Texture
 */
/**
 * @brief Binds a mipmapped array to a texture [Deprecated]
 *
 * @param [in] tex pointer to the texture reference to bind
 * @param [in] mipmappedArray memory mipmapped array on the device
 * @param [in] desc opointer to the channel format
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * @warning This API is deprecated.
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipBindTextureToMipmappedArray(const textureReference* tex,
                                          hipMipmappedArray_const_t mipmappedArray,
                                          const hipChannelFormatDesc* desc);

/**
 * @brief Gets the texture reference related with the symbol [Deprecated]
 *
 * @param [out] texref texture reference
 * @param [in] symbol pointer to the symbol related with the texture for the reference
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * @warning This API is deprecated.
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipGetTextureReference(const textureReference** texref, const void* symbol);

/**
 * @brief Gets the border color used by a texture reference [Deprecated]
 *
 * @param [out] pBorderColor Returned Type and Value of RGBA color.
 * @param [in] texRef Texture reference.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * @warning This API is deprecated.
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipTexRefGetBorderColor(float* pBorderColor, const textureReference* texRef);

/**
 * @brief Gets the array bound to a texture reference [Deprecated]
 *
 * @param [in] pArray Returned array.
 * @param [in] texRef texture reference.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * @warning This API is deprecated.
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipTexRefGetArray(hipArray_t* pArray, const textureReference* texRef);

/**
 * @brief Sets address mode for a texture reference [Deprecated]
 *
 * @param [in] texRef texture reference.
 * @param [in] dim Dimension of the texture.
 * @param [in] am Value of the texture address mode.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * @warning This API is deprecated.
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipTexRefSetAddressMode(textureReference* texRef, int dim,
                                   enum hipTextureAddressMode am);

/**
 * @brief Binds an array as a texture reference [Deprecated]
 *
 * @param [in] tex Pointer texture reference.
 * @param [in] array Array to bind.
 * @param [in] flags Flags should be set as HIP_TRSA_OVERRIDE_FORMAT, as a valid value.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * @warning This API is deprecated.
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipTexRefSetArray(textureReference* tex, hipArray_const_t array, unsigned int flags);

/**
 * @brief Set filter mode for a texture reference [Deprecated]
 *
 * @param [in] texRef Pointer texture reference.
 * @param [in] fm Value of texture filter mode.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * @warning This API is deprecated.
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipTexRefSetFilterMode(textureReference* texRef, enum hipTextureFilterMode fm);

/**
 * @brief Set flags for a texture reference [Deprecated]
 *
 * @param [in] texRef Pointer texture reference.
 * @param [in] Flags Value of flags.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * @warning This API is deprecated.
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipTexRefSetFlags(textureReference* texRef, unsigned int Flags);

/**
 * @brief Set format for a texture reference [Deprecated]
 *
 * @param [in] texRef Pointer texture reference.
 * @param [in] fmt Value of format.
 * @param [in] NumPackedComponents Number of components per array.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * @warning This API is deprecated.
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipTexRefSetFormat(textureReference* texRef, hipArray_Format fmt,
                              int NumPackedComponents);

/**
 * @brief Binds a memory area to a texture [Deprecated]
 *
 * @param [in] offset Offset in bytes.
 * @param [in] tex Texture to bind.
 * @param [in] devPtr Pointer of memory on the device.
 * @param [in] desc Pointer of channel format descriptor.
 * @param [in] size Size of memory in bites.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 *
 * @warning This API is deprecated.
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipBindTexture(size_t* offset, const textureReference* tex, const void* devPtr,
                          const hipChannelFormatDesc* desc, size_t size __dparm(UINT_MAX));

/**
 * @brief Binds a 2D memory area to a texture [Deprecated]
 *
 * @param [in] offset Offset in bytes.
 * @param [in] tex Texture to bind.
 * @param [in] devPtr Pointer of 2D memory area on the device.
 * @param [in] desc Pointer of channel format descriptor.
 * @param [in] width Width in texel units.
 * @param [in] height Height in texel units.
 * @param [in] pitch Pitch in bytes.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 *
 * @warning This API is deprecated.
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipBindTexture2D(size_t* offset, const textureReference* tex, const void* devPtr,
                            const hipChannelFormatDesc* desc, size_t width, size_t height,
                            size_t pitch);

/**
 * @brief Binds a memory area to a texture [Deprecated]
 *
 * @param [in] tex Pointer of texture reference.
 * @param [in] array Array to bind.
 * @param [in] desc Pointer of channel format descriptor.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 *
 * @warning This API is deprecated.
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipBindTextureToArray(const textureReference* tex, hipArray_const_t array,
                                 const hipChannelFormatDesc* desc);

/**
 * @brief Get the offset of the alignment in a texture [Deprecated]
 *
 * @param [in] offset Offset in bytes.
 * @param [in] texref Pointer of texture reference.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 *
 * @warning This API is deprecated.
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipGetTextureAlignmentOffset(size_t* offset, const textureReference* texref);

/**
 * @brief Unbinds a texture [Deprecated]
 *
 * @param [in] tex Texture to unbind.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 *
 * @warning This API is deprecated.
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipUnbindTexture(const textureReference* tex);

/**
 * @brief Gets the address for a texture reference [Deprecated]
 *
 * @param [out] dev_ptr Pointer of device address.
 * @param [in] texRef Pointer of texture reference.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 *
 * @warning This API is deprecated.
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipTexRefGetAddress(hipDeviceptr_t* dev_ptr, const textureReference* texRef);

/**
 * @brief Gets the address mode for a texture reference [Deprecated]
 *
 * @param [out] pam Pointer of address mode.
 * @param [in] texRef Pointer of texture reference.
 * @param [in] dim Dimension.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 *
 * @warning This API is deprecated.
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipTexRefGetAddressMode(enum hipTextureAddressMode* pam, const textureReference* texRef,
                                   int dim);

/**
 * @brief Gets filter mode for a texture reference [Deprecated]
 *
 * @param [out] pfm Pointer of filter mode.
 * @param [in] texRef Pointer of texture reference.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 *
 * @warning This API is deprecated.
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipTexRefGetFilterMode(enum hipTextureFilterMode* pfm, const textureReference* texRef);

/**
 * @brief Gets flags for a texture reference [Deprecated]
 *
 * @param [out] pFlags Pointer of flags.
 * @param [in] texRef Pointer of texture reference.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 *
 * @warning This API is deprecated.
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipTexRefGetFlags(unsigned int* pFlags, const textureReference* texRef);

/**
 * @brief Gets texture format for a texture reference [Deprecated]
 *
 * @param [out] pFormat Pointer of the format.
 * @param [out] pNumChannels Pointer of number of channels.
 * @param [in] texRef Pointer of texture reference.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 *
 * @warning This API is deprecated.
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipTexRefGetFormat(hipArray_Format* pFormat, int* pNumChannels,
                              const textureReference* texRef);

/**
 * @brief Gets the maximum anisotropy for a texture reference [Deprecated]
 *
 * @param [out] pmaxAnsio Pointer of the maximum anisotropy.
 * @param [in] texRef Pointer of texture reference.
 *
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 *
 * @warning This API is deprecated.
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipTexRefGetMaxAnisotropy(int* pmaxAnsio, const textureReference* texRef);

/**
 * @brief Gets the mipmap filter mode for a texture reference [Deprecated]
 *
 * @param [out] pfm Pointer of the mipmap filter mode.
 * @param [in] texRef Pointer of texture reference.
 *
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 *
 * @warning This API is deprecated.
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipTexRefGetMipmapFilterMode(enum hipTextureFilterMode* pfm,
                                        const textureReference* texRef);

/**
 * @brief Gets the mipmap level bias for a texture reference [Deprecated]
 *
 * @param [out] pbias Pointer of the mipmap level bias.
 * @param [in] texRef Pointer of texture reference.
 *
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 *
 * @warning This API is deprecated.
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipTexRefGetMipmapLevelBias(float* pbias, const textureReference* texRef);

/**
 * @brief Gets the minimum and maximum mipmap level clamps for a texture reference [Deprecated]
 *
 * @param [out] pminMipmapLevelClamp Pointer of the minimum mipmap level clamp.
 * @param [out] pmaxMipmapLevelClamp Pointer of the maximum mipmap level clamp.
 * @param [in] texRef Pointer of texture reference.
 *
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 *
 * @warning This API is deprecated.
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipTexRefGetMipmapLevelClamp(float* pminMipmapLevelClamp, float* pmaxMipmapLevelClamp,
                                        const textureReference* texRef);

/**
 * @brief Gets the mipmapped array bound to a texture reference [Deprecated]
 *
 * @param [out] pArray Pointer of the mipmapped array.
 * @param [in] texRef Pointer of texture reference.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 *
 * @warning This API is deprecated.
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipTexRefGetMipMappedArray(hipMipmappedArray_t* pArray, const textureReference* texRef);

/**
 * @brief Sets an bound address for a texture reference [Deprecated]
 *
 * @param [out] ByteOffset Pointer of the offset in bytes.
 * @param [in] texRef Pointer of texture reference.
 * @param [in] dptr Pointer of device address to bind.
 * @param [in] bytes Size in bytes.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * @warning This API is deprecated.
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipTexRefSetAddress(size_t* ByteOffset, textureReference* texRef, hipDeviceptr_t dptr,
                               size_t bytes);

/**
 * @brief Set a bind an address as a 2D texture reference [Deprecated]
 *
 * @param [in] texRef Pointer of texture reference.
 * @param [in] desc Pointer of array descriptor.
 * @param [in] dptr Pointer of device address to bind.
 * @param [in] Pitch Pitch in bytes.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 *
 * @warning This API is deprecated.
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipTexRefSetAddress2D(textureReference* texRef, const HIP_ARRAY_DESCRIPTOR* desc,
                                 hipDeviceptr_t dptr, size_t Pitch);

/**
 * @brief Sets the maximum anisotropy for a texture reference [Deprecated]
 *
 * @param [in] texRef Pointer of texture reference.
 * @param [out] maxAniso Value of the maximum anisotropy.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 *
 * @warning This API is deprecated.
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipTexRefSetMaxAnisotropy(textureReference* texRef, unsigned int maxAniso);

/**
 * @brief Sets border color for a texture reference [Deprecated]
 *
 * @param [in] texRef Pointer of texture reference.
 * @param [in] pBorderColor Pointer of border color.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 *
 * @warning This API is deprecated.
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipTexRefSetBorderColor(textureReference* texRef, float* pBorderColor);

/**
 * @brief Sets mipmap filter mode for a texture reference [Deprecated]
 *
 * @param [in] texRef Pointer of texture reference.
 * @param [in] fm Value of filter mode.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 *
 * @warning This API is deprecated.
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipTexRefSetMipmapFilterMode(textureReference* texRef, enum hipTextureFilterMode fm);

/**
 * @brief Sets mipmap level bias for a texture reference [Deprecated]
 *
 * @param [in] texRef Pointer of texture reference.
 * @param [in] bias Value of mipmap bias.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 *
 * @warning This API is deprecated.
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipTexRefSetMipmapLevelBias(textureReference* texRef, float bias);

/**
 * @brief Sets mipmap level clamp for a texture reference [Deprecated]
 *
 * @param [in] texRef Pointer of texture reference.
 * @param [in] minMipMapLevelClamp Value of minimum mipmap level clamp.
 * @param [in] maxMipMapLevelClamp Value of maximum mipmap level clamp.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 *
 * @warning This API is deprecated.
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipTexRefSetMipmapLevelClamp(textureReference* texRef, float minMipMapLevelClamp,
                                        float maxMipMapLevelClamp);

/**
 * @brief Binds mipmapped array to a texture reference [Deprecated]
 *
 * @param [in] texRef Pointer of texture reference to bind.
 * @param [in] mipmappedArray Pointer of mipmapped array to bind.
 * @param [in] Flags Flags should be set as HIP_TRSA_OVERRIDE_FORMAT, as a valid value.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * @warning This API is deprecated.
 */
HIP_DEPRECATED(HIP_DEPRECATED_MSG)
hipError_t hipTexRefSetMipmappedArray(textureReference* texRef,
                                      struct hipMipmappedArray* mipmappedArray, unsigned int Flags);

/**
 * @}
 */

/**
 * @}
 */

/**
 * @defgroup Callback Callback Activity APIs
 * @{
 * @brief This section describes the callback/Activity of HIP runtime API.
 */
/**
 * @brief Returns HIP API name by ID.
 *
 * @param [in] id ID of HIP API
 *
 * @returns #hipSuccess, #hipErrorInvalidValue
 */
const char* hipApiName(uint32_t id);

/**
 * @brief Returns kernel name reference by function name.
 *
 * @param [in] f Name of function
 *
 * @returns #hipSuccess, #hipErrorInvalidValue
 */
const char* hipKernelNameRef(const hipFunction_t f);

/**
 * @brief Retrives kernel for a given host pointer, unless stated otherwise.
 *
 * @param [in] hostFunction Pointer of host function.
 * @param [in] stream Stream the kernel is executed on.
 *
 * @returns The name of the passed kernel function object, or nullptr.
 */
const char* hipKernelNameRefByPtr(const void* hostFunction, hipStream_t stream);

/**
 * @brief Returns device ID on the stream.
 *
 * @param [in] stream Stream of device executed on.
 *
 * @returns The device ID on the stream.
 */
int hipGetStreamDeviceId(hipStream_t stream);

/**
 * @}
 */

/**
 * @defgroup Graph Graph Management
 * @{
 * @brief This section describes the graph management types & functions of HIP runtime API.
 *
 * @note hipGraph_t objects are not thread-safe. It is the user's responsibility to ensure that
 * multiple threads do not concurrently access the same hipGraph_t.
 */
/**
 * @brief Begins graph capture on a stream.
 *
 * @param [in] stream - Stream to initiate capture.
 * @param [in] mode - Controls the interaction of this capture sequence with other API calls that
 * are not safe.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipStreamBeginCapture(hipStream_t stream, hipStreamCaptureMode mode);

/**
 * @brief Begins graph capture on a stream to an existing graph.
 *
 * @param [in] stream - Stream to initiate capture.
 * @param [in] graph - Graph to capture into.
 * @param [in] dependencies - Dependencies of the first node captured in the stream. Can be NULL if
 * numDependencies is 0.
 * @param [in] dependencyData - Optional array of data associated with each dependency.
 * @param [in] numDependencies - Number of dependencies.
 * @param [in] mode - Controls the interaction of this capture sequence with other API calls that
 * are not safe.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * @warning param "const hipGraphEdgeData* dependencyData" is currently not supported and has to be
 * passed as nullptr. This API is marked as beta, meaning, while this is feature complete, it is
 * still open to changes and may have outstanding issues.
 */
hipError_t hipStreamBeginCaptureToGraph(hipStream_t stream, hipGraph_t graph,
                                        const hipGraphNode_t* dependencies,
                                        const hipGraphEdgeData* dependencyData,
                                        size_t numDependencies, hipStreamCaptureMode mode);

/**
 * @brief Ends capture on a stream, returning the captured graph.
 *
 * @param [in] stream - Stream to end capture.
 * @param [out] pGraph - Captured graph. Set to NULL on every error.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorStreamCaptureInvalidated
 * @retval #hipErrorStreamCaptureUnjoined
 */
hipError_t hipStreamEndCapture(hipStream_t stream, hipGraph_t* pGraph);

/**
 * @brief Get capture status of a stream.
 *
 * @param [in] stream - Stream of which to get capture status from.
 * @param [out] pCaptureStatus - Returns current capture status.
 * @param [out] pId - Unique capture ID.
 *
 * @retval #hipSuccess
 * @retval #hipErrorStreamCaptureImplicit
 */
hipError_t hipStreamGetCaptureInfo(hipStream_t stream, hipStreamCaptureStatus* pCaptureStatus,
                                   unsigned long long* pId);

/**
 * @brief Get stream's capture state
 *
 * @param [in] stream - Stream of which to get capture status from.
 * @param [out] captureStatus_out - Returns current capture status.
 * @param [out] id_out - Unique capture ID.
 * @param [out] graph_out - Returns the graph being captured into.
 * @param [out] dependencies_out - Pointer to an array of nodes representing the graphs
 * dependencies.
 * @param [out] numDependencies_out - Returns size of the array returned in dependencies_out.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorStreamCaptureImplicit
 */
hipError_t hipStreamGetCaptureInfo_v2(hipStream_t stream, hipStreamCaptureStatus* captureStatus_out,
                                      unsigned long long* id_out __dparm(0),
                                      hipGraph_t* graph_out __dparm(0),
                                      const hipGraphNode_t** dependencies_out __dparm(0),
                                      size_t* numDependencies_out __dparm(0));

/**
 * @brief Get stream's capture state
 *
 * @param [in] stream - Stream of which to get capture status from.
 * @param [out] pCaptureStatus - Returns current capture status.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorStreamCaptureImplicit
 */
hipError_t hipStreamIsCapturing(hipStream_t stream, hipStreamCaptureStatus* pCaptureStatus);

/**
 * @brief Update the set of dependencies in a capturing stream
 *
 * @param [in] stream Stream that is being captured.
 * @param [in] dependencies Pointer to an array of nodes to add/replace.
 * @param [in] numDependencies Size of the dependencies array.
 * @param [in] flags Flag to update dependency set. Should be one of the values in enum
 * #hipStreamUpdateCaptureDependenciesFlags.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorIllegalState
 * @retval #hipErrorStreamCaptureInvalidated
 */
hipError_t hipStreamUpdateCaptureDependencies(hipStream_t stream, hipGraphNode_t* dependencies,
                                              size_t numDependencies,
                                              unsigned int flags __dparm(0));

/**
 * @brief Swaps the stream capture mode of a thread.
 *
 * @param [in] mode - Pointer to mode value to swap with the current mode.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipThreadExchangeStreamCaptureMode(hipStreamCaptureMode* mode);

/**
 * @brief Creates a graph
 *
 * @param [out] pGraph - pointer to graph to create.
 * @param [in] flags - flags for graph creation, must be 0.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorMemoryAllocation
 */
hipError_t hipGraphCreate(hipGraph_t* pGraph, unsigned int flags);

/**
 * @brief Destroys a graph
 *
 * @param [in] graph - instance of graph to destroy.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphDestroy(hipGraph_t graph);

/**
 * @brief Adds dependency edges to a graph.
 *
 * @param [in] graph - Instance of the graph to add dependencies to.
 * @param [in] from - Pointer to the graph nodes with dependencies to add from.
 * @param [in] to - Pointer to the graph nodes to add dependencies to.
 * @param [in] numDependencies - Number of dependencies to add.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphAddDependencies(hipGraph_t graph, const hipGraphNode_t* from,
                                   const hipGraphNode_t* to, size_t numDependencies);

/**
 * @brief Removes dependency edges from a graph.
 *
 * @param [in] graph - Instance of the graph to remove dependencies from.
 * @param [in] from - Array of nodes that provide the dependencies.
 * @param [in] to - Array of dependent nodes.
 * @param [in] numDependencies - Number of dependencies to remove.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphRemoveDependencies(hipGraph_t graph, const hipGraphNode_t* from,
                                      const hipGraphNode_t* to, size_t numDependencies);

/**
 * @brief Returns a graph's dependency edges.
 *
 * @param [in] graph - Instance of the graph to get the edges from.
 * @param [out] from - Pointer to the graph nodes to return edge endpoints.
 * @param [out] to - Pointer to the graph nodes to return edge endpoints.
 * @param [out] numEdges - Returns number of edges.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * from and to may both be NULL, in which case this function only returns the number of edges in
 * numEdges. Otherwise, numEdges entries will be filled in. If numEdges is higher than the actual
 * number of edges, the remaining entries in from and to will be set to NULL, and the number of
 * edges actually returned will be written to numEdges.
 */
hipError_t hipGraphGetEdges(hipGraph_t graph, hipGraphNode_t* from, hipGraphNode_t* to,
                            size_t* numEdges);

/**
 * @brief Returns a graph's nodes.
 *
 * @param [in] graph - Instance of graph to get the nodes from.
 * @param [out] nodes - Pointer to return the graph nodes.
 * @param [out] numNodes - Returns the number of graph nodes.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * nodes may be NULL, in which case this function will return the number of nodes in numNodes.
 * Otherwise, numNodes entries will be filled in. If numNodes is higher than the actual number of
 * nodes, the remaining entries in nodes will be set to NULL, and the number of nodes actually
 * obtained will be returned in numNodes.
 */
hipError_t hipGraphGetNodes(hipGraph_t graph, hipGraphNode_t* nodes, size_t* numNodes);

/**
 * @brief Returns a graph's root nodes.
 *
 * @param [in] graph - Instance of the graph to get the nodes from.
 * @param [out] pRootNodes - Pointer to return the graph's root nodes.
 * @param [out] pNumRootNodes - Returns the number of graph's root nodes.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * pRootNodes may be NULL, in which case this function will return the number of root nodes in
 * pNumRootNodes. Otherwise, pNumRootNodes entries will be filled in. If pNumRootNodes is higher
 * than the actual number of root nodes, the remaining entries in pRootNodes will be set to NULL,
 * and the number of nodes actually obtained will be returned in pNumRootNodes.
 */
hipError_t hipGraphGetRootNodes(hipGraph_t graph, hipGraphNode_t* pRootNodes,
                                size_t* pNumRootNodes);

/**
 * @brief Returns a node's dependencies.
 *
 * @param [in] node - Graph node to get the dependencies from.
 * @param [out] pDependencies - Pointer to return the dependencies.
 * @param [out] pNumDependencies - Returns the number of graph node dependencies.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * pDependencies may be NULL, in which case this function will return the number of dependencies in
 * pNumDependencies. Otherwise, pNumDependencies entries will be filled in. If pNumDependencies is
 * higher than the actual number of dependencies, the remaining entries in pDependencies will be set
 * to NULL, and the number of nodes actually obtained will be returned in pNumDependencies.
 */
hipError_t hipGraphNodeGetDependencies(hipGraphNode_t node, hipGraphNode_t* pDependencies,
                                       size_t* pNumDependencies);

/**
 * @brief Returns a node's dependent nodes.
 *
 * @param [in] node - Graph node to get the dependent nodes from.
 * @param [out] pDependentNodes - Pointer to return the graph dependent nodes.
 * @param [out] pNumDependentNodes - Returns the number of graph node dependent nodes.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * pDependentNodes may be NULL, in which case this function will return the number of dependent
 * nodes in pNumDependentNodes. Otherwise, pNumDependentNodes entries will be filled in. If
 * pNumDependentNodes is higher than the actual number of dependent nodes, the remaining entries in
 * pDependentNodes will be set to NULL, and the number of nodes actually obtained will be returned
 * in pNumDependentNodes.
 */
hipError_t hipGraphNodeGetDependentNodes(hipGraphNode_t node, hipGraphNode_t* pDependentNodes,
                                         size_t* pNumDependentNodes);

/**
 * @brief Returns a node's type.
 *
 * @param [in] node - Node to get type of.
 * @param [out] pType - Returns the node's type.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphNodeGetType(hipGraphNode_t node, hipGraphNodeType* pType);

/**
 * @brief Returns the local node ID of a graph node.
 *
 * @param [in] node - Node to query.
 * @param [out] nodeId - Returns the node ID.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 *
 * Returns the node ID of @p node in @p nodeId. The value matches the node ID reported by
 * #hipGraphDebugDotPrint. The local node ID and graph ID together uniquely identify the node.
 */
hipError_t hipGraphNodeGetLocalId(hipGraphNode_t node, unsigned int* nodeId);

/**
 * @brief Returns an ID used by tools to identify a graph node.
 *
 * @param [in] node - Node to query.
 * @param [out] toolsId - Returns the ID used by tools.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 */
hipError_t hipGraphNodeGetToolsId(hipGraphNode_t node, unsigned long long* toolsId);

/**
 * @brief Returns the ID of a graph.
 *
 * @param [in] graph - Graph to query.
 * @param [out] graphId - Returns the graph ID.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 *
 * Returns the ID of @p graph in @p graphId. The value matches the graph ID reported by
 * #hipGraphDebugDotPrint.
 */
hipError_t hipGraphGetId(hipGraph_t graph, unsigned int* graphId);

/**
 * @brief Returns the ID of an executable graph.
 *
 * @param [in] graphExec - Executable graph to query.
 * @param [out] graphId - Returns the executable graph ID.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 *
 * Returns the ID of @p graphExec in @p graphId.
 */
hipError_t hipGraphExecGetId(hipGraphExec_t graphExec, unsigned int* graphId);

/**
 * @brief Remove a node from the graph.
 *
 * @param [in] node - graph node to remove
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphDestroyNode(hipGraphNode_t node);

/**
 * @brief Clones a graph.
 *
 * @param [out] pGraphClone - Returns newly created cloned graph.
 * @param [in] originalGraph - original graph to clone from.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorMemoryAllocation
 */
hipError_t hipGraphClone(hipGraph_t* pGraphClone, hipGraph_t originalGraph);

/**
 * @brief Finds a cloned version of a node.
 *
 * @param [out] pNode - Returns the cloned node.
 * @param [in] originalNode - original node handle.
 * @param [in] clonedGraph - Cloned graph to query.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphNodeFindInClone(hipGraphNode_t* pNode, hipGraphNode_t originalNode,
                                   hipGraph_t clonedGraph);

/**
 * @brief Creates an executable graph from a graph
 *
 * @param [out] pGraphExec - Pointer to instantiated executable graph.
 * @param [in] graph - Instance of graph to instantiate.
 * @param [out] pErrorNode - Pointer to error node. In case an error occured during graph
 * instantiation, it could modify the corresponding node.
 * @param [out] pLogBuffer - Pointer to log buffer.
 * @param [out] bufferSize - Size of the log buffer.
 *
 * @retval #hipSuccess
 * @retval #hipErrorOutOfMemory
 */
hipError_t hipGraphInstantiate(hipGraphExec_t* pGraphExec, hipGraph_t graph,
                               hipGraphNode_t* pErrorNode, char* pLogBuffer, size_t bufferSize);

/**
 * @brief Creates an executable graph from a graph.
 *
 * @param [out] pGraphExec - Pointer to instantiated executable graph.
 * @param [in] graph - Instance of graph to instantiate.
 * @param [in] flags - Flags to control instantiation.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * @warning This API does not support any of flag and is behaving as hipGraphInstantiate.
 */
hipError_t hipGraphInstantiateWithFlags(hipGraphExec_t* pGraphExec, hipGraph_t graph,
                                        unsigned long long flags);

/**
 * @brief Creates an executable graph from a graph.
 *
 * @param [out] pGraphExec - Pointer to instantiated executable graph.
 * @param [in] graph - Instance of graph to instantiate.
 * @param [in] instantiateParams - Graph instantiation Params
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphInstantiateWithParams(hipGraphExec_t* pGraphExec, hipGraph_t graph,
                                         hipGraphInstantiateParams* instantiateParams);

/**
 * @brief Launches an executable graph in the specified stream.
 *
 * @param [in] graphExec - Instance of executable graph to launch.
 * @param [in] stream - Instance of stream in which to launch executable graph.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphLaunch(hipGraphExec_t graphExec, hipStream_t stream);

/**
 * @brief Uploads an executable graph to a stream
 *
 * @param [in] graphExec - Instance of executable graph to be uploaded.
 * @param [in] stream - Instance of stream to which the executable graph is uploaded to.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphUpload(hipGraphExec_t graphExec, hipStream_t stream);

/**
 * @brief Creates a kernel execution node and adds it to a graph.
 *
 * @param [out] pGraphNode - Pointer to kernel graph node that is created.
 * @param [in] graph - Instance of graph to add the created node to.
 * @param [in] pDependencies - Pointer to the dependencies on the kernel execution node.
 * @param [in] numDependencies - Number of dependencies.
 * @param [in] nodeParams - Pointer to the node parameters.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphAddNode(hipGraphNode_t* pGraphNode, hipGraph_t graph,
                           const hipGraphNode_t* pDependencies, size_t numDependencies,
                           hipGraphNodeParams* nodeParams);

/**
 * @brief Return the flags of an executable graph.
 *
 * @param [in] graphExec - Executable graph to get the flags from.
 * @param [out] flags - Flags used to instantiate this executable graph.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphExecGetFlags(hipGraphExec_t graphExec, unsigned long long* flags);

/**
 * @brief Updates parameters of a graph's node.
 *
 * @param [in] node - Instance of the node to set parameters for.
 * @param [in] nodeParams - Pointer to the parameters to be set.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidDeviceFunction
 * @retval #hipErrorNotSupported
 */
hipError_t hipGraphNodeSetParams(hipGraphNode_t node, hipGraphNodeParams* nodeParams);

/**
 * @brief Returns a graph node's parameters.
 *
 * @param [in] node - Instance of the node to get parameters from.
 * @param [out] nodeParams - Pointer to return the node's type and parameters.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 *
 * Any pointers returned in \p nodeParams point to memory owned by the node. That memory remains
 * valid until the node is destroyed or its parameters are set, and must not be modified. A 1D
 * memcpy node is described by linear #hipMemcpy3DParms. Memcpy nodes that copy to or from a
 * symbol, driver memcpy nodes and batch memory operation nodes have no description in
 * #hipGraphNodeParams and return #hipErrorNotSupported.
 *
 * @note Not yet available on the NVIDIA backend.
 */
hipError_t hipGraphNodeGetParams(hipGraphNode_t node, hipGraphNodeParams* nodeParams);

/**
 * @brief Updates parameters of an executable graph's node.
 *
 * @param [in] graphExec - Instance of the executable graph.
 * @param [in] node - Instance of the node to set parameters to.
 * @param [in] nodeParams - Pointer to the parameters to be set.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidDeviceFunction
 * @retval #hipErrorNotSupported
 */
hipError_t hipGraphExecNodeSetParams(hipGraphExec_t graphExec, hipGraphNode_t node,
                                     hipGraphNodeParams* nodeParams);

/**
 * @brief Destroys an executable graph
 *
 * @param [in] graphExec - Instance of executable graph to destroy.
 *
 * @retval #hipSuccess
 */
hipError_t hipGraphExecDestroy(hipGraphExec_t graphExec);

/**
 * @brief Check whether an executable graph can be updated with a graph and perform the update if *
 * possible.
 *
 * @param [in] hGraphExec - instance of executable graph to update.
 * @param [in] hGraph - graph that contains the updated parameters.
 * @param [in] hErrorNode_out - node which caused the permissibility check to forbid the update.
 * @param [in] updateResult_out - Return code whether the graph update was performed.
 *
 * @retval #hipSuccess
 * @retval #hipErrorGraphExecUpdateFailure
 */
hipError_t hipGraphExecUpdate(hipGraphExec_t hGraphExec, hipGraph_t hGraph,
                              hipGraphNode_t* hErrorNode_out,
                              hipGraphExecUpdateResult* updateResult_out);

/**
 * @brief Creates a kernel execution node and adds it to a graph.
 *
 * @param [out] pGraphNode - Pointer to graph node that is created
 * @param [in] graph - Instance of graph to add the created node to.
 * @param [in] pDependencies - Pointer to the dependencies of the kernel execution node.
 * @param [in] numDependencies - The number of the dependencies.
 * @param [in] pNodeParams - Pointer to the parameters of the kernel execution node.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorInvalidDeviceFunction
 */
hipError_t hipGraphAddKernelNode(hipGraphNode_t* pGraphNode, hipGraph_t graph,
                                 const hipGraphNode_t* pDependencies, size_t numDependencies,
                                 const hipKernelNodeParams* pNodeParams);

/**
 * @brief Gets kernel node's parameters.
 *
 * @param [in] node - instance of the node to get parameters from.
 * @param [out] pNodeParams - pointer to the parameters
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphKernelNodeGetParams(hipGraphNode_t node, hipKernelNodeParams* pNodeParams);

/**
 * @brief Sets a kernel node's parameters.
 *
 * @param [in] node - Instance of the node to set parameters of.
 * @param [in] pNodeParams - const pointer to the parameters.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphKernelNodeSetParams(hipGraphNode_t node, const hipKernelNodeParams* pNodeParams);

/**
 * @brief Sets the parameters for a kernel node in the given graphExec.
 *
 * @param [in] hGraphExec - Instance of the executable graph with the node.
 * @param [in] node - Instance of the node to set parameters of.
 * @param [in] pNodeParams - const pointer to the kernel node parameters.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphExecKernelNodeSetParams(hipGraphExec_t hGraphExec, hipGraphNode_t node,
                                           const hipKernelNodeParams* pNodeParams);

/**
 * @brief Creates a memcpy node and adds it to a graph.
 *
 * @param [out] phGraphNode - Pointer to graph node that is created.
 * @param [in] hGraph - Instance of graph to add the created node to.
 * @param [in] dependencies - const pointer to the dependencies of the memcpy execution node.
 * @param [in] numDependencies - The number of dependencies.
 * @param [in] copyParams - const pointer to the parameters for the memory copy.
 * @param [in] ctx - context related to current device.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipDrvGraphAddMemcpyNode(hipGraphNode_t* phGraphNode, hipGraph_t hGraph,
                                    const hipGraphNode_t* dependencies, size_t numDependencies,
                                    const HIP_MEMCPY3D* copyParams, hipCtx_t ctx);

/**
 * @brief Creates a memcpy node and adds it to a graph.
 *
 * @param [out] pGraphNode - Pointer to graph node that is created.
 * @param [in] graph - Instance of graph to add the created node to.
 * @param [in] pDependencies - const pointer to the dependencies of the memcpy execution node.
 * @param [in] numDependencies - The number of dependencies.
 * @param [in] pCopyParams - const pointer to the parameters for the memory copy.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphAddMemcpyNode(hipGraphNode_t* pGraphNode, hipGraph_t graph,
                                 const hipGraphNode_t* pDependencies, size_t numDependencies,
                                 const hipMemcpy3DParms* pCopyParams);

/**
 * @brief Gets a memcpy node's parameters.
 *
 * @param [in] node - instance of the node to get parameters from.
 * @param [out] pNodeParams - pointer to the parameters.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphMemcpyNodeGetParams(hipGraphNode_t node, hipMemcpy3DParms* pNodeParams);

/**
 * @brief Sets a memcpy node's parameters.
 *
 * @param [in] node - instance of the node to set parameters to.
 * @param [in] pNodeParams - const pointer to the parameters.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphMemcpyNodeSetParams(hipGraphNode_t node, const hipMemcpy3DParms* pNodeParams);

/**
 * @brief Sets a node's attribute.
 *
 * @param [in] hNode - Instance of the node to set parameters of.
 * @param [in] attr - The attribute type to be set.
 * @param [in] value - const pointer to the parameters.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphKernelNodeSetAttribute(hipGraphNode_t hNode, hipKernelNodeAttrID attr,
                                          const hipKernelNodeAttrValue* value);

/**
 * @brief Gets a node's attribute.
 *
 * @param [in] hNode - Instance of the node to set parameters of.
 * @param [in] attr - The attribute type to be set.
 * @param [in] value - const pointer to the parameters.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphKernelNodeGetAttribute(hipGraphNode_t hNode, hipKernelNodeAttrID attr,
                                          hipKernelNodeAttrValue* value);

/**
 * @brief Sets the parameters of a memcpy node in the given graphExec.
 *
 * @param [in] hGraphExec - Instance of the executable graph with the node.
 * @param [in] node - Instance of the node to set parameters of.
 * @param [in] pNodeParams - const pointer to the kernel node parameters.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphExecMemcpyNodeSetParams(hipGraphExec_t hGraphExec, hipGraphNode_t node,
                                           hipMemcpy3DParms* pNodeParams);

/**
 * @brief Creates a 1D memcpy node and adds it to a graph.
 *
 * @param [out] pGraphNode - Pointer to graph node that is created.
 * @param [in] graph - Instance of graph to add the created node to.
 * @param [in] pDependencies - const pointer to the dependencies of the memcpy execution node.
 * @param [in] numDependencies - The number of dependencies.
 * @param [in] dst - Pointer to memory address of the destination.
 * @param [in] src - Pointer to memory address of the source.
 * @param [in] count - Size of the memory to copy.
 * @param [in] kind - Type of memory copy.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphAddMemcpyNode1D(hipGraphNode_t* pGraphNode, hipGraph_t graph,
                                   const hipGraphNode_t* pDependencies, size_t numDependencies,
                                   void* dst, const void* src, size_t count, hipMemcpyKind kind);

/**
 * @brief Sets a memcpy node's parameters to perform a 1-dimensional copy.
 *
 * @param [in] node - Instance of the node to set parameters of.
 * @param [in] dst - Pointer to memory address of the destination.
 * @param [in] src - Pointer to memory address of the source.
 * @param [in] count - Size of the memory to copy.
 * @param [in] kind - Type of memory copy.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphMemcpyNodeSetParams1D(hipGraphNode_t node, void* dst, const void* src,
                                         size_t count, hipMemcpyKind kind);

/**
 * @brief Sets the parameters for a memcpy node in the given graphExec to perform a 1-dimensional
 * copy.
 *
 * @param [in] hGraphExec - Instance of the executable graph with the node.
 * @param [in] node - Instance of the node to set parameters of.
 * @param [in] dst - Pointer to memory address of the destination.
 * @param [in] src - Pointer to memory address of the source.
 * @param [in] count - Size of the memory to copy.
 * @param [in] kind - Type of memory copy.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphExecMemcpyNodeSetParams1D(hipGraphExec_t hGraphExec, hipGraphNode_t node,
                                             void* dst, const void* src, size_t count,
                                             hipMemcpyKind kind);

/**
 * @brief Creates a memcpy node to copy from a symbol on the device and adds it to a graph.
 *
 * @param [out] pGraphNode - Pointer to graph node that is created.
 * @param [in] graph - Instance of graph to add the created node to.
 * @param [in] pDependencies - const pointer to the dependencies of the memcpy execution node.
 * @param [in] numDependencies - Number of the dependencies.
 * @param [in] dst - Pointer to memory address of the destination.
 * @param [in] symbol - Device symbol address.
 * @param [in] count - Size of the memory to copy.
 * @param [in] offset - Offset from start of symbol in bytes.
 * @param [in] kind - Type of memory copy.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphAddMemcpyNodeFromSymbol(hipGraphNode_t* pGraphNode, hipGraph_t graph,
                                           const hipGraphNode_t* pDependencies,
                                           size_t numDependencies, void* dst, const void* symbol,
                                           size_t count, size_t offset, hipMemcpyKind kind);

/**
 * @brief Sets a memcpy node's parameters to copy from a symbol on the device.
 *
 * @param [in] node - Instance of the node to set parameters of.
 * @param [in] dst - Pointer to memory address of the destination.
 * @param [in] symbol - Device symbol address.
 * @param [in] count - Size of the memory to copy.
 * @param [in] offset - Offset from start of symbol in bytes.
 * @param [in] kind - Type of memory copy.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphMemcpyNodeSetParamsFromSymbol(hipGraphNode_t node, void* dst, const void* symbol,
                                                 size_t count, size_t offset, hipMemcpyKind kind);

/**
 * @brief Sets the parameters for a memcpy node in the given graphExec to copy from a symbol on the
 * * device.
 *
 * @param [in] hGraphExec - Instance of the executable graph with the node.
 * @param [in] node - Instance of the node to set parameters of.
 * @param [in] dst - Pointer to memory address of the destination.
 * @param [in] symbol - Device symbol address.
 * @param [in] count - Size of the memory to copy.
 * @param [in] offset - Offset from start of symbol in bytes.
 * @param [in] kind - Type of memory copy.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphExecMemcpyNodeSetParamsFromSymbol(hipGraphExec_t hGraphExec, hipGraphNode_t node,
                                                     void* dst, const void* symbol, size_t count,
                                                     size_t offset, hipMemcpyKind kind);

/**
 * @brief Creates a memcpy node to copy to a symbol on the device and adds it to a graph.
 *
 * @param [out] pGraphNode - Pointer to graph node that is created.
 * @param [in] graph - Instance of graph to add the created node to.
 * @param [in] pDependencies - const pointer to the dependencies on the memcpy execution node.
 * @param [in] numDependencies - Number of dependencies.
 * @param [in] symbol - Device symbol address.
 * @param [in] src - Pointer to memory address of the src.
 * @param [in] count - Size of the memory to copy.
 * @param [in] offset - Offset from start of symbol in bytes.
 * @param [in] kind - Type of memory copy.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphAddMemcpyNodeToSymbol(hipGraphNode_t* pGraphNode, hipGraph_t graph,
                                         const hipGraphNode_t* pDependencies,
                                         size_t numDependencies, const void* symbol,
                                         const void* src, size_t count, size_t offset,
                                         hipMemcpyKind kind);

/**
 * @brief Sets a memcpy node's parameters to copy to a symbol on the device.
 *
 * @param [in] node - Instance of the node to set parameters of.
 * @param [in] symbol - Device symbol address.
 * @param [in] src - Pointer to memory address of the src.
 * @param [in] count - Size of the memory to copy.
 * @param [in] offset - Offset from start of symbol in bytes.
 * @param [in] kind - Type of memory copy.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphMemcpyNodeSetParamsToSymbol(hipGraphNode_t node, const void* symbol,
                                               const void* src, size_t count, size_t offset,
                                               hipMemcpyKind kind);

/**
 * @brief Sets the parameters for a memcpy node in the given graphExec to copy to a symbol on the
 * device.
 *
 * @param [in] hGraphExec - Instance of the executable graph with the node.
 * @param [in] node - Instance of the node to set parameters of.
 * @param [in] symbol - Device symbol address.
 * @param [in] src - Pointer to memory address of the src.
 * @param [in] count - Size of the memory to copy.
 * @param [in] offset - Offset from start of symbol in bytes.
 * @param [in] kind - Type of memory copy.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphExecMemcpyNodeSetParamsToSymbol(hipGraphExec_t hGraphExec, hipGraphNode_t node,
                                                   const void* symbol, const void* src,
                                                   size_t count, size_t offset, hipMemcpyKind kind);

/**
 * @brief Creates a memset node and adds it to a graph.
 *
 * @param [out] pGraphNode - Pointer to graph node that is created.
 * @param [in] graph - Instance of the graph to add the created node to.
 * @param [in] pDependencies - const pointer to the dependencies on the memset execution node.
 * @param [in] numDependencies - Number of dependencies.
 * @param [in] pMemsetParams - const pointer to the parameters for the memory set.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphAddMemsetNode(hipGraphNode_t* pGraphNode, hipGraph_t graph,
                                 const hipGraphNode_t* pDependencies, size_t numDependencies,
                                 const hipMemsetParams* pMemsetParams);

/**
 * @brief Gets a memset node's parameters.
 *
 * @param [in] node - Instance of the node to get parameters of.
 * @param [out] pNodeParams - Pointer to the parameters.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphMemsetNodeGetParams(hipGraphNode_t node, hipMemsetParams* pNodeParams);

/**
 * @brief Sets a memset node's parameters.
 *
 * @param [in] node - Instance of the node to set parameters of.
 * @param [in] pNodeParams - Pointer to the parameters.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphMemsetNodeSetParams(hipGraphNode_t node, const hipMemsetParams* pNodeParams);

/**
 * @brief Sets the parameters for a memset node in the given graphExec.
 *
 * @param [in] hGraphExec - Instance of the executable graph with the node.
 * @param [in] node - Instance of the node to set parameters of.
 * @param [in] pNodeParams - Pointer to the parameters.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphExecMemsetNodeSetParams(hipGraphExec_t hGraphExec, hipGraphNode_t node,
                                           const hipMemsetParams* pNodeParams);

/**
 * @brief Creates a host execution node and adds it to a graph.
 *
 * @param [out] pGraphNode - Pointer to graph node that is created.
 * @param [in] graph - Instance of the graph to add the created node to.
 * @param [in] pDependencies - const pointer to the dependencies of the memset execution node.
 * @param [in] numDependencies - Number of dependencies.
 * @param [in] pNodeParams - Pointer to the parameters.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphAddHostNode(hipGraphNode_t* pGraphNode, hipGraph_t graph,
                               const hipGraphNode_t* pDependencies, size_t numDependencies,
                               const hipHostNodeParams* pNodeParams);

/**
 * @brief Returns a host node's parameters.
 *
 * @param [in] node - Instance of the node to get parameters of.
 * @param [out] pNodeParams - Pointer to the parameters.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphHostNodeGetParams(hipGraphNode_t node, hipHostNodeParams* pNodeParams);

/**
 * @brief Sets a host node's parameters.
 *
 * @param [in] node - Instance of the node to set parameters of.
 * @param [in] pNodeParams - Pointer to the parameters.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphHostNodeSetParams(hipGraphNode_t node, const hipHostNodeParams* pNodeParams);

/**
 * @brief Sets the parameters for a host node in the given graphExec.
 *
 * @param [in] hGraphExec - Instance of the executable graph with the node.
 * @param [in] node - Instance of the node to set parameters of.
 * @param [in] pNodeParams - Pointer to the parameters.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphExecHostNodeSetParams(hipGraphExec_t hGraphExec, hipGraphNode_t node,
                                         const hipHostNodeParams* pNodeParams);

/**
 * @brief Creates a child graph node and adds it to a graph.
 *
 * @param [out] pGraphNode - Pointer to graph node that is created.
 * @param [in] graph - Instance of the graph to add the created node.
 * @param [in] pDependencies - const pointer to the dependencies of the memset execution node.
 * @param [in] numDependencies - Number of dependencies.
 * @param [in] childGraph - Graph to clone into this node
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphAddChildGraphNode(hipGraphNode_t* pGraphNode, hipGraph_t graph,
                                     const hipGraphNode_t* pDependencies, size_t numDependencies,
                                     hipGraph_t childGraph);

/**
 * @brief Gets a handle to the embedded graph of a child graph node.
 *
 * @param [in] node - Instance of the node to get child graph of.
 * @param [out] pGraph - Pointer to get the graph.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphChildGraphNodeGetGraph(hipGraphNode_t node, hipGraph_t* pGraph);

/**
 * @brief Updates node parameters in the child graph node in the given graphExec.
 *
 * @param [in] hGraphExec - instance of the executable graph with the node.
 * @param [in] node - node from the graph which was used to instantiate graphExec.
 * @param [in] childGraph - child graph with updated parameters.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphExecChildGraphNodeSetParams(hipGraphExec_t hGraphExec, hipGraphNode_t node,
                                               hipGraph_t childGraph);

/**
 * @brief Creates an empty node and adds it to a graph.
 *
 * @param [out] pGraphNode - Pointer to graph node that is created.
 * @param [in] graph - Instance of the graph the node is added to.
 * @param [in] pDependencies - const pointer to the node dependencies.
 * @param [in] numDependencies - Number of dependencies.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphAddEmptyNode(hipGraphNode_t* pGraphNode, hipGraph_t graph,
                                const hipGraphNode_t* pDependencies, size_t numDependencies);

/**
 * @brief Creates an event record node and adds it to a graph.
 *
 * @param [out] pGraphNode - Pointer to graph node that is created.
 * @param [in] graph - Instance of the graph the node is added to.
 * @param [in] pDependencies - const pointer to the node dependencies.
 * @param [in] numDependencies - Number of dependencies.
 * @param [in] event - Event of the node.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphAddEventRecordNode(hipGraphNode_t* pGraphNode, hipGraph_t graph,
                                      const hipGraphNode_t* pDependencies, size_t numDependencies,
                                      hipEvent_t event);

/**
 * @brief Returns the event associated with an event record node.
 *
 * @param [in] node - Instance of the node to get event of.
 * @param [out] event_out - Pointer to return the event.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphEventRecordNodeGetEvent(hipGraphNode_t node, hipEvent_t* event_out);

/**
 * @brief Sets an event record node's event.
 *
 * @param [in] node - Instance of the node to set event to.
 * @param [in] event - Pointer to the event.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphEventRecordNodeSetEvent(hipGraphNode_t node, hipEvent_t event);

/**
 * @brief Sets the event for an event record node in the given graphExec.
 *
 * @param [in] hGraphExec - instance of the executable graph with the node.
 * @param [in] hNode - node from the graph which was used to instantiate graphExec.
 * @param [in] event - pointer to the event.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphExecEventRecordNodeSetEvent(hipGraphExec_t hGraphExec, hipGraphNode_t hNode,
                                               hipEvent_t event);

/**
 * @brief Creates an event wait node and adds it to a graph.
 *
 * @param [out] pGraphNode - Pointer to graph node that is created.
 * @param [in] graph - Instance of the graph the node to be added.
 * @param [in] pDependencies - const pointer to the node dependencies.
 * @param [in] numDependencies - Number of dependencies.
 * @param [in] event - Event for the node.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphAddEventWaitNode(hipGraphNode_t* pGraphNode, hipGraph_t graph,
                                    const hipGraphNode_t* pDependencies, size_t numDependencies,
                                    hipEvent_t event);

/**
 * @brief Returns the event associated with an event wait node.
 *
 * @param [in] node - Instance of the node to get event of.
 * @param [out] event_out - Pointer to return the event.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphEventWaitNodeGetEvent(hipGraphNode_t node, hipEvent_t* event_out);

/**
 * @brief Sets an event wait node's event.
 *
 * @param [in] node - Instance of the node to set event of.
 * @param [in] event - Pointer to the event.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphEventWaitNodeSetEvent(hipGraphNode_t node, hipEvent_t event);

/**
 * @brief Sets the event for an event record node in the given graphExec.
 *
 * @param [in] hGraphExec - instance of the executable graph with the node.
 * @param [in] hNode - node from the graph which was used to instantiate graphExec.
 * @param [in] event - pointer to the event.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphExecEventWaitNodeSetEvent(hipGraphExec_t hGraphExec, hipGraphNode_t hNode,
                                             hipEvent_t event);

/**
 * @brief Creates a memory allocation node and adds it to a graph
 *
 * @param [out] pGraphNode - Pointer to the graph node to create and add to the graph
 * @param [in] graph - Instance of the graph node to be added
 * @param [in] pDependencies - Const pointer to the node dependencies
 * @param [in] numDependencies - The number of dependencies
 * @param [in,out] pNodeParams - Node parameters for memory allocation, returns a pointer to the
 * allocated memory.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphAddMemAllocNode(hipGraphNode_t* pGraphNode, hipGraph_t graph,
                                   const hipGraphNode_t* pDependencies, size_t numDependencies,
                                   hipMemAllocNodeParams* pNodeParams);

/**
 * @brief Returns parameters for memory allocation node
 *
 * @param [in] node - Memory allocation node to query
 * @param [out] pNodeParams - Parameters for the specified memory allocation node
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphMemAllocNodeGetParams(hipGraphNode_t node, hipMemAllocNodeParams* pNodeParams);

/**
 * @brief Creates a memory free node and adds it to a graph
 *
 * @param [out] pGraphNode - Pointer to the graph node to create and add to the graph
 * @param [in] graph - Instance of the graph node to be added
 * @param [in] pDependencies - Const pointer to the node dependencies
 * @param [in] numDependencies - The number of dependencies
 * @param [in] dev_ptr - Pointer to the memory to be freed
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphAddMemFreeNode(hipGraphNode_t* pGraphNode, hipGraph_t graph,
                                  const hipGraphNode_t* pDependencies, size_t numDependencies,
                                  void* dev_ptr);

/**
 * @brief Returns parameters for memory free node
 *
 * @param [in] node - Memory free node to query
 * @param [out] dev_ptr - Device pointer of the specified memory free node
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphMemFreeNodeGetParams(hipGraphNode_t node, void* dev_ptr);

/**
 * @brief Get the mem attribute for graphs.
 *
 * @param [in] device - Device to get attributes from
 * @param [in] attr - Attribute type to be queried
 * @param [out] value - Value of the queried attribute
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDevice
 */
hipError_t hipDeviceGetGraphMemAttribute(int device, hipGraphMemAttributeType attr, void* value);

/**
 * @brief Set the mem attribute for graphs.
 *
 * @param [in] device - Device to set attribute of.
 * @param [in] attr - Attribute type to be set.
 * @param [in] value - Value of the attribute.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDevice
 */
hipError_t hipDeviceSetGraphMemAttribute(int device, hipGraphMemAttributeType attr, void* value);

/**
 * @brief Free unused memory reserved for graphs on a specific device and return it back to the OS.
 *
 * @param [in] device - Device for which memory should be trimmed
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidDevice
 */
hipError_t hipDeviceGraphMemTrim(int device);

/**
 * @brief Create an instance of userObject to manage lifetime of a resource.
 *
 * @param [out] object_out - pointer to instace of userobj.
 * @param [in] ptr - pointer to pass to destroy function.
 * @param [in] destroy - destroy callback to remove resource.
 * @param [in] initialRefcount - reference to resource.
 * @param [in] flags - flags passed to API.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipUserObjectCreate(hipUserObject_t* object_out, void* ptr, hipHostFn_t destroy,
                               unsigned int initialRefcount, unsigned int flags);

/**
 * @brief Release number of references to resource.
 *
 * @param [in] object - pointer to instace of userobj.
 * @param [in] count - reference to resource to be retained.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipUserObjectRelease(hipUserObject_t object, unsigned int count __dparm(1));

/**
 * @brief Retain number of references to resource.
 *
 * @param [in] object - pointer to instace of userobj.
 * @param [in] count - reference to resource to be retained.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipUserObjectRetain(hipUserObject_t object, unsigned int count __dparm(1));

/**
 * @brief Retain user object for graphs.
 *
 * @param [in] graph - pointer to graph to retain the user object for.
 * @param [in] object - pointer to instace of userobj.
 * @param [in] count - reference to resource to be retained.
 * @param [in] flags - flags passed to API.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphRetainUserObject(hipGraph_t graph, hipUserObject_t object,
                                    unsigned int count __dparm(1), unsigned int flags __dparm(0));

/**
 * @brief Release user object from graphs.
 *
 * @param [in] graph - pointer to graph to retain the user object for.
 * @param [in] object - pointer to instace of userobj.
 * @param [in] count - reference to resource to be retained.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphReleaseUserObject(hipGraph_t graph, hipUserObject_t object,
                                     unsigned int count __dparm(1));

/**
 * @brief Write a DOT file describing graph structure.
 *
 * @param [in] graph - graph object for which DOT file has to be generated.
 * @param [in] path - path to write the DOT file.
 * @param [in] flags - Flags from hipGraphDebugDotFlags to get additional node information.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorOperatingSystem
 */
hipError_t hipGraphDebugDotPrint(hipGraph_t graph, const char* path, unsigned int flags);

/**
 * @brief Copies attributes from source node to destination node.
 *
 * @param [in] hSrc - Source node. For list of attributes see ::hipKernelNodeAttrID.
 * @param [out] hDst - Destination node.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidContext
 *
 * Copies attributes from source node to destination node.
 * Both node must have the same context.
 */
hipError_t hipGraphKernelNodeCopyAttributes(hipGraphNode_t hSrc, hipGraphNode_t hDst);

/**
 * @brief Enables or disables the specified node in the given graphExec
 *
 * @param [in] hGraphExec - The executable graph in which to set the specified node.
 * @param [in] hNode - Node from the graph from which graphExec was instantiated.
 * @param [in] isEnabled - Node is enabled if != 0, otherwise the node is disabled.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * Sets hNode to be either enabled or disabled. Disabled nodes are functionally equivalent
 * to empty nodes until they are reenabled. Existing node parameters are not affected by
 * disabling/enabling the node.
 *
 * The node is identified by the corresponding hNode in the non-executable graph, from which the
 * executable graph was instantiated.
 *
 * hNode must not have been removed from the original graph.
 *
 * @note Currently only kernel, memset and memcpy nodes are supported.
 */
hipError_t hipGraphNodeSetEnabled(hipGraphExec_t hGraphExec, hipGraphNode_t hNode,
                                  unsigned int isEnabled);

/**
 * @brief Query whether a node in the given graphExec is enabled
 *
 * @param [in] hGraphExec - The executable graph in which to set the specified node.
 * @param [in] hNode - Node from the graph from which graphExec was instantiated.
 * @param [out] isEnabled - Location to return the enabled status of the node.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * Sets isEnabled to 1 if hNode is enabled, or 0 if it is disabled.
 *
 * The node is identified by the corresponding node in the non-executable graph, from which the
 * executable graph was instantiated.
 *
 * hNode must not have been removed from the original graph.
 *
 * @note Currently only kernel, memset and memcpy nodes are supported.
 */
hipError_t hipGraphNodeGetEnabled(hipGraphExec_t hGraphExec, hipGraphNode_t hNode,
                                  unsigned int* isEnabled);

/**
 * @brief Creates a external semaphor wait node and adds it to a graph.
 *
 * @param [out] pGraphNode - pointer to the graph node to create.
 * @param [in] graph - instance of the graph to add the created node.
 * @param [in] pDependencies - const pointer to the dependencies on the memset execution node.
 * @param [in] numDependencies - the number of the dependencies.
 * @param [in] nodeParams -pointer to the parameters.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphAddExternalSemaphoresWaitNode(
    hipGraphNode_t* pGraphNode, hipGraph_t graph, const hipGraphNode_t* pDependencies,
    size_t numDependencies, const hipExternalSemaphoreWaitNodeParams* nodeParams);

/**
 * @brief Creates a external semaphor signal node and adds it to a graph.
 *
 * @param [out] pGraphNode - pointer to the graph node to create.
 * @param [in] graph - instance of the graph to add the created node.
 * @param [in] pDependencies - const pointer to the dependencies on the memset execution node.
 * @param [in] numDependencies - the number of the dependencies.
 * @param [in] nodeParams -pointer to the parameters.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphAddExternalSemaphoresSignalNode(
    hipGraphNode_t* pGraphNode, hipGraph_t graph, const hipGraphNode_t* pDependencies,
    size_t numDependencies, const hipExternalSemaphoreSignalNodeParams* nodeParams);

/**
 * @brief Updates node parameters in the external semaphore signal node.
 *
 * @param [in] hNode - Node from the graph from which graphExec was instantiated.
 * @param [in] nodeParams - Pointer to the params to be set.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphExternalSemaphoresSignalNodeSetParams(
    hipGraphNode_t hNode, const hipExternalSemaphoreSignalNodeParams* nodeParams);

/**
 * @brief Updates node parameters in the external semaphore wait node.
 *
 * @param [in] hNode - Node from the graph from which graphExec was instantiated.
 * @param [in] nodeParams - Pointer to the params to be set.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphExternalSemaphoresWaitNodeSetParams(
    hipGraphNode_t hNode, const hipExternalSemaphoreWaitNodeParams* nodeParams);

/**
 * @brief Returns external semaphore signal node params.
 *
 * @param [in] hNode - Node from the graph from which graphExec was instantiated.
 * @param [out] params_out - Pointer to params.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphExternalSemaphoresSignalNodeGetParams(
    hipGraphNode_t hNode, hipExternalSemaphoreSignalNodeParams* params_out);

/**
 * @brief Returns external semaphore wait node params.
 *
 * @param [in] hNode - Node from the graph from which graphExec was instantiated.
 * @param [out] params_out - Pointer to params.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphExternalSemaphoresWaitNodeGetParams(
    hipGraphNode_t hNode, hipExternalSemaphoreWaitNodeParams* params_out);

/**
 * @brief Updates node parameters in the external semaphore signal node in the given graphExec.
 *
 * @param [in] hGraphExec - The executable graph in which to set the specified node.
 * @param [in] hNode - Node from the graph from which graphExec was instantiated.
 * @param [in] nodeParams - Pointer to the params to be set.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphExecExternalSemaphoresSignalNodeSetParams(
    hipGraphExec_t hGraphExec, hipGraphNode_t hNode,
    const hipExternalSemaphoreSignalNodeParams* nodeParams);

/**
 * @brief Updates node parameters in the external semaphore wait node in the given graphExec.
 *
 * @param [in] hGraphExec - The executable graph in which to set the specified node.
 * @param [in] hNode - Node from the graph from which graphExec was instantiated.
 * @param [in] nodeParams - Pointer to the params to be set.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphExecExternalSemaphoresWaitNodeSetParams(
    hipGraphExec_t hGraphExec, hipGraphNode_t hNode,
    const hipExternalSemaphoreWaitNodeParams* nodeParams);

/**
 * @brief Gets a memcpy node's parameters.
 *
 * @param [in] hNode - instance of the node to get parameters from.
 * @param [out] nodeParams - pointer to the parameters.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipDrvGraphMemcpyNodeGetParams(hipGraphNode_t hNode, HIP_MEMCPY3D* nodeParams);

/**
 * @brief Sets a memcpy node's parameters.
 *
 * @param [in] hNode - instance of the node to Set parameters for.
 * @param [out] nodeParams - pointer to the parameters.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipDrvGraphMemcpyNodeSetParams(hipGraphNode_t hNode, const HIP_MEMCPY3D* nodeParams);

/**
 * @brief Creates a memset node and adds it to a graph.
 *
 * @param [out] phGraphNode - pointer to graph node to create.
 * @param [in] hGraph - instance of graph to add the created node to.
 * @param [in] dependencies - const pointer to the dependencies on the memset execution node.
 * @param [in] numDependencies - number of the dependencies.
 * @param [in] memsetParams - const pointer to the parameters for the memory set.
 * @param [in] ctx - cotext related to current device.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipDrvGraphAddMemsetNode(hipGraphNode_t* phGraphNode, hipGraph_t hGraph,
                                    const hipGraphNode_t* dependencies, size_t numDependencies,
                                    const hipMemsetParams* memsetParams, hipCtx_t ctx);

/**
 * @brief Creates a memory free node and adds it to a graph
 *
 * @param [out] phGraphNode - Pointer to the graph node to create and add to the graph
 * @param [in] hGraph - Instance of the graph the node to be added
 * @param [in] dependencies - Const pointer to the node dependencies
 * @param [in] numDependencies - The number of dependencies
 * @param [in] dptr - Pointer to the memory to be freed
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipDrvGraphAddMemFreeNode(hipGraphNode_t* phGraphNode, hipGraph_t hGraph,
                                     const hipGraphNode_t* dependencies, size_t numDependencies,
                                     hipDeviceptr_t dptr);

/**
 * @brief Sets the parameters for a memcpy node in the given graphExec.
 *
 * @param [in] hGraphExec - instance of the executable graph with the node.
 * @param [in] hNode - instance of the node to set parameters to.
 * @param [in] copyParams - const pointer to the memcpy node params.
 * @param [in] ctx - cotext related to current device.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipDrvGraphExecMemcpyNodeSetParams(hipGraphExec_t hGraphExec, hipGraphNode_t hNode,
                                              const HIP_MEMCPY3D* copyParams, hipCtx_t ctx);

/**
 * @brief Sets the parameters for a memset node in the given graphExec.
 *
 * @param [in] hGraphExec - instance of the executable graph with the node.
 * @param [in] hNode - instance of the node to set parameters to.
 * @param [in] memsetParams - pointer to the parameters.
 * @param [in] ctx - cotext related to current device.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipDrvGraphExecMemsetNodeSetParams(hipGraphExec_t hGraphExec, hipGraphNode_t hNode,
                                              const hipMemsetParams* memsetParams, hipCtx_t ctx);

/**
 * @}
 */

/**
 * @defgroup Virtual Virtual Memory Management
 * @{
 * @brief This section describes the virtual memory management functions of HIP runtime API.
 *
 * @note Please note, the virtual memory management functions of HIP runtime
 * API are implemented on Linux, under development on Windows. The
 * following Virtual Memory Management APIs are not (yet)
 * supported in HIP:
 * - hipMemMapArrayAsync
 */
/**
 * @brief Frees an address range reservation made via hipMemAddressReserve
 *
 * @param [in] devPtr - starting address of the range.
 * @param [in] size - size of the range.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 */
hipError_t hipMemAddressFree(void* devPtr, size_t size);

/**
 * @brief Reserves an address range
 *
 * @param [out] ptr - starting address of the reserved range.
 * @param [in] size - size of the reservation.
 * @param [in] alignment - alignment of the address.
 * @param [in] addr - requested starting address of the range.
 * @param [in] flags - currently unused, must be zero.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 */
hipError_t hipMemAddressReserve(void** ptr, size_t size, size_t alignment, void* addr,
                                unsigned long long flags);

/**
 * @brief Creates a memory handle for the allocation described by the properties and given size
 *
 * @param [out] handle - value of the returned handle.
 * @param [in] size - size of the allocation.
 * @param [in] prop - properties of the allocation.
 * @param [in] flags - currently unused, must be zero.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 *
 * This API creates a memory allocation on the target device specified through the prop structure.
 * The prop allocation type must be specified as either #hipMemAllocationTypePinned or
 * #hipMemAllocationTypeUncached.
 * The prop location type must be specified as #hipMemLocationTypeDevice or #hipMemLocationTypeHost.
 * Any other value results in #hipErrorInvalidValue.
 */
hipError_t hipMemCreate(hipMemGenericAllocationHandle_t* handle, size_t size,
                        const hipMemAllocationProp* prop, unsigned long long flags);

/**
 * @brief Exports an allocation to a requested shareable handle type.
 *
 * @param [out] shareableHandle - value of the returned handle.
 * @param [in] handle - handle to share.
 * @param [in] handleType - type of the shareable handle.
 * @param [in] flags - currently unused, must be zero.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 *
 * @note This API is implemented on Linux and is under development on Microsoft Windows.
 */
hipError_t hipMemExportToShareableHandle(void* shareableHandle,
                                         hipMemGenericAllocationHandle_t handle,
                                         hipMemAllocationHandleType handleType,
                                         unsigned long long flags);

/**
 * @brief Get the access flags set for the given location and ptr.
 *
 * @param [out] flags - flags for this location.
 * @param [in] location - target location.
 * @param [in] ptr - address to check the access flags.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 */
hipError_t hipMemGetAccess(unsigned long long* flags, const hipMemLocation* location, void* ptr);

/**
 * @brief Calculates either the minimal or recommended granularity.
 *
 * @param [out] granularity - returned granularity.
 * @param [in] prop - location properties.
 * @param [in] option - determines which granularity to return.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 */
hipError_t hipMemGetAllocationGranularity(size_t* granularity, const hipMemAllocationProp* prop,
                                          hipMemAllocationGranularity_flags option);

/**
 * @brief Retrieve the property structure of the given handle.
 *
 * @param [out] prop - properties of the given handle.
 * @param [in] handle - handle to perform the query on.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 */
hipError_t hipMemGetAllocationPropertiesFromHandle(hipMemAllocationProp* prop,
                                                   hipMemGenericAllocationHandle_t handle);

/**
 * @brief Imports an allocation from a requested shareable handle type.
 *
 * @param [out] handle - returned value.
 * @param [in] osHandle - shareable handle representing the memory allocation.
 * @param [in] shHandleType - handle type.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 *
 * @note This API is implemented on Linux and is under development on Microsoft Windows.
 */
hipError_t hipMemImportFromShareableHandle(hipMemGenericAllocationHandle_t* handle, void* osHandle,
                                           hipMemAllocationHandleType shHandleType);

/**
 * @brief Maps an allocation handle to a reserved virtual address range.
 *
 * @param [in] ptr - address where the memory will be mapped.
 * @param [in] size - size of the mapping.
 * @param [in] offset - offset into the memory, currently must be zero.
 * @param [in] handle - memory allocation to be mapped.
 * @param [in] flags - currently unused, must be zero.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 */
hipError_t hipMemMap(void* ptr, size_t size, size_t offset, hipMemGenericAllocationHandle_t handle,
                     unsigned long long flags);

/**
 * @brief Maps or unmaps subregions of sparse HIP arrays and sparse HIP mipmapped arrays.
 *
 * @param [in] mapInfoList - list of hipArrayMapInfo.
 * @param [in] count - number of hipArrayMapInfo in mapInfoList.
 * @param [in] stream - stream identifier for the stream to use for map or unmap operations.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 */
hipError_t hipMemMapArrayAsync(hipArrayMapInfo* mapInfoList, unsigned int count,
                               hipStream_t stream);

/**
 * @brief Release a memory handle representing a memory allocation which was previously allocated
 * through hipMemCreate.
 *
 * @param [in] handle - handle of the memory allocation.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 */
hipError_t hipMemRelease(hipMemGenericAllocationHandle_t handle);

/**
 * @brief Returns the allocation handle of the backing memory allocation given the address.
 *
 * @param [out] handle - handle representing addr.
 * @param [in] addr - address to look up.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 */
hipError_t hipMemRetainAllocationHandle(hipMemGenericAllocationHandle_t* handle, void* addr);

/**
 * @brief Set the access flags for each location specified in desc for the given virtual address
 * range.
 *
 * @param [in] ptr - starting address of the virtual address range.
 * @param [in] size - size of the range.
 * @param [in] desc - array of hipMemAccessDesc.
 * @param [in] count - number of hipMemAccessDesc in desc.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 */
hipError_t hipMemSetAccess(void* ptr, size_t size, const hipMemAccessDesc* desc, size_t count);

/**
 * @brief Unmap memory allocation of a given address range.
 *
 * @param [in] ptr - starting address of the range to unmap.
 * @param [in] size - size of the virtual address range.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorNotSupported
 */
hipError_t hipMemUnmap(void* ptr, size_t size);

/**
 * @}
 */

/**
 * @defgroup GraphicsInterop Graphics Interoperability
 * @{
 * @brief This section describes graphics interoperability functions of HIP runtime API.
 */
/**
 * @brief Maps a graphics resource for access.
 *
 * @param [in] count - Number of resources to map.
 * @param [in] resources - Pointer of resources to map.
 * @param [in] stream - Stream for synchronization.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorUnknown
 * @retval #hipErrorInvalidResourceHandle
 */
hipError_t hipGraphicsMapResources(int count, hipGraphicsResource_t* resources,
                                   hipStream_t stream __dparm(0));

/**
 * @brief Get an array through which to access a subresource of a mapped graphics resource.
 *
 * @param [out] array - Pointer of array through which a subresource of resource may be accessed.
 * @param [in] resource - Mapped resource to access.
 * @param [in] arrayIndex - Array index for the subresource to access.
 * @param [in] mipLevel - Mipmap level for the subresource to access.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * @note In this API, the value of arrayIndex higher than zero is currently not supported.
 */
hipError_t hipGraphicsSubResourceGetMappedArray(hipArray_t* array, hipGraphicsResource_t resource,
                                                unsigned int arrayIndex, unsigned int mipLevel);

/**
 * @brief Gets device accessible address of a graphics resource.
 *
 * @param [out] devPtr - Pointer of device through which graphic resource may be accessed.
 * @param [out] size - Size of the buffer accessible from devPtr.
 * @param [in] resource - Mapped resource to access.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipGraphicsResourceGetMappedPointer(void** devPtr, size_t* size,
                                               hipGraphicsResource_t resource);

/**
 * @brief Unmaps graphics resources.
 *
 * @param [in] count - Number of resources to unmap.
 * @param [in] resources - Pointer of resources to unmap.
 * @param [in] stream - Stream for synchronization.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 * @retval #hipErrorUnknown
 * @retval #hipErrorContextIsDestroyed
 */
hipError_t hipGraphicsUnmapResources(int count, hipGraphicsResource_t* resources,
                                     hipStream_t stream __dparm(0));

/**
 * @brief Unregisters a graphics resource.
 *
 * @param [in] resource - Graphics resources to unregister.
 *
 * @retval #hipSuccess
 */
hipError_t hipGraphicsUnregisterResource(hipGraphicsResource_t resource);

/**
 * @}
 */

/**
 * @defgroup Surface Surface Object
 * @{
 * @brief This section describes surface object functions of HIP runtime API.
 *
 * @note APIs in this section are under development.
 */
/**
 * @brief Create a surface object.
 *
 * @param [out] pSurfObject Pointer of surface object to be created.
 * @param [in] pResDesc Pointer of suface object descriptor.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipCreateSurfaceObject(hipSurfaceObject_t* pSurfObject, const hipResourceDesc* pResDesc);

/**
 * @brief Destroy a surface object.
 *
 * @param [in] surfaceObject Surface object to be destroyed.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 */
hipError_t hipDestroySurfaceObject(hipSurfaceObject_t surfaceObject);

/**
 * @brief Enable HIP runtime logging.
 *
 * @retval #hipSuccess
 *
 * This function enables the HIP runtime logging mechanism, allowing diagnostic
 * and trace information to be captured during HIP API execution.
 *
 * @see hipExtDisableLogging, hipExtSetLoggingParams
 */
hipError_t hipExtEnableLogging(void);

/**
 * @brief Disable HIP runtime logging.
 *
 * @retval #hipSuccess
 *
 * This function disables the HIP runtime logging mechanism, stopping the capture
 * of diagnostic and trace information during HIP API execution.
 *
 * @see hipExtEnableLogging, hipExtSetLoggingParams
 */
hipError_t hipExtDisableLogging(void);

/**
 * @brief Set HIP runtime logging parameters.
 *
 * @param [in] log_level The logging verbosity level. Higher values produce more detailed output.
 * @param [in] log_size Reserved for future use. Currently not implemented.
 * @param [in] log_mask A bitmask specifying which HIP runtime components to log.
 *
 * @retval #hipSuccess
 * @retval #hipErrorInvalidValue
 *
 * This function configures the logging behavior of the HIP runtime, including
 * the verbosity level, buffer size, and which components to log.
 *
 * @see hipExtEnableLogging, hipExtDisableLogging
 */
hipError_t hipExtSetLoggingParams(size_t log_level, size_t log_size, size_t log_mask);
#ifdef __cplusplus
}
#endif

/**
 * @}
 */

#endif
