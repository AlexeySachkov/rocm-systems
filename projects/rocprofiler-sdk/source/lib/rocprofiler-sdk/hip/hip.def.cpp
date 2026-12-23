// MIT License
//
// Copyright (c) 2023-2025 Advanced Micro Devices, Inc. All rights reserved.
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
// THE SOFTWARE.

#if defined(ROCPROFILER_LIB_ROCPROFILER_HIP_HIP_CPP_IMPL) &&                                       \
    ROCPROFILER_LIB_ROCPROFILER_HIP_HIP_CPP_IMPL == 1

#    include <rocprofiler-sdk/external_correlation.h>
#    include <rocprofiler-sdk/hip.h>

#    include "defines.hpp"
#    include "hip.hpp"

namespace rocprofiler
{
namespace hip
{
template <>
struct hip_domain_info<ROCPROFILER_HIP_TABLE_ID_LAST>
{
    using args_type              = rocprofiler_hip_api_args_t;
    using retval_type            = rocprofiler_hip_api_retval_t;
    using callback_data_type     = rocprofiler_callback_tracing_hip_api_data_t;
    using buffered_data_type     = rocprofiler_buffer_tracing_hip_api_record_t;
    using buffered_ext_data_type = rocprofiler_buffer_tracing_hip_api_ext_record_t;
};

template <>
struct hip_domain_info<ROCPROFILER_HIP_TABLE_ID_Runtime>
: hip_domain_info<ROCPROFILER_HIP_TABLE_ID_LAST>
{
    static constexpr auto callback_domain_idx     = ROCPROFILER_CALLBACK_TRACING_HIP_RUNTIME_API;
    static constexpr auto buffered_domain_idx     = ROCPROFILER_BUFFER_TRACING_HIP_RUNTIME_API;
    static constexpr auto buffered_ext_domain_idx = ROCPROFILER_BUFFER_TRACING_HIP_RUNTIME_API_EXT;
    static constexpr auto none                    = ROCPROFILER_HIP_RUNTIME_API_ID_NONE;
    static constexpr auto last                    = ROCPROFILER_HIP_RUNTIME_API_ID_LAST;
    static constexpr auto external_correlation_id_domain_idx =
        ROCPROFILER_EXTERNAL_CORRELATION_REQUEST_HIP_RUNTIME_API;
};

template <>
struct hip_domain_info<ROCPROFILER_HIP_TABLE_ID_Compiler>
: hip_domain_info<ROCPROFILER_HIP_TABLE_ID_LAST>
{
    static constexpr auto callback_domain_idx     = ROCPROFILER_CALLBACK_TRACING_HIP_COMPILER_API;
    static constexpr auto buffered_domain_idx     = ROCPROFILER_BUFFER_TRACING_HIP_COMPILER_API;
    static constexpr auto buffered_ext_domain_idx = ROCPROFILER_BUFFER_TRACING_HIP_COMPILER_API_EXT;
    static constexpr auto none                    = ROCPROFILER_HIP_COMPILER_API_ID_NONE;
    static constexpr auto last                    = ROCPROFILER_HIP_COMPILER_API_ID_LAST;
    static constexpr auto external_correlation_id_domain_idx =
        ROCPROFILER_EXTERNAL_CORRELATION_REQUEST_HIP_COMPILER_API;
};
}  // namespace hip
}  // namespace rocprofiler

// clang-format off
HIP_API_TABLE_LOOKUP_DEFINITION(ROCPROFILER_HIP_TABLE_ID_Compiler, hip_compiler_api_table_t, compiler)
HIP_API_TABLE_LOOKUP_DEFINITION(ROCPROFILER_HIP_TABLE_ID_Runtime, hip_runtime_api_table_t, runtime)
// clang-format on

// The tracing definition of every HIP API, generated from the HIP API specs
// (projects/hip/api) into the build tree.
#    include "hip_api_info.inc"

#else
#    error "Do not compile this file directly. It is included by lib/rocprofiler-sdk/hip/hip.cpp"
#endif
