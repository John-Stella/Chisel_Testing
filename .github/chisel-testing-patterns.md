# Chisel Testing Patterns and Best Practices

This file documents the verified patterns and conventions for testing Chisel modules in this repository.
Referenced by Copilot agents for refining and extending Chisel test implementations.

## Project Stack
- **Chisel Version**: 7.11.0 (updated from 7.10.0)
- **Build Tool**: Scala-CLI (for single-file projects), SBT recommended for multi-file projects
- **Scala Version**: 2.13.18
- **Simulator**: Verilator (via svsim)
- **Test Framework**: ChiselSim (native Chisel simulation API)

## Testing Architecture Pattern

### 1. Data Structure for Test Cases
Use **case classes** for immutable, structured test data:

```scala
case class TestCase(
  // ... input ports ...
  // ... expected output ...
)

val testCases = List(
  TestCase(...),
  TestCase(...),
  // ... more test cases ...
)
```

**Why case classes?**
- Automatically generate `equals`, `hashCode`, `toString`, `copy`
- Immutable by default (thread-safe)
- Pattern matching support
- Clear, declarative test data

### 2. Golden Dataset Strategy
Define expected outputs based on module behavior:
- **Test coverage**: Include edge cases (no conditions met, multiple conditions true, boundary values)
- **Initialization**: Register/state values initialize to 0 unless specified otherwise
- **Timing**: Account for clock step required to update registers (peek before step = old value, peek after = new value)

### 3. Simulation and Result Collection
Pattern for running tests and collecting results:

```scala
// Define a result case class
case class TestResult(testCase: TestCase, actual: Int, passed: Boolean)

// Map over test cases, run simulations, collect results
val results: List[TestResult] = testCases.zipWithIndex.map { case (tc, index) =>
  var result: TestResult = null
  simulate(new ModuleUnderTest) { dut =>
    // Poke inputs
    dut.input.poke(tc.inputValue.B)  // for Bool
    dut.input.poke(tc.inputValue.U)  // for UInt
    
    // Step clock
    dut.clock.step(1)
    
    // Peek output and compare
    val actual = dut.output.peek().litValue.toInt
    val passed = actual == tc.expected
    result = TestResult(tc, actual, passed)
  }
  result
}
```

**Key Points:**
- Use `var result: Type = null` outside simulate block if you need to capture results
- `simulate()` requires a lambda that takes `dut` as parameter
- `poke()` sets input values; `.B` for Bool literals, `.U` for UInt literals
- `step(n)` toggles clock n times; registers update on clock edge
- `peek()` reads a value without affecting simulation; returns a Chisel type
- `.litValue.toInt` converts Chisel UInt to Scala Int for comparison

### 4. Results Output Format
Always output to a file with structured format:

```
Test Results Header
==================

Test N:
  Inputs: <all inputs in key=value format>
  Actual Output: <value>
  Expected Output: <value>
  Passed: <true/false>

Summary:
  Total Tests: N
  Passes: X
  Failures: Y
```

**Implementation:** Use `java.io.PrintWriter` for file I/O:
```scala
val writer = new PrintWriter("test_results.txt")
writer.println("content")
writer.close()
```

## Scala/OOP Concepts for Documentation

When writing/refining tests, include comments explaining:

### Objects vs Classes
- **class**: Blueprint for instances; can have multiple instances
- **object**: Singleton; exactly one instance exists in the program
- `extends App`: Makes object executable as a main program

### Case Classes
- Data-focused classes with automatic `equals`, `hashCode`, `toString`
- Immutable by default (fields are val)
- Great for data structures, test inputs/outputs
- Support pattern matching

### Collections
- **List**: Ordered, immutable collection; `List(item1, item2, ...)`
- **map()**: Transform each element; `list.map(x => transform(x))`
- **zipWithIndex()**: Pair each element with its index
- **foreach()**: Iterate with side effects; `list.foreach(x => println(x))`

### Functional Programming
- **Lambda syntax**: `{ case (x, y) => expression }` or `(x, y) => expression`
- **chaining**: `.map(...).filter(...).foreach(...)`

## Scala-CLI Workflow

### Running Tests
```bash
scala-cli run <file.scala>
```

### Specifying Dependencies
Add at top of file:
```scala
//> using dep org.chipsalliance::chisel:7.11.0
//> using plugin org.chipsalliance:::chisel-plugin:7.11.0
//> using options -unchecked -deprecation -language:reflectiveCalls -feature
```

### Repository Structure for Scala-CLI
- Single `.scala` file per project
- Dependencies inline via `//> using`
- No build.sbt needed (keep it simple)

## SBT for Multi-File Projects (Future)

When scaling to multiple files/tests, migrate to SBT:

### Basic build.sbt
```scala
name := "chisel-tests"
version := "0.1"
scalaVersion := "2.13.18"

libraryDependencies += "org.chipsalliance" %% "chisel" % "7.11.0"
addCompilerPlugin("org.chipsalliance" % "chisel-plugin" % "7.11.0" cross CrossVersion.full)

scalacOptions += "-Ymacro-annotations"
```

### Directory Structure
```
project/
  build.properties
build.sbt
src/
  main/scala/
    Main.scala
    FooModule.scala
  test/scala/
    FooModuleTest.scala
```

### Common SBT Commands
- `sbt compile` — Compile sources
- `sbt test` — Run tests (requires test framework like ScalaTest)
- `sbt run` — Execute main class
- `sbt clean` — Remove build artifacts
- `sbt package` — Create JAR

## Testing Best Practices

1. **Declarative Test Data**: Use case classes and Lists for clear, maintainable golden datasets
2. **File Output**: Always write results to file for post-run analysis and CI integration
3. **Comments Explain OOP**: Include detailed comments on Scala/OOP concepts for newcomers
4. **One Simulation Per Test**: Each test case gets its own `simulate { dut => ... }` block for isolation
5. **Result Counts**: Always include total tests, passes, failures in summary
6. **Clock Timing**: Remember to step clock before peeking outputs that depend on sequential logic

## Example: Complete Test Pattern

See `svsim-test/main.scala` for a reference implementation:
- Foo module (register-based, conditional updates)
- 5 test cases (no update, update foo, update bar, both, different values)
- Full result collection and file output
- Detailed inline comments explaining Scala concepts

## Extending This Pattern

### Adding CSV Test Data
Use a CSV library (e.g., kantan.csv):
```scala
//> using dep com.nrinaudo::kantan.csv:0.7.1
```

### Integrating ScalaTest
For structured test reporting:
```scala
import org.scalatest.funspec.AnyFunSpec
import chisel3.simulator.scalatest.ChiselSim

class ModuleTest extends AnyFunSpec with ChiselSim {
  describe("ModuleName") {
    it("should behave like X") {
      simulate(new Module) { dut =>
        // test code
      }
    }
  }
}
```

### Random Test Generation
Generate test cases procedurally instead of manually defining them.

---

**Last Updated**: April 23, 2026
**Pattern Source**: svsim-test/main.scala (Foo module testing implementation)
