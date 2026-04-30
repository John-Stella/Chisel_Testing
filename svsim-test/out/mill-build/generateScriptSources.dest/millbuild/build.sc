package millbuild

import _root_.mill.runner.MillBuildRootModule

object MiscInfo_build {
  implicit lazy val millBuildRootModuleInfo: _root_.mill.runner.MillBuildRootModule.Info = _root_.mill.runner.MillBuildRootModule.Info(
    Vector("/home/js/Documents/git-repos/Chisel_Testing/svsim-test/out/mill-launcher/0.11.5.jar").map(_root_.os.Path(_)),
    _root_.os.Path("/home/js/Documents/git-repos/Chisel_Testing/svsim-test"),
    _root_.os.Path("/home/js/Documents/git-repos/Chisel_Testing/svsim-test"),
    _root_.scala.Seq()
  )
  implicit lazy val millBaseModuleInfo: _root_.mill.main.RootModule.Info = _root_.mill.main.RootModule.Info(
    millBuildRootModuleInfo.projectRoot,
    _root_.mill.define.Discover[build]
  )
}
import MiscInfo_build.{millBuildRootModuleInfo, millBaseModuleInfo}
object build extends build
class build extends _root_.mill.main.RootModule {

//MILL_ORIGINAL_FILE_PATH=/home/js/Documents/git-repos/Chisel_Testing/svsim-test/build.sc
//MILL_USER_CODE_START_MARKER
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

}