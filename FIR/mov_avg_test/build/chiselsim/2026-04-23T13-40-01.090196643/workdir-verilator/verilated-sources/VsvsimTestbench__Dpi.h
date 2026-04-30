// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Prototypes for DPI import and export functions.
//
// Verilator includes this file in all generated .cpp files that use DPI functions.
// Manually include this file where DPI .c import functions are declared to ensure
// the C functions match the expectations of the DPI imports.

#ifndef VERILATED_VSVSIMTESTBENCH__DPI_H_
#define VERILATED_VSVSIMTESTBENCH__DPI_H_  // guard

#include "svdpi.h"

#ifdef __cplusplus
extern "C" {
#endif


    // DPI EXPORTS
    // DPI export at /home/js/Documents/git-repos/Chisel_Testing/FIR/mov_avg_test/build/chiselsim/2026-04-23T13-40-01.090196643/workdir-verilator/../generated-sources/testbench.sv:23:17
    extern void getBitWidthImpl_clock(int* value);
    // DPI export at /home/js/Documents/git-repos/Chisel_Testing/FIR/mov_avg_test/build/chiselsim/2026-04-23T13-40-01.090196643/workdir-verilator/../generated-sources/testbench.sv:93:17
    extern void getBitWidthImpl_io_in(int* value);
    // DPI export at /home/js/Documents/git-repos/Chisel_Testing/FIR/mov_avg_test/build/chiselsim/2026-04-23T13-40-01.090196643/workdir-verilator/../generated-sources/testbench.sv:81:17
    extern void getBitWidthImpl_io_out(int* value);
    // DPI export at /home/js/Documents/git-repos/Chisel_Testing/FIR/mov_avg_test/build/chiselsim/2026-04-23T13-40-01.090196643/workdir-verilator/../generated-sources/testbench.sv:69:17
    extern void getBitWidthImpl_io_z1_state(int* value);
    // DPI export at /home/js/Documents/git-repos/Chisel_Testing/FIR/mov_avg_test/build/chiselsim/2026-04-23T13-40-01.090196643/workdir-verilator/../generated-sources/testbench.sv:57:17
    extern void getBitWidthImpl_io_z2_state(int* value);
    // DPI export at /home/js/Documents/git-repos/Chisel_Testing/FIR/mov_avg_test/build/chiselsim/2026-04-23T13-40-01.090196643/workdir-verilator/../generated-sources/testbench.sv:40:17
    extern void getBitWidthImpl_reset(int* value);
    // DPI export at /home/js/Documents/git-repos/Chisel_Testing/FIR/mov_avg_test/build/chiselsim/2026-04-23T13-40-01.090196643/workdir-verilator/../generated-sources/testbench.sv:33:17
    extern void getBitsImpl_clock(svBitVecVal* value_clock);
    // DPI export at /home/js/Documents/git-repos/Chisel_Testing/FIR/mov_avg_test/build/chiselsim/2026-04-23T13-40-01.090196643/workdir-verilator/../generated-sources/testbench.sv:103:17
    extern void getBitsImpl_io_in(svBitVecVal* value_io_in);
    // DPI export at /home/js/Documents/git-repos/Chisel_Testing/FIR/mov_avg_test/build/chiselsim/2026-04-23T13-40-01.090196643/workdir-verilator/../generated-sources/testbench.sv:86:17
    extern void getBitsImpl_io_out(svBitVecVal* value_io_out);
    // DPI export at /home/js/Documents/git-repos/Chisel_Testing/FIR/mov_avg_test/build/chiselsim/2026-04-23T13-40-01.090196643/workdir-verilator/../generated-sources/testbench.sv:74:17
    extern void getBitsImpl_io_z1_state(svBitVecVal* value_io_z1_state);
    // DPI export at /home/js/Documents/git-repos/Chisel_Testing/FIR/mov_avg_test/build/chiselsim/2026-04-23T13-40-01.090196643/workdir-verilator/../generated-sources/testbench.sv:62:17
    extern void getBitsImpl_io_z2_state(svBitVecVal* value_io_z2_state);
    // DPI export at /home/js/Documents/git-repos/Chisel_Testing/FIR/mov_avg_test/build/chiselsim/2026-04-23T13-40-01.090196643/workdir-verilator/../generated-sources/testbench.sv:50:17
    extern void getBitsImpl_reset(svBitVecVal* value_reset);
    // DPI export at /home/js/Documents/git-repos/Chisel_Testing/FIR/mov_avg_test/build/chiselsim/2026-04-23T13-40-01.090196643/workdir-verilator/../generated-sources/testbench.sv:28:17
    extern void setBitsImpl_clock(const svBitVecVal* value_clock);
    // DPI export at /home/js/Documents/git-repos/Chisel_Testing/FIR/mov_avg_test/build/chiselsim/2026-04-23T13-40-01.090196643/workdir-verilator/../generated-sources/testbench.sv:98:17
    extern void setBitsImpl_io_in(const svBitVecVal* value_io_in);
    // DPI export at /home/js/Documents/git-repos/Chisel_Testing/FIR/mov_avg_test/build/chiselsim/2026-04-23T13-40-01.090196643/workdir-verilator/../generated-sources/testbench.sv:45:17
    extern void setBitsImpl_reset(const svBitVecVal* value_reset);
    // DPI export at /home/js/Documents/git-repos/Chisel_Testing/FIR/mov_avg_test/build/chiselsim/2026-04-23T13-40-01.090196643/workdir-verilator/../generated-sources/testbench.sv:176:17
    extern void simulation_disableTrace(int* success);
    // DPI export at /home/js/Documents/git-repos/Chisel_Testing/FIR/mov_avg_test/build/chiselsim/2026-04-23T13-40-01.090196643/workdir-verilator/../generated-sources/testbench.sv:161:17
    extern void simulation_enableTrace(int* success);
    // DPI export at /home/js/Documents/git-repos/Chisel_Testing/FIR/mov_avg_test/build/chiselsim/2026-04-23T13-40-01.090196643/workdir-verilator/../generated-sources/testbench.sv:137:17
    extern void simulation_initializeTrace(const char* traceFilePath);

    // DPI IMPORTS
    // DPI import at /home/js/Documents/git-repos/Chisel_Testing/FIR/mov_avg_test/build/chiselsim/2026-04-23T13-40-01.090196643/workdir-verilator/../generated-sources/testbench.sv:18:40
    extern void initTestBenchScope();
    // DPI import at /home/js/Documents/git-repos/Chisel_Testing/FIR/mov_avg_test/build/chiselsim/2026-04-23T13-40-01.090196643/workdir-verilator/../generated-sources/testbench.sv:131:32
    extern void run_simulation(int timesteps, int* done);
    // DPI import at /home/js/Documents/git-repos/Chisel_Testing/FIR/mov_avg_test/build/chiselsim/2026-04-23T13-40-01.090196643/workdir-verilator/../generated-sources/testbench.sv:109:31
    extern int simulation_body();
    // DPI import at /home/js/Documents/git-repos/Chisel_Testing/FIR/mov_avg_test/build/chiselsim/2026-04-23T13-40-01.090196643/workdir-verilator/../generated-sources/testbench.sv:119:31
    extern int simulation_final();

#ifdef __cplusplus
}
#endif

#endif  // guard
