//> using repository https://central.sonatype.com/repository/maven-snapshots
//> using scala 2.13.18
//> using dep org.chipsalliance::chisel:7.11.0
//> using plugin org.chipsalliance:::chisel-plugin:7.11.0
//> using options -unchecked -deprecation -language:reflectiveCalls -feature -Xcheckinit
//> using options -Xfatal-warnings -Ywarn-dead-code -Ywarn-unused -Ymacro-annotations

import chisel3._
import chisel3.simulator.ChiselSim
import java.io.PrintWriter

// Below imports are for SV output generation, NOT USED
// _root_ disambiguates from package chisel3.util.circt if user imports chisel3.util._
//import _root_.circt.stage.ChiselStage

// 3-point moving sum implemented in the style of a FIR filter
class MovingSum3(bitWidth: Int) extends Module {
  val io = IO(new Bundle {
    val in = Input(UInt(bitWidth.W))
    val out = Output(UInt(bitWidth.W))
    val z1_state = Output(UInt(bitWidth.W))  // Register z1 state for debugging
    val z2_state = Output(UInt(bitWidth.W))  // Register z2 state for debugging
  })

  // Use registers to hold previous values
  val z1 = RegInit(0.U(bitWidth.W))
  val z2 = RegInit(0.U(bitWidth.W))

  // Shift register: z2 <- z1 <- in
  z2 := z1
  z1 := io.in

  // Output is the sum of current input and two previous values
  io.out := io.in + z1 + z2
  
  // Export register states for visibility
  io.z1_state := z1
  io.z2_state := z2
}

object Main extends App with ChiselSim {
  // Parse command line arguments
  val bitWidth = if (args.length > 0) {
    try {
      args(0).toInt
    } catch {
      case _: NumberFormatException =>
        println(s"Invalid bitwidth argument: ${args(0)}. Using default of 16.")
        16
    }
  } else {
    16  // default bitwidth
  }

  println(s"Using bitwidth: $bitWidth")

  /**
   * Case class for storing per-step output data.
   * Records the step number, input value, output value, and internal register states (z1, z2).
   */
  case class StepOutput(stepNum: Int, inputValue: Int, z1: Int, z2: Int, outputValue: Int)

  /**
   * Test input using hardcoded values. NOTE: val Lists are immutable
   *
   * TODO: Move to a separate file (aka CSV or TXT), or generate programmatically.
   */
  val testInputs = List(1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2)

  /**
   * Variable to hold the results outside the simulate block
   */
  var stepOutputs: List[StepOutput] = List()
  var finalOutput: Int = 0
  var stepCount: Int = 0

  // Instantiate module as dut and run the streaming test
  simulate(new MovingSum3(bitWidth)) { dut =>
    /**
    * Apply each input in the stream and record outputs
    * Note: .zipWithIndex reformats the list into a list of pairs (value, index)
    *      List(1, 2, 3) => List((1,0), (2,1), (3,2))
    */
    // Apply each input in the stream and record outputs
    testInputs.zipWithIndex.foreach { case (input, index) =>
      // Poke the input value
      dut.io.in.poke(input)
      
      // Record the combinational output BEFORE the clock step
      val z1Val = dut.io.z1_state.peek().litValue.toInt
      val z2Val = dut.io.z2_state.peek().litValue.toInt
      val output = dut.io.out.peek().litValue.toInt

      // Append the step output to the list
      stepOutputs = stepOutputs :+ StepOutput(index, input, z1Val, z2Val, output)
      
      println(s"Step $index: Input=$input, Z1=$z1Val, Z2=$z2Val, Output=$output")
      
      // Step the clock
      dut.clock.step(1)
    }

    // After all steps, record the final output
    finalOutput = dut.io.out.peek().litValue.toInt
    stepCount = testInputs.length
  }

  // Write results to a file
  val writer = new PrintWriter("test_results.txt")

  // Write header
  writer.println("Chisel Moving Sum Module - Streaming Test Results")
  writer.println("==================================================")
  writer.println()

  // Write test parameters
  writer.println("Test Parameters:")
  writer.println(s"  Bit Width: $bitWidth")
  writer.println(s"  Total Steps: $stepCount")
  writer.println(s"  Input Sequence: ${testInputs.mkString(", ")}")
  writer.println()

  // Write per-step outputs
  writer.println("Per-Step Outputs:")
  writer.println("  Step | Input | Z1    | Z2    | Output")
  writer.println("  -----|-------|-------|-------|-------")
  stepOutputs.foreach { step =>
    writer.println(f"  ${step.stepNum}%4d | ${step.inputValue}%5d | ${step.z1}%5d | ${step.z2}%5d | ${step.outputValue}%6d")
  }
  writer.println()

  // Write final results
  writer.println("Final Results:")
  writer.println(s"  Total Steps Executed: $stepCount")
  writer.println(s"  Final Output Value: $finalOutput")

  // Close the file
  writer.close()

  // Print confirmation to console
  println()
  println("Testing complete. Results written to test_results.txt")
}