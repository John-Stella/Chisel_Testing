import mill._
import mill.scalalib._
import mill.scalalib.scalafmt._

// Define the main Scala module for Chisel testing
object svsimtest extends ScalaModule with ScalafmtModule {
  // Scala version for compilation
  def scalaVersion = "2.13.18"

  // Specify the main class for execution
  def mainClass = Some("Main")

  // Define library dependencies
  // Using ::: for plugins that need to be available at compile time
  def ivyDeps = Agg(
    ivy"org.chipsalliance::chisel:7.11.0"
  )

  // Compiler plugins (needed for Chisel macro annotations)
  def scalacPluginIvyDeps = Agg(
    ivy"org.chipsalliance:::chisel-plugin:7.11.0"
  )

  // Scala compiler options
  def scalacOptions = Seq(
    "-unchecked",
    "-deprecation",
    "-language:reflectiveCalls",
    "-feature",
    "-Xcheckinit",
    "-Xfatal-warnings",
    "-Ywarn-dead-code",
    "-Ywarn-unused",
    "-Ymacro-annotations"
  )
}
