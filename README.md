# ATM Controller Example

This project implements a simple ATM Controller in C++, adhering to strict architectural guidelines such as loose coupling, state-machine validation, and comprehensive unit testing.

## 🏗 Architecture & Design

1. **Dependency Injection & Interfaces**
   The `ATMController` does not rely on concrete hardware or network implementations. Instead, it depends entirely on `IBankService` and `ICashBin` interfaces. This allows seamless integration with future actual bank APIs or real ATM hardware.

2. **Strict State Machine**
   An `ATMState` enum (`Idle`, `PinRequired`, `AccountSelectionRequired`, `Ready`) guarantees that users cannot skip authentication steps. Invalid flow attempts immediately throw specific exceptions.

3. **Exception Handling**
   Robust custom exceptions (`InvalidPinError`, `InsufficientAtmCashError`, `InvalidAccountSelectionError`, etc.) ensure that any future User Interface (UI) can precisely inform users of the exact issue without parsing raw strings.

4. **Testability**
   Thanks to the interface-driven design, GoogleMock is used to create `MockBankService` and `MockCashBin`. This allows a 100% testable environment for the business logic, testing everything from the happy path to complex edge cases (e.g., when the account has funds but the physical ATM hardware does not).

## How to Build and Run Tests

### Prerequisites
- CMake (3.14 or higher)
- C++20 compatible compiler (GCC, Clang, or MSVC)
- *Note: GoogleTest (GTest) will be fetched automatically via CMake.*

### Build Instructions

1. Clone the repository and navigate into the root folder:
   ```bash
   git clone https://github.com/parkdg44/atm_controller_example.git
   cd atm_controller_example
   ```

2. Create a build directory and configure the project with CMake:
   ```bash
   mkdir build
   cd build
   cmake ..
   ```
   *(Optional: If you want to skip building the tests and just build the library, you can use `cmake -DATM_BUILD_TESTS=OFF ..`)*

3. Compile the project:
   ```bash
   make
   ```

### Running Tests
After compiling, the test executable `atm_test` will be created. Run the unit tests using the following command:

```bash
./tests/atm_test
```

You should see output similar to this, indicating all tests (including edge cases and state violations) have passed successfully:
```text
[==========] Running 8 tests from 2 test suites.
[----------] Global test environment set-up.
...
[  PASSED  ] 8 tests.
```