# Copilot Instructions for Chisel Testing Workspace

These instructions apply to all Copilot interactions within the Chisel_Testing workspace, guiding agents to implement consistent, well-documented test implementations for Chisel modules.

## Context

This workspace contains a reference implementation of Chisel module testing using the ChiselSim API (Chisel 7.11.0, Scala 2.13.18). The goal is to create automated tests that:
- Compare simulation outputs against golden datasets
- Output detailed results (inputs, actual, expected, pass/fail) to files
- Include educational comments explaining Scala/OOP concepts for maintainability

**Key Reference**: `svsim-test/main.scala` — Template implementation for the `Foo` module

## Guidelines for Refining Chisel Modules

### 1. Testing Approach
When working on test implementations for any Chisel module:

- **Use Case Classes for Test Data**: Define a `TestCase` case class with all inputs and expected output. Create a `List` of test cases representing your golden dataset.
- **Cover Edge Cases**: Include tests for boundary conditions (all inputs false, mixed conditions, maximum values, etc.)
- **Account for Timing**: Remember that registers update on clock edges:
  - `peek()` before `step()` returns the old value
  - `peek()` after `step(1)` returns the new value
- **One Simulation Per Test**: Each test case should run independently within its own `simulate { dut => ... }` block for isolation
- **Collect Results**: Use a `TestResult` case class to capture actual output, expected output, and pass/fail status

### 2. File Output Requirements

Every test implementation must write results to a file in this format:

```
Chisel Module Testing Results
=============================

Test N:
  Inputs: <input1=value1, input2=value2, ...>
  Actual Output: <value>
  Expected Output: <value>
  Passed: <true/false>

Summary:
  Total Tests: X
  Passes: Y
  Failures: Z
```

This enables post-test analysis, debugging, and CI integration.

### 3. Code Comments and Explanations

Include detailed inline comments explaining:

#### Object-Oriented Programming Concepts
- When defining `object Main extends App`, explain that objects are singletons and `extends App` makes it executable
- Explain that `class Foo extends Module` defines a reusable blueprint, while `new Foo` creates an instance

#### Scala Collections and Functional Programming
- When using `List`, explain it's an ordered, immutable collection
- When using `.map()`, `.filter()`, `.foreach()`, explain what each does and why it's useful
- When using lambda syntax like `{ case (x, y) => ... }`, explain pattern matching

#### Case Classes
- Explain that case classes are immutable data structures with auto-generated methods
- Show how `case class TestCase(...)` cleanly defines test data

#### Chisel Testing API
- Explain `poke()` for setting inputs (use `.B` for Bool, `.U` for UInt)
- Explain `peek()` for reading values
- Explain `step(n)` for advancing the clock
- Explain `.litValue.toInt` for converting Chisel types to Scala types

### 4. Build System Usage

#### For Single-File Projects
Use **Scala-CLI**:
- Specify dependencies via `//> using dep` directives
- Run with `scala-cli run <file.scala>`
- No separate build.sbt needed

#### For Multi-File Projects
Use **SBT**:
- Create a `build.sbt` with scalaVersion and libraryDependencies
- Organize code in `src/main/scala/` and `src/test/scala/`
- Run with `sbt compile`, `sbt run`, `sbt test`

### 5. When Extending or Refining Tests

- **Read the reference first**: Check `svsim-test/main.scala` to understand the established patterns
- **Preserve the structure**: Keep the case class → list of test cases → simulation loop → results output flow
- **Maintain consistency**: Use the same naming conventions and comment style
- **Document module behavior**: In the test comments, clearly explain the module's inputs, outputs, and triggering conditions
- **Validate golden dataset**: Ensure expected outputs match the module's actual behavior (trace through logic manually if needed)

## Chisel Module Analysis Template

When starting a test for a new module, first document:

```scala
/**
 * Module: <ModuleName>
 * 
 * Inputs:
 *   - <input1>: <type, width> - <purpose>
 *   - <input2>: <type, width> - <purpose>
 * 
 * Outputs:
 *   - <output1>: <type, width> - <purpose>
 * 
 * Internal State:
 *   - <state1>: <type, width> - <initialization, update conditions>
 * 
 * Behavior:
 *   - When <condition>, do <action>
 *   - Register updates on clock edge when <trigger>
 *   - Output reflects <internal state or combinational logic>
 * 
 * Test Strategy:
 *   - Test case 1: <scenario>
 *   - Test case 2: <scenario>
 *   - ...
 */
```

## File Organization for Tests

Depending on project scope:

**Single-File (Scala-CLI)**:
```
module-folder/
  main.scala  (contains module definition + tests + output)
```

**Multi-File (SBT)**:
```
module-folder/
  src/main/scala/
    ModuleName.scala  (module definition)
  src/test/scala/
    ModuleNameTest.scala  (test implementation)
  build.sbt
```

## Resources and References

- **Chisel Testing Patterns**: See `.github/chisel-testing-patterns.md` for detailed patterns and best practices
- **Chisel Docs**: https://www.chisel-lang.org/docs/explanations/testing
- **Example Implementation**: `svsim-test/main.scala` — Foo module with 5 test cases and results output
- **Scala-CLI Docs**: https://scala-cli.virtuslab.org/
- **SBT Getting Started**: https://www.scala-sbt.org/1.x/docs/Getting-Started.html

## Checklist for Copilot Agents

Before completing a Chisel test implementation:

- [ ] Test cases defined as a `List` of case class instances
- [ ] Golden dataset covers edge cases and typical scenarios
- [ ] Each test case runs in its own `simulate { dut => ... }` block
- [ ] Results collected in a case class and written to a file
- [ ] File output includes per-test inputs, actual, expected, passed, and summary stats
- [ ] Code includes detailed comments explaining Scala/OOP concepts
- [ ] Clock timing is correctly handled (step before peeking sequential state)
- [ ] Correct Chisel type literals used (`.B` for Bool, `.U` for UInt)
- [ ] Build system setup is correct (Scala-CLI or SBT)
- [ ] Tests run successfully and all expected behaviors verified

---

**Effective From**: April 23, 2026
**Scope**: All Chisel module testing in `Chisel_Testing/` workspace
**Audience**: Copilot agents refining or creating new Chisel module tests
