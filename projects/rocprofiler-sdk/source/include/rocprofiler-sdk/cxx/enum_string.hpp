// MIT License
//
// Copyright (c) 2025-2026 Advanced Micro Devices, Inc. All rights reserved.
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
//

#pragma once

#include <rocprofiler-sdk/buffer_tracing.h>
#include <rocprofiler-sdk/callback_tracing.h>
#include <rocprofiler-sdk/experimental/kernel_replay.h>
#include <rocprofiler-sdk/experimental/thread_trace.h>
#include <rocprofiler-sdk/external_correlation.h>
#include <rocprofiler-sdk/fwd.h>
#include <rocprofiler-sdk/hsa.h>

#include <cstddef>
#include <cstdint>
#include <string_view>
#include <type_traits>
#include <utility>

#define ROCPROFILER_ENUM_LABEL(VALUE)                                                              \
    static_assert(VALUE >= 0, #VALUE " is < 0. Do not use ROCPROFILER_ENUM_LABEL for this value"); \
    template <>                                                                                    \
    struct rocprofiler_enum_label<decltype(VALUE), VALUE>                                          \
    {                                                                                              \
        using type                        = decltype(VALUE);                                       \
        static constexpr auto   supported = true;                                                  \
        static constexpr auto   name      = #VALUE;                                                \
        static constexpr size_t value     = VALUE;                                                 \
    };

#define ROCPROFILER_ENUM_INFO(ENUM_T, BEG_VALUE, END_VALUE, IS_BITSET, IS_OPERATION)               \
    template <>                                                                                    \
    struct rocprofiler_enum_info<ENUM_T>                                                           \
    {                                                                                              \
        using type                          = ENUM_T;                                              \
        static constexpr size_t begin       = BEG_VALUE;                                           \
        static constexpr size_t end         = END_VALUE;                                           \
        static constexpr auto   is_bitset   = IS_BITSET;                                           \
        static constexpr bool   supported   = true;                                                \
        static constexpr auto   unsupported = "unsupported_" #ENUM_T;                              \
        static constexpr auto   compute(size_t Idx)                                                \
        {                                                                                          \
            if constexpr(is_bitset)                                                                \
                return (1 << Idx);                                                                 \
            else                                                                                   \
                return Idx;                                                                        \
        }                                                                                          \
        static_assert(!IS_OPERATION ||                                                             \
                          (end <= ::rocprofiler::sdk::details::context_domain_ops_padding),        \
                      "operation enum range exceeds domain last value");                           \
    };

namespace rocprofiler
{
namespace sdk
{
namespace details
{
// Number of bits to reserve all op codes. This is set here so we can apply static_asserts to ensure
// that any operation enumeration does not exceed this value. This value is used in
// "lib/rocprofiler-sdk/context/domain.hpp" to create a bitset for the enabled operations.
constexpr size_t context_domain_ops_padding = 1024;
constexpr auto   is_operation               = true;
constexpr auto   not_operation              = false;

template <typename EnumT, size_t Value>
struct rocprofiler_enum_label
{
    static constexpr bool supported = false;
};

template <typename EnumT>
struct rocprofiler_enum_info
{
    static constexpr bool supported = false;
};

template <size_t Idx, size_t N = 0>
constexpr size_t
compute_bitset_sequence_range()
{
    static_assert(N <= 64, "recursive limit for 64-bit bitset");
    if constexpr(Idx == 0)
    {
        return N;
    }
    else
    {
        constexpr auto NextIdx = (Idx >> 1);
        return compute_bitset_sequence_range<NextIdx, N + 1>();
    }
}

template <typename EnumT, size_t Idx, size_t... IdxTail>
constexpr auto
get_enum_label(EnumT val, std::index_sequence<Idx, IdxTail...>)
{
    using info  = rocprofiler_enum_info<EnumT>;
    using label = rocprofiler_enum_label<EnumT, info::is_bitset ? info::compute(Idx) : Idx>;

    if constexpr(label::supported)
    {
        if(val == label::value) return label::name;
    }

    if constexpr(sizeof...(IdxTail) > 0)
        return get_enum_label(val, std::index_sequence<IdxTail...>{});

    return info::unsupported;
    (void) val;  // suppress unused-but-set-parameter warning
}

// Table ID
ROCPROFILER_ENUM_INFO(rocprofiler_hsa_table_id_t,
                      0,
                      ROCPROFILER_HSA_TABLE_ID_LAST,
                      false,
                      not_operation)
ROCPROFILER_ENUM_INFO(rocprofiler_hip_table_id_t,
                      0,
                      ROCPROFILER_HIP_TABLE_ID_LAST,
                      false,
                      not_operation)
ROCPROFILER_ENUM_INFO(rocprofiler_marker_table_id_t,
                      0,
                      ROCPROFILER_MARKER_TABLE_ID_LAST,
                      false,
                      not_operation)
ROCPROFILER_ENUM_INFO(rocprofiler_rccl_table_id_t,
                      0,
                      ROCPROFILER_RCCL_TABLE_ID_LAST,
                      false,
                      not_operation)
ROCPROFILER_ENUM_INFO(rocprofiler_rocdecode_table_id_t,
                      0,
                      ROCPROFILER_ROCDECODE_TABLE_ID_LAST,
                      false,
                      not_operation)
ROCPROFILER_ENUM_INFO(rocprofiler_rocjpeg_table_id_t,
                      0,
                      ROCPROFILER_ROCJPEG_TABLE_ID_LAST,
                      false,
                      not_operation)
ROCPROFILER_ENUM_INFO(rocprofiler_rocshmem_table_id_t,
                      0,
                      ROCPROFILER_ROCSHMEM_TABLE_ID_LAST,
                      false,
                      not_operation)

// table enums
// rocprofiler_hsa_core_api_id_t
ROCPROFILER_ENUM_INFO(rocprofiler_hsa_core_api_id_t,
                      0,
                      ROCPROFILER_HSA_CORE_API_ID_LAST,
                      false,
                      is_operation)
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_init);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_shut_down);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_system_get_info);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_system_extension_supported);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_system_get_extension_table);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_iterate_agents);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_agent_get_info);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_queue_create);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_soft_queue_create);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_queue_destroy);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_queue_inactivate);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_queue_load_read_index_scacquire);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_queue_load_read_index_relaxed);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_queue_load_write_index_scacquire);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_queue_load_write_index_relaxed);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_queue_store_write_index_relaxed);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_queue_store_write_index_screlease);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_queue_cas_write_index_scacq_screl);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_queue_cas_write_index_scacquire);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_queue_cas_write_index_relaxed);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_queue_cas_write_index_screlease);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_queue_add_write_index_scacq_screl);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_queue_add_write_index_scacquire);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_queue_add_write_index_relaxed);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_queue_add_write_index_screlease);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_queue_store_read_index_relaxed);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_queue_store_read_index_screlease);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_agent_iterate_regions);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_region_get_info);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_agent_get_exception_policies);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_agent_extension_supported);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_memory_register);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_memory_deregister);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_memory_allocate);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_memory_free);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_memory_copy);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_memory_assign_agent);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_signal_create);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_signal_destroy);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_signal_load_relaxed);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_signal_load_scacquire);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_signal_store_relaxed);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_signal_store_screlease);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_signal_wait_relaxed);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_signal_wait_scacquire);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_signal_and_relaxed);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_signal_and_scacquire);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_signal_and_screlease);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_signal_and_scacq_screl);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_signal_or_relaxed);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_signal_or_scacquire);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_signal_or_screlease);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_signal_or_scacq_screl);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_signal_xor_relaxed);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_signal_xor_scacquire);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_signal_xor_screlease);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_signal_xor_scacq_screl);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_signal_exchange_relaxed);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_signal_exchange_scacquire);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_signal_exchange_screlease);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_signal_exchange_scacq_screl);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_signal_add_relaxed);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_signal_add_scacquire);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_signal_add_screlease);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_signal_add_scacq_screl);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_signal_subtract_relaxed);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_signal_subtract_scacquire);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_signal_subtract_screlease);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_signal_subtract_scacq_screl);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_signal_cas_relaxed);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_signal_cas_scacquire);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_signal_cas_screlease);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_signal_cas_scacq_screl);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_isa_from_name);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_isa_get_info);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_isa_compatible);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_code_object_serialize);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_code_object_deserialize);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_code_object_destroy);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_code_object_get_info);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_code_object_get_symbol);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_code_symbol_get_info);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_code_object_iterate_symbols);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_executable_create);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_executable_destroy);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_executable_load_code_object);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_executable_freeze);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_executable_get_info);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_executable_global_variable_define);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_executable_agent_global_variable_define);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_executable_readonly_variable_define);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_executable_validate);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_executable_get_symbol);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_executable_symbol_get_info);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_executable_iterate_symbols);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_status_string);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_extension_get_name);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_system_major_extension_supported);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_system_get_major_extension_table);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_agent_major_extension_supported);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_cache_get_info);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_agent_iterate_caches);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_signal_silent_store_relaxed);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_signal_silent_store_screlease);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_signal_group_create);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_signal_group_destroy);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_signal_group_wait_any_scacquire);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_signal_group_wait_any_relaxed);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_agent_iterate_isas);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_isa_get_info_alt);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_isa_get_exception_policies);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_isa_get_round_method);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_wavefront_get_info);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_isa_iterate_wavefronts);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_code_object_get_symbol_from_name);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_code_object_reader_create_from_file);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_code_object_reader_create_from_memory);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_code_object_reader_destroy);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_executable_create_alt);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_executable_load_program_code_object);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_executable_load_agent_code_object);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_executable_validate_alt);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_executable_get_symbol_by_name);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_executable_iterate_agent_symbols);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_CORE_API_ID_hsa_executable_iterate_program_symbols);
static_assert(ROCPROFILER_HSA_CORE_API_ID_LAST == 125);

// rocprofiler_hsa_amd_ext_api_id_t
ROCPROFILER_ENUM_INFO(rocprofiler_hsa_amd_ext_api_id_t,
                      0,
                      ROCPROFILER_HSA_AMD_EXT_API_ID_LAST,
                      false,
                      is_operation)
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_coherency_get_type);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_coherency_set_type);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_profiling_set_profiler_enabled);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_profiling_async_copy_enable);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_profiling_get_dispatch_time);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_profiling_get_async_copy_time);
ROCPROFILER_ENUM_LABEL(
    ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_profiling_convert_tick_to_system_domain);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_signal_async_handler);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_async_function);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_signal_wait_any);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_queue_cu_set_mask);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_memory_pool_get_info);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_agent_iterate_memory_pools);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_memory_pool_allocate);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_memory_pool_free);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_memory_async_copy);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_memory_async_copy_on_engine);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_memory_copy_engine_status);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_agent_memory_pool_get_info);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_agents_allow_access);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_memory_pool_can_migrate);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_memory_migrate);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_memory_lock);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_memory_unlock);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_memory_fill);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_interop_map_buffer);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_interop_unmap_buffer);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_image_create);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_pointer_info);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_pointer_info_set_userdata);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_ipc_memory_create);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_ipc_memory_attach);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_ipc_memory_detach);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_signal_create);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_ipc_signal_create);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_ipc_signal_attach);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_register_system_event_handler);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_queue_intercept_create);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_queue_intercept_register);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_queue_set_priority);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_memory_async_copy_rect);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_runtime_queue_create_register);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_memory_lock_to_pool);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_register_deallocation_callback);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_deregister_deallocation_callback);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_signal_value_pointer);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_svm_attributes_set);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_svm_attributes_get);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_svm_prefetch_async);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_spm_acquire);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_spm_release);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_spm_set_dest_buffer);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_queue_cu_get_mask);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_portable_export_dmabuf);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_portable_close_dmabuf);

#if HSA_AMD_EXT_API_TABLE_MAJOR_VERSION >= 0x02
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_vmem_address_reserve);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_vmem_address_free);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_vmem_handle_create);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_vmem_handle_release);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_vmem_map);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_vmem_unmap);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_vmem_set_access);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_vmem_get_access);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_vmem_export_shareable_handle);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_vmem_import_shareable_handle);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_vmem_retain_alloc_handle);
ROCPROFILER_ENUM_LABEL(
    ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_vmem_get_alloc_properties_from_handle);
#    if HSA_AMD_EXT_API_TABLE_STEP_VERSION >= 0x01
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_agent_set_async_scratch_limit);
#    endif
#    if HSA_AMD_EXT_API_TABLE_STEP_VERSION >= 0x02
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_queue_get_info);
#    endif
#    if HSA_AMD_EXT_API_TABLE_STEP_VERSION >= 0x03
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_vmem_address_reserve_align);
#    endif
#    if HSA_AMD_EXT_API_TABLE_STEP_VERSION >= 0x04
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_enable_logging);
#    endif
#    if HSA_AMD_EXT_API_TABLE_STEP_VERSION >= 0x05
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_signal_wait_all);
#    endif
#    if HSA_AMD_EXT_API_TABLE_STEP_VERSION >= 0x06
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_memory_get_preferred_copy_engine);
#    endif
#    if HSA_AMD_EXT_API_TABLE_STEP_VERSION >= 0x07
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_portable_export_dmabuf_v2);
#    endif
#    if HSA_AMD_EXT_API_TABLE_STEP_VERSION >= 0x08
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_ais_file_write);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_ais_file_read);
#    endif
#    if HSA_AMD_EXT_API_TABLE_STEP_VERSION >= 0x09
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_counted_queue_acquire);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_counted_queue_release);
#    endif
#    if HSA_AMD_EXT_API_TABLE_STEP_VERSION >= 0x0A
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_memory_async_batch_copy);
#    endif
#    if HSA_AMD_EXT_API_TABLE_STEP_VERSION >= 0x0B
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_agent_preload);
#    endif
#    if HSA_AMD_EXT_API_TABLE_STEP_VERSION >= 0x0C
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_svm_discard_batch_async);
#    endif
#    if HSA_AMD_EXT_API_TABLE_STEP_VERSION >= 0x0D
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_signal_get_event_id);
#    endif
#    if HSA_AMD_EXT_API_TABLE_STEP_VERSION >= 0x0E
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_external_semaphore_handle_open);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_external_semaphore_handle_close);
#    endif
#    if HSA_AMD_EXT_API_TABLE_STEP_VERSION >= 0x0F
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_vmem_export_fabric_handle);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_vmem_import_fabric_handle);
#    endif
#    if HSA_AMD_EXT_API_TABLE_STEP_VERSION >= 0x10
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_queue_create);
#    endif
#    if HSA_AMD_EXT_API_TABLE_STEP_VERSION >= 0x11
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_queue_signal_external_semaphore);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_queue_wait_external_semaphore);
#    endif
#    if HSA_AMD_EXT_API_TABLE_STEP_VERSION >= 0x12
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_image_create_v2);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_interop_map_buffer_with_size);
#    endif
#    if HSA_AMD_EXT_API_TABLE_STEP_VERSION >= 0x13
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_svm_discard_and_prefetch_batch_async);
#    endif
#    if HSA_AMD_EXT_API_TABLE_STEP_VERSION >= 0x14
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_agent_set_attribute);
#    endif
#    if HSA_AMD_EXT_API_TABLE_STEP_VERSION >= 0x15
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_vmem_get_vmem_info);
#    endif
#    if HSA_AMD_EXT_API_TABLE_STEP_VERSION >= 0x16
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_enable_high_precision_timestamps);
#    endif
#    if HSA_AMD_EXT_API_TABLE_STEP_VERSION >= 0x17
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_signal_batch_create);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_AMD_EXT_API_ID_hsa_amd_signal_batch_destroy);
#    endif
#endif

#if HSA_AMD_EXT_API_TABLE_MAJOR_VERSION == 0x01
static_assert(ROCPROFILER_HSA_AMD_EXT_API_ID_LAST == 55);
#elif HSA_AMD_EXT_API_TABLE_MAJOR_VERSION == 0x02
#    if HSA_AMD_EXT_API_TABLE_STEP_VERSION == 0x00
static_assert(ROCPROFILER_HSA_AMD_EXT_API_ID_LAST == 67);
#    elif HSA_AMD_EXT_API_TABLE_STEP_VERSION == 0x01
static_assert(ROCPROFILER_HSA_AMD_EXT_API_ID_LAST == 68);
#    elif HSA_AMD_EXT_API_TABLE_STEP_VERSION == 0x02
static_assert(ROCPROFILER_HSA_AMD_EXT_API_ID_LAST == 69);
#    elif HSA_AMD_EXT_API_TABLE_STEP_VERSION == 0x03
static_assert(ROCPROFILER_HSA_AMD_EXT_API_ID_LAST == 70);
#    elif HSA_AMD_EXT_API_TABLE_STEP_VERSION == 0x04
static_assert(ROCPROFILER_HSA_AMD_EXT_API_ID_LAST == 71);
#    elif HSA_AMD_EXT_API_TABLE_STEP_VERSION == 0x05
static_assert(ROCPROFILER_HSA_AMD_EXT_API_ID_LAST == 72);
#    elif HSA_AMD_EXT_API_TABLE_STEP_VERSION == 0x06
static_assert(ROCPROFILER_HSA_AMD_EXT_API_ID_LAST == 73);
#    elif HSA_AMD_EXT_API_TABLE_STEP_VERSION == 0x07
static_assert(ROCPROFILER_HSA_AMD_EXT_API_ID_LAST == 74);
#    elif HSA_AMD_EXT_API_TABLE_STEP_VERSION == 0x08
static_assert(ROCPROFILER_HSA_AMD_EXT_API_ID_LAST == 76);
#    elif HSA_AMD_EXT_API_TABLE_STEP_VERSION == 0x09
static_assert(ROCPROFILER_HSA_AMD_EXT_API_ID_LAST == 78);
#    elif HSA_AMD_EXT_API_TABLE_STEP_VERSION == 0x0A
static_assert(ROCPROFILER_HSA_AMD_EXT_API_ID_LAST == 79);
#    elif HSA_AMD_EXT_API_TABLE_STEP_VERSION == 0x0B
static_assert(ROCPROFILER_HSA_AMD_EXT_API_ID_LAST == 80);
#    elif HSA_AMD_EXT_API_TABLE_STEP_VERSION == 0x0C
static_assert(ROCPROFILER_HSA_AMD_EXT_API_ID_LAST == 81);
#    elif HSA_AMD_EXT_API_TABLE_STEP_VERSION == 0x0D
static_assert(ROCPROFILER_HSA_AMD_EXT_API_ID_LAST == 82);
#    elif HSA_AMD_EXT_API_TABLE_STEP_VERSION == 0x0E
static_assert(ROCPROFILER_HSA_AMD_EXT_API_ID_LAST == 84);
#    elif HSA_AMD_EXT_API_TABLE_STEP_VERSION == 0x0F
static_assert(ROCPROFILER_HSA_AMD_EXT_API_ID_LAST == 86);
#    elif HSA_AMD_EXT_API_TABLE_STEP_VERSION == 0x10
static_assert(ROCPROFILER_HSA_AMD_EXT_API_ID_LAST == 87);
#    elif HSA_AMD_EXT_API_TABLE_STEP_VERSION == 0x11
static_assert(ROCPROFILER_HSA_AMD_EXT_API_ID_LAST == 89);
#    elif HSA_AMD_EXT_API_TABLE_STEP_VERSION == 0x12
static_assert(ROCPROFILER_HSA_AMD_EXT_API_ID_LAST == 91);
#    elif HSA_AMD_EXT_API_TABLE_STEP_VERSION == 0x13
static_assert(ROCPROFILER_HSA_AMD_EXT_API_ID_LAST == 92);
#    elif HSA_AMD_EXT_API_TABLE_STEP_VERSION == 0x14
static_assert(ROCPROFILER_HSA_AMD_EXT_API_ID_LAST == 93);
#    elif HSA_AMD_EXT_API_TABLE_STEP_VERSION == 0x15
static_assert(ROCPROFILER_HSA_AMD_EXT_API_ID_LAST == 94);
#    elif HSA_AMD_EXT_API_TABLE_STEP_VERSION == 0x16
static_assert(ROCPROFILER_HSA_AMD_EXT_API_ID_LAST == 95);
#    elif HSA_AMD_EXT_API_TABLE_STEP_VERSION == 0x17
static_assert(ROCPROFILER_HSA_AMD_EXT_API_ID_LAST == 97);
#    else
#        if !defined(ROCPROFILER_UNSAFE_NO_VERSION_CHECK) &&                                       \
            (defined(ROCPROFILER_CI) && ROCPROFILER_CI > 0)
static_assert(false, "Support for new HSA_AMD_EXT_API_TABLE_STEP_VERSION enumerations is required");
#        endif
#    endif
#else
#    if !defined(ROCPROFILER_UNSAFE_NO_VERSION_CHECK) &&                                           \
        (defined(ROCPROFILER_CI) && ROCPROFILER_CI > 0)
static_assert(false, "Support for HSA_AMD_EXT_API_TABLE_MAJOR_VERSION is required");
#    endif
#endif

// rocprofiler_hsa_image_ext_api_id_t
ROCPROFILER_ENUM_INFO(rocprofiler_hsa_image_ext_api_id_t,
                      0,
                      ROCPROFILER_HSA_IMAGE_EXT_API_ID_LAST,
                      false,
                      is_operation)
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_IMAGE_EXT_API_ID_hsa_ext_image_get_capability);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_IMAGE_EXT_API_ID_hsa_ext_image_data_get_info);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_IMAGE_EXT_API_ID_hsa_ext_image_create);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_IMAGE_EXT_API_ID_hsa_ext_image_import);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_IMAGE_EXT_API_ID_hsa_ext_image_export);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_IMAGE_EXT_API_ID_hsa_ext_image_copy);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_IMAGE_EXT_API_ID_hsa_ext_image_clear);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_IMAGE_EXT_API_ID_hsa_ext_image_destroy);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_IMAGE_EXT_API_ID_hsa_ext_sampler_create);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_IMAGE_EXT_API_ID_hsa_ext_sampler_destroy);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_IMAGE_EXT_API_ID_hsa_ext_image_get_capability_with_layout);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_IMAGE_EXT_API_ID_hsa_ext_image_data_get_info_with_layout);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_IMAGE_EXT_API_ID_hsa_ext_image_create_with_layout);
static_assert(ROCPROFILER_HSA_IMAGE_EXT_API_ID_LAST == 13);

// rocprofiler_hsa_finalize_ext_api_id_t
ROCPROFILER_ENUM_INFO(rocprofiler_hsa_finalize_ext_api_id_t,
                      0,
                      ROCPROFILER_HSA_FINALIZE_EXT_API_ID_LAST,
                      false,
                      is_operation)
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_FINALIZE_EXT_API_ID_hsa_ext_program_create);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_FINALIZE_EXT_API_ID_hsa_ext_program_destroy);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_FINALIZE_EXT_API_ID_hsa_ext_program_add_module);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_FINALIZE_EXT_API_ID_hsa_ext_program_iterate_modules);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_FINALIZE_EXT_API_ID_hsa_ext_program_get_info);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_FINALIZE_EXT_API_ID_hsa_ext_program_finalize);
static_assert(ROCPROFILER_HSA_FINALIZE_EXT_API_ID_LAST == 6);

// rocprofiler_hip_compiler_api_id_t, rocprofiler_hip_runtime_api_id_t: generated from the HIP
// API specs (projects/hip/api).
#include <rocprofiler-sdk/cxx/hip_enum_string.hpp>

// rocprofiler_marker_core_api_id_t
ROCPROFILER_ENUM_INFO(rocprofiler_marker_core_api_id_t,
                      0,
                      ROCPROFILER_MARKER_CORE_API_ID_LAST,
                      false,
                      is_operation)
ROCPROFILER_ENUM_LABEL(ROCPROFILER_MARKER_CORE_API_ID_roctxMarkA);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_MARKER_CORE_API_ID_roctxRangePushA);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_MARKER_CORE_API_ID_roctxRangePop);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_MARKER_CORE_API_ID_roctxRangeStartA);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_MARKER_CORE_API_ID_roctxRangeStop);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_MARKER_CORE_API_ID_roctxGetThreadId);
static_assert(ROCPROFILER_MARKER_CORE_API_ID_LAST == 6);

// rocprofiler_marker_control_api_id_t
ROCPROFILER_ENUM_INFO(rocprofiler_marker_control_api_id_t,
                      0,
                      ROCPROFILER_MARKER_CONTROL_API_ID_LAST,
                      false,
                      is_operation)
ROCPROFILER_ENUM_LABEL(ROCPROFILER_MARKER_CONTROL_API_ID_roctxProfilerPause);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_MARKER_CONTROL_API_ID_roctxProfilerResume);
static_assert(ROCPROFILER_MARKER_CONTROL_API_ID_LAST == 2);

// rocprofiler_marker_name_api_id_t
ROCPROFILER_ENUM_INFO(rocprofiler_marker_name_api_id_t,
                      0,
                      ROCPROFILER_MARKER_NAME_API_ID_LAST,
                      false,
                      is_operation)
ROCPROFILER_ENUM_LABEL(ROCPROFILER_MARKER_NAME_API_ID_roctxNameOsThread);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_MARKER_NAME_API_ID_roctxNameHsaAgent);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_MARKER_NAME_API_ID_roctxNameHipDevice);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_MARKER_NAME_API_ID_roctxNameHipStream);
static_assert(ROCPROFILER_MARKER_NAME_API_ID_LAST == 4);

ROCPROFILER_ENUM_INFO(rocprofiler_marker_core_range_api_id_t,
                      0,
                      ROCPROFILER_MARKER_CORE_RANGE_API_ID_LAST,
                      false,
                      is_operation)
ROCPROFILER_ENUM_LABEL(ROCPROFILER_MARKER_CORE_RANGE_API_ID_roctxMarkA);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_MARKER_CORE_RANGE_API_ID_roctxThreadRangeA);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_MARKER_CORE_RANGE_API_ID_roctxProcessRangeA);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_MARKER_CORE_RANGE_API_ID_roctxGetThreadId);
static_assert(ROCPROFILER_MARKER_CORE_RANGE_API_ID_LAST == 4);

// rocprofiler_ompt_operation_t
ROCPROFILER_ENUM_INFO(rocprofiler_ompt_operation_t,
                      0,
                      ROCPROFILER_OMPT_ID_LAST,
                      false,
                      is_operation);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_OMPT_ID_thread_begin);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_OMPT_ID_thread_end);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_OMPT_ID_parallel_begin);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_OMPT_ID_parallel_end);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_OMPT_ID_task_create);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_OMPT_ID_task_schedule);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_OMPT_ID_implicit_task);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_OMPT_ID_device_initialize);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_OMPT_ID_device_finalize);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_OMPT_ID_device_load);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_OMPT_ID_sync_region_wait);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_OMPT_ID_mutex_released);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_OMPT_ID_dependences);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_OMPT_ID_task_dependence);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_OMPT_ID_work);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_OMPT_ID_masked);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_OMPT_ID_sync_region);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_OMPT_ID_lock_init);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_OMPT_ID_lock_destroy);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_OMPT_ID_mutex_acquire);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_OMPT_ID_mutex_acquired);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_OMPT_ID_nest_lock);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_OMPT_ID_flush);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_OMPT_ID_cancel);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_OMPT_ID_reduction);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_OMPT_ID_dispatch);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_OMPT_ID_target_emi);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_OMPT_ID_target_data_op_emi);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_OMPT_ID_target_submit_emi);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_OMPT_ID_error);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_OMPT_ID_callback_functions);
static_assert(ROCPROFILER_OMPT_ID_LAST == 31);

// rocprofiler_rccl_api_id_t
ROCPROFILER_ENUM_INFO(rocprofiler_rccl_api_id_t,
                      0,
                      ROCPROFILER_RCCL_API_ID_LAST,
                      false,
                      is_operation)
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclAllGather);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclAllReduce);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclAllToAll);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclAllToAllv);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclBroadcast);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclGather);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclReduce);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclReduceScatter);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclScatter);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclSend);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclRecv);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclRedOpCreatePreMulSum);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclRedOpDestroy);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclGroupStart);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclGroupEnd);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclGetVersion);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclGetUniqueId);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclCommInitRank);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclCommInitAll);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclCommInitRankConfig);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclCommFinalize);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclCommDestroy);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclCommAbort);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclCommSplit);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclGetErrorString);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclGetLastError);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclCommGetAsyncError);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclCommCount);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclCommCuDevice);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclCommUserRank);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclMemAlloc);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclMemFree);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_mscclLoadAlgo);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_mscclRunAlgo);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_mscclUnloadAlgo);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclCommRegister);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclCommDeregister);
#if RCCL_API_TRACE_VERSION_PATCH >= 1
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclAllReduceWithBias);
#endif
#if RCCL_API_TRACE_VERSION_PATCH >= 2
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclCommShrink);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclCommWindowRegister);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclCommWindowDeregister);
#endif
#if RCCL_API_TRACE_VERSION_PATCH >= 3
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclAlltoAll);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclAlltoAllv);
#endif
#if RCCL_API_TRACE_VERSION_PATCH >= 4
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclCommRevoke);
#endif
#if RCCL_API_TRACE_VERSION_PATCH >= 5
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclCommSuspend);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclCommResume);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclCommMemStats);
#endif
#if RCCL_API_TRACE_VERSION_PATCH >= 6
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclPutSignal);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclSignal);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclWaitSignal);
#endif
#if RCCL_API_TRACE_VERSION_PATCH >= 7
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclCommGetUniqueId);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_API_ID_ncclCommGrow);
#endif

#if RCCL_API_TRACE_VERSION_PATCH == 0
static_assert(ROCPROFILER_RCCL_API_ID_LAST == 37);
#elif RCCL_API_TRACE_VERSION_PATCH == 1
static_assert(ROCPROFILER_RCCL_API_ID_LAST == 38);
#elif RCCL_API_TRACE_VERSION_PATCH == 2
static_assert(ROCPROFILER_RCCL_API_ID_LAST == 41);
#elif RCCL_API_TRACE_VERSION_PATCH == 3
static_assert(ROCPROFILER_RCCL_API_ID_LAST == 43);
#elif RCCL_API_TRACE_VERSION_PATCH == 4
static_assert(ROCPROFILER_RCCL_API_ID_LAST == 44);
#elif RCCL_API_TRACE_VERSION_PATCH == 5
static_assert(ROCPROFILER_RCCL_API_ID_LAST == 47);
#elif RCCL_API_TRACE_VERSION_PATCH == 6
static_assert(ROCPROFILER_RCCL_API_ID_LAST == 50);
#elif RCCL_API_TRACE_VERSION_PATCH == 7
static_assert(ROCPROFILER_RCCL_API_ID_LAST == 52);
#else
#    if !defined(ROCPROFILER_UNSAFE_NO_VERSION_CHECK) &&                                           \
        (defined(ROCPROFILER_CI) && ROCPROFILER_CI > 0)
static_assert(false, "Support for new RCCL_API_TRACE_VERSION_PATCH enumerations is required");
#    endif
#endif

// rocprofiler_rocdecode_api_id_t
ROCPROFILER_ENUM_INFO(rocprofiler_rocdecode_api_id_t,
                      0,
                      ROCPROFILER_ROCDECODE_API_ID_LAST,
                      false,
                      is_operation)
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCDECODE_API_ID_rocDecCreateVideoParser);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCDECODE_API_ID_rocDecParseVideoData);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCDECODE_API_ID_rocDecDestroyVideoParser);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCDECODE_API_ID_rocDecCreateDecoder);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCDECODE_API_ID_rocDecDestroyDecoder);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCDECODE_API_ID_rocDecGetDecoderCaps);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCDECODE_API_ID_rocDecDecodeFrame);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCDECODE_API_ID_rocDecGetDecodeStatus);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCDECODE_API_ID_rocDecReconfigureDecoder);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCDECODE_API_ID_rocDecGetVideoFrame);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCDECODE_API_ID_rocDecGetErrorName);
#if ROCDECODE_RUNTIME_API_TABLE_STEP_VERSION >= 1
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCDECODE_API_ID_rocDecCreateBitstreamReader);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCDECODE_API_ID_rocDecGetBitstreamCodecType);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCDECODE_API_ID_rocDecGetBitstreamBitDepth);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCDECODE_API_ID_rocDecGetBitstreamPicData);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCDECODE_API_ID_rocDecDestroyBitstreamReader);
#endif

#if ROCDECODE_RUNTIME_API_TABLE_STEP_VERSION == 0
static_assert(ROCPROFILER_ROCDECODE_API_ID_LAST == 11);
#elif ROCDECODE_RUNTIME_API_TABLE_STEP_VERSION == 1
static_assert(ROCPROFILER_ROCDECODE_API_ID_LAST == 16);
#else
#    if !defined(ROCPROFILER_UNSAFE_NO_VERSION_CHECK) &&                                           \
        (defined(ROCPROFILER_CI) && ROCPROFILER_CI > 0)
static_assert(false,
              "Support for new ROCDECODE_RUNTIME_API_TABLE_STEP_VERSION enumerations is required");
#    endif
#endif

// rocprofiler_rocjpeg_api_id_t
ROCPROFILER_ENUM_INFO(rocprofiler_rocjpeg_api_id_t,
                      0,
                      ROCPROFILER_ROCJPEG_API_ID_LAST,
                      false,
                      is_operation);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCJPEG_API_ID_rocJpegStreamCreate);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCJPEG_API_ID_rocJpegStreamParse);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCJPEG_API_ID_rocJpegStreamDestroy);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCJPEG_API_ID_rocJpegCreate);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCJPEG_API_ID_rocJpegDestroy);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCJPEG_API_ID_rocJpegGetImageInfo);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCJPEG_API_ID_rocJpegDecode);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCJPEG_API_ID_rocJpegDecodeBatched);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCJPEG_API_ID_rocJpegGetErrorName);
#if ROCJPEG_RUNTIME_API_TABLE_STEP_VERSION >= 1
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCJPEG_API_ID_rocJpegDecodeAsync);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCJPEG_API_ID_rocJpegDecodeSync);
#endif
#if ROCJPEG_RUNTIME_API_TABLE_STEP_VERSION >= 2
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCJPEG_API_ID_rocJpegDecodeBatchedAsync);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCJPEG_API_ID_rocJpegDecodeBatchedSync);
#endif
#if ROCJPEG_RUNTIME_API_TABLE_STEP_VERSION >= 3
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCJPEG_API_ID_rocJpegGetDecoderCaps);
#endif

#if ROCJPEG_RUNTIME_API_TABLE_STEP_VERSION == 0
static_assert(ROCPROFILER_ROCJPEG_API_ID_LAST == 9);
#elif ROCJPEG_RUNTIME_API_TABLE_STEP_VERSION == 1
static_assert(ROCPROFILER_ROCJPEG_API_ID_LAST == 11);
#elif ROCJPEG_RUNTIME_API_TABLE_STEP_VERSION == 2
static_assert(ROCPROFILER_ROCJPEG_API_ID_LAST == 13);
#elif ROCJPEG_RUNTIME_API_TABLE_STEP_VERSION == 3
static_assert(ROCPROFILER_ROCJPEG_API_ID_LAST == 14);
#else
#    if !defined(ROCPROFILER_UNSAFE_NO_VERSION_CHECK) &&                                           \
        (defined(ROCPROFILER_CI) && ROCPROFILER_CI > 0)
static_assert(false,
              "Support for new ROCJPEG_RUNTIME_API_TABLE_STEP_VERSION enumerations is required");
#    endif
#endif

// rocprofiler_rocshmem_api_id_t
ROCPROFILER_ENUM_INFO(rocprofiler_rocshmem_api_id_t,
                      0,
                      ROCPROFILER_ROCSHMEM_API_ID_LAST,
                      false,
                      is_operation);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCSHMEM_API_ID_barrier_all_on_stream);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCSHMEM_API_ID_quiet_on_stream);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCSHMEM_API_ID_sync_all_on_stream);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCSHMEM_API_ID_alltoallmem_on_stream);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCSHMEM_API_ID_broadcastmem_on_stream);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCSHMEM_API_ID_getmem_on_stream);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCSHMEM_API_ID_putmem_on_stream);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCSHMEM_API_ID_putmem_signal_on_stream);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCSHMEM_API_ID_signal_wait_until_on_stream);
#if ROCSHMEM_API_TRACE_VERSION_PATCH >= 8
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCSHMEM_API_ID_signal_add_on_stream);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCSHMEM_API_ID_signal_set_on_stream);
#endif

#if ROCSHMEM_API_TRACE_VERSION_PATCH < 8
static_assert(ROCPROFILER_ROCSHMEM_API_ID_LAST == 9);
#elif ROCSHMEM_API_TRACE_VERSION_PATCH == 8
static_assert(ROCPROFILER_ROCSHMEM_API_ID_LAST == 11);
#else
#    if !defined(ROCPROFILER_UNSAFE_NO_VERSION_CHECK) &&                                           \
        (defined(ROCPROFILER_CI) && ROCPROFILER_CI > 0)
static_assert(false, "Support for new ROCSHMEM_API_TRACE_VERSION_PATCH enumerations is required");
#    endif
#endif

// rocprofiler_hipfile_api_id_t
ROCPROFILER_ENUM_INFO(rocprofiler_hipfile_api_id_t,
                      0,
                      ROCPROFILER_HIPFILE_API_ID_LAST,
                      false,
                      is_operation);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIPFILE_API_ID_hipFileGetOpErrorString);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIPFILE_API_ID_hipFileHandleRegister);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIPFILE_API_ID_hipFileHandleDeregister);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIPFILE_API_ID_hipFileBufRegister);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIPFILE_API_ID_hipFileBufDeregister);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIPFILE_API_ID_hipFileRead);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIPFILE_API_ID_hipFileWrite);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIPFILE_API_ID_hipFileDriverOpen);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIPFILE_API_ID_hipFileDriverClose);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIPFILE_API_ID_hipFileUseCount);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIPFILE_API_ID_hipFileDriverGetProperties);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIPFILE_API_ID_hipFileDriverSetPollMode);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIPFILE_API_ID_hipFileDriverSetMaxDirectIOSize);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIPFILE_API_ID_hipFileDriverSetMaxCacheSize);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIPFILE_API_ID_hipFileDriverSetMaxPinnedMemSize);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIPFILE_API_ID_hipFileBatchIOSetUp);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIPFILE_API_ID_hipFileBatchIOSubmit);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIPFILE_API_ID_hipFileBatchIOGetStatus);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIPFILE_API_ID_hipFileBatchIOCancel);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIPFILE_API_ID_hipFileBatchIODestroy);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIPFILE_API_ID_hipFileReadAsync);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIPFILE_API_ID_hipFileWriteAsync);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIPFILE_API_ID_hipFileStreamRegister);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIPFILE_API_ID_hipFileStreamDeregister);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIPFILE_API_ID_hipFileGetVersion);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIPFILE_API_ID_hipFileGetParameterSizeT);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIPFILE_API_ID_hipFileGetParameterBool);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIPFILE_API_ID_hipFileGetParameterString);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIPFILE_API_ID_hipFileSetParameterSizeT);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIPFILE_API_ID_hipFileSetParameterBool);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIPFILE_API_ID_hipFileSetParameterString);

#if HIPFILE_RUNTIME_API_TABLE_STEP_VERSION >= 1
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIPFILE_API_ID_hipFileGetStatsL1);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIPFILE_API_ID_hipFileGetStatsL2);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIPFILE_API_ID_hipFileGetStatsL3);
#endif

#if HIPFILE_RUNTIME_API_TABLE_STEP_VERSION == 0
static_assert(ROCPROFILER_HIPFILE_API_ID_LAST == 31);
#elif HIPFILE_RUNTIME_API_TABLE_STEP_VERSION == 1
static_assert(ROCPROFILER_HIPFILE_API_ID_LAST == 34);
#else
#    if !defined(ROCPROFILER_UNSAFE_NO_VERSION_CHECK) &&                                           \
        (defined(ROCPROFILER_CI) && ROCPROFILER_CI > 0)
static_assert(false,
              "Support for new HIPFILE_RUNTIME_API_TABLE_STEP_VERSION enumerations is required");
#    endif
#endif

// fwd.h
ROCPROFILER_ENUM_INFO(rocprofiler_status_t,
                      ROCPROFILER_STATUS_SUCCESS,
                      ROCPROFILER_STATUS_LAST,
                      false,
                      not_operation);
ROCPROFILER_ENUM_INFO(rocprofiler_buffer_category_t,
                      ROCPROFILER_BUFFER_CATEGORY_NONE,
                      ROCPROFILER_BUFFER_CATEGORY_LAST,
                      false,
                      not_operation);
ROCPROFILER_ENUM_INFO(rocprofiler_agent_type_t,
                      ROCPROFILER_AGENT_TYPE_NONE,
                      ROCPROFILER_AGENT_TYPE_LAST,
                      false,
                      not_operation);
ROCPROFILER_ENUM_INFO(rocprofiler_callback_phase_t,
                      ROCPROFILER_CALLBACK_PHASE_NONE,
                      ROCPROFILER_CALLBACK_PHASE_LAST,
                      false,
                      not_operation);
ROCPROFILER_ENUM_INFO(rocprofiler_callback_tracing_kind_t,
                      ROCPROFILER_CALLBACK_TRACING_NONE,
                      ROCPROFILER_CALLBACK_TRACING_LAST,
                      false,
                      not_operation);
ROCPROFILER_ENUM_INFO(rocprofiler_buffer_tracing_kind_t,
                      ROCPROFILER_BUFFER_TRACING_NONE,
                      ROCPROFILER_BUFFER_TRACING_LAST,
                      false,
                      not_operation);
ROCPROFILER_ENUM_INFO(rocprofiler_code_object_operation_t,
                      ROCPROFILER_CODE_OBJECT_NONE,
                      ROCPROFILER_CODE_OBJECT_LAST,
                      false,
                      is_operation);
ROCPROFILER_ENUM_INFO(rocprofiler_hip_stream_operation_t,
                      ROCPROFILER_HIP_STREAM_NONE,
                      ROCPROFILER_HIP_STREAM_LAST,
                      false,
                      is_operation);
ROCPROFILER_ENUM_INFO(rocprofiler_hip_graph_operation_t,
                      ROCPROFILER_HIP_GRAPH_OPERATION_NONE,
                      ROCPROFILER_HIP_GRAPH_OPERATION_LAST,
                      false,
                      is_operation);
ROCPROFILER_ENUM_INFO(rocprofiler_memory_copy_operation_t,
                      ROCPROFILER_MEMORY_COPY_NONE,
                      ROCPROFILER_MEMORY_COPY_LAST,
                      false,
                      is_operation);
ROCPROFILER_ENUM_INFO(rocprofiler_memory_allocation_operation_t,
                      ROCPROFILER_MEMORY_ALLOCATION_NONE,
                      ROCPROFILER_MEMORY_ALLOCATION_LAST,
                      false,
                      is_operation);
ROCPROFILER_ENUM_INFO(rocprofiler_kernel_dispatch_operation_t,
                      ROCPROFILER_KERNEL_DISPATCH_NONE,
                      ROCPROFILER_KERNEL_DISPATCH_LAST,
                      false,
                      is_operation);
ROCPROFILER_ENUM_INFO(rocprofiler_kernel_replay_operation_t,
                      ROCPROFILER_KERNEL_REPLAY_NONE,
                      ROCPROFILER_KERNEL_REPLAY_LAST,
                      false,
                      is_operation);
ROCPROFILER_ENUM_INFO(rocprofiler_kernel_replay_option_flag_t,
                      ROCPROFILER_KERNEL_REPLAY_OPTION_NONE,
                      ROCPROFILER_KERNEL_REPLAY_OPTION_SNAPSHOT_DISK + 1,
                      true,
                      not_operation);
ROCPROFILER_ENUM_INFO(rocprofiler_hip_event_operation_t,
                      ROCPROFILER_HIP_EVENT_NONE,
                      ROCPROFILER_HIP_EVENT_LAST,
                      false,
                      is_operation);
ROCPROFILER_ENUM_INFO(rocprofiler_range_replay_operation_t,
                      ROCPROFILER_RANGE_REPLAY_NONE,
                      ROCPROFILER_RANGE_REPLAY_LAST,
                      false,
                      is_operation);
ROCPROFILER_ENUM_INFO(rocprofiler_pc_sampling_method_t,
                      ROCPROFILER_PC_SAMPLING_METHOD_NONE,
                      ROCPROFILER_PC_SAMPLING_METHOD_LAST,
                      false,
                      not_operation);
ROCPROFILER_ENUM_INFO(rocprofiler_pc_sampling_unit_t,
                      ROCPROFILER_PC_SAMPLING_UNIT_NONE,
                      ROCPROFILER_PC_SAMPLING_UNIT_LAST,
                      false,
                      not_operation);
ROCPROFILER_ENUM_INFO(rocprofiler_buffer_policy_t,
                      ROCPROFILER_BUFFER_POLICY_NONE,
                      ROCPROFILER_BUFFER_POLICY_LAST,
                      false,
                      not_operation);
ROCPROFILER_ENUM_INFO(rocprofiler_scratch_memory_operation_t,
                      ROCPROFILER_SCRATCH_MEMORY_NONE,
                      ROCPROFILER_SCRATCH_MEMORY_LAST,
                      false,
                      is_operation);
ROCPROFILER_ENUM_INFO(rocprofiler_scratch_alloc_flag_t,
                      ROCPROFILER_SCRATCH_ALLOC_FLAG_NONE,
                      HSA_AMD_EVENT_SCRATCH_ALLOC_FLAG_ALT + 1,
                      true,
                      not_operation);
ROCPROFILER_ENUM_INFO(rocprofiler_runtime_initialization_operation_t,
                      ROCPROFILER_RUNTIME_INITIALIZATION_NONE,
                      ROCPROFILER_RUNTIME_INITIALIZATION_LAST,
                      false,
                      is_operation);
ROCPROFILER_ENUM_INFO(rocprofiler_counter_info_version_id_t,
                      ROCPROFILER_COUNTER_INFO_VERSION_NONE,
                      ROCPROFILER_COUNTER_INFO_VERSION_LAST,
                      false,
                      not_operation);
ROCPROFILER_ENUM_INFO(rocprofiler_counter_record_kind_t,
                      ROCPROFILER_COUNTER_RECORD_NONE,
                      ROCPROFILER_COUNTER_RECORD_LAST,
                      false,
                      not_operation);
ROCPROFILER_ENUM_INFO(rocprofiler_counter_flag_t,
                      ROCPROFILER_COUNTER_FLAG_NONE,
                      ROCPROFILER_COUNTER_FLAG_LAST,
                      false,
                      not_operation);
ROCPROFILER_ENUM_INFO(rocprofiler_code_object_storage_type_t,
                      ROCPROFILER_CODE_OBJECT_STORAGE_TYPE_NONE,
                      ROCPROFILER_CODE_OBJECT_STORAGE_TYPE_LAST,
                      false,
                      not_operation);
ROCPROFILER_ENUM_INFO(rocprofiler_runtime_library_t,
                      ROCPROFILER_LIBRARY,
                      details::compute_bitset_sequence_range<ROCPROFILER_LIBRARY_LAST>(),
                      true,
                      not_operation);
ROCPROFILER_ENUM_INFO(rocprofiler_intercept_table_t,
                      ROCPROFILER_HSA_TABLE,
                      details::compute_bitset_sequence_range<ROCPROFILER_TABLE_LAST>(),
                      true,
                      not_operation);
// callback_tracing.h
ROCPROFILER_ENUM_INFO(rocprofiler_pc_sampling_record_kind_t,
                      ROCPROFILER_PC_SAMPLING_RECORD_NONE,
                      ROCPROFILER_PC_SAMPLING_RECORD_LAST,
                      false,
                      not_operation);

// kfd/kfd_id.h
ROCPROFILER_ENUM_INFO(rocprofiler_kfd_event_page_migrate_operation_t,
                      ROCPROFILER_KFD_EVENT_PAGE_MIGRATE_NONE,
                      ROCPROFILER_KFD_EVENT_PAGE_MIGRATE_LAST,
                      false,
                      is_operation);
ROCPROFILER_ENUM_INFO(rocprofiler_kfd_event_page_fault_operation_t,
                      ROCPROFILER_KFD_EVENT_PAGE_FAULT_NONE,
                      ROCPROFILER_KFD_EVENT_PAGE_FAULT_LAST,
                      false,
                      is_operation);
ROCPROFILER_ENUM_INFO(rocprofiler_kfd_event_queue_operation_t,
                      ROCPROFILER_KFD_EVENT_QUEUE_NONE,
                      ROCPROFILER_KFD_EVENT_QUEUE_LAST,
                      false,
                      is_operation);
ROCPROFILER_ENUM_INFO(rocprofiler_kfd_event_unmap_from_gpu_operation_t,
                      ROCPROFILER_KFD_EVENT_UNMAP_FROM_GPU_NONE,
                      ROCPROFILER_KFD_EVENT_UNMAP_FROM_GPU_LAST,
                      false,
                      is_operation);
ROCPROFILER_ENUM_INFO(rocprofiler_kfd_event_dropped_events_operation_t,
                      ROCPROFILER_KFD_EVENT_DROPPED_EVENTS_NONE,
                      ROCPROFILER_KFD_EVENT_DROPPED_EVENTS_LAST,
                      false,
                      is_operation);
ROCPROFILER_ENUM_INFO(rocprofiler_kfd_page_migrate_operation_t,
                      ROCPROFILER_KFD_PAGE_MIGRATE_NONE,
                      ROCPROFILER_KFD_PAGE_MIGRATE_LAST,
                      false,
                      is_operation);
ROCPROFILER_ENUM_INFO(rocprofiler_kfd_page_fault_operation_t,
                      ROCPROFILER_KFD_PAGE_FAULT_NONE,
                      ROCPROFILER_KFD_PAGE_FAULT_LAST,
                      false,
                      is_operation);
ROCPROFILER_ENUM_INFO(rocprofiler_kfd_queue_operation_t,
                      ROCPROFILER_KFD_QUEUE_NONE,
                      ROCPROFILER_KFD_QUEUE_LAST,
                      false,
                      is_operation);

ROCPROFILER_ENUM_INFO(rocprofiler_external_correlation_id_request_kind_t,
                      ROCPROFILER_EXTERNAL_CORRELATION_REQUEST_NONE,
                      ROCPROFILER_EXTERNAL_CORRELATION_REQUEST_LAST,
                      false,
                      is_operation);

ROCPROFILER_ENUM_INFO(rocprofiler_thread_trace_parameter_type_t,
                      ROCPROFILER_THREAD_TRACE_PARAMETER_TARGET_CU,
                      ROCPROFILER_THREAD_TRACE_PARAMETER_LAST,
                      false,
                      not_operation);
ROCPROFILER_ENUM_INFO(rocprofiler_thread_trace_resource_mode_t,
                      ROCPROFILER_THREAD_TRACE_PARAMETER_RESOURCE_MODE_DEFAULT,
                      ROCPROFILER_THREAD_TRACE_PARAMETER_RESOURCE_MODE_LAST,
                      false,
                      not_operation);

ROCPROFILER_ENUM_INFO(rocprofiler_agent_version_t,
                      ROCPROFILER_AGENT_INFO_VERSION_NONE,
                      ROCPROFILER_AGENT_INFO_VERSION_LAST,
                      false,
                      not_operation);

// begin fwd.h
// rocprofiler_hsa_table_id_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_TABLE_ID_Core);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_TABLE_ID_AmdExt);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_TABLE_ID_ImageExt);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_TABLE_ID_FinalizeExt);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_TABLE_ID_AmdTool);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_TABLE_ID_PcSamplingExt);
static_assert(ROCPROFILER_HSA_TABLE_ID_LAST == 6);

// rocprofiler_hip_table_id_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIP_TABLE_ID_Compiler);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIP_TABLE_ID_Runtime);
static_assert(ROCPROFILER_HIP_TABLE_ID_LAST == 2);

// rocprofiler_marker_table_id_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_MARKER_TABLE_ID_RoctxCore);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_MARKER_TABLE_ID_RoctxControl);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_MARKER_TABLE_ID_RoctxName);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_MARKER_TABLE_ID_RoctxCoreRange);
static_assert(ROCPROFILER_MARKER_TABLE_ID_LAST == 4);

// rocprofiler_rccl_table_id_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_TABLE_ID);
static_assert(ROCPROFILER_RCCL_TABLE_ID_LAST == 1);

// rocprofiler_rocdecode_table_id_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCDECODE_TABLE_ID_CORE);
static_assert(ROCPROFILER_ROCDECODE_TABLE_ID_LAST == 1);

// rocprofiler_rocjpeg_table_id_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCJPEG_TABLE_ID_CORE);
static_assert(ROCPROFILER_ROCJPEG_TABLE_ID_LAST == 1);

// rocprofiler_rocshmem_table_id_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCSHMEM_TABLE_ID_CORE);
static_assert(ROCPROFILER_ROCSHMEM_TABLE_ID_LAST == 1);

// rocprofiler_hipfile_table_id_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIPFILE_TABLE_ID_CORE);
static_assert(ROCPROFILER_HIPFILE_TABLE_ID_LAST == 1);

// rocprofiler_status_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_STATUS_SUCCESS);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_STATUS_ERROR);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_STATUS_ERROR_CONTEXT_NOT_FOUND);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_STATUS_ERROR_BUFFER_NOT_FOUND);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_STATUS_ERROR_KIND_NOT_FOUND);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_STATUS_ERROR_OPERATION_NOT_FOUND);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_STATUS_ERROR_THREAD_NOT_FOUND);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_STATUS_ERROR_AGENT_NOT_FOUND);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_STATUS_ERROR_COUNTER_NOT_FOUND);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_STATUS_ERROR_CONTEXT_ERROR);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_STATUS_ERROR_CONTEXT_INVALID);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_STATUS_ERROR_CONTEXT_NOT_STARTED);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_STATUS_ERROR_CONTEXT_CONFLICT);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_STATUS_ERROR_CONTEXT_ID_NOT_ZERO);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_STATUS_ERROR_BUFFER_BUSY);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_STATUS_ERROR_SERVICE_ALREADY_CONFIGURED);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_STATUS_ERROR_CONFIGURATION_LOCKED);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_STATUS_ERROR_NOT_IMPLEMENTED);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_STATUS_ERROR_INCOMPATIBLE_ABI);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_STATUS_ERROR_INVALID_ARGUMENT);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_STATUS_ERROR_METRIC_NOT_VALID_FOR_AGENT);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_STATUS_ERROR_FINALIZED);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_STATUS_ERROR_HSA_NOT_LOADED);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_STATUS_ERROR_DIM_NOT_FOUND);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_STATUS_ERROR_PROFILE_COUNTER_NOT_FOUND);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_STATUS_ERROR_AST_GENERATION_FAILED);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_STATUS_ERROR_AST_NOT_FOUND);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_STATUS_ERROR_AQL_NO_EVENT_COORD);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_STATUS_ERROR_INCOMPATIBLE_KERNEL);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_STATUS_ERROR_OUT_OF_RESOURCES);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_STATUS_ERROR_CONFIG_NOT_FOUND);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_STATUS_ERROR_AGENT_DISPATCH_CONFLICT);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_STATUS_INTERNAL_NO_AGENT_CONTEXT);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_STATUS_ERROR_SAMPLE_RATE_EXCEEDED);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_STATUS_ERROR_NO_PROFILE_QUEUE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_STATUS_ERROR_NO_HARDWARE_COUNTERS);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_STATUS_ERROR_AGENT_MISMATCH);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_STATUS_ERROR_NOT_AVAILABLE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_STATUS_ERROR_EXCEEDS_HW_LIMIT);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_STATUS_ERROR_AGENT_ARCH_NOT_SUPPORTED);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_STATUS_ERROR_PERMISSION_DENIED);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_STATUS_ERROR_INCOMPATIBLE_REGISTER_VERSION);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_STATUS_ERROR_TIMEOUT);
static_assert(ROCPROFILER_STATUS_LAST == 43);

// rocprofiler_buffer_category_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_CATEGORY_NONE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_CATEGORY_TRACING);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_CATEGORY_PC_SAMPLING);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_CATEGORY_COUNTERS);
static_assert(ROCPROFILER_BUFFER_CATEGORY_LAST == 4);

// rocprofiler_agent_type_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_AGENT_TYPE_NONE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_AGENT_TYPE_CPU);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_AGENT_TYPE_GPU);
static_assert(ROCPROFILER_AGENT_TYPE_LAST == 3);

// rocprofiler_callback_phase_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_CALLBACK_PHASE_NONE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_CALLBACK_PHASE_ENTER);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_CALLBACK_PHASE_EXIT);
static_assert(ROCPROFILER_CALLBACK_PHASE_LAST == 3);

// rocprofiler_callback_tracing_kind_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_CALLBACK_TRACING_NONE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_CALLBACK_TRACING_HSA_CORE_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_CALLBACK_TRACING_HSA_AMD_EXT_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_CALLBACK_TRACING_HSA_IMAGE_EXT_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_CALLBACK_TRACING_HSA_FINALIZE_EXT_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_CALLBACK_TRACING_HIP_RUNTIME_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_CALLBACK_TRACING_HIP_COMPILER_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_CALLBACK_TRACING_MARKER_CORE_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_CALLBACK_TRACING_MARKER_CORE_RANGE_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_CALLBACK_TRACING_MARKER_CONTROL_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_CALLBACK_TRACING_MARKER_NAME_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_CALLBACK_TRACING_CODE_OBJECT);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_CALLBACK_TRACING_SCRATCH_MEMORY);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_CALLBACK_TRACING_KERNEL_DISPATCH);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_CALLBACK_TRACING_MEMORY_COPY);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_CALLBACK_TRACING_RCCL_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_CALLBACK_TRACING_OMPT);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_CALLBACK_TRACING_MEMORY_ALLOCATION);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_CALLBACK_TRACING_RUNTIME_INITIALIZATION);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_CALLBACK_TRACING_ROCDECODE_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_CALLBACK_TRACING_ROCJPEG_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_CALLBACK_TRACING_HIP_STREAM);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_CALLBACK_TRACING_HIP_GRAPH);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_CALLBACK_TRACING_ROCSHMEM_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_CALLBACK_TRACING_HIPFILE_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_CALLBACK_TRACING_KERNEL_REPLAY);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_CALLBACK_TRACING_HIP_EVENT);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_CALLBACK_TRACING_RANGE_REPLAY);
static_assert(ROCPROFILER_CALLBACK_TRACING_LAST == 28);

// rocprofiler_buffer_tracing_kind_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_TRACING_NONE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_TRACING_HSA_CORE_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_TRACING_HSA_AMD_EXT_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_TRACING_HSA_IMAGE_EXT_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_TRACING_HSA_FINALIZE_EXT_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_TRACING_HIP_RUNTIME_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_TRACING_HIP_COMPILER_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_TRACING_MARKER_CORE_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_TRACING_MARKER_CORE_RANGE_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_TRACING_MARKER_CONTROL_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_TRACING_MARKER_NAME_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_TRACING_MEMORY_COPY);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_TRACING_KERNEL_DISPATCH);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_TRACING_SCRATCH_MEMORY);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_TRACING_CORRELATION_ID_RETIREMENT);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_TRACING_RCCL_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_TRACING_OMPT);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_TRACING_MEMORY_ALLOCATION);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_TRACING_RUNTIME_INITIALIZATION);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_TRACING_ROCDECODE_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_TRACING_ROCJPEG_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_TRACING_HIP_STREAM);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_TRACING_HIP_RUNTIME_API_EXT);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_TRACING_HIP_COMPILER_API_EXT);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_TRACING_ROCDECODE_API_EXT);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_TRACING_KFD_EVENT_PAGE_MIGRATE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_TRACING_KFD_EVENT_PAGE_FAULT);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_TRACING_KFD_EVENT_QUEUE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_TRACING_KFD_EVENT_UNMAP_FROM_GPU);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_TRACING_KFD_EVENT_DROPPED_EVENTS);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_TRACING_KFD_PAGE_MIGRATE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_TRACING_KFD_PAGE_FAULT);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_TRACING_KFD_QUEUE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_TRACING_HIP_GRAPH);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_TRACING_ROCSHMEM_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_TRACING_ROCSHMEM_API_EXT);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_TRACING_HIPFILE_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_TRACING_HIPFILE_API_EXT);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_TRACING_HIP_EVENT);
static_assert(ROCPROFILER_BUFFER_TRACING_LAST == 39);

// rocprofiler_code_object_operation_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_CODE_OBJECT_NONE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_CODE_OBJECT_LOAD);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_CODE_OBJECT_DEVICE_KERNEL_SYMBOL_REGISTER);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_CODE_OBJECT_HOST_KERNEL_SYMBOL_REGISTER);
static_assert(ROCPROFILER_CODE_OBJECT_LAST == 4);

// rocprofiler_hip_stream_operation_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIP_STREAM_NONE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIP_STREAM_CREATE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIP_STREAM_DESTROY);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIP_STREAM_SET);
static_assert(ROCPROFILER_HIP_STREAM_LAST == 4);

// rocprofiler_hip_graph_operation_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIP_GRAPH_OPERATION_NONE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIP_GRAPH_OPERATION_EXEC_CREATE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIP_GRAPH_OPERATION_EXEC_DESTROY);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIP_GRAPH_OPERATION_EXEC_LAUNCH);
static_assert(ROCPROFILER_HIP_GRAPH_OPERATION_LAST == 4);

// rocprofiler_memory_copy_operation_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_MEMORY_COPY_NONE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_MEMORY_COPY_HOST_TO_HOST);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_MEMORY_COPY_HOST_TO_DEVICE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_MEMORY_COPY_DEVICE_TO_HOST);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_MEMORY_COPY_DEVICE_TO_DEVICE);
static_assert(ROCPROFILER_MEMORY_COPY_LAST == 5);

// rocprofiler_memory_allocation_operation_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_MEMORY_ALLOCATION_NONE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_MEMORY_ALLOCATION_ALLOCATE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_MEMORY_ALLOCATION_VMEM_ALLOCATE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_MEMORY_ALLOCATION_FREE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_MEMORY_ALLOCATION_VMEM_FREE);
static_assert(ROCPROFILER_MEMORY_ALLOCATION_LAST == 5);

// rocprofiler_kernel_dispatch_operation_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KERNEL_DISPATCH_NONE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KERNEL_DISPATCH_ENQUEUE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KERNEL_DISPATCH_COMPLETE);
static_assert(ROCPROFILER_KERNEL_DISPATCH_LAST == 3);

// rocprofiler_kernel_replay_operation_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KERNEL_REPLAY_NONE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KERNEL_REPLAY_CONFIG);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KERNEL_REPLAY_PASS);
static_assert(ROCPROFILER_KERNEL_REPLAY_LAST == 3);

// rocprofiler_kernel_replay_option_flag_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KERNEL_REPLAY_OPTION_SNAPSHOT_DEVICE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KERNEL_REPLAY_OPTION_SNAPSHOT_HOST_PINNED);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KERNEL_REPLAY_OPTION_SNAPSHOT_HOST_PAGEABLE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KERNEL_REPLAY_OPTION_SNAPSHOT_DISK);

// rocprofiler_hip_event_operation_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIP_EVENT_NONE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIP_EVENT_RECORD);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIP_EVENT_WAIT);
static_assert(ROCPROFILER_HIP_EVENT_LAST == 3);

// rocprofiler_range_replay_operation_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RANGE_REPLAY_NONE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RANGE_REPLAY_CONFIG);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RANGE_REPLAY_PASS);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RANGE_REPLAY_CLOSE);
static_assert(ROCPROFILER_RANGE_REPLAY_LAST == 4);

// rocprofiler_pc_sampling_method_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_PC_SAMPLING_METHOD_NONE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_PC_SAMPLING_METHOD_STOCHASTIC);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_PC_SAMPLING_METHOD_HOST_TRAP);
static_assert(ROCPROFILER_PC_SAMPLING_METHOD_LAST == 3);

// rocprofiler_pc_sampling_unit_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_PC_SAMPLING_UNIT_NONE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_PC_SAMPLING_UNIT_INSTRUCTIONS);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_PC_SAMPLING_UNIT_CYCLES);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_PC_SAMPLING_UNIT_TIME);
static_assert(ROCPROFILER_PC_SAMPLING_UNIT_LAST == 4);

// rocprofiler_buffer_policy_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_POLICY_NONE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_POLICY_DISCARD);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_BUFFER_POLICY_LOSSLESS);
static_assert(ROCPROFILER_BUFFER_POLICY_LAST == 3);

// rocprofiler_scratch_memory_operation_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_SCRATCH_MEMORY_NONE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_SCRATCH_MEMORY_ALLOC);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_SCRATCH_MEMORY_FREE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_SCRATCH_MEMORY_ASYNC_RECLAIM);
static_assert(ROCPROFILER_SCRATCH_MEMORY_LAST == 4);

ROCPROFILER_ENUM_LABEL(ROCPROFILER_SCRATCH_ALLOC_FLAG_USE_ONCE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_SCRATCH_ALLOC_FLAG_ALT);

// rocprofiler_runtime_library_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_LIBRARY)
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_LIBRARY)
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIP_LIBRARY)
ROCPROFILER_ENUM_LABEL(ROCPROFILER_MARKER_LIBRARY)
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_LIBRARY)
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCDECODE_LIBRARY)
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCJPEG_LIBRARY)
ROCPROFILER_ENUM_LABEL(ROCPROFILER_OMPT_LIBRARY)
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCSHMEM_LIBRARY)
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIPFILE_LIBRARY)
static_assert(ROCPROFILER_LIBRARY_LAST == ROCPROFILER_HIPFILE_LIBRARY);

// rocprofiler_intercept_table_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HSA_TABLE)
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIP_RUNTIME_TABLE)
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIP_COMPILER_TABLE)
ROCPROFILER_ENUM_LABEL(ROCPROFILER_MARKER_CORE_TABLE)
ROCPROFILER_ENUM_LABEL(ROCPROFILER_MARKER_CONTROL_TABLE)
ROCPROFILER_ENUM_LABEL(ROCPROFILER_MARKER_NAME_TABLE)
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RCCL_TABLE)
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCDECODE_TABLE)
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCJPEG_TABLE)
ROCPROFILER_ENUM_LABEL(ROCPROFILER_ROCSHMEM_TABLE)
ROCPROFILER_ENUM_LABEL(ROCPROFILER_HIPFILE_TABLE)
static_assert(ROCPROFILER_TABLE_LAST == ROCPROFILER_HIPFILE_TABLE);

// rocprofiler_runtime_initialization_operation_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RUNTIME_INITIALIZATION_NONE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RUNTIME_INITIALIZATION_HSA);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RUNTIME_INITIALIZATION_HIP);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RUNTIME_INITIALIZATION_MARKER);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RUNTIME_INITIALIZATION_RCCL);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RUNTIME_INITIALIZATION_ROCDECODE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RUNTIME_INITIALIZATION_ROCJPEG);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RUNTIME_INITIALIZATION_OMPT);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RUNTIME_INITIALIZATION_ROCSHMEM);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_RUNTIME_INITIALIZATION_HIPFILE);
static_assert(ROCPROFILER_RUNTIME_INITIALIZATION_LAST == 10);

// rocprofiler_counter_info_version_id_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_COUNTER_INFO_VERSION_NONE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_COUNTER_INFO_VERSION_0);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_COUNTER_INFO_VERSION_1);
static_assert(ROCPROFILER_COUNTER_INFO_VERSION_LAST == 3);

// rocprofiler_counter_record_kind_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_COUNTER_RECORD_NONE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_COUNTER_RECORD_PROFILE_COUNTING_DISPATCH_HEADER);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_COUNTER_RECORD_VALUE);
static_assert(ROCPROFILER_COUNTER_RECORD_LAST == 3);

// rocprofiler_counter_flag_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_COUNTER_FLAG_NONE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_COUNTER_FLAG_ASYNC);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_COUNTER_FLAG_APPEND_DEFINITION);
static_assert(ROCPROFILER_COUNTER_FLAG_LAST == 3);

// rocprofiler_pc_sampling_record_kind_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_PC_SAMPLING_RECORD_NONE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_PC_SAMPLING_RECORD_INVALID_SAMPLE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_PC_SAMPLING_RECORD_HOST_TRAP_V0_SAMPLE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_PC_SAMPLING_RECORD_STOCHASTIC_V0_SAMPLE);
static_assert(ROCPROFILER_PC_SAMPLING_RECORD_LAST == 4);

// kfd events
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KFD_EVENT_PAGE_MIGRATE_PREFETCH);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KFD_EVENT_PAGE_MIGRATE_PAGEFAULT_GPU);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KFD_EVENT_PAGE_MIGRATE_PAGEFAULT_CPU);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KFD_EVENT_PAGE_MIGRATE_TTM_EVICTION);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KFD_EVENT_PAGE_MIGRATE_END);
static_assert(ROCPROFILER_KFD_EVENT_PAGE_MIGRATE_LAST == 5);

// rocprofiler_kfd_event_page_fault_operation_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KFD_EVENT_PAGE_FAULT_START);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KFD_EVENT_PAGE_FAULT_START_READ_FAULT);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KFD_EVENT_PAGE_FAULT_START_WRITE_FAULT);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KFD_EVENT_PAGE_FAULT_END_PAGE_MIGRATED);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KFD_EVENT_PAGE_FAULT_END_PAGE_UPDATED);
static_assert(ROCPROFILER_KFD_EVENT_PAGE_FAULT_LAST == 5);

// rocprofiler_kfd_event_queue_operation_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KFD_EVENT_QUEUE_EVICT_SVM);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KFD_EVENT_QUEUE_EVICT_USERPTR);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KFD_EVENT_QUEUE_EVICT_TTM);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KFD_EVENT_QUEUE_EVICT_SUSPEND);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KFD_EVENT_QUEUE_EVICT_CRIU_CHECKPOINT);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KFD_EVENT_QUEUE_EVICT_CRIU_RESTORE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KFD_EVENT_QUEUE_RESTORE_RESCHEDULED);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KFD_EVENT_QUEUE_RESTORE);
static_assert(ROCPROFILER_KFD_EVENT_QUEUE_LAST == 8);

// rocprofiler_kfd_event_unmap_from_gpu_operation_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KFD_EVENT_UNMAP_FROM_GPU_MMU_NOTIFY);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KFD_EVENT_UNMAP_FROM_GPU_MMU_NOTIFY_MIGRATE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KFD_EVENT_UNMAP_FROM_GPU_UNMAP_FROM_CPU);
static_assert(ROCPROFILER_KFD_EVENT_UNMAP_FROM_GPU_LAST == 3);

// rocprofiler_kfd_event_dropped_events_operation_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KFD_EVENT_DROPPED_EVENTS);
static_assert(ROCPROFILER_KFD_EVENT_DROPPED_EVENTS_LAST == 1);

// rocprofiler_kfd_page_migrate_operation_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KFD_PAGE_MIGRATE_PREFETCH);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KFD_PAGE_MIGRATE_PAGEFAULT_GPU);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KFD_PAGE_MIGRATE_PAGEFAULT_CPU);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KFD_PAGE_MIGRATE_TTM_EVICTION);
static_assert(ROCPROFILER_KFD_PAGE_MIGRATE_LAST == 4);

// rocprofiler_kfd_page_fault_operation_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KFD_PAGE_FAULT_READ_FAULT_MIGRATED);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KFD_PAGE_FAULT_READ_FAULT_UPDATED);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KFD_PAGE_FAULT_WRITE_FAULT_MIGRATED);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KFD_PAGE_FAULT_WRITE_FAULT_UPDATED);
static_assert(ROCPROFILER_KFD_PAGE_FAULT_LAST == 4);

// rocprofiler_kfd_queue_operation_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KFD_QUEUE_EVICT_SVM);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KFD_QUEUE_EVICT_USERPTR);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KFD_QUEUE_EVICT_TTM);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KFD_QUEUE_EVICT_SUSPEND);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KFD_QUEUE_EVICT_CRIU_CHECKPOINT);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_KFD_QUEUE_EVICT_CRIU_RESTORE);
static_assert(ROCPROFILER_KFD_QUEUE_LAST == 6);

// rocprofiler_external_correlation_id_request_kind_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_EXTERNAL_CORRELATION_REQUEST_NONE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_EXTERNAL_CORRELATION_REQUEST_HSA_CORE_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_EXTERNAL_CORRELATION_REQUEST_HSA_AMD_EXT_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_EXTERNAL_CORRELATION_REQUEST_HSA_IMAGE_EXT_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_EXTERNAL_CORRELATION_REQUEST_HSA_FINALIZE_EXT_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_EXTERNAL_CORRELATION_REQUEST_HIP_RUNTIME_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_EXTERNAL_CORRELATION_REQUEST_HIP_COMPILER_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_EXTERNAL_CORRELATION_REQUEST_MARKER_CORE_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_EXTERNAL_CORRELATION_REQUEST_MARKER_CONTROL_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_EXTERNAL_CORRELATION_REQUEST_MARKER_NAME_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_EXTERNAL_CORRELATION_REQUEST_MEMORY_COPY);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_EXTERNAL_CORRELATION_REQUEST_KERNEL_DISPATCH);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_EXTERNAL_CORRELATION_REQUEST_SCRATCH_MEMORY);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_EXTERNAL_CORRELATION_REQUEST_RCCL_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_EXTERNAL_CORRELATION_REQUEST_OMPT);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_EXTERNAL_CORRELATION_REQUEST_MEMORY_ALLOCATION);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_EXTERNAL_CORRELATION_REQUEST_ROCDECODE_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_EXTERNAL_CORRELATION_REQUEST_ROCJPEG_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_EXTERNAL_CORRELATION_REQUEST_MARKER_CORE_RANGE_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_EXTERNAL_CORRELATION_REQUEST_ROCSHMEM_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_EXTERNAL_CORRELATION_REQUEST_HIPFILE_API);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_EXTERNAL_CORRELATION_REQUEST_HIP_EVENT);
static_assert(ROCPROFILER_EXTERNAL_CORRELATION_REQUEST_LAST == 22);

// rocprofiler_thread_trace_parameter_type_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_THREAD_TRACE_PARAMETER_TARGET_CU);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_THREAD_TRACE_PARAMETER_SHADER_ENGINE_MASK);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_THREAD_TRACE_PARAMETER_BUFFER_SIZE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_THREAD_TRACE_PARAMETER_SIMD_SELECT);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_THREAD_TRACE_PARAMETER_PERFCOUNTERS_CTRL);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_THREAD_TRACE_PARAMETER_PERFCOUNTER);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_THREAD_TRACE_PARAMETER_SERIALIZE_ALL);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_THREAD_TRACE_PARAMETER_PERFCOUNTER_EXCLUDE_MASK);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_THREAD_TRACE_PARAMETER_NO_DETAIL);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_THREAD_TRACE_PARAMETER_NUM_BUFFERS);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_THREAD_TRACE_PARAMETER_RESOURCE_MODE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_THREAD_TRACE_PARAMETER_EXEC_MASK_TRACE);
static_assert(ROCPROFILER_THREAD_TRACE_PARAMETER_LAST == 12);

ROCPROFILER_ENUM_LABEL(ROCPROFILER_THREAD_TRACE_CONTROL_NONE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_THREAD_TRACE_CONTROL_START_AND_STOP);

ROCPROFILER_ENUM_LABEL(ROCPROFILER_THREAD_TRACE_PARAMETER_RESOURCE_MODE_DEFAULT);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_THREAD_TRACE_PARAMETER_RESOURCE_MODE_HSA);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_THREAD_TRACE_PARAMETER_RESOURCE_MODE_HIP);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_THREAD_TRACE_PARAMETER_RESOURCE_MODE_ALL);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_THREAD_TRACE_PARAMETER_RESOURCE_MODE_CODE_OBJECT);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_THREAD_TRACE_PARAMETER_RESOURCE_MODE_DISPATCH);
static_assert(ROCPROFILER_THREAD_TRACE_PARAMETER_RESOURCE_MODE_LAST == 6);

// rocprofiler_agent_version_t
ROCPROFILER_ENUM_LABEL(ROCPROFILER_AGENT_INFO_VERSION_NONE);
ROCPROFILER_ENUM_LABEL(ROCPROFILER_AGENT_INFO_VERSION_0);
static_assert(ROCPROFILER_AGENT_INFO_VERSION_LAST == 2);

}  // namespace details

template <typename EnumT>
// constexpr auto
constexpr std::string_view
get_enum_label(EnumT val)
{
    if constexpr(details::rocprofiler_enum_info<EnumT>::supported)
    {
        return details::get_enum_label(val,
                                       std::make_index_sequence<static_cast<size_t>(
                                           details::rocprofiler_enum_info<EnumT>::end)>{});
    }
    else
    {
        static_assert(sizeof(EnumT) < 0, "Unsupported enum type");
    }

    return "unsupported";
}
}  // namespace sdk
}  // namespace rocprofiler
