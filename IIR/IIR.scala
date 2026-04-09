//> using repository https://central.sonatype.com/repository/maven-snapshots
//> using scala 2.13.18
//> using dep org.chipsalliance::chisel:7.10.0
//> using plugin org.chipsalliance:::chisel-plugin:7.10.0
//> using options -unchecked -deprecation -language:reflectiveCalls -feature -Xcheckinit
//> using options -Xfatal-warnings -Ywarn-dead-code -Ywarn-unused -Ymacro-annotations

import chisel3._
// _root_ disambiguates from package chisel3.util.circt if user imports chisel3.util._
import _root_.circt.stage.ChiselStage

// First Order IIR filter, alpha scaled by 256
class IirFilter(bitWidth: Int, alpha: Int) extends Module {
  val io = IO(new Bundle {
    val in = Input(SInt(bitWidth.W))
    val out = Output(SInt(bitWidth.W))
  })
  
  val mem = RegInit(0.S((bitWidth+8).W))
  
  // Forward Coefficient
  val a = alpha.S
  
  // Feedback Coefficient
  val b = (256 - alpha).S
  
  val next_y = (io.in * a) + (mem * b)
  
  val next_y_adjusted = next_y >> 8 // Some interesting behavior with '/ 256.S'
  
  mem := next_y_adjusted
  
  io.out := next_y_adjusted(bitWidth-1, 0).asSInt // Bit extractor and signed-int cast.
}

object Main extends App {
    ChiselStage.emitSystemVerilogFile(
      gen = new IirFilter(8, 5),
      firtoolOpts = Array("-disable-all-randomization", "-strip-debug-info", "-default-layer-specialization=enable")
    )
}