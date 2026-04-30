//> using repository https://central.sonatype.com/repository/maven-snapshots
//> using scala 2.13.18
//> using dep org.chipsalliance::chisel:7.11.0
//> using plugin org.chipsalliance:::chisel-plugin:7.11.0
//> using options -unchecked -deprecation -language:reflectiveCalls -feature -Xcheckinit
//> using options -Xfatal-warnings -Ywarn-dead-code -Ywarn-unused -Ymacro-annotations

import chisel3._
import chisel3.simulator.ChiselSim

/**
 * Template for Chisel Module Testing
 * 
 * INSTRUCTIONS FOR USE:
 * 1. Replace "MyModule" with your actual Chisel module class name
 * 2. Update the TestCase case class fields to match your module's inputs
 * 3. Create test cases that cover:
 *    - Normal operation
 *    - Edge cases (all false/true, boundary values)
 *    - Different condition combinations
 * 4. Adjust the simulation poke/step/peek logic for your module's behavior
 * 5. Run: scala-cli run main.scala
 * 6. View results: cat test_results.txt
 * 
 * Module Under Test Documentation:
 * ================================
 * Name: [YOUR MODULE NAME]
 * 
 * Inputs:
 *   - [input1]: [type, width] - [purpose]
 *   - [input2]: [type, width] - [purpose]
 * 
 * Outputs:
 *   - [output1]: [type, width] - [purpose]
 * 
 * Internal State:
 *   - [state1]: [type, width] - [initialization and update logic]
 * 
 * Behavior:
 *   - [condition1]: [action]
 *   - [condition2]: [action]
 */

// Placeholder module - REPLACE with your actual module
class MyModule extends Module {
  val a = IO(Input(Bool()))
  val b = IO(Input(Bool()))
  val out = IO(Output(UInt(8.W)))
  
  out := 0.U  // Replace with actual logic
}

object Main extends App with ChiselSim {
  // In Scala, 'object' is a singleton - there's only one instance of it.
  // 'extends App' makes it executable, with the code below running as main.
  // 'with ChiselSim' mixes in simulation methods like simulate().

  /**
   * Define a case class for test inputs and expected outputs.
   * Case classes are immutable data structures that automatically generate
   * equals(), hashCode(), toString(), and copy() methods.
   * They're perfect for organizing test data clearly and concisely.
   */
  case class TestCase(
    a: Boolean, b: Boolean,  // Replace with your module's inputs
    expected: Int            // Expected output value
  )

  /**
   * Golden dataset: a List of test cases covering your module's behavior.
   * List is an immutable, ordered collection in Scala.
   * 
   * Test coverage should include:
   * - Cases where inputs don't trigger any logic (default behavior)
   * - Cases where conditions are met (each branch/condition)
   * - Edge cases and boundary values
   */
  val testCases = List(
    // Test 1: Both inputs false - should not trigger update
    TestCase(false, false, 0),
    
    // Test 2: Input a true - triggers update
    TestCase(true, false, 42),  // Replace 42 with expected output
    
    // Test 3: Input b true - different condition
    TestCase(false, true, 99),  // Replace 99 with expected output
    
    // Test 4: Both true - multiple conditions
    TestCase(true, true, 10),   // Replace 10 with expected output
  )

  /**
   * Case class for collecting test results.
   * We use this to store the actual output, expected output, and pass/fail status.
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
    // 3. Runs a Verilator simulation
    // 4. Passes control to the lambda with dut (Device Under Test)
    simulate(new MyModule) { dut =>
      // Poke: Set values on the module's input ports.
      // .B converts a Boolean to a Chisel Bool literal
      // .U converts an Int to a Chisel UInt literal
      dut.a.poke(tc.a.B)
      dut.b.poke(tc.b.B)

      // Peek before step: Read current output (may be initial/old value)
      val initialValue = dut.out.peek().litValue.toInt
      println(s"Test ${index+1} initial output: $initialValue")

      // step(n): Advance the clock n cycles.
      // This is crucial for sequential logic: registers update on clock edges.
      dut.clock.step(1)

      // Peek after step: Read the new output (updated by the clock edge)
      val actual = dut.out.peek().litValue.toInt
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
    val tc = result.testCase
    writer.println(s"Test ${index+1}:")
    writer.println(s"  Inputs: a=${tc.a}, b=${tc.b}")  // Adjust for your module
    writer.println(s"  Actual Output: ${result.actual}")
    writer.println(s"  Expected Output: ${tc.expected}")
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
