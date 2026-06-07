#ifndef MOCK_BANK_SERVICE_HPP
#define MOCK_BANK_SERVICE_HPP

#include <gmock/gmock.h>

#include "IBankService.hpp"

class MockBankService : public IBankService {
 public:
  MOCK_METHOD(bool, verifyPin,
              (const std::string& cardNumber, const std::string& pin),
              (override));
  MOCK_METHOD(std::vector<std::string>, getAccounts,
              (const std::string& cardNumber), (override));
  MOCK_METHOD(int, getBalance, (const std::string& accountId), (override));
  MOCK_METHOD(bool, deposit, (const std::string& accountId, int amount),
              (override));
  MOCK_METHOD(bool, withdraw, (const std::string& accountId, int amount),
              (override));
};

#endif  // MOCK_BANK_SERVICE_HPP
