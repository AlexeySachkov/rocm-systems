/*
 * Copyright (c) Advanced Micro Devices, Inc., or its affiliates.
 *
 * SPDX-License-Identifier: MIT
 */

/**
 * @file hiprtc_decls.h
 *
 * @brief Declarations of the HIP runtime API.
 */

// WARNING: This file is generated from the HIP API spec (projects/hip/api/hiprtc.yaml).
// Do not edit it by hand: edit the spec and run projects/hip/tools/hipapigen/hipapigen.py.

#ifndef HIP_INCLUDE_HIP_HIPRTC_DECLS_H
#define HIP_INCLUDE_HIP_HIPRTC_DECLS_H

/**
 * @addtogroup GlobalDefs
 * @{
 */
#ifdef __cplusplus
extern "C" {
#endif
/**
 * @brief hiprtc error code
 */
typedef enum hiprtcResult {
  HIPRTC_SUCCESS = 0,  ///< Success
  HIPRTC_ERROR_OUT_OF_MEMORY = 1,  ///< Out of memory
  HIPRTC_ERROR_PROGRAM_CREATION_FAILURE = 2,  ///< Failed to create program
  HIPRTC_ERROR_INVALID_INPUT = 3,  ///< Invalid input
  HIPRTC_ERROR_INVALID_PROGRAM = 4,  ///< Invalid program
  HIPRTC_ERROR_INVALID_OPTION = 5,  ///< Invalid option
  HIPRTC_ERROR_COMPILATION = 6,  ///< Compilation error
  HIPRTC_ERROR_BUILTIN_OPERATION_FAILURE = 7,  ///< Failed in builtin operation
  HIPRTC_ERROR_NO_NAME_EXPRESSIONS_AFTER_COMPILATION = 8,  ///< No name expression after compilation
  HIPRTC_ERROR_NO_LOWERED_NAMES_BEFORE_COMPILATION = 9,  ///< No lowered names before compilation
  HIPRTC_ERROR_NAME_EXPRESSION_NOT_VALID = 10,  ///< Invalid name expression
  HIPRTC_ERROR_INTERNAL_ERROR = 11,  ///< Internal error
  HIPRTC_ERROR_LINKING = 100  ///< Error in linking
} hiprtcResult;

#define hiprtcJIT_option hipJitOption  ///< hiprtc JIT option

/**
 * @brief CUDA Only Maximum registers may be used in a thread, passed to compiler
 */
#define HIPRTC_JIT_MAX_REGISTERS hipJitOptionMaxRegisters

/**
 * @brief CUDA Only Number of thread per block
 */
#define HIPRTC_JIT_THREADS_PER_BLOCK hipJitOptionThreadsPerBlock

#define HIPRTC_JIT_WALL_TIME hipJitOptionWallTime  ///< CUDA Only Value for total wall clock time

/**
 * @brief CUDA Only Pointer to the buffer with logged information
 */
#define HIPRTC_JIT_INFO_LOG_BUFFER hipJitOptionInfoLogBuffer

/**
 * @brief CUDA Only Size of the buffer in bytes for logged info
 */
#define HIPRTC_JIT_INFO_LOG_BUFFER_SIZE_BYTES hipJitOptionInfoLogBufferSizeBytes

/**
 * @brief CUDA Only Pointer to the buffer with logged error(s)
 */
#define HIPRTC_JIT_ERROR_LOG_BUFFER hipJitOptionErrorLogBuffer

/**
 * @brief CUDA Only Size of the buffer in bytes for logged error(s)
 */
#define HIPRTC_JIT_ERROR_LOG_BUFFER_SIZE_BYTES hipJitOptionErrorLogBufferSizeBytes

/**
 * @brief Value of optimization level for generated codes, acceptable options -O0, -O1, -O2, -O3
 */
#define HIPRTC_JIT_OPTIMIZATION_LEVEL hipJitOptionOptimizationLevel

/**
 * @brief CUDA Only The target context, which is the default
 */
#define HIPRTC_JIT_TARGET_FROM_HIPCONTEXT hipJitOptionTargetFromContext

#define HIPRTC_JIT_TARGET hipJitOptionTarget  ///< CUDA Only JIT target

#define HIPRTC_JIT_FALLBACK_STRATEGY hipJitOptionFallbackStrategy  ///< CUDA Only Fallback strategy

/**
 * @brief CUDA Only Generate debug information
 */
#define HIPRTC_JIT_GENERATE_DEBUG_INFO hipJitOptionGenerateDebugInfo

#define HIPRTC_JIT_LOG_VERBOSE hipJitOptionLogVerbose  ///< CUDA Only Generate log verbose

/**
 * @brief CUDA Only Generate line number information
 */
#define HIPRTC_JIT_GENERATE_LINE_INFO hipJitOptionGenerateLineInfo

#define HIPRTC_JIT_CACHE_MODE hipJitOptionCacheMode  ///< CUDA Only Set cache mode

#define HIPRTC_JIT_NEW_SM3X_OPT hipJitOptionSm3xOpt  ///< CUDA Only New SM3X option. Deprecated.

#define HIPRTC_JIT_FAST_COMPILE hipJitOptionFastCompile  ///< CUDA Only Set fast compile

/**
 * @brief CUDA Only Array of device symbol names to be relocated to the host
 */
#define HIPRTC_JIT_GLOBAL_SYMBOL_NAMES hipJitOptionGlobalSymbolNames

/**
 * @brief CUDA Only Array of host addresses to be relocated to the device
 */
#define HIPRTC_JIT_GLOBAL_SYMBOL_ADDRESS hipJitOptionGlobalSymbolAddresses

/**
 * @brief CUDA Only Number of symbol count.
 */
#define HIPRTC_JIT_GLOBAL_SYMBOL_COUNT hipJitOptionGlobalSymbolCount

/**
 * @brief CUDA Only Enable link-time optimization for device code Deprecated.
 */
#define HIPRTC_JIT_LTO hipJitOptionLto

#define HIPRTC_JIT_FTZ hipJitOptionFtz  ///< CUDA Only Set single-precision denormals. Deprecated.

/**
 * @brief CUDA Only Set single-precision floating-point division and reciprocals Deprecated.
 */
#define HIPRTC_JIT_PREC_DIV hipJitOptionPrecDiv

/**
 * @brief CUDA Only Set single-precision floating-point square root Deprecated.
 */
#define HIPRTC_JIT_PREC_SQRT hipJitOptionPrecSqrt

/**
 * @brief CUDA Only Enable floating-point multiplies and adds/subtracts operations Deprecated.
 */
#define HIPRTC_JIT_FMA hipJitOptionFma

/**
 * @brief CUDA Only Generates Position Independent code
 */
#define HIPRTC_JIT_POSITION_INDEPENDENT_CODE hipJitOptionPositionIndependentCode

/**
 * @brief CUDA Only Hints to JIT compiler the minimum number of CTAs frin kernel's grid to be mapped
 * to SM
 */
#define HIPRTC_JIT_MIN_CTA_PER_SM hipJitOptionMinCTAPerSM

/**
 * @brief CUDA only Maximum number of threads in a thread block
 */
#define HIPRTC_JIT_MAX_THREADS_PER_BLOCK hipJitOptionMaxThreadsPerBlock

/**
 * @brief CUDA only Override Directive Values
 */
#define HIPRTC_JIT_OVERRIDE_DIRECT_VALUES hipJitOptionOverrideDirectiveValues

#define HIPRTC_JIT_NUM_OPTIONS hipJitOptionNumOptions  ///< Number of options

/**
 * @brief HIP Only Linker options to be passed on to compiler
 */
#define HIPRTC_JIT_IR_TO_ISA_OPT_EXT hipJitOptionIRtoISAOptExt

/**
 * @brief HIP Only Count of linker options to be passed on to
 */
#define HIPRTC_JIT_IR_TO_ISA_OPT_COUNT_EXT hipJitOptionIRtoISAOptCountExt

#define hiprtcJITInputType hipJitInputType  ///< hiprtc JIT input type

#define HIPRTC_JIT_INPUT_CUBIN hipJitInputCubin  ///< Cuda only Input Cubin

#define HIPRTC_JIT_INPUT_PTX hipJitInputPtx  ///< Cuda only Input PTX

#define HIPRTC_JIT_INPUT_FATBINARY hipJitInputFatBinary  ///< Cuda Only Input FAT Binary

/**
 * @brief Cuda Only Host Object with embedded device code
 */
#define HIPRTC_JIT_INPUT_OBJECT hipJitInputObject

/**
 * @brief Cuda Only Archive of Host Objects with embedded device code
 */
#define HIPRTC_JIT_INPUT_LIBRARY hipJitInputLibrary

/**
 * @brief CUDA only High Level intermediate code for LTO Deprecated.
 */
#define HIPRTC_JIT_INPUT_NVVM hipJitInputNvvm

/**
 * @brief Count of Legacy Input Types
 */
#define HIPRTC_JIT_NUM_LEGACY_INPUT_TYPES hipJitNumLegacyInputTypes

/**
 * @brief HIP Only LLVM Bitcode or IR assembly
 */
#define HIPRTC_JIT_INPUT_LLVM_BITCODE hipJitInputLLVMBitcode

/**
 * @brief HIP Only LLVM Clang Bundled Code
 */
#define HIPRTC_JIT_INPUT_LLVM_BUNDLED_BITCODE hipJitInputLLVMBundledBitcode

/**
 * @brief HIP Only LLVM Archives of Bundled Bitcode
 */
#define HIPRTC_JIT_INPUT_LLVM_ARCHIVES_OF_BUNDLED_BITCODE hipJitInputLLVMArchivesOfBundledBitcode

#define HIPRTC_JIT_INPUT_SPIRV hipJitInputSpirv  ///< HIP Only SPIRV Code Object

#define HIPRTC_JIT_NUM_INPUT_TYPES hipJitNumInputTypes  ///< Count of Input Types

/**
 * @}
 */

/**
 * @defgroup Runtime Runtime Compilation
 * @{
 * @brief Compiling HIP programs at run time, and linking the results (libhiprtc).
 */
/**
 * @brief hiprtc link state
 */
typedef struct ihiprtcLinkState* hiprtcLinkState;

/**
 * @brief Returns text string message to explain the error which occurred
 *
 * @param [in] result code to convert to string.
 *
 * @returns const char pointer to the NULL-terminated error string
 *
 * @warning In HIP, this function returns the name of the error, if the hiprtc result is defined, it
 * will return "Invalid HIPRTC error code"
 *
 * @see hiprtcResult
 */
const char* hiprtcGetErrorString(hiprtcResult result);

/**
 * @brief Sets the parameters as major and minor version.
 *
 * @param [out] major HIP Runtime Compilation major version.
 * @param [out] minor HIP Runtime Compilation minor version.
 *
 * @returns #HIPRTC_ERROR_INVALID_INPUT, #HIPRTC_SUCCESS
 */
hiprtcResult hiprtcVersion(int* major, int* minor);

/**
 * @brief hiprtc program
 */
typedef struct _hiprtcProgram* hiprtcProgram;

/**
 * @brief Adds the given name exprssion to the runtime compilation program.
 *
 * @param [in] prog runtime compilation program instance.
 * @param [in] name_expression const char pointer to the name expression.
 *
 * @returns #HIPRTC_SUCCESS
 *
 * If const char pointer is NULL, it will return #HIPRTC_ERROR_INVALID_INPUT.
 *
 * @see hiprtcResult
 */
hiprtcResult hiprtcAddNameExpression(hiprtcProgram prog, const char* name_expression);

/**
 * @brief Compiles the given runtime compilation program.
 *
 * @param [in] prog runtime compilation program instance.
 * @param [in] numOptions number of compiler options.
 * @param [in] options compiler options as const array of strins.
 *
 * @returns #HIPRTC_SUCCESS
 *
 * If the compiler failed to build the runtime compilation program,
 * it will return #HIPRTC_ERROR_COMPILATION.
 *
 * @see hiprtcResult
 */
hiprtcResult hiprtcCompileProgram(hiprtcProgram prog, int numOptions, const char* const* options);

/**
 * @brief Creates an instance of hiprtcProgram with the given input parameters, and sets the output
 * hiprtcProgram prog with it.
 *
 * @param [in,out] prog runtime compilation program instance.
 * @param [in] src const char pointer to the program source.
 * @param [in] name const char pointer to the program name.
 * @param [in] numHeaders number of headers.
 * @param [in] headers array of strings pointing to headers.
 * @param [in] includeNames array of strings pointing to names included in program source.
 *
 * @returns #HIPRTC_SUCCESS
 *
 * Any invalide input parameter, it will return #HIPRTC_ERROR_INVALID_INPUT
 * or #HIPRTC_ERROR_INVALID_PROGRAM.
 *
 * If failed to create the program, it will return #HIPRTC_ERROR_PROGRAM_CREATION_FAILURE.
 *
 * @see hiprtcResult
 */
hiprtcResult hiprtcCreateProgram(hiprtcProgram* prog, const char* src, const char* name,
                                 int numHeaders, const char* const* headers,
                                 const char* const* includeNames);

/**
 * @brief Destroys an instance of given hiprtcProgram.
 *
 * @param [in] prog runtime compilation program instance.
 *
 * @returns #HIPRTC_SUCCESS
 *
 * If prog is NULL, it will return #HIPRTC_ERROR_INVALID_INPUT.
 *
 * @see hiprtcResult
 */
hiprtcResult hiprtcDestroyProgram(hiprtcProgram* prog);

/**
 * @brief Gets the lowered (mangled) name from an instance of hiprtcProgram with the given input
 * parameters, and sets the output lowered_name with it.
 *
 * @param [in] prog runtime compilation program instance.
 * @param [in] name_expression const char pointer to the name expression.
 * @param [in,out] lowered_name const char array to the lowered (mangled) name.
 *
 * @returns #HIPRTC_SUCCESS
 *
 * If any invalide nullptr input parameters, it will return #HIPRTC_ERROR_INVALID_INPUT
 *
 * If name_expression is not found, it will return #HIPRTC_ERROR_NAME_EXPRESSION_NOT_VALID
 *
 * If failed to get lowered_name from the program, it will return #HIPRTC_ERROR_COMPILATION.
 *
 * @see hiprtcResult
 */
hiprtcResult hiprtcGetLoweredName(hiprtcProgram prog, const char* name_expression,
                                  const char** lowered_name);

/**
 * @brief Gets the log generated by the runtime compilation program instance.
 *
 * @param [in] prog runtime compilation program instance.
 * @param [out] log memory pointer to the generated log.
 *
 * @returns #HIPRTC_SUCCESS
 *
 * @see hiprtcResult
 */
hiprtcResult hiprtcGetProgramLog(hiprtcProgram prog, char* log);

/**
 * @brief Gets the size of log generated by the runtime compilation program instance.
 *
 * @param [in] prog runtime compilation program instance.
 * @param [out] logSizeRet size of generated log.
 *
 * @returns #HIPRTC_SUCCESS
 *
 * @see hiprtcResult
 */
hiprtcResult hiprtcGetProgramLogSize(hiprtcProgram prog, size_t* logSizeRet);

/**
 * @brief Gets the pointer of compilation binary by the runtime compilation program instance.
 *
 * @param [in] prog runtime compilation program instance.
 * @param [out] code char pointer to binary.
 *
 * @returns #HIPRTC_SUCCESS
 *
 * @see hiprtcResult
 */
hiprtcResult hiprtcGetCode(hiprtcProgram prog, char* code);

/**
 * @brief Gets the size of compilation binary by the runtime compilation program instance.
 *
 * @param [in] prog runtime compilation program instance.
 * @param [out] codeSizeRet the size of binary.
 *
 * @returns #HIPRTC_SUCCESS
 *
 * @see hiprtcResult
 */
hiprtcResult hiprtcGetCodeSize(hiprtcProgram prog, size_t* codeSizeRet);

/**
 * @brief Gets the pointer of compiled bitcode by the runtime compilation program instance.
 *
 * @param [in] prog runtime compilation program instance.
 * @param [out] bitcode char pointer to bitcode.
 *
 * @returns HIPRTC_SUCCESS
 *
 * @see hiprtcResult
 */
hiprtcResult hiprtcGetBitcode(hiprtcProgram prog, char* bitcode);

/**
 * @brief Gets the size of compiled bitcode by the runtime compilation program instance.
 *
 * @param [in] prog runtime compilation program instance.
 * @param [out] bitcode_size the size of bitcode.
 *
 * @returns #HIPRTC_SUCCESS
 *
 * @see hiprtcResult
 */
hiprtcResult hiprtcGetBitcodeSize(hiprtcProgram prog, size_t* bitcode_size);

/**
 * @brief Creates the link instance via hiprtc APIs.
 *
 * @param [in] num_options Number of options
 * @param [in] option_ptr Array of options
 * @param [in] option_vals_pptr Array of option values cast to void*
 * @param [out] hip_link_state_ptr hiprtc link state created upon success
 *
 * @returns #HIPRTC_SUCCESS, #HIPRTC_ERROR_INVALID_INPUT, #HIPRTC_ERROR_INVALID_OPTION
 *
 * @see hiprtcResult
 */
hiprtcResult hiprtcLinkCreate(unsigned int num_options, hiprtcJIT_option* option_ptr,
                              void** option_vals_pptr, hiprtcLinkState* hip_link_state_ptr);

/**
 * @brief Adds a file with bit code to be linked with options
 *
 * @param [in] hip_link_state hiprtc link state
 * @param [in] input_type Type of the input data or bitcode
 * @param [in] file_path Path to the input file where bitcode is present
 * @param [in] num_options Size of the options
 * @param [in] options_ptr Array of options applied to this input
 * @param [in] option_values Array of option values cast to void*
 *
 * @returns #HIPRTC_SUCCESS
 *
 * If input values are invalid, it will
 * @return #HIPRTC_ERROR_INVALID_INPUT
 *
 * @see hiprtcResult
 */
hiprtcResult hiprtcLinkAddFile(hiprtcLinkState hip_link_state, hiprtcJITInputType input_type,
                               const char* file_path, unsigned int num_options,
                               hiprtcJIT_option* options_ptr, void** option_values);

/**
 * @brief Completes the linking of the given program.
 *
 * @param [in] hip_link_state hiprtc link state
 * @param [in] input_type Type of the input data or bitcode
 * @param [in] image Input data which is null terminated
 * @param [in] image_size Size of the input data
 * @param [in] name Optional name for this input
 * @param [in] num_options Size of the options
 * @param [in] options_ptr Array of options applied to this input
 * @param [in] option_values Array of option values cast to void*
 *
 * @returns #HIPRTC_SUCCESS, #HIPRTC_ERROR_INVALID_INPUT
 *
 * If adding the file fails, it will
 * @return #HIPRTC_ERROR_PROGRAM_CREATION_FAILURE
 *
 * @see hiprtcResult
 */
hiprtcResult hiprtcLinkAddData(hiprtcLinkState hip_link_state, hiprtcJITInputType input_type,
                               void* image, size_t image_size, const char* name,
                               unsigned int num_options, hiprtcJIT_option* options_ptr,
                               void** option_values);

/**
 * @brief Completes the linking of the given program.
 *
 * @param [in] hip_link_state hiprtc link state
 * @param [out] bin_out Upon success, points to the output binary
 * @param [out] size_out Size of the binary is stored (optional)
 *
 * @returns #HIPRTC_SUCCESS
 *
 * If adding the data fails, it will
 * @return #HIPRTC_ERROR_LINKING
 *
 * @see hiprtcResult
 */
hiprtcResult hiprtcLinkComplete(hiprtcLinkState hip_link_state, void** bin_out, size_t* size_out);

/**
 * @brief Deletes the link instance via hiprtc APIs.
 *
 * @param [in] hip_link_state link state instance
 *
 * @returns #HIPRTC_SUCCESS
 *
 * @see hiprtcResult
 */
hiprtcResult hiprtcLinkDestroy(hiprtcLinkState hip_link_state);
#ifdef __cplusplus
}
#endif

/**
 * @}
 */

#endif
