//> using repository https://central.sonatype.com/repository/maven-snapshots
//> using scala 2.13.18
//> using dep org.chipsalliance::chisel:7.10.0
//> using plugin org.chipsalliance:::chisel-plugin:7.10.0
//> using options -unchecked -deprecation -language:reflectiveCalls -feature -Xcheckinit
//> using options -Xfatal-warnings -Ywarn-dead-code -Ywarn-unused -Ymacro-annotations

import chisel3._
import chisel3.simulator.EphemeralSimulator._
// _root_ disambiguates from package chisel3.util.circt if user imports chisel3.util._
// import _root_.circt.stage.ChiselStage

class Foo extends Module {
  val a, b, c = IO(Input(Bool()))
  val d, e, f = IO(Input(Bool()))
  val foo, bar = IO(Input(UInt(8.W)))
  val out = IO(Output(UInt(8.W)))

  val myReg = RegInit(0.U(8.W))
  out := myReg

  when(a && b && c) {
    myReg := foo
  }
  when(d && e && f) {
    myReg := bar
  }
}

object Main extends App {
  /*
  //println(
    ChiselStage.emitSystemVerilogFile(
      gen = new Foo,
      firtoolOpts = Array("-disable-all-randomization", "-strip-debug-info", "-default-layer-specialization=enable")
    )
  //)
  */

  // Setup a test for the Foo module
  simulate(new Foo) { c =>
    // Test case 1: a, b, c are true, d, e,
    // f are false, foo is 42, bar is 0
    c.a.poke(true.B)
    c.b.poke(true.B)
    c.c.poke(true.B)
    c.d.poke(false.B)
    c.e.poke(false.B)
    c.f.poke(false.B)
    c.foo.poke(42.U)
    c.bar.poke(0.U)
    var outValue = c.out.peek()
    println(s"Output before clock step: $outValue") // Peek the output before the clock step
    c.clock.step(1) // Step the clock to update the output
    outValue = c.out.peek() // Peek the output after the clock step
    println(s"Output after clock step: $outValue") // Print the output after the clock step
    c.out.expect(42.U) // Expect out to be 42
  }
}

