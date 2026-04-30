// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Primary model header
//
// This header should be included by all source files instantiating the design.
// The class here is then constructed to instantiate the design.
// See the Verilator manual for examples.

#ifndef VERILATED_VSVSIMTESTBENCH_H_
#define VERILATED_VSVSIMTESTBENCH_H_  // guard

#include "verilated.h"
#include "svdpi.h"

class VsvsimTestbench__Syms;
class VsvsimTestbench___024root;

// This class is the main interface to the Verilated model
class alignas(VL_CACHE_LINE_BYTES) VsvsimTestbench VL_NOT_FINAL : public VerilatedModel {
  private:
    // Symbol table holding complete model state (owned by this class)
    VsvsimTestbench__Syms* const vlSymsp;

  public:

    // CONSTEXPR CAPABILITIES
    // Verilated with --trace?
    static constexpr bool traceCapable = false;

    // PORTS
    // The application code writes and reads these signals to
    // propagate new values into/out from the Verilated model.

    // CELLS
    // Public to allow access to /* verilator public */ items.
    // Otherwise the application code can consider these internals.

    // Root instance pointer to allow access to model internals,
    // including inlined /* verilator public_flat_* */ items.
    VsvsimTestbench___024root* const rootp;

    // CONSTRUCTORS
    /// Construct the model; called by application code
    /// If contextp is null, then the model will use the default global context
    /// If name is "", then makes a wrapper with a
    /// single model invisible with respect to DPI scope names.
    explicit VsvsimTestbench(VerilatedContext* contextp, const char* name = "TOP");
    explicit VsvsimTestbench(const char* name = "TOP");
    /// Destroy the model; called (often implicitly) by application code
    virtual ~VsvsimTestbench();
  private:
    VL_UNCOPYABLE(VsvsimTestbench);  ///< Copying not allowed

  public:
    // API METHODS
    /// Evaluate the model.  Application must call when inputs change.
    void eval() { eval_step(); }
    /// Evaluate when calling multiple units/models per time step.
    void eval_step();
    /// Evaluate at end of a timestep for tracing, when using eval_step().
    /// Application must call after all eval() and before time changes.
    void eval_end_step() {}
    /// Simulation complete, run final blocks.  Application must call on completion.
    void final();
    /// Are there scheduled events to handle?
    bool eventsPending();
    /// Returns time at next time slot. Aborts if !eventsPending()
    uint64_t nextTimeSlot();
    /// Trace signals in the model; called by application code
    void trace(VerilatedTraceBaseC* tfp, int levels, int options = 0) { contextp()->trace(tfp, levels, options); }
    /// Retrieve name of this model instance (as passed to constructor).
    const char* name() const;

    /// DPI Export functions
    static void getBitWidthImpl_a(int* value);
    static void getBitWidthImpl_b(int* value);
    static void getBitWidthImpl_bar(int* value);
    static void getBitWidthImpl_c(int* value);
    static void getBitWidthImpl_clock(int* value);
    static void getBitWidthImpl_d(int* value);
    static void getBitWidthImpl_e(int* value);
    static void getBitWidthImpl_f(int* value);
    static void getBitWidthImpl_foo(int* value);
    static void getBitWidthImpl_out(int* value);
    static void getBitWidthImpl_reset(int* value);
    static void getBitsImpl_a(svBitVecVal* value_a);
    static void getBitsImpl_b(svBitVecVal* value_b);
    static void getBitsImpl_bar(svBitVecVal* value_bar);
    static void getBitsImpl_c(svBitVecVal* value_c);
    static void getBitsImpl_clock(svBitVecVal* value_clock);
    static void getBitsImpl_d(svBitVecVal* value_d);
    static void getBitsImpl_e(svBitVecVal* value_e);
    static void getBitsImpl_f(svBitVecVal* value_f);
    static void getBitsImpl_foo(svBitVecVal* value_foo);
    static void getBitsImpl_out(svBitVecVal* value_out);
    static void getBitsImpl_reset(svBitVecVal* value_reset);
    static void setBitsImpl_a(const svBitVecVal* value_a);
    static void setBitsImpl_b(const svBitVecVal* value_b);
    static void setBitsImpl_bar(const svBitVecVal* value_bar);
    static void setBitsImpl_c(const svBitVecVal* value_c);
    static void setBitsImpl_clock(const svBitVecVal* value_clock);
    static void setBitsImpl_d(const svBitVecVal* value_d);
    static void setBitsImpl_e(const svBitVecVal* value_e);
    static void setBitsImpl_f(const svBitVecVal* value_f);
    static void setBitsImpl_foo(const svBitVecVal* value_foo);
    static void setBitsImpl_reset(const svBitVecVal* value_reset);
    static void simulation_disableTrace(int* success);
    static void simulation_enableTrace(int* success);
    static void simulation_initializeTrace(const char* traceFilePath);

    // Abstract methods from VerilatedModel
    const char* hierName() const override final;
    const char* modelName() const override final;
    unsigned threads() const override final;
    /// Prepare for cloning the model at the process level (e.g. fork in Linux)
    /// Release necessary resources. Called before cloning.
    void prepareClone() const;
    /// Re-init after cloning the model at the process level (e.g. fork in Linux)
    /// Re-allocate necessary resources. Called after cloning.
    void atClone() const;
  private:
    // Internal functions - trace registration
    void traceBaseModel(VerilatedTraceBaseC* tfp, int levels, int options);
};

#endif  // guard
