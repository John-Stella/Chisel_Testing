//> using repository https://central.sonatype.com/repository/maven-snapshots
//> using scala 2.13.18
//> using dep org.chipsalliance::chisel:7.10.0
//> using plugin org.chipsalliance:::chisel-plugin:7.10.0
//> using options -unchecked -deprecation -language:reflectiveCalls -feature -Xcheckinit
//> using options -Xfatal-warnings -Ywarn-dead-code -Ywarn-unused -Ymacro-annotations

import chisel3._
import chisel3.tester._
// _root_ disambiguates from package chisel3.util.circt if user imports chisel3.util._
//import _root_.circt.stage.ChiselStage

// 3-point moving sum implemented in the style of a FIR filter
class MovingSum3(bitWidth: Int) extends Module {
  val io = IO(new Bundle {
    val in = Input(UInt(bitWidth.W))
    val out = Output(UInt(bitWidth.W))
  })

  val z1 = RegNext(io.in)
  val z2 = RegNext(z1)

  io.out := (io.in * 1.U) + (z1 * 1.U) + (z2 * 1.U)
}

test(new MovingSum3(16)) { c =>
  c.io.in.poke(1.U)
  c.io.out.expect(1.U) // 1
  c.io.in.poke(2.U)
  c.io.out.expect(3.U) // 1 + 2
  c.io.in.poke(3.U)
  c.io.out.expect(6.U) // 1 + 2 + 3
  c.io.in.poke(4.U)
  c.io.out.expect(9.U) // 2 + 3 + 4
}
/*
object Main extends App {
  //println(
    ChiselStage.emitSystemVerilogFile(
      gen = new MovingSum3(8),
      firtoolOpts = Array("-disable-all-randomization", "-strip-debug-info", "-default-layer-specialization=enable")
    )
  //)
}
*/