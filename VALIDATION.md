# Implementation and validation

Implemented the Minimal BASIC interpreter with parsed expression trees,
ordered program storage, line replacement/deletion, immediate statements,
conditional and unconditional jumps, input retries, and specified errors.
Program lines preserve their original text for LIST. CLEAR removes both
variables and program lines. Owned syntax trees are released on replacement,
deletion, parse failure, and interpreter shutdown.

Program storage and jumps take O(log L) time for L stored lines. Expression
parsing and evaluation take O(E) time for E expression tokens. Stored syntax
trees and source text require space proportional to the program size.

Validation before the first OJ submission:

- CMake build using C++17 succeeded.
- `python3 tests/compare.py`: 100/100 public traces matched the reference exactly.
- AddressSanitizer and UndefinedBehaviorSanitizer build: 100/100 traces passed.
- Additional checks covered malformed expressions, divide by zero, undefined
  variables, failed replacement, missing jump targets, leading-zero line
  numbers, and numeric INPUT variable names without sanitizer errors.

The detailed PDF specifies that only LET, PRINT, and INPUT execute directly;
the implementation follows that specification and the reference executable.

## Online judge result

- Submission ID: `879381` (attempt 1 of 7).
- Tested commit: `a165a7cbebb4322ced98f8cb218c4b7c3a6dcdc3`.
- Final status: Accepted.
- Score: 100/100; all 100 test points accepted.
- No repository changes or pushes were made while evaluation was active.
