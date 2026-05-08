/** 
 * File: Main.scala
 * Description: Paramerized FIR filter gererator, relized using Chisel
 * Date: 4-26
 * Author: John Stella
 * Acknowledgements: https://www.chisel-lang.org/docs/cookbooks, https://github.com/chipsalliance/chisel/tree/main/README.md
 * VsCode Copilot: Claude Haiku 4.5 (MILL intigration, Inline autocompletion, Java File IO Template)
 */

/** 
 * 
 */

import chisel3._
import chisel3.simulator.ChiselSim
import svsim.verilator.Backend.CompilationSettings
import svsim.verilator.Backend.CompilationSettings.TraceKind
import java.io.PrintWriter

/** 
 * Creat a 'trait' (like an enum) to hold FIR Architectures.
 * 'sealed' is a safe gaued to ensure all cases are handled
 */
sealed trait FIRArch

/** 
 * Create a 'companion object' for FIRArch.
 * This handles input clensing and enables a convenient way to dynamically select the architecture based on a string input.
 * As far as I understand, 'Direct' and 'Transposed' are "empty" objects that allow for the 'match' statement to work.
 */
object FIRArch {
  case object Direct extends FIRArch
  case object Transposed extends FIRArch

  def fromString(s: String): FIRArch = s.toLowerCase match {
    case "direct" => Direct
    case "transposed" => Transposed
    case _ => throw new IllegalArgumentException(s"Unknown FIR architecture: $s")
  }
}

/** 
 * Define a class to hold FIR configuration parameters.
 * The skeleton for implementation.
 */
case class FIRConfigs(
  bitWidth: Int,
  coeffs: Seq[Int],
  arch: FIRArch
)

/** 
 * Create the FIR filter module.
 */
class FIR(configs: FIRConfigs) extends Module {
  val io = IO(new Bundle {
    val in = Input(SInt(configs.bitWidth.W))
    val out = Output(SInt(configs.bitWidth.W))
  })
  
  // Architecture selection. This should create the selected FIR arch at compile time. NO MUXING
  configs.arch match {
    // Implement the direct form FIR filter
    case FIRArch.Direct => 
      // Pulled from https://www.github.com/chipsalliance/chisel/tree/main/README.md#fir-filter-example
      // Create the serial-in, parallel-out shift register
      val zs = Reg(Vec(configs.coeffs.length, SInt(configs.bitWidth.W)))
      zs(0) := io.in
      for (i <- 1 until configs.coeffs.length) {
        zs(i) := zs(i-1)
      }

      // Do the multiplies
      val products = VecInit.tabulate(configs.coeffs.length)(i => zs(i) * configs.coeffs(i).S)

      // Sum up the products
      io.out := products.reduce(_ + _)

    // Implement the transposed form FIR filter
    case FIRArch.Transposed =>
      // Create the parallel-in serial-out shift register
      val zs = Reg(Vec(configs.coeffs.length, SInt(configs.bitWidth.W)))
      
      val products = VecInit.tabulate(configs.coeffs.length)(i => io.in * configs.coeffs(i).S)
      
      zs(0) := products(0)
      for (i <- 1 until configs.coeffs.length) {
        zs(i) := zs(i-1) + products(i)
      }
      io.out := zs.last
  }
}

/** 
 * Main object for running the FIR filter simulation.
 */
object Main extends App with ChiselSim {
  // Parse command line arguments
  // Defaults: Direct architecture, 16 bit width, coeffs = [1, 2, 3, 2, 1]

  // Takes the args array and returns the value associated with the --flag. (returns 'None' if the flag is not found)
  def getArg(args: Array[String], name: String): Option[String] =
    args.sliding(2).collectFirst {
      case Array(flag, value) if flag == name => value
    }

  // Parses a comma-separated string of coefficients into a sequence of integers.
  def parseCoeffs(s: String): Seq[Int] =
    s.split(",")
      .map(_.trim)
      .filter(_.nonEmpty)
      .map(_.toInt)
      .toSeq

  val arch = FIRArch.fromString(
    getArg(args, "--arch").getOrElse("direct")
  )

  val bitWidth = getArg(args, "--bitWidth")
    .getOrElse("16")
    .toInt

  val coeffs = getArg(args, "--coeffs")
    .map(parseCoeffs)
    .getOrElse(Seq(1, 2, 3, 2, 1))

  val cfg = FIRConfigs(
    bitWidth = bitWidth,
    coeffs = coeffs,
    arch = arch
  )


  println(s"Generating FIR with config: $cfg")

  /**
   * Case class for storing per-step output data.
   * Records the step number, input value, and output value.
   */
  case class StepOutput(stepNum: Int, inputValue: Int, outputValue: Int)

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

  // Configure the simulator to generate VCD
  implicit val backendSettingsModifications: svsim.BackendSettingsModifications =
    new svsim.BackendSettingsModifications {
      override def apply(settings: svsim.Backend.Settings): svsim.Backend.Settings =
        settings match {
          case v: CompilationSettings =>
            v.withTraceStyle(Some(CompilationSettings.TraceStyle(
              TraceKind.Vcd,
              traceUnderscore = false,
              traceStructs = false,
              traceParams = false,
              None,
              None,
              None
            )))
          case _ => settings
        }
    }

  // Instantiate module as dut and run the streaming test
  simulate(new FIR(cfg)) { dut =>
    // Enable VCD waveform tracing
    enableWaves()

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
      val output = dut.io.out.peek().litValue.toInt

      // Append the step output to the list
      stepOutputs = stepOutputs :+ StepOutput(index, input, output)
      
      println(s"Step $index: Input=$input, Output=$output")
      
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
  writer.println("Chisel FIR Module - Streaming Test Results")
  writer.println("==========================================")
  writer.println()

  // Write test parameters
  writer.println("Test Parameters:")
  writer.println(s"  Bit Width: ${cfg.bitWidth.toString}")
  writer.println(s"  Filter Order: ${cfg.coeffs.length.toString}")
  writer.println(s"  Coefficients: ${cfg.coeffs.mkString(", ")}")
  writer.println(s"  Architecture: ${cfg.arch.toString}")
  writer.println(s"  Input Sequence: ${testInputs.mkString(", ")}")
  writer.println(s"  Total Steps: $stepCount")
  writer.println()

  // Write per-step outputs
  writer.println("Per-Step Outputs:")
  writer.println("  Step | Input | Output")
  writer.println("  -----|-------|-------")
  stepOutputs.foreach { step =>
    writer.println(f"  ${step.stepNum}%4d | ${step.inputValue}%5d | ${step.outputValue}%6d")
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
