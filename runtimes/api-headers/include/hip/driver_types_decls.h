/*
 * Copyright (c) Advanced Micro Devices, Inc., or its affiliates.
 *
 * SPDX-License-Identifier: MIT
 */

/**
 * @file driver_types_decls.h
 *
 * @brief Declarations of the HIP API: Driver Types.
 */

// WARNING: This file is generated from the HIP API spec (projects/hip/api/hip_runtime_api.yaml).
// Do not edit it by hand: edit the spec and run projects/hip/tools/hipapigen/hipapigen.py.

#ifndef HIP_INCLUDE_HIP_DRIVER_TYPES_DECLS_H
#define HIP_INCLUDE_HIP_DRIVER_TYPES_DECLS_H

/**
 * @defgroup DriverTypes Driver Types
 * @{
 * @brief This section describes the driver data types.
 */
typedef void* hipDeviceptr_t;

/**
 * @brief HIP channel format kinds
 */
typedef enum hipChannelFormatKind {
  hipChannelFormatKindSigned = 0,    ///< Signed channel format
  hipChannelFormatKindUnsigned = 1,  ///< Unsigned channel format
  hipChannelFormatKindFloat = 2,     ///< Float channel format
  hipChannelFormatKindNone = 3       ///< No channel format
} hipChannelFormatKind;

/**
 * @brief HIP channel format descriptor
 */
typedef struct hipChannelFormatDesc {
  int x;
  int y;
  int z;
  int w;
  enum hipChannelFormatKind f;  ///< Channel format kind
} hipChannelFormatDesc;

/**
 * @brief The hipTexRefSetArray function flags parameter override format value
 */
#define HIP_TRSA_OVERRIDE_FORMAT 0x01

/**
 * @brief The hipTexRefSetFlags function flags parameter read as integer value
 */
#define HIP_TRSF_READ_AS_INTEGER 0x01

/**
 * @brief The hipTexRefSetFlags function flags parameter normalized coordinate value
 */
#define HIP_TRSF_NORMALIZED_COORDINATES 0x02

#define HIP_TRSF_SRGB 0x10  ///< The hipTexRefSetFlags function flags parameter srgb value
typedef struct hipArray* hipArray_t;
typedef const struct hipArray* hipArray_const_t;

/**
 * @brief HIP array format
 */
typedef enum hipArray_Format {
  HIP_AD_FORMAT_UNSIGNED_INT8 = 0x01,   ///< Unsigned 8-bit array format
  HIP_AD_FORMAT_UNSIGNED_INT16 = 0x02,  ///< Unsigned 16-bit array format
  HIP_AD_FORMAT_UNSIGNED_INT32 = 0x03,  ///< Unsigned 32-bit array format
  HIP_AD_FORMAT_SIGNED_INT8 = 0x08,     ///< Signed 8-bit array format
  HIP_AD_FORMAT_SIGNED_INT16 = 0x09,    ///< Signed 16-bit array format
  HIP_AD_FORMAT_SIGNED_INT32 = 0x0a,    ///< Signed 32-bit array format
  HIP_AD_FORMAT_HALF = 0x10,            ///< Half array format
  HIP_AD_FORMAT_FLOAT = 0x20            ///< Float array format
} hipArray_Format;

/**
 * @brief HIP array descriptor
 */
typedef struct HIP_ARRAY_DESCRIPTOR {
  size_t Width;                 ///< Width of the array
  size_t Height;                ///< Height of the array
  enum hipArray_Format Format;  ///< Format of the array
  unsigned int NumChannels;     ///< Number of channels of the array
} HIP_ARRAY_DESCRIPTOR;

/**
 * @brief HIP 3D array descriptor
 */
typedef struct HIP_ARRAY3D_DESCRIPTOR {
  size_t Width;                 ///< Width of the array
  size_t Height;                ///< Height of the array
  size_t Depth;                 ///< Depth of the array
  enum hipArray_Format Format;  ///< Format of the array
  unsigned int NumChannels;     ///< Number of channels of the array
  unsigned int Flags;           ///< Flags of the array
} HIP_ARRAY3D_DESCRIPTOR;

/**
 * @brief HIP mipmapped array
 */
typedef struct hipMipmappedArray {
  void* data;                        ///< Data pointer of the mipmapped array
  struct hipChannelFormatDesc desc;  ///< Description of the mipmapped array
  unsigned int type;                 ///< Type of the mipmapped array
  unsigned int width;                ///< Width of the mipmapped array
  unsigned int height;               ///< Height of the mipmapped array
  unsigned int depth;                ///< Depth of the mipmapped array
  unsigned int min_mipmap_level;     ///< Minimum level of the mipmapped array
  unsigned int max_mipmap_level;     ///< Maximum level of the mipmapped array
  unsigned int flags;                ///< Flags of the mipmapped array
  enum hipArray_Format format;       ///< Format of the mipmapped array
  unsigned int num_channels;         ///< Number of channels of the mipmapped array
} hipMipmappedArray;

/**
 * @brief HIP mipmapped array pointer
 */
typedef struct hipMipmappedArray* hipMipmappedArray_t;
typedef hipMipmappedArray_t hipmipmappedArray;
typedef const struct hipMipmappedArray* hipMipmappedArray_const_t;

/**
 * @brief HIP resource types
 */
typedef enum hipResourceType {
  hipResourceTypeArray = 0x00,           ///< Array resource
  hipResourceTypeMipmappedArray = 0x01,  ///< Mipmapped array resource
  hipResourceTypeLinear = 0x02,          ///< Linear resource
  hipResourceTypePitch2D = 0x03          ///< Pitch 2D resource
} hipResourceType;

typedef enum HIPresourcetype_enum {
  HIP_RESOURCE_TYPE_ARRAY = 0x00,            ///< Array resource
  HIP_RESOURCE_TYPE_MIPMAPPED_ARRAY = 0x01,  ///< Mipmapped array resource
  HIP_RESOURCE_TYPE_LINEAR = 0x02,           ///< Linear resource
  HIP_RESOURCE_TYPE_PITCH2D = 0x03           ///< Pitch 2D resource
} HIPresourcetype;

typedef HIPresourcetype hipResourcetype;

/**
 * @brief HIP texture address modes
 */
typedef enum HIPaddress_mode_enum {
  HIP_TR_ADDRESS_MODE_WRAP = 0,    ///< Wrap address mode
  HIP_TR_ADDRESS_MODE_CLAMP = 1,   ///< Clamp address mode
  HIP_TR_ADDRESS_MODE_MIRROR = 2,  ///< Mirror address mode
  HIP_TR_ADDRESS_MODE_BORDER = 3   ///< Border address mode
} HIPaddress_mode;

/**
 * @brief HIP filter modes
 */
typedef enum HIPfilter_mode_enum {
  HIP_TR_FILTER_MODE_POINT = 0,  ///< Filter mode point
  HIP_TR_FILTER_MODE_LINEAR = 1  ///< Filter mode linear
} HIPfilter_mode;

/**
 * @brief HIP texture descriptor
 */
typedef struct HIP_TEXTURE_DESC_st {
  HIPaddress_mode addressMode[3];   ///< Address modes
  HIPfilter_mode filterMode;        ///< Filter mode
  unsigned int flags;               ///< Flags
  unsigned int maxAnisotropy;       ///< Maximum anisotropy ratio
  HIPfilter_mode mipmapFilterMode;  ///< Mipmap filter mode
  float mipmapLevelBias;            ///< Mipmap level bias
  float minMipmapLevelClamp;        ///< Mipmap minimum level clamp
  float maxMipmapLevelClamp;        ///< Mipmap maximum level clamp
  float borderColor[4];             ///< Border Color
  int reserved[12];
} HIP_TEXTURE_DESC;

/**
 * @brief HIP texture resource view formats
 */
typedef enum hipResourceViewFormat {
  hipResViewFormatNone = 0x00,                       ///< No resource view format (use underlying
                                                     ///< resource format)
  hipResViewFormatUnsignedChar1 = 0x01,              ///< 1 channel, unsigned 8-bit integers
  hipResViewFormatUnsignedChar2 = 0x02,              ///< 2 channels, unsigned 8-bit integers
  hipResViewFormatUnsignedChar4 = 0x03,              ///< 4 channels, unsigned 8-bit integers
  hipResViewFormatSignedChar1 = 0x04,                ///< 1 channel, signed 8-bit integers
  hipResViewFormatSignedChar2 = 0x05,                ///< 2 channels, signed 8-bit integers
  hipResViewFormatSignedChar4 = 0x06,                ///< 4 channels, signed 8-bit integers
  hipResViewFormatUnsignedShort1 = 0x07,             ///< 1 channel, unsigned 16-bit integers
  hipResViewFormatUnsignedShort2 = 0x08,             ///< 2 channels, unsigned 16-bit integers
  hipResViewFormatUnsignedShort4 = 0x09,             ///< 4 channels, unsigned 16-bit integers
  hipResViewFormatSignedShort1 = 0x0a,               ///< 1 channel, signed 16-bit integers
  hipResViewFormatSignedShort2 = 0x0b,               ///< 2 channels, signed 16-bit integers
  hipResViewFormatSignedShort4 = 0x0c,               ///< 4 channels, signed 16-bit integers
  hipResViewFormatUnsignedInt1 = 0x0d,               ///< 1 channel, unsigned 32-bit integers
  hipResViewFormatUnsignedInt2 = 0x0e,               ///< 2 channels, unsigned 32-bit integers
  hipResViewFormatUnsignedInt4 = 0x0f,               ///< 4 channels, unsigned 32-bit integers
  hipResViewFormatSignedInt1 = 0x10,                 ///< 1 channel, signed 32-bit integers
  hipResViewFormatSignedInt2 = 0x11,                 ///< 2 channels, signed 32-bit integers
  hipResViewFormatSignedInt4 = 0x12,                 ///< 4 channels, signed 32-bit integers
  hipResViewFormatHalf1 = 0x13,                      ///< 1 channel, 16-bit floating point
  hipResViewFormatHalf2 = 0x14,                      ///< 2 channels, 16-bit floating point
  hipResViewFormatHalf4 = 0x15,                      ///< 4 channels, 16-bit floating point
  hipResViewFormatFloat1 = 0x16,                     ///< 1 channel, 32-bit floating point
  hipResViewFormatFloat2 = 0x17,                     ///< 2 channels, 32-bit floating point
  hipResViewFormatFloat4 = 0x18,                     ///< 4 channels, 32-bit floating point
  hipResViewFormatUnsignedBlockCompressed1 = 0x19,   ///< Block-compressed 1
  hipResViewFormatUnsignedBlockCompressed2 = 0x1a,   ///< Block-compressed 2
  hipResViewFormatUnsignedBlockCompressed3 = 0x1b,   ///< Block-compressed 3
  hipResViewFormatUnsignedBlockCompressed4 = 0x1c,   ///< Block-compressed 4 unsigned
  hipResViewFormatSignedBlockCompressed4 = 0x1d,     ///< Block-compressed 4 signed
  hipResViewFormatUnsignedBlockCompressed5 = 0x1e,   ///< Block-compressed 5 unsigned
  hipResViewFormatSignedBlockCompressed5 = 0x1f,     ///< Block-compressed 5 signed
  hipResViewFormatUnsignedBlockCompressed6H = 0x20,  ///< Block-compressed 6 unsigned half-float
  hipResViewFormatSignedBlockCompressed6H = 0x21,    ///< Block-compressed 6 signed half-float
  hipResViewFormatUnsignedBlockCompressed7 = 0x22    ///< Block-compressed 7
} hipResourceViewFormat;

/**
 * @brief HIP texture resource view formats
 */
typedef enum HIPresourceViewFormat_enum {
  HIP_RES_VIEW_FORMAT_NONE = 0x00,           ///< No resource view format (use underlying resource
                                             ///< format)
  HIP_RES_VIEW_FORMAT_UINT_1X8 = 0x01,       ///< 1 channel, unsigned 8-bit integers
  HIP_RES_VIEW_FORMAT_UINT_2X8 = 0x02,       ///< 2 channels, unsigned 8-bit integers
  HIP_RES_VIEW_FORMAT_UINT_4X8 = 0x03,       ///< 4 channels, unsigned 8-bit integers
  HIP_RES_VIEW_FORMAT_SINT_1X8 = 0x04,       ///< 1 channel, signed 8-bit integers
  HIP_RES_VIEW_FORMAT_SINT_2X8 = 0x05,       ///< 2 channels, signed 8-bit integers
  HIP_RES_VIEW_FORMAT_SINT_4X8 = 0x06,       ///< 4 channels, signed 8-bit integers
  HIP_RES_VIEW_FORMAT_UINT_1X16 = 0x07,      ///< 1 channel, unsigned 16-bit integers
  HIP_RES_VIEW_FORMAT_UINT_2X16 = 0x08,      ///< 2 channels, unsigned 16-bit integers
  HIP_RES_VIEW_FORMAT_UINT_4X16 = 0x09,      ///< 4 channels, unsigned 16-bit integers
  HIP_RES_VIEW_FORMAT_SINT_1X16 = 0x0a,      ///< 1 channel, signed 16-bit integers
  HIP_RES_VIEW_FORMAT_SINT_2X16 = 0x0b,      ///< 2 channels, signed 16-bit integers
  HIP_RES_VIEW_FORMAT_SINT_4X16 = 0x0c,      ///< 4 channels, signed 16-bit integers
  HIP_RES_VIEW_FORMAT_UINT_1X32 = 0x0d,      ///< 1 channel, unsigned 32-bit integers
  HIP_RES_VIEW_FORMAT_UINT_2X32 = 0x0e,      ///< 2 channels, unsigned 32-bit integers
  HIP_RES_VIEW_FORMAT_UINT_4X32 = 0x0f,      ///< 4 channels, unsigned 32-bit integers
  HIP_RES_VIEW_FORMAT_SINT_1X32 = 0x10,      ///< 1 channel, signed 32-bit integers
  HIP_RES_VIEW_FORMAT_SINT_2X32 = 0x11,      ///< 2 channels, signed 32-bit integers
  HIP_RES_VIEW_FORMAT_SINT_4X32 = 0x12,      ///< 4 channels, signed 32-bit integers
  HIP_RES_VIEW_FORMAT_FLOAT_1X16 = 0x13,     ///< 1 channel, 16-bit floating point
  HIP_RES_VIEW_FORMAT_FLOAT_2X16 = 0x14,     ///< 2 channels, 16-bit floating point
  HIP_RES_VIEW_FORMAT_FLOAT_4X16 = 0x15,     ///< 4 channels, 16-bit floating point
  HIP_RES_VIEW_FORMAT_FLOAT_1X32 = 0x16,     ///< 1 channel, 32-bit floating point
  HIP_RES_VIEW_FORMAT_FLOAT_2X32 = 0x17,     ///< 2 channels, 32-bit floating point
  HIP_RES_VIEW_FORMAT_FLOAT_4X32 = 0x18,     ///< 4 channels, 32-bit floating point
  HIP_RES_VIEW_FORMAT_UNSIGNED_BC1 = 0x19,   ///< Block-compressed 1
  HIP_RES_VIEW_FORMAT_UNSIGNED_BC2 = 0x1a,   ///< Block-compressed 2
  HIP_RES_VIEW_FORMAT_UNSIGNED_BC3 = 0x1b,   ///< Block-compressed 3
  HIP_RES_VIEW_FORMAT_UNSIGNED_BC4 = 0x1c,   ///< Block-compressed 4 unsigned
  HIP_RES_VIEW_FORMAT_SIGNED_BC4 = 0x1d,     ///< Block-compressed 4 signed
  HIP_RES_VIEW_FORMAT_UNSIGNED_BC5 = 0x1e,   ///< Block-compressed 5 unsigned
  HIP_RES_VIEW_FORMAT_SIGNED_BC5 = 0x1f,     ///< Block-compressed 5 signed
  HIP_RES_VIEW_FORMAT_UNSIGNED_BC6H = 0x20,  ///< Block-compressed 6 unsigned half-float
  HIP_RES_VIEW_FORMAT_SIGNED_BC6H = 0x21,    ///< Block-compressed 6 signed half-float
  HIP_RES_VIEW_FORMAT_UNSIGNED_BC7 = 0x22    ///< Block-compressed 7
} HIPresourceViewFormat;

/**
 * @brief HIP resource descriptor
 */
typedef struct hipResourceDesc {
  enum hipResourceType resType;  ///< Resource type
  union {
    struct {
      hipArray_t array;  ///< HIP array
    } array;
    struct {
      hipMipmappedArray_t mipmap;  ///< HIP mipmapped array
    } mipmap;
    struct {
      void* devPtr;                      ///< Device pointer
      struct hipChannelFormatDesc desc;  ///< Channel format description
      size_t sizeInBytes;                ///< Size in bytes
    } linear;
    struct {
      void* devPtr;                      ///< Device pointer
      struct hipChannelFormatDesc desc;  ///< Channel format description
      size_t width;                      ///< Width of the array in elements
      size_t height;                     ///< Height of the array in elements
      size_t pitchInBytes;               ///< Pitch between two rows in bytes
    } pitch2D;
  } res;
} hipResourceDesc;

/**
 * @brief HIP resource view descriptor struct
 */
typedef struct HIP_RESOURCE_DESC_st {
  HIPresourcetype resType;  ///< Resource type
  union {
    struct {
      hipArray_t hArray;  ///< HIP array
    } array;
    struct {
      hipMipmappedArray_t hMipmappedArray;  ///< HIP mipmapped array
    } mipmap;
    struct {
      hipDeviceptr_t devPtr;     ///< Device pointer
      hipArray_Format format;    ///< Array format
      unsigned int numChannels;  ///< Channels per array element
      size_t sizeInBytes;        ///< Size in bytes
    } linear;
    struct {
      hipDeviceptr_t devPtr;     ///< Device pointer
      hipArray_Format format;    ///< Array format
      unsigned int numChannels;  ///< Channels per array element
      size_t width;              ///< Width of the array in elements
      size_t height;             ///< Height of the array in elements
      size_t pitchInBytes;       ///< Pitch between two rows in bytes
    } pitch2D;
    struct {
      int reserved[32];
    } reserved;
  } res;
  unsigned int flags;  ///< Flags (must be zero)
} HIP_RESOURCE_DESC;

/**
 * @brief HIP resource view descriptor
 */
struct hipResourceViewDesc {
  enum hipResourceViewFormat format;  ///< Resource view format
  size_t width;                       ///< Width of the resource view
  size_t height;                      ///< Height of the resource view
  size_t depth;                       ///< Depth of the resource view
  unsigned int firstMipmapLevel;      ///< First defined mipmap level
  unsigned int lastMipmapLevel;       ///< Last defined mipmap level
  unsigned int firstLayer;            ///< First layer index
  unsigned int lastLayer;             ///< Last layer index
};

/**
 * @brief Resource view descriptor
 */
typedef struct HIP_RESOURCE_VIEW_DESC_st {
  HIPresourceViewFormat format;   ///< Resource view format
  size_t width;                   ///< Width of the resource view
  size_t height;                  ///< Height of the resource view
  size_t depth;                   ///< Depth of the resource view
  unsigned int firstMipmapLevel;  ///< First defined mipmap level
  unsigned int lastMipmapLevel;   ///< Last defined mipmap level
  unsigned int firstLayer;        ///< First layer index
  unsigned int lastLayer;         ///< Last layer index
  unsigned int reserved[16];
} HIP_RESOURCE_VIEW_DESC;

/**
 * @}
 */

#endif
