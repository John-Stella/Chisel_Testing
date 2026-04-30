// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Implementation of DPI export functions
//
// Verilator compiles this file in when DPI functions are used.
// If you have multiple Verilated designs with the same DPI exported
// function names, you will get multiple definition link errors from here.
// This is an unfortunate result of the DPI specification.
// To solve this, either
//    1. Call VsvsimTestbench::{export_function} instead,
//       and do not even bother to compile this file
// or 2. Compile all __Dpi.cpp files in the same compiler run,
//       and #ifdefs already inserted here will sort everything out.

#include "VsvsimTestbench__Dpi.h"
#include "VsvsimTestbench.h"

#ifndef VL_DPIDECL_getBitWidthImpl_clock_
#define VL_DPIDECL_getBitWidthImpl_clock_
void getBitWidthImpl_clock(int* value) {
    // DPI export at /home/js/Documents/git-repos/Chisel_Testing/FIR/mov_avg_test/build/chiselsim/2026-04-23T06-12-01.121955656/workdir-verilator/../generated-sources/testbench.sv:23:17
    return VsvsimTestbench::getBitWidthImpl_clock(value);
}
#endif

#ifndef VL_DPIDECL_getBitWidthImpl_io_in_
#define VL_DPIDECL_getBitWidthImpl_io_in_
void getBitWidthImpl_io_in(int* value) {
    // DPI export at /home/js/Documents/git-repos/Chisel_Testing/FIR/mov_avg_test/build/chiselsim/2026-04-23T06-12-01.121955656/workdir-verilator/../generated-sources/testbench.sv:93:17
    return VsvsimTestbench::getBitWidthImpl_io_in(value);
}
#endif

#ifndef VL_DPIDECL_getBitWidthImpl_io_out_
#define VL_DPIDECL_getBitWidthImpl_io_out_
void getBitWidthImpl_io_out(int* value) {
    // DPI export at /home/js/Documents/git-repos/Chisel_Testing/FIR/mov_avg_test/build/chiselsim/2026-04-23T06-12-01.121955656/workdir-verilator/../generated-sources/testbench.sv:81:17
    return VsvsimTestbench::getBitWidthImpl_io_out(value);
}
#endif

#ifndef VL_DPIDECL_getBitWidthImpl_io_z1_state_
#define VL_DPIDECL_getBitWidthImpl_io_z1_state_
void getBitWidthImpl_io_z1_state(int* value) {
    // DPI export at /home/js/Documents/git-repos/Chisel_Testing/FIR/mov_avg_test/build/chiselsim/2026-04-23T06-12-01.121955656/workdir-verilator/../generated-sources/testbench.sv:69:17
    return VsvsimTestbench::getBitWidthImpl_io_z1_state(value);
}
#endif

#ifndef VL_DPIDECL_getBitWidthImpl_io_z2_state_
#define VL_DPIDECL_getBitWidthImpl_io_z2_state_
void getBitWidthImpl_io_z2_state(int* value) {
    // DPI export at /home/js/Documents/git-repos/Chisel_Testing/FIR/mov_avg_test/build/chiselsim/2026-04-23T06-12-01.121955656/workdir-verilator/../generated-sources/testbench.sv:57:17
    return VsvsimTestbench::getBitWidthImpl_io_z2_state(value);
}
#endif

#ifndef VL_DPIDECL_getBitWidthImpl_reset_
#define VL_DPIDECL_getBitWidthImpl_reset_
void getBitWidthImpl_reset(int* value) {
    // DPI export at /home/js/Documents/git-repos/Chisel_Testing/FIR/mov_avg_test/build/chiselsim/2026-04-23T06-12-01.121955656/workdir-verilator/../generated-sources/testbench.sv:40:17
    return VsvsimTestbench::getBitWidthImpl_reset(value);
}
#endif

#ifndef VL_DPIDECL_getBitsImpl_clock_
#define VL_DPIDECL_getBitsImpl_clock_
void getBitsImpl_clock(svBitVecVal* value_clock) {
    // DPI export at /home/js/Documents/git-repos/Chisel_Testing/FIR/mov_avg_test/build/chiselsim/2026-04-23T06-12-01.121955656/workdir-verilator/../generated-sources/testbench.sv:33:17
    return VsvsimTestbench::getBitsImpl_clock(value_clock);
}
#endif

#ifndef VL_DPIDECL_getBitsImpl_io_in_
#define VL_DPIDECL_getBitsImpl_io_in_
void getBitsImpl_io_in(svBitVecVal* value_io_in) {
    // DPI export at /home/js/Documents/git-repos/Chisel_Testing/FIR/mov_avg_test/build/chiselsim/2026-04-23T06-12-01.121955656/workdir-verilator/../generated-sources/testbench.sv:103:17
    return VsvsimTestbench::getBitsImpl_io_in(value_io_in);
}
#endif

#ifndef VL_DPIDECL_getBitsImpl_io_out_
#define VL_DPIDECL_getBitsImpl_io_out_
void getBitsImpl_io_out(svBitVecVal* value_io_out) {
    // DPI export at /home/js/Documents/git-repos/Chisel_Testing/FIR/mov_avg_test/build/chiselsim/2026-04-23T06-12-01.121955656/workdir-verilator/../generated-sources/testbench.sv:86:17
    return VsvsimTestbench::getBitsImpl_io_out(value_io_out);
}
#endif

#ifndef VL_DPIDECL_getBitsImpl_io_z1_state_
#define VL_DPIDECL_getBitsImpl_io_z1_state_
void getBitsImpl_io_z1_state(svBitVecVal* value_io_z1_state) {
    // DPI export at /home/js/Documents/git-repos/Chisel_Testing/FIR/mov_avg_test/build/chiselsim/2026-04-23T06-12-01.121955656/workdir-verilator/../generated-sources/testbench.sv:74:17
    return VsvsimTestbench::getBitsImpl_io_z1_state(value_io_z1_state);
}
#endif

#ifndef VL_DPIDECL_getBitsImpl_io_z2_state_
#define VL_DPIDECL_getBitsImpl_io_z2_state_
void getBitsImpl_io_z2_state(svBitVecVal* value_io_z2_state) {
    // DPI export at /home/js/Documents/git-repos/Chisel_Testing/FIR/mov_avg_test/build/chiselsim/2026-04-23T06-12-01.121955656/workdir-verilator/../generated-sources/testbench.sv:62:17
    return VsvsimTestbench::getBitsImpl_io_z2_state(value_io_z2_state);
}
#endif

#ifndef VL_DPIDECL_getBitsImpl_reset_
#define VL_DPIDECL_getBitsImpl_reset_
void getBitsImpl_reset(svBitVecVal* value_reset) {
    // DPI export at /home/js/Documents/git-repos/Chisel_Testing/FIR/mov_avg_test/build/chiselsim/2026-04-23T06-12-01.121955656/workdir-verilator/../generated-sources/testbench.sv:50:17
    return VsvsimTestbench::getBitsImpl_reset(value_reset);
}
#endif

#ifndef VL_DPIDECL_setBitsImpl_clock_
#define VL_DPIDECL_setBitsImpl_clock_
void setBitsImpl_clock(const svBitVecVal* value_clock) {
    // DPI export at /home/js/Documents/git-repos/Chisel_Testing/FIR/mov_avg_test/build/chiselsim/2026-04-23T06-12-01.121955656/workdir-verilator/../generated-sources/testbench.sv:28:17
    return VsvsimTestbench::setBitsImpl_clock(value_clock);
}
#endif

#ifndef VL_DPIDECL_setBitsImpl_io_in_
#define VL_DPIDECL_setBitsImpl_io_in_
void setBitsImpl_io_in(const svBitVecVal* value_io_in) {
    // DPI export at /home/js/Documents/git-repos/Chisel_Testing/FIR/mov_avg_test/build/chiselsim/2026-04-23T06-12-01.121955656/workdir-verilator/../generated-sources/testbench.sv:98:17
    return VsvsimTestbench::setBitsImpl_io_in(value_io_in);
}
#endif

#ifndef VL_DPIDECL_setBitsImpl_reset_
#define VL_DPIDECL_setBitsImpl_reset_
void setBitsImpl_reset(const svBitVecVal* value_reset) {
    // DPI export at /home/js/Documents/git-repos/Chisel_Testing/FIR/mov_avg_test/build/chiselsim/2026-04-23T06-12-01.121955656/workdir-verilator/../generated-sources/testbench.sv:45:17
    return VsvsimTestbench::setBitsImpl_reset(value_reset);
}
#endif

#ifndef VL_DPIDECL_simulation_disableTrace_
#define VL_DPIDECL_simulation_disableTrace_
void simulation_disableTrace(int* success) {
    // DPI export at /home/js/Documents/git-repos/Chisel_Testing/FIR/mov_avg_test/build/chiselsim/2026-04-23T06-12-01.121955656/workdir-verilator/../generated-sources/testbench.sv:176:17
    return VsvsimTestbench::simulation_disableTrace(success);
}
#endif

#ifndef VL_DPIDECL_simulation_enableTrace_
#define VL_DPIDECL_simulation_enableTrace_
void simulation_enableTrace(int* success) {
    // DPI export at /home/js/Documents/git-repos/Chisel_Testing/FIR/mov_avg_test/build/chiselsim/2026-04-23T06-12-01.121955656/workdir-verilator/../generated-sources/testbench.sv:161:17
    return VsvsimTestbench::simulation_enableTrace(success);
}
#endif

#ifndef VL_DPIDECL_simulation_initializeTrace_
#define VL_DPIDECL_simulation_initializeTrace_
void simulation_initializeTrace(const char* traceFilePath) {
    // DPI export at /home/js/Documents/git-repos/Chisel_Testing/FIR/mov_avg_test/build/chiselsim/2026-04-23T06-12-01.121955656/workdir-verilator/../generated-sources/testbench.sv:137:17
    return VsvsimTestbench::simulation_initializeTrace(traceFilePath);
}
#endif

