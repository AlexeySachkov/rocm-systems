/*
 * Copyright (c) Advanced Micro Devices, Inc., or its affiliates.
 *
 * SPDX-License-Identifier: MIT
 */

// HipToolsDispatchTable, written by hand: its slots are callbacks between the runtime and the tools,
// not HIP API functions. hip_api_trace.hpp, generated from the HIP API specs
// (projects/hip/api/dispatch/hip_api_trace.yaml), includes this header.
//
// The tables are ABI: only append slots, and never reorder, remove or change existing ones. The
// HIP_ENFORCE_ABI checks in clr's hip_api_trace.cpp record the layout.

#pragma once

#include <hip/hip_runtime.h>

// The version of HipToolsDispatchTable, frozen like those of the other tables (hip_api_trace.hpp).
#define HIP_TOOLS_API_TABLE_MAJOR_VERSION 0
#define HIP_TOOLS_API_TABLE_STEP_VERSION 1

// Types of the HipToolsDispatchTable slots
typedef void (*t___hipReportDevices)(size_t numDevices, const hipUUID* uuids);
typedef void (*t___hipTriggerReportDevices)(void);

// HIP Tools dispatch table: callbacks between the runtime and the tools, which are not HIP API
// functions.
struct HipToolsDispatchTable {
  size_t size;
  // Callback implemented and registered in profiler, called in hip.
  t___hipReportDevices __hipReportDevices_fn;
  // Callback implemented in hip, called in hip::init(), and again in profiler when app attached by
  // profiler.
  t___hipTriggerReportDevices __hipTriggerReportDevices_fn;
};
