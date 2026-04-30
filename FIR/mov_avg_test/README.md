test_movingsum.scala:

This file contains a unit-test/simulation example using the moving sum module written for Chisel. It instantiates the moving sum logic over sample inputs and records the output values in a seperate file.

FEATURES:
- Compile time parameter arguments
- Records cycle accurate dataflow

TODO:
- Add basic asserts
- Move to SBT or MILL for multi-file support and better test calling
- Move the input vector to an input file
- Add golden data to an input file
