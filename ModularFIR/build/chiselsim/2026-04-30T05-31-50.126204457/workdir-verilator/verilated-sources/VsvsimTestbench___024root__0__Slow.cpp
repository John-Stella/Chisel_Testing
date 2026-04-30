// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See VsvsimTestbench.h for the primary calling header

#include "VsvsimTestbench__pch.h"

VL_ATTR_COLD void VsvsimTestbench___024root___eval_static(VsvsimTestbench___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    VsvsimTestbench___024root___eval_static\n"); );
    VsvsimTestbench__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.svsimTestbench__DOT__clock = 0U;
    vlSelfRef.svsimTestbench__DOT__reset = 0U;
    vlSelfRef.svsimTestbench__DOT__io_in = 0U;
    vlSelfRef.svsimTestbench__DOT__simulationState = 0U;
    vlSelfRef.__Vtrigprevexpr___TOP__svsimTestbench__DOT__simulationState__0 = 0U;
    vlSelfRef.__Vtrigprevexpr___TOP__svsimTestbench__DOT__clock__0 
        = vlSelfRef.svsimTestbench__DOT__clock;
}

VL_ATTR_COLD void VsvsimTestbench___024root___eval_static__TOP(VsvsimTestbench___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    VsvsimTestbench___024root___eval_static__TOP\n"); );
    VsvsimTestbench__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.svsimTestbench__DOT__clock = 0U;
    vlSelfRef.svsimTestbench__DOT__reset = 0U;
    vlSelfRef.svsimTestbench__DOT__io_in = 0U;
    vlSelfRef.svsimTestbench__DOT__simulationState = 0U;
}

VL_ATTR_COLD void VsvsimTestbench___024root___eval_initial__TOP(VsvsimTestbench___024root* vlSelf);

VL_ATTR_COLD void VsvsimTestbench___024root___eval_initial(VsvsimTestbench___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    VsvsimTestbench___024root___eval_initial\n"); );
    VsvsimTestbench__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    VsvsimTestbench___024root___eval_initial__TOP(vlSelf);
}

void VsvsimTestbench___024root____Vdpiimwrap_svsimTestbench__DOT__initTestBenchScope_TOP(const VerilatedScope* __Vscopep, const char* __Vfilenamep, IData/*31:0*/ __Vlineno);

VL_ATTR_COLD void VsvsimTestbench___024root___eval_initial__TOP(VsvsimTestbench___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    VsvsimTestbench___024root___eval_initial__TOP\n"); );
    VsvsimTestbench__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ svsimTestbench__DOT__dut__DOT____Vlvbound_h36f3d03a__0;
    svsimTestbench__DOT__dut__DOT____Vlvbound_h36f3d03a__0 = 0;
    VlUnpacked<IData/*31:0*/, 3> svsimTestbench__DOT__dut__DOT__unnamedblk1__DOT___RANDOM;
    for (int __Vi0 = 0; __Vi0 < 3; ++__Vi0) {
        svsimTestbench__DOT__dut__DOT__unnamedblk1__DOT___RANDOM[__Vi0] = 0;
    }
    // Body
    VsvsimTestbench___024root____Vdpiimwrap_svsimTestbench__DOT__initTestBenchScope_TOP(
                                                                                (vlSymsp->__Vscopep_svsimTestbench), 
                                                                                "/home/js/Documents/git-repos/Chisel_Testing/ModularFIR/build/chiselsim/2026-04-30T05-31-50.126204457/workdir-verilator/../generated-sources/testbench.sv", 0x00000010U);
    vlSelfRef.svsimTestbench__DOT__simulationState = 1U;
    for (int __Vi0 = 0; __Vi0 < 3; ++__Vi0) {
        svsimTestbench__DOT__dut__DOT__unnamedblk1__DOT___RANDOM[__Vi0] = 0;
    }
    svsimTestbench__DOT__dut__DOT____Vlvbound_h36f3d03a__0 
        = VL_RANDOM_I();
    svsimTestbench__DOT__dut__DOT__unnamedblk1__DOT___RANDOM[0U] 
        = svsimTestbench__DOT__dut__DOT____Vlvbound_h36f3d03a__0;
    svsimTestbench__DOT__dut__DOT____Vlvbound_h36f3d03a__0 
        = VL_RANDOM_I();
    svsimTestbench__DOT__dut__DOT__unnamedblk1__DOT___RANDOM[1U] 
        = svsimTestbench__DOT__dut__DOT____Vlvbound_h36f3d03a__0;
    svsimTestbench__DOT__dut__DOT____Vlvbound_h36f3d03a__0 
        = VL_RANDOM_I();
    svsimTestbench__DOT__dut__DOT__unnamedblk1__DOT___RANDOM[2U] 
        = svsimTestbench__DOT__dut__DOT____Vlvbound_h36f3d03a__0;
    vlSelfRef.svsimTestbench__DOT__dut__DOT__zs_0 = 
        (0x0000ffffU & svsimTestbench__DOT__dut__DOT__unnamedblk1__DOT___RANDOM[0U]);
    vlSelfRef.svsimTestbench__DOT__dut__DOT__zs_1 = 
        (svsimTestbench__DOT__dut__DOT__unnamedblk1__DOT___RANDOM[0U] 
         >> 0x10U);
    vlSelfRef.svsimTestbench__DOT__dut__DOT__zs_2 = 
        (0x0000ffffU & svsimTestbench__DOT__dut__DOT__unnamedblk1__DOT___RANDOM[1U]);
    vlSelfRef.svsimTestbench__DOT__dut__DOT__zs_3 = 
        (svsimTestbench__DOT__dut__DOT__unnamedblk1__DOT___RANDOM[1U] 
         >> 0x10U);
    vlSelfRef.svsimTestbench__DOT__dut__DOT__zs_4 = 
        (0x0000ffffU & svsimTestbench__DOT__dut__DOT__unnamedblk1__DOT___RANDOM[2U]);
}

VL_ATTR_COLD void VsvsimTestbench___024root___eval_final__TOP(VsvsimTestbench___024root* vlSelf);

VL_ATTR_COLD void VsvsimTestbench___024root___eval_final(VsvsimTestbench___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    VsvsimTestbench___024root___eval_final\n"); );
    VsvsimTestbench__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    VsvsimTestbench___024root___eval_final__TOP(vlSelf);
}

void VsvsimTestbench___024root____Vdpiimwrap_svsimTestbench__DOT__simulation_final_TOP(const VerilatedScope* __Vscopep, const char* __Vfilenamep, IData/*31:0*/ __Vlineno);

VL_ATTR_COLD void VsvsimTestbench___024root___eval_final__TOP(VsvsimTestbench___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    VsvsimTestbench___024root___eval_final__TOP\n"); );
    VsvsimTestbench__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    VsvsimTestbench___024root____Vdpiimwrap_svsimTestbench__DOT__simulation_final_TOP(
                                                                                (vlSymsp->__Vscopep_svsimTestbench), 
                                                                                "/home/js/Documents/git-repos/Chisel_Testing/ModularFIR/build/chiselsim/2026-04-30T05-31-50.126204457/workdir-verilator/../generated-sources/testbench.sv", 0x0000005dU);
}

VL_ATTR_COLD void VsvsimTestbench___024root___eval_settle(VsvsimTestbench___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    VsvsimTestbench___024root___eval_settle\n"); );
    VsvsimTestbench__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

bool VsvsimTestbench___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 2> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void VsvsimTestbench___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 2> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    VsvsimTestbench___024root___dump_triggers__act\n"); );
    // Body
    if ((1U & (~ (IData)(VsvsimTestbench___024root___trigger_anySet__act(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: @( svsimTestbench.simulationState)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 1U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 1 is active: @(posedge svsimTestbench.clock)\n");
    }
    if ((1U & (IData)(triggers[1U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 64 is active: Internal 'act' trigger - DPI export trigger\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void VsvsimTestbench___024root___ctor_var_reset(VsvsimTestbench___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    VsvsimTestbench___024root___ctor_var_reset\n"); );
    VsvsimTestbench__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    const uint64_t __VscopeHash = VL_MURMUR64_HASH(vlSelf->vlNamep);
    vlSelf->svsimTestbench__DOT__dut__DOT__zs_0 = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 9352229440087492207ull);
    vlSelf->svsimTestbench__DOT__dut__DOT__zs_1 = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 718687461302979292ull);
    vlSelf->svsimTestbench__DOT__dut__DOT__zs_2 = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 898967678718063315ull);
    vlSelf->svsimTestbench__DOT__dut__DOT__zs_3 = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 13939941848614671035ull);
    vlSelf->svsimTestbench__DOT__dut__DOT__zs_4 = VL_SCOPED_RAND_RESET_I(16, __VscopeHash, 15787470726757754804ull);
    vlSelf->__Vdpi_export_trigger = 0;
    for (int __Vi0 = 0; __Vi0 < 2; ++__Vi0) {
        vlSelf->__VactTriggered[__Vi0] = 0;
    }
    vlSelf->__Vtrigprevexpr___TOP__svsimTestbench__DOT__simulationState__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__svsimTestbench__DOT__clock__0 = 0;
    vlSelf->__VactDidInit = 0;
    for (int __Vi0 = 0; __Vi0 < 2; ++__Vi0) {
        vlSelf->__VnbaTriggered[__Vi0] = 0;
    }
}
