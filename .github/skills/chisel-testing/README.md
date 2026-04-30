# Chisel Testing Skill: Quick Start

This skill provides templates, patterns, and guidance for implementing Chisel module tests.

## Files in This Skill

- **SKILL.md** — Overview of the skill, common patterns, and troubleshooting
- **test-template.scala** — Ready-to-adapt template with detailed comments explaining every concept

## How to Use

### For a New Module in a Different Folder

1. **Copy the template** to your new module folder:
   ```bash
   cp test-template.scala /path/to/new-module/main.scala
   ```

2. **Update the template** with your module details:
   - Replace `MyModule` class with your actual Chisel module
   - Update `TestCase` fields to match your module's input ports
   - Create test cases based on your module's behavior
   - Adjust the `simulate { dut => ... }` block to match your I/O

3. **Run the tests**:
   ```bash
   cd /path/to/new-module
   scala-cli run main.scala
   ```

4. **Check results**:
   ```bash
   cat test_results.txt
   ```

### For Existing Module Tests

Use the patterns in **SKILL.md** to:
- Refactor existing tests to case class structure
- Add result collection and file output
- Integrate detailed Scala/OOP explanations

## Key Concepts (Explained in Template)

- **Object vs Class**: Understand singletons and instances
- **Case Classes**: Immutable data structures for test data
- **Collections**: Using List and .map()/.foreach()
- **Lambdas & Pattern Matching**: `{ case (x, y) => ... }`
- **Chisel API**: poke/peek/step/clock
- **File I/O**: Writing results to text files

## Reference Documentation

- **Detailed Patterns**: See `.github/chisel-testing-patterns.md`
- **Agent Guidelines**: See `.github/copilot-instructions.md`
- **Working Example**: See `svsim-test/main.scala` (Foo module with 5 tests)

## Common Adaptations

### Module with Different Port Types

```scala
// If your module has different inputs:
case class TestCase(
  control: Boolean,
  data: Int,           // 32-bit data instead of 8-bit
  enable: Boolean,
  expected: Long       // 64-bit output
)

// In simulate block:
dut.control.poke(tc.control.B)
dut.data.poke(tc.data.U)
dut.enable.poke(tc.enable.B)
dut.clock.step(1)
val actual = dut.output.peek().litValue.toLong
```

### Multiple Clock Domains

```scala
// If your module needs multiple steps or different clocking:
dut.clock.step(2)  // Step 2 cycles
dut.input.poke(newValue.U)
dut.clock.step(3)  // Step 3 more cycles
```

### CSV-Based Test Data

See patterns documentation for adding CSV library:
```scala
//> using dep com.nrinaudo::kantan.csv:0.7.1
// Read test cases from CSV file instead of hardcoding
```

---

**Need Help?** Refer to full documentation in `.github/` folder or the working example in `svsim-test/main.scala`.
