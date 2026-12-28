/*
 * Copyright (c) Advanced Micro Devices, Inc., or its affiliates.
 *
 * SPDX-License-Identifier: MIT
 */

// This is the entry point of all APIs we need to support. This file needs to
// guarantee ABI stability so we need to see all versions. The entry points themselves are
// generated (hip_api_entry_points.inc); this file provides what they use.
#include <hip/amd_detail/hip_api_trace.hpp>
#include <hip/hip_deprecated.h> // For hipDeviceProp_tR0000
#include "hip_internal.hpp"
#include "utils/flags.hpp"
#include "utils/debug.hpp"
#include <exception>
#include <tuple>

#if defined(__GNUC__)
#define __forceinline __inline__ __attribute__((always_inline))
#endif

namespace hip {
const HipDispatchTable* GetHipDispatchTable();
const HipCompilerDispatchTable* GetHipCompilerDispatchTable();
const HipToolsDispatchTable* GetHipToolsDispatchTable();

// ================================================================================================
// Generic exception handler - returns default value for non-hipError_t types
template <typename T>
__forceinline T HandleException() {
  std::ignore = HandleException<hipError_t>();
  return T();
}

// ================================================================================================
// Specialization for hipError_t with full exception handling
template <> hipError_t HandleException<hipError_t>() {
  try {
    throw;
  } catch (const std::bad_alloc&) {
    LogPrintfError("HIP Exception: C++ BadAlloc\n");
    return hipErrorOutOfMemory;
  } catch (const std::nested_exception& e) {
    LogPrintfError("HIP Exception: C++ Callback Threw, forwarding.\n");
    e.rethrow_nested();
  } catch (const std::exception& e) {
    LogPrintfError("HIP Exception: C++ Exception: %s\n", e.what());
    return hipErrorUnknown;
  } catch (...) {
    assert(false && "HIP Exception: Unhandled.");
    return hipErrorUnknown;
  }
}
}  // namespace hip

#define TRY try {
#define CATCH } catch(...) { HIP_RETURN(hip::HandleException<hipError_t>()); }
#define CATCHRET(RETURN_TYPE) } catch(...) { return hip::HandleException<RETURN_TYPE>(); }

// The exported HIP API functions, each calling its dispatch table slot. Generated from the HIP
// API dispatch table spec (projects/hip/api/dispatch/hip_api_trace.yaml) into the build tree.
#include "hip_api_entry_points.inc"
