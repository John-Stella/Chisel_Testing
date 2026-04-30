module svsimTestbench;
  reg  [$bits(dut.clock)-1:0] clock = '0;
  reg  [$bits(dut.reset)-1:0] reset = '0;
  reg  [$bits(dut.a)-1:0] a = '0;
  reg  [$bits(dut.b)-1:0] b = '0;
  reg  [$bits(dut.c)-1:0] c = '0;
  reg  [$bits(dut.d)-1:0] d = '0;
  reg  [$bits(dut.e)-1:0] e = '0;
  reg  [$bits(dut.f)-1:0] f = '0;
  reg  [$bits(dut.foo)-1:0] foo = '0;
  reg  [$bits(dut.bar)-1:0] bar = '0;
  wire [$bits(dut.out)-1:0] out;

Foo dut (
    .clock(clock),
    .reset(reset),
    .a(a),
    .b(b),
    .c(c),
    .d(d),
    .e(e),
    .f(f),
    .foo(foo),
    .bar(bar),
    .out(out)
);

  import "DPI-C" context function void initTestBenchScope();
  initial
    initTestBenchScope();
  // Port 0: clock
  export "DPI-C" function getBitWidthImpl_clock;
  function void getBitWidthImpl_clock;
    output int value;
    value = $bits(dut.clock);
  endfunction
  export "DPI-C" function setBitsImpl_clock;
  function void setBitsImpl_clock;
    input bit [$bits(dut.clock)-1:0] value_clock;
    clock = value_clock;
  endfunction
  export "DPI-C" function getBitsImpl_clock;
  function void getBitsImpl_clock;
    output bit [$bits(dut.clock)-1:0] value_clock;
    value_clock = clock;
  endfunction

  // Port 1: reset
  export "DPI-C" function getBitWidthImpl_reset;
  function void getBitWidthImpl_reset;
    output int value;
    value = $bits(dut.reset);
  endfunction
  export "DPI-C" function setBitsImpl_reset;
  function void setBitsImpl_reset;
    input bit [$bits(dut.reset)-1:0] value_reset;
    reset = value_reset;
  endfunction
  export "DPI-C" function getBitsImpl_reset;
  function void getBitsImpl_reset;
    output bit [$bits(dut.reset)-1:0] value_reset;
    value_reset = reset;
  endfunction

  // Port 2: a
  export "DPI-C" function getBitWidthImpl_a;
  function void getBitWidthImpl_a;
    output int value;
    value = $bits(dut.a);
  endfunction
  export "DPI-C" function setBitsImpl_a;
  function void setBitsImpl_a;
    input bit [$bits(dut.a)-1:0] value_a;
    a = value_a;
  endfunction
  export "DPI-C" function getBitsImpl_a;
  function void getBitsImpl_a;
    output bit [$bits(dut.a)-1:0] value_a;
    value_a = a;
  endfunction

  // Port 3: b
  export "DPI-C" function getBitWidthImpl_b;
  function void getBitWidthImpl_b;
    output int value;
    value = $bits(dut.b);
  endfunction
  export "DPI-C" function setBitsImpl_b;
  function void setBitsImpl_b;
    input bit [$bits(dut.b)-1:0] value_b;
    b = value_b;
  endfunction
  export "DPI-C" function getBitsImpl_b;
  function void getBitsImpl_b;
    output bit [$bits(dut.b)-1:0] value_b;
    value_b = b;
  endfunction

  // Port 4: c
  export "DPI-C" function getBitWidthImpl_c;
  function void getBitWidthImpl_c;
    output int value;
    value = $bits(dut.c);
  endfunction
  export "DPI-C" function setBitsImpl_c;
  function void setBitsImpl_c;
    input bit [$bits(dut.c)-1:0] value_c;
    c = value_c;
  endfunction
  export "DPI-C" function getBitsImpl_c;
  function void getBitsImpl_c;
    output bit [$bits(dut.c)-1:0] value_c;
    value_c = c;
  endfunction

  // Port 5: d
  export "DPI-C" function getBitWidthImpl_d;
  function void getBitWidthImpl_d;
    output int value;
    value = $bits(dut.d);
  endfunction
  export "DPI-C" function setBitsImpl_d;
  function void setBitsImpl_d;
    input bit [$bits(dut.d)-1:0] value_d;
    d = value_d;
  endfunction
  export "DPI-C" function getBitsImpl_d;
  function void getBitsImpl_d;
    output bit [$bits(dut.d)-1:0] value_d;
    value_d = d;
  endfunction

  // Port 6: e
  export "DPI-C" function getBitWidthImpl_e;
  function void getBitWidthImpl_e;
    output int value;
    value = $bits(dut.e);
  endfunction
  export "DPI-C" function setBitsImpl_e;
  function void setBitsImpl_e;
    input bit [$bits(dut.e)-1:0] value_e;
    e = value_e;
  endfunction
  export "DPI-C" function getBitsImpl_e;
  function void getBitsImpl_e;
    output bit [$bits(dut.e)-1:0] value_e;
    value_e = e;
  endfunction

  // Port 7: f
  export "DPI-C" function getBitWidthImpl_f;
  function void getBitWidthImpl_f;
    output int value;
    value = $bits(dut.f);
  endfunction
  export "DPI-C" function setBitsImpl_f;
  function void setBitsImpl_f;
    input bit [$bits(dut.f)-1:0] value_f;
    f = value_f;
  endfunction
  export "DPI-C" function getBitsImpl_f;
  function void getBitsImpl_f;
    output bit [$bits(dut.f)-1:0] value_f;
    value_f = f;
  endfunction

  // Port 8: foo
  export "DPI-C" function getBitWidthImpl_foo;
  function void getBitWidthImpl_foo;
    output int value;
    value = $bits(dut.foo);
  endfunction
  export "DPI-C" function setBitsImpl_foo;
  function void setBitsImpl_foo;
    input bit [$bits(dut.foo)-1:0] value_foo;
    foo = value_foo;
  endfunction
  export "DPI-C" function getBitsImpl_foo;
  function void getBitsImpl_foo;
    output bit [$bits(dut.foo)-1:0] value_foo;
    value_foo = foo;
  endfunction

  // Port 9: bar
  export "DPI-C" function getBitWidthImpl_bar;
  function void getBitWidthImpl_bar;
    output int value;
    value = $bits(dut.bar);
  endfunction
  export "DPI-C" function setBitsImpl_bar;
  function void setBitsImpl_bar;
    input bit [$bits(dut.bar)-1:0] value_bar;
    bar = value_bar;
  endfunction
  export "DPI-C" function getBitsImpl_bar;
  function void getBitsImpl_bar;
    output bit [$bits(dut.bar)-1:0] value_bar;
    value_bar = bar;
  endfunction

  // Port a: out
  export "DPI-C" function getBitWidthImpl_out;
  function void getBitWidthImpl_out;
    output int value;
    value = $bits(dut.out);
  endfunction
  export "DPI-C" function getBitsImpl_out;
  function void getBitsImpl_out;
    output bit [$bits(dut.out)-1:0] value_out;
    value_out = out;
  endfunction

  // Simulation
  import "DPI-C" context task simulation_body();
  enum {INIT, RUN, DONE} simulationState = INIT;
  initial
    simulationState = RUN;
  always @(simulationState) begin
    if (simulationState == RUN) begin
      simulation_body();
      simulationState = DONE;
    end
  end
  import "DPI-C" context task simulation_final();
  final
    simulation_final();
  `ifdef SVSIM_BACKEND_SUPPORTS_DELAY_IN_PUBLIC_FUNCTIONS
  export "DPI-C" task run_simulation;
  task run_simulation;
    input int timesteps;
    output int finish;
    #(timesteps*0.1);
    finish = 0;
  endtask
  `else
  import "DPI-C" function void run_simulation(input int timesteps, output int done);
  `endif

  // Tracing
  int traceSupported = 0;
  export "DPI-C" function simulation_initializeTrace;
  function void simulation_initializeTrace;
    input string traceFilePath;
    `ifdef SVSIM_ENABLE_FST_TRACING_SUPPORT
      $dumpfile({traceFilePath,".fst"});
      $dumpvars(0, dut);
      traceSupported = 1;
    `elsif SVSIM_ENABLE_VCD_TRACING_SUPPORT
      $dumpfile({traceFilePath,".vcd"});
      $dumpvars(0, dut);
      traceSupported = 1;
    `endif
    `ifdef SVSIM_ENABLE_VPD_TRACING_SUPPORT
      $vcdplusfile({traceFilePath,".vpd"});
      $dumpvars(0, dut);
      $vcdpluson(0, dut);
      traceSupported = 1;
    `endif
    `ifdef SVSIM_ENABLE_FSDB_TRACING_SUPPORT
      $fsdbDumpfile({traceFilePath,".fsdb"});
      $fsdbDumpvars(0, dut, "+all");
      traceSupported = 1;
    `endif
  endfunction
  export "DPI-C" function simulation_enableTrace;
  function void simulation_enableTrace;
    output int success;
    success = traceSupported;
    `ifdef SVSIM_ENABLE_VCD_TRACING_SUPPORT
    $dumpon;
    `elsif SVSIM_ENABLE_FST_TRACING_SUPPORT
    $dumpon;
    `elsif SVSIM_ENABLE_VPD_TRACING_SUPPORT
    $dumpon;
    `endif
    `ifdef SVSIM_ENABLE_FSDB_TRACING_SUPPORT
    $fsdbDumpon;
    `endif
  endfunction
  export "DPI-C" function simulation_disableTrace;
  function void simulation_disableTrace;
    output int success;
    success = traceSupported;
    `ifdef SVSIM_ENABLE_VCD_TRACING_SUPPORT
    $dumpoff;
    `elsif SVSIM_ENABLE_FST_TRACING_SUPPORT
    $dumpoff;
    `elsif SVSIM_ENABLE_VPD_TRACING_SUPPORT
    $dumpoff;
    `endif
    `ifdef SVSIM_ENABLE_FSDB_TRACING_SUPPORT
    $fsdbDumpoff;
    `endif
  endfunction

endmodule
