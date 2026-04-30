# Mill Build System Configuration and Documentation

## What is Mill?

Mill is a fast, Scala-native build system with a Python-like syntax. It's an alternative to SBT that's particularly good for:
- Faster builds (due to better parallelization)
- Clearer syntax (less magic than SBT)
- Better for complex multi-module projects
- Excellent support for Scala compiler plugins (like Chisel's)

## Project Structure

Mill expects a specific directory structure where nested modules have their sources in `<module-name>/src/`:

```
svsim-test/
  build.sc            # Build definition (not build.mill!)
  .mill-version       # Specifies Mill version (0.11.5)
  mill                # Mill bootstrap script
  svsimtest/          # Module directory (matches object name in build.sc)
    src/
      Main.scala      # Source files (auto-discovered)
      Foo.scala       # (optional) Other modules
  out/                # Generated build artifacts (Mill output)
  test_results.txt    # Output from the tests
```

### Key Points About Directory Structure

- **Module names must match directory names**: In `build.sc`, if you define `object svsimtest extends ScalaModule`, Mill looks for sources in `svsimtest/src/`
- **Sources are auto-discovered**: All `.scala` files in `<module-name>/src/` are compiled
- **Output goes to `out/`**: Compiled classes go to `out/svsimtest/compile.dest/classes/`
- **Not `build.mill`**: Mill build files are named `build.sc`, NOT `build.mill`

## Successful Mill Setup

The working `build.sc` for this project:

```scala
import mill._
import mill.scalalib._
import mill.scalalib.scalafmt._

object svsimtest extends ScalaModule with ScalafmtModule {
  def scalaVersion = "2.13.18"
  def mainClass = Some("Main")
  
  def ivyDeps = Agg(
    ivy"org.chipsalliance::chisel:7.11.0"
  )
  
  def scalacPluginIvyDeps = Agg(
    ivy"org.chipsalliance:::chisel-plugin:7.11.0"
  )
  
  def scalacOptions = Seq(
    "-unchecked", "-deprecation", "-language:reflectiveCalls",
    "-feature", "-Xcheckinit", "-Xfatal-warnings",
    "-Ywarn-dead-code", "-Ywarn-unused", "-Ymacro-annotations"
  )
}
```

**Why this works**:
- Chisel 7.11.0 is available in Maven Central (no custom repos needed)
- `scalacPluginIvyDeps` enables Chisel's macro transformations
- `mainClass` tells Mill which object to run
- Module name `svsimtest` matches the directory

## Running Tests with Mill

### Basic Commands

```bash
# Compile the project
./mill svsimtest.compile

# Run the main class (executes tests)
./mill svsimtest.run

# Run with arguments
./mill svsimtest.run arg1 arg2

# Interactive Mill shell
./mill -i

# List all available tasks
./mill svsimtest --list

# Get help
./mill --help

# Check Mill version
./mill --version
```

### For This Chisel Project

```bash
# Compile and run the Foo module tests
./mill svsimtest.run

# This will:
# 1. Resolve dependencies (Chisel, plugins, etc.)
# 2. Compile svsimtest/src/Main.scala with Chisel plugin
# 3. Execute the Main object (runs simulations)
# 4. Generate test_results.txt
```

## Mill Version Management

Mill uses a `.mill-version` file to pin the version:

```
0.11.5
```

This ensures all developers/CI systems use the same Mill version. Available versions: https://github.com/lihaoyi/mill/releases

## Build Configuration Explained (build.sc)

### Imports
```scala
import mill._                 # Core Mill functionality
import mill.scalalib._        # Scala compilation support
import mill.scalalib.scalafmt._ # Code formatting (optional)
```

### Module Definition
```scala
object svsimtest extends ScalaModule with ScalafmtModule {
  // Configuration...
}
```

- **ScalaModule**: Provides compile, run, package tasks for Scala
- **ScalafmtModule**: Adds `fmt` task for code formatting (optional)

### Key Configuration Methods

```scala
def scalaVersion = "2.13.18"                # Scala version to use

def mainClass = Some("Main")                # Main class for `./mill run`

def ivyDeps = Agg(                          # Regular dependencies
  ivy"org.chipsalliance::chisel:7.11.0"
)

def scalacPluginIvyDeps = Agg(              # Compiler plugins
  ivy"org.chipsalliance:::chisel-plugin:7.11.0"
)

def scalacOptions = Seq(                    # Scala compiler flags
  "-unchecked", "-deprecation",
  "-language:reflectiveCalls", "-feature"
)
```

### Ivy Notation

- `::` Cross-platform dependency (includes Scala version): `org.chipsalliance::chisel`
- `:::` Plugin dependency (cross-platform cross-bridge): `org.chipsalliance:::chisel-plugin`

## Common Tasks

| Task | Command | Purpose |
|------|---------|---------|
| Compile | `./mill svsimtest.compile` | Compile sources to `.class` files |
| Run | `./mill svsimtest.run` | Compile and execute main class |
| Format | `./mill svsimtest.fmt` | Auto-format code with Scalafmt |
| Package | `./mill svsimtest.assembly` | Create executable JAR |
| Clean | `rm -rf out/` | Remove all build artifacts |
| Show Classpath | `./mill svsimtest.runClasspath` | Display runtime classpath |

## Multi-Module Projects

For projects with multiple modules:

```scala
object moduleA extends ScalaModule {
  def scalaVersion = "2.13.18"
}

object moduleB extends ScalaModule with moduleA {
  def moduleDeps = Seq(moduleA)  # moduleB depends on moduleA
}

// Run specific modules:
// ./mill moduleA.run
// ./mill moduleB.run
// ./mill moduleA.compile moduleB.test
```

## Comparing Build Systems

| Feature | Mill | SBT | Scala-CLI |
|---------|------|-----|-----------|
| Speed | Very Fast | Slower | Very Fast (no build) |
| Syntax | Python-like | Scala DSL | Inline directives |
| Multi-module | Excellent | Good | Single file |
| Learning Curve | Medium | Steep | Shallow |
| Plugin Support | Excellent | Good | Limited |
| Ideal For | Medium-large projects | Large projects | Scripts/prototypes |
| Config File | `build.sc` | `build.sbt` | None (inline) |

## Troubleshooting

### Issue: `./mill: command not found`
**Solution**: Make sure the `mill` bootstrap script is executable:
```bash
chmod +x mill
```

### Issue: `build.sc file not found. Are you in a Mill project folder?`
**Solution**: Ensure you're in the correct directory and the file is named `build.sc` (not `build.mill`)

### Issue: `Could not find or load main class Main`
**Solution**: Verify:
1. Main class exists in `svsimtest/src/Main.scala`
2. `mainClass = Some("Main")` is set in `build.sc`
3. No package declaration in Main.scala (it should be in default package)

### Issue: Compilation fails with plugin errors
**Solution**: Ensure `scalacPluginIvyDeps` includes the correct compiler plugin with `:::` notation

### Issue: `out/` directory too large
**Solution**: Remove build artifacts:
```bash
rm -rf out/
```

## Migrating from Scala-CLI

To convert a Scala-CLI project to Mill:

1. **Create `build.sc`** with Mill configuration
2. **Create `.mill-version`** file with Mill version
3. **Organize sources** into `<module-name>/src/`
4. **Remove `//> using` directives** from `.scala` files
5. **Replace inline dependencies** with `ivyDeps` in `build.sc`
6. **Add `mill` bootstrap script** (you already have this)

## Next Steps

1. **Commit to version control**:
   ```bash
   git add build.sc .mill-version mill svsimtest/
   git commit -m "Transition project to Mill build system"
   ```

2. **For team development**:
   - Everyone uses the same `.mill-version`
   - All run `./mill svsimtest.run` (no need to install Mill separately)

3. **Add to `.gitignore`**:
   ```
   out/
   .mill-work/
   ```

4. **For CI/CD pipelines**:
   ```bash
   ./mill svsimtest.compile svsimtest.run
   ```

## Resources

- **Mill Documentation**: https://mill-build.com/mill/
- **CLI Reference**: https://mill-build.com/mill/Command-Line-Reference.html
- **Scala-CLI to Mill Migration**: https://mill-build.com/mill/By-Example.html
- **Chisel Documentation**: https://www.chisel-lang.org/

---

**Transition Date**: April 24, 2026
**Mill Version**: 0.11.5
**Scala**: 2.13.18
**Chisel**: 7.11.0
**Status**: ✅ Successfully transitioned and tested

