//> using repository https://central.sonatype.com/repository/maven-snapshots
//> using scala 2.13.18
//> using dep org.chipsalliance::chisel:7.11.0
//> using plugin org.chipsalliance:::chisel-plugin:7.11.0
//> using options -unchecked -deprecation -language:reflectiveCalls -feature -Xcheckinit
//> using options -Xfatal-warnings -Ywarn-dead-code -Ywarn-unused -Ymacro-annotations

import chisel3._
import chisel3.simulator.ChiselSim
import java.io.PrintWriter

// _root_ disambiguates from package chisel3.util.circt if user imports chisel3.util._
//import _root_.circt.stage.ChiselStage

// 3-point moving sum implemented in the style of a FIR filter
class MovingSum3(bitWidth: Int) extends Module {
  val io = IO(new Bundle {
    val in = Input(UInt(bitWidth.W))
    val out = Output(UInt(bitWidth.W))
  })

  // Use registers to hold previous values
  val z1 = RegInit(0.U(bitWidth.W))
  val z2 = RegInit(0.U(bitWidth.W))

  // Shift register: z2 <- z1 <- in
  z2 := z1
  z1 := io.in

  // Output is the sum of current input and two previous values
  io.out := io.in + z1 + z2
}

object Main extends App with ChiselSim {
  // In Scala, 'object' is a singleton - there's only one instance of it.
  // 'extends App' makes it executable with ChiselSim for simulation support.

  /**
   * Define a case class for test inputs and expected outputs.
   * Case classes are immutable data structures that automatically generate
   * equals(), hashCode(), toString(), and copy() methods.
   * They're perfect for organizing test data clearly and concisely.
   * 
   * For this sequential module, each test case is a sequence of inputs,
   * and the expected output after applying all inputs.
   */
  case class TestCase(
    inputs: List[Int],  // Sequence of inputs to poke
    expected: Int       // Expected output after the sequence
  )

  /**
   * Golden dataset: a List of test cases covering the module's behavior.
   * List is an immutable, ordered collection in Scala.
   * 
   * Test coverage includes:
   * - Single input (initial state)
   * - Two inputs (building history)
   * - Three inputs (full window)
   * - Different values
   * - Zero inputs
   */
  val testCases = List(
    // Test 1: Single input of 1 - after step, z1=1, z2=0, output = 1+1+0 = 2
    TestCase(List(1), 2),
    
    // Test 2: Inputs 1 then 2 - after step, z1=2, z2=1, output = 2+2+1 = 5
    TestCase(List(1, 2), 5),
    
    // Test 3: Inputs 1,2,3 - after step, z1=3, z2=2, output = 3+3+2 = 8
    TestCase(List(1, 2, 3), 8),
    
    // Test 4: Inputs 2,3,4 - after step, z1=4, z2=3, output = 4+4+3 = 11
    TestCase(List(2, 3, 4), 11),
    
    // Test 5: Larger values 5,10,15 - after step, z1=15, z2=10, output = 15+15+10 = 40
    TestCase(List(5, 10, 15), 40),
    
    // Test 6: All zeros - after step, z1=0, z2=0, output = 0+0+0 = 0
    TestCase(List(0, 0, 0), 0),
    
    // Test 7: Arbitrary sequence 7,3,9 - after step, z1=9, z2=3, output = 9+9+3 = 21
    TestCase(List(7, 3, 9), 21)
  )

  /**
   * Case class for collecting test results.
   * We use this to store the test case, actual output, and pass/fail status.
   */
  case class TestResult(testCase: TestCase, actual: Int, passed: Boolean)

  /**
   * Run tests and collect results.
   * 
   * .zipWithIndex pairs each test case with its index for numbering.
   * .map() transforms each test case into a TestResult.
   * 
   * Functional programming concept: instead of a for-loop, we describe
   * a transformation of each element, making intent clear and composable.
   */
  val results: List[TestResult] = testCases.zipWithIndex.map { case (tc, index) =>
    // Lambda syntax: { case (tc, index) => ... } uses pattern matching.
    // This unpacks the tuple (testCase, index) directly.

    // Variable to hold result outside simulate block
    var result: TestResult = null

    // simulate() is a method from ChiselSim that:
    // 1. Elaborates the module
    // 2. Compiles to SystemVerilog
    // 3. Runs a simulation
    // 4. Passes control to the lambda with dut (Device Under Test)
    simulate(new MovingSum3(16)) { dut =>
      // For each input in the sequence, poke it and step the clock
      tc.inputs.foreach { input =>
        dut.io.in.poke(input)
        dut.clock.step(1)
      }

      // After the sequence, peek the final output
      val actual = dut.io.out.peek().litValue.toInt
      println(s"Test ${index+1} actual output: $actual")

      // Compare actual output to expected output
      val passed = actual == tc.expected
      println(s"Test ${index+1} expected: ${tc.expected}, passed: $passed")

      // Create result object
      result = TestResult(tc, actual, passed)
    }

    // Return the result to the list
    result
  }

  // Write results to a file
  // java.io.PrintWriter is a Scala/Java class for writing text to files
  val writer = new PrintWriter("test_results.txt")

  // Write header
  writer.println("Chisel Module Testing Results")
  writer.println("=============================")
  writer.println()

  // Write each test result
  // .zipWithIndex pairs each result with its index (for test numbering)
  // .foreach() iterates with side effects (printing/writing, not building a result)
  results.zipWithIndex.foreach { case (result, index) =>
    writer.println(s"Test ${index+1}:")
    writer.println(s"  Inputs: ${result.testCase.inputs.mkString(",")}")
    writer.println(s"  Actual Output: ${result.actual}")
    writer.println(s"  Expected Output: ${result.testCase.expected}")
    writer.println(s"  Passed: ${result.passed}")
    writer.println()
  }

  // Write summary statistics
  val totalTests = results.length
  val passes = results.count(_.passed)  // .count() counts elements matching condition
  val failures = totalTests - passes
  
  writer.println("Summary:")
  writer.println(s"  Total Tests: $totalTests")
  writer.println(s"  Passes: $passes")
  writer.println(s"  Failures: $failures")

  // Close the file
  writer.close()

  // Print confirmation to console
  println("Testing complete. Results written to test_results.txt")
}