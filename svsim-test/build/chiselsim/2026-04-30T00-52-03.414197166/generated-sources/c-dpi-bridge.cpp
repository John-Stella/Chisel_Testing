#include <stdint.h>

#ifdef SVSIM_ENABLE_VERILATOR_SUPPORT
#include "verilated-sources/VsvsimTestbench__Dpi.h"
#endif
#ifdef SVSIM_ENABLE_VCS_SUPPORT
#include "vc_hdrs.h"
#endif

extern "C" {
 svScope setScopeToTestBench();
void getBitWidth_clock(int* result) {
           svScope prev = setScopeToTestBench();
           getBitWidthImpl_clock(result);
           svSetScope(prev);
        }
void getBits_clock(svBitVecVal* result) {
           svScope prev = setScopeToTestBench();
           getBitsImpl_clock(result);
           svSetScope(prev);
        }
void setBits_clock(const svBitVecVal* data) {
           svScope prev = setScopeToTestBench();
           setBitsImpl_clock(data);
           svSetScope(prev);
        }
void getBitWidth_reset(int* result) {
           svScope prev = setScopeToTestBench();
           getBitWidthImpl_reset(result);
           svSetScope(prev);
        }
void getBits_reset(svBitVecVal* result) {
           svScope prev = setScopeToTestBench();
           getBitsImpl_reset(result);
           svSetScope(prev);
        }
void setBits_reset(const svBitVecVal* data) {
           svScope prev = setScopeToTestBench();
           setBitsImpl_reset(data);
           svSetScope(prev);
        }
void getBitWidth_a(int* result) {
           svScope prev = setScopeToTestBench();
           getBitWidthImpl_a(result);
           svSetScope(prev);
        }
void getBits_a(svBitVecVal* result) {
           svScope prev = setScopeToTestBench();
           getBitsImpl_a(result);
           svSetScope(prev);
        }
void setBits_a(const svBitVecVal* data) {
           svScope prev = setScopeToTestBench();
           setBitsImpl_a(data);
           svSetScope(prev);
        }
void getBitWidth_b(int* result) {
           svScope prev = setScopeToTestBench();
           getBitWidthImpl_b(result);
           svSetScope(prev);
        }
void getBits_b(svBitVecVal* result) {
           svScope prev = setScopeToTestBench();
           getBitsImpl_b(result);
           svSetScope(prev);
        }
void setBits_b(const svBitVecVal* data) {
           svScope prev = setScopeToTestBench();
           setBitsImpl_b(data);
           svSetScope(prev);
        }
void getBitWidth_c(int* result) {
           svScope prev = setScopeToTestBench();
           getBitWidthImpl_c(result);
           svSetScope(prev);
        }
void getBits_c(svBitVecVal* result) {
           svScope prev = setScopeToTestBench();
           getBitsImpl_c(result);
           svSetScope(prev);
        }
void setBits_c(const svBitVecVal* data) {
           svScope prev = setScopeToTestBench();
           setBitsImpl_c(data);
           svSetScope(prev);
        }
void getBitWidth_d(int* result) {
           svScope prev = setScopeToTestBench();
           getBitWidthImpl_d(result);
           svSetScope(prev);
        }
void getBits_d(svBitVecVal* result) {
           svScope prev = setScopeToTestBench();
           getBitsImpl_d(result);
           svSetScope(prev);
        }
void setBits_d(const svBitVecVal* data) {
           svScope prev = setScopeToTestBench();
           setBitsImpl_d(data);
           svSetScope(prev);
        }
void getBitWidth_e(int* result) {
           svScope prev = setScopeToTestBench();
           getBitWidthImpl_e(result);
           svSetScope(prev);
        }
void getBits_e(svBitVecVal* result) {
           svScope prev = setScopeToTestBench();
           getBitsImpl_e(result);
           svSetScope(prev);
        }
void setBits_e(const svBitVecVal* data) {
           svScope prev = setScopeToTestBench();
           setBitsImpl_e(data);
           svSetScope(prev);
        }
void getBitWidth_f(int* result) {
           svScope prev = setScopeToTestBench();
           getBitWidthImpl_f(result);
           svSetScope(prev);
        }
void getBits_f(svBitVecVal* result) {
           svScope prev = setScopeToTestBench();
           getBitsImpl_f(result);
           svSetScope(prev);
        }
void setBits_f(const svBitVecVal* data) {
           svScope prev = setScopeToTestBench();
           setBitsImpl_f(data);
           svSetScope(prev);
        }
void getBitWidth_foo(int* result) {
           svScope prev = setScopeToTestBench();
           getBitWidthImpl_foo(result);
           svSetScope(prev);
        }
void getBits_foo(svBitVecVal* result) {
           svScope prev = setScopeToTestBench();
           getBitsImpl_foo(result);
           svSetScope(prev);
        }
void setBits_foo(const svBitVecVal* data) {
           svScope prev = setScopeToTestBench();
           setBitsImpl_foo(data);
           svSetScope(prev);
        }
void getBitWidth_bar(int* result) {
           svScope prev = setScopeToTestBench();
           getBitWidthImpl_bar(result);
           svSetScope(prev);
        }
void getBits_bar(svBitVecVal* result) {
           svScope prev = setScopeToTestBench();
           getBitsImpl_bar(result);
           svSetScope(prev);
        }
void setBits_bar(const svBitVecVal* data) {
           svScope prev = setScopeToTestBench();
           setBitsImpl_bar(data);
           svSetScope(prev);
        }
void getBitWidth_out(int* result) {
           svScope prev = setScopeToTestBench();
           getBitWidthImpl_out(result);
           svSetScope(prev);
        }
void getBits_out(svBitVecVal* result) {
           svScope prev = setScopeToTestBench();
           getBitsImpl_out(result);
           svSetScope(prev);
        }

int port_getter(int id, int *bitWidth, void (**getter)(uint8_t*)) {
  switch (id) {
    case 0: // clock
      getBitWidth_clock(bitWidth);
      *getter = (void(*)(uint8_t*))getBits_clock;
      return 0;
    case 1: // reset
      getBitWidth_reset(bitWidth);
      *getter = (void(*)(uint8_t*))getBits_reset;
      return 0;
    case 2: // a
      getBitWidth_a(bitWidth);
      *getter = (void(*)(uint8_t*))getBits_a;
      return 0;
    case 3: // b
      getBitWidth_b(bitWidth);
      *getter = (void(*)(uint8_t*))getBits_b;
      return 0;
    case 4: // c
      getBitWidth_c(bitWidth);
      *getter = (void(*)(uint8_t*))getBits_c;
      return 0;
    case 5: // d
      getBitWidth_d(bitWidth);
      *getter = (void(*)(uint8_t*))getBits_d;
      return 0;
    case 6: // e
      getBitWidth_e(bitWidth);
      *getter = (void(*)(uint8_t*))getBits_e;
      return 0;
    case 7: // f
      getBitWidth_f(bitWidth);
      *getter = (void(*)(uint8_t*))getBits_f;
      return 0;
    case 8: // foo
      getBitWidth_foo(bitWidth);
      *getter = (void(*)(uint8_t*))getBits_foo;
      return 0;
    case 9: // bar
      getBitWidth_bar(bitWidth);
      *getter = (void(*)(uint8_t*))getBits_bar;
      return 0;
    case 10: // out
      getBitWidth_out(bitWidth);
      *getter = (void(*)(uint8_t*))getBits_out;
      return 0;
    default:
      return -1;
  }
}

int port_setter(int id, int *bitWidth, void (**setter)(const uint8_t*)) {
  switch (id) {
    case 0: // clock
      getBitWidth_clock(bitWidth);
      *setter = (void(*)(const uint8_t*))setBits_clock;
      return 0;
    case 1: // reset
      getBitWidth_reset(bitWidth);
      *setter = (void(*)(const uint8_t*))setBits_reset;
      return 0;
    case 2: // a
      getBitWidth_a(bitWidth);
      *setter = (void(*)(const uint8_t*))setBits_a;
      return 0;
    case 3: // b
      getBitWidth_b(bitWidth);
      *setter = (void(*)(const uint8_t*))setBits_b;
      return 0;
    case 4: // c
      getBitWidth_c(bitWidth);
      *setter = (void(*)(const uint8_t*))setBits_c;
      return 0;
    case 5: // d
      getBitWidth_d(bitWidth);
      *setter = (void(*)(const uint8_t*))setBits_d;
      return 0;
    case 6: // e
      getBitWidth_e(bitWidth);
      *setter = (void(*)(const uint8_t*))setBits_e;
      return 0;
    case 7: // f
      getBitWidth_f(bitWidth);
      *setter = (void(*)(const uint8_t*))setBits_f;
      return 0;
    case 8: // foo
      getBitWidth_foo(bitWidth);
      *setter = (void(*)(const uint8_t*))setBits_foo;
      return 0;
    case 9: // bar
      getBitWidth_bar(bitWidth);
      *setter = (void(*)(const uint8_t*))setBits_bar;
      return 0;
    default:
      return -1;
  }
}

} // extern "C"

