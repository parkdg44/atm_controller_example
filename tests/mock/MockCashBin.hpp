#ifndef MOCK_CASH_BIN_HPP
#define MOCK_CASH_BIN_HPP

#include <gmock/gmock.h>

#include "ICashBin.hpp"

class MockCashBin : public ICashBin {
 public:
  MOCK_METHOD(int, getAvailableCash, (), (const, override));
  MOCK_METHOD(bool, dispenseCash, (int amount), (override));
  MOCK_METHOD(void, acceptCash, (int amount), (override));
};

#endif  // MOCK_CASH_BIN_HPP
