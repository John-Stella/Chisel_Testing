import chisel3._
import chisel3.simulator.ChiselSim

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

object Main extends App with ChiselSim {
  /*
  //println(
    ChiselStage.emitSystemVerilogFile(
      gen = new Foo,
      firtoolOpts = Array("-disable-all-randomization", "-strip-debug-info", "-default-layer-specialization=enable")
    )
  //)
  */

  // In Scala, an 'object' is a singleton class - there's only one instance of it.
  // 'extends App' makes it executable, with the code in the body running as main.
  // This is Object-Oriented Programming (OOP): we define classes (like Foo) and objects.

  // Define a case class for test cases. Case classes are immutable data holders,
  // automatically generating equals, hashCode, toString, and copy methods.
  // Great for data structures like test inputs and expected outputs.
  case class TestCase(
    a: Boolean, b: Boolean, c: Boolean,
    d: Boolean, e: Boolean, f: Boolean,
    foo: Int, bar: Int,
    expected: Int
  )

  // Golden dataset: a list of test cases. List is a collection in Scala,
  // similar to arrays but immutable by default.
  val testCases = List(
    // Test 1: No conditions true, register stays 0
    TestCase(false, false, false, false, false, false, 42, 99, 0),
    // Test 2: a,b,c true, should set to foo=42
    TestCase(true, true, true, false, false, false, 42, 99, 42),
    // Test 3: d,e,f true, should set to bar=99
    TestCase(false, false, false, true, true, true, 42, 99, 99),
    // Test 4: Both conditions true, last when wins, so bar=99
    TestCase(true, true, true, true, true, true, 42, 99, 99),
    // Test 5: Another case, foo=10
    TestCase(true, true, true, false, false, false, 10, 99, 10)
  )

  // Case class for test results
  case class TestResult(testCase: TestCase, actual: Int, passed: Boolean)

  // Run tests and collect results
  val results: List[TestResult] = testCases.zipWithIndex.map { case (tc, index) =>
    // For each test case, run a separate simulation
    var result: TestResult = null
    simulate(new Foo) { dut =>
      // Poke inputs: set the values on the DUT (Device Under Test)
      dut.a.poke(tc.a.B)
      dut.b.poke(tc.b.B)
      dut.c.poke(tc.c.B)
      dut.d.poke(tc.d.B)
      dut.e.poke(tc.e.B)
      dut.f.poke(tc.f.B)
      dut.foo.poke(tc.foo.U)
      dut.bar.poke(tc.bar.U)

      // Peek initial output (before step, should be previous or 0)
      val initial = dut.out.peek().litValue.toInt
      println(s"Test ${index+1} initial out: $initial")

      // Step the clock once to update the register
      dut.clock.step(1)

      // Peek the output after step
      val actual = dut.out.peek().litValue.toInt
      println(s"Test ${index+1} actual out: $actual")

      // Compare to expected
      val passed = actual == tc.expected
      println(s"Test ${index+1} expected: ${tc.expected}, passed: $passed")

      result = TestResult(tc, actual, passed)
    }
    result
  }

  // Now, output results to a file
  // In Scala, we use java.io for file operations
  import java.io.PrintWriter
  val writer = new PrintWriter("test_results.txt")

  // Write header
  writer.println("Chisel Module Testing Results")
  writer.println("=============================")
  writer.println()

  // Write each test result
  results.zipWithIndex.foreach { case (result, index) =>
    val tc = result.testCase
    writer.println(s"Test ${index+1}:")
    writer.println(s"  Inputs: a=${tc.a}, b=${tc.b}, c=${tc.c}, d=${tc.d}, e=${tc.e}, f=${tc.f}, foo=${tc.foo}, bar=${tc.bar}")
    writer.println(s"  Actual Output: ${result.actual}")
    writer.println(s"  Expected Output: ${tc.expected}")
    writer.println(s"  Passed: ${result.passed}")
    writer.println()
  }

  // Summary
  val totalTests = results.length
  val passes = results.count(_.passed)
  val failures = totalTests - passes
  writer.println("Summary:")
  writer.println(s"  Total Tests: $totalTests")
  writer.println(s"  Passes: $passes")
  writer.println(s"  Failures: $failures")

  writer.close()

  println("Testing complete. Results written to test_results.txt")
}
