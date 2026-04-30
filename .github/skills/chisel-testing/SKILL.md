---
name: chisel-testing
description: "Use when: creating a new Chisel module test, refining an existing test implementation, or setting up testing for a different Chisel module. Implements structured test patterns with golden datasets, simulation, result collection, and file-based output. Includes detailed Scala/OOP comments for maintainability. Best for Chisel 7.11.0 modules using ChiselSim API."
---

# Chisel Module Testing Skill

This skill provides a complete workflow for creating and refining Chisel module tests with:
- Structured test data (case classes and Lists)
- Simulation and result collection
- File output with detailed results and summary stats
- Educational comments explaining Scala/OOP concepts

## Workflow

### 1. Analyze the Module
Start by understanding the Chisel module:
- **Inputs**: Types, widths, purpose
- **Outputs**: Types, widths, purpose
- **Internal State**: Registers, initial values, update conditions
- **Behavior**: Logic conditions, sequential vs combinational paths

### 2. Define Test Cases
Create a `TestCase` case class with inputs and expected outputs:
```scala
case class TestCase(
  // inputs matching module ports
  expected: Int  // expected output after simulation
)
```

Define edge cases:
- Inputs that don't trigger any logic (default behavior)
- Inputs that trigger conditional updates
- Boundary values and multiple simultaneous conditions

### 3. Implement Simulation Loop
For each test case:
1. Open a `simulate(new ModuleUnderTest) { dut => ... }` block
2. Poke inputs: `dut.input.poke(value.B)` or `dut.input.poke(value.U)`
3. Step clock if using sequential logic: `dut.clock.step(1)`
4. Peek output: `dut.output.peek().litValue.toInt`
5. Compare to expected and collect result

### 4. Write Results to File
Output to a structured text file with:
- Per-test entries (inputs, actual, expected, pass/fail)
- Summary stats (total tests, passes, failures)

### 5. Add Explanatory Comments
Include comments explaining:
- What the test case tests (scenario/edge case)
- Scala/OOP concepts used
- Chisel API usage (poke/peek/step)

## Template

See `test-template.scala` for a complete template ready to adapt.

## Key Patterns

### Case Classes for Test Data
```scala
case class TestCase(a: Boolean, b: Boolean, expected: Int)
val testCases = List(
  TestCase(false, false, 0),
  TestCase(true, true, 42),
)
```

### Simulation Loop
```scala
val results = testCases.zipWithIndex.map { case (tc, index) =>
  var result: TestResult = null
  simulate(new Module) { dut =>
    dut.input1.poke(tc.input1.B)
    dut.input2.poke(tc.input2.U)
    dut.clock.step(1)
    val actual = dut.output.peek().litValue.toInt
    result = TestResult(tc, actual, actual == tc.expected)
  }
  result
}
```

### File Output
```scala
val writer = new PrintWriter("test_results.txt")
results.zipWithIndex.foreach { case (result, index) =>
  writer.println(s"Test ${index+1}:")
  writer.println(s"  Inputs: ${result.testCase}")
  writer.println(s"  Actual: ${result.actual}, Expected: ${result.testCase.expected}")
  writer.println(s"  Passed: ${result.passed}")
}
writer.println(s"Summary: ${results.count(_.passed)}/${results.length} passed")
writer.close()
```

## Common Issues

**Issue**: `simulate` not found
**Solution**: Mix in `ChiselSim` trait or use `extends App with ChiselSim`

**Issue**: Register value doesn't change after poke
**Solution**: Remember to `step()` the clock; registers update on clock edges

**Issue**: Test output looks truncated
**Solution**: Use `.litValue.toInt` to properly convert Chisel types to Scala integers

## Extensions

### CSV Test Data
Add `//> using dep com.nrinaudo::kantan.csv:0.7.1` and read test cases from CSV.

### ScalaTest Integration
Wrap simulations in ScalaTest test cases for better framework integration and reporting.

### Random Testing
Generate test cases procedurally with random inputs to explore edge cases.

## References

- Full patterns: `.github/chisel-testing-patterns.md`
- Agent instructions: `.github/copilot-instructions.md`
- Example: `svsim-test/main.scala`
