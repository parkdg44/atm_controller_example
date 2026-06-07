include(FetchContent)

# Fetch GoogleTest
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)

# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

# Create test executable
add_executable(atm_test ATMControllerTest.cpp)

# Link testing libraries and main library
target_link_libraries(atm_test
  PRIVATE
    ATMController
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(atm_test)
