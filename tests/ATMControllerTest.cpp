#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "mock/MockBankService.hpp"
#include "mock/MockCashBin.hpp"

using ::testing::_;
using ::testing::Return;

TEST(MockObjectTest, VerifyMockBankServiceBehavior) {
  auto mockBank = std::make_shared<MockBankService>();

  // Mocking verifyPin to return true for any card number and PIN
  EXPECT_CALL(*mockBank, verifyPin(_, _)).WillOnce(Return(true));

  bool result = mockBank->verifyPin("1234-5678", "0000");
  EXPECT_TRUE(result);
}

TEST(MockObjectTest, VerifyMockCashBinBehavior) {
  auto mockBin = std::make_shared<MockCashBin>();

  // Mocking getAvailableCash to return 10000
  EXPECT_CALL(*mockBin, getAvailableCash()).WillOnce(Return(10000));

  int cash = mockBin->getAvailableCash();
  EXPECT_EQ(cash, 10000);
}
