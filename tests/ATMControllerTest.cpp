#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <memory>
#include <vector>

#include "ATMController.hpp"
#include "ATMExceptions.hpp"
#include "mock/MockBankService.hpp"
#include "mock/MockCashBin.hpp"

using ::testing::_;
using ::testing::Return;

class ATMControllerTest : public ::testing::Test {
 protected:
  std::shared_ptr<MockBankService> mockBank;
  std::shared_ptr<MockCashBin> mockBin;
  std::unique_ptr<ATMController> controller;

  void SetUp() override {
    mockBank = std::make_shared<MockBankService>();
    mockBin = std::make_shared<MockCashBin>();
    controller = std::make_unique<ATMController>(mockBank, mockBin);
  }
};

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

// Happy Path: Full transaction flow
TEST_F(ATMControllerTest, HappyPathFlow) {
  std::string cardNumber = "1234-5678-9012";
  std::string pin = "1234";
  std::string accountId = "ACC-123";
  std::vector<std::string> accounts = {"ACC-123", "ACC-456"};

  // Expectations for Authentication and Account Selection
  EXPECT_CALL(*mockBank, verifyPin(cardNumber, pin)).WillOnce(Return(true));
  EXPECT_CALL(*mockBank, getAccounts(cardNumber)).WillOnce(Return(accounts));

  // Expectations for transactions (Balance check, Deposit, Withdraw)
  // getBalance is called multiple times, so we use WillRepeatedly
  EXPECT_CALL(*mockBank, getBalance(accountId)).WillRepeatedly(Return(150));

  // Deposit expectations
  EXPECT_CALL(*mockBin, acceptCash(100)).Times(1);
  EXPECT_CALL(*mockBank, deposit(accountId, 100)).WillOnce(Return(true));

  // Withdraw expectations
  EXPECT_CALL(*mockBin, getAvailableCash()).WillOnce(Return(5000));
  EXPECT_CALL(*mockBank, withdraw(accountId, 50)).WillOnce(Return(true));
  EXPECT_CALL(*mockBin, dispenseCash(50)).Times(1);

  // Execute Flow
  EXPECT_NO_THROW(controller->insertCard(cardNumber));
  EXPECT_TRUE(controller->enterPin(pin));
  EXPECT_NO_THROW(controller->selectAccount(accountId));

  // Check Balance
  EXPECT_EQ(controller->checkBalance(), 150);

  // Deposit
  EXPECT_EQ(controller->deposit(100), 150);

  // Withdraw
  EXPECT_EQ(controller->withdraw(50), 150);

  // Eject Card
  EXPECT_NO_THROW(controller->ejectCard());
}

// Exception: Invalid PIN
TEST_F(ATMControllerTest, InvalidPin) {
  std::string cardNumber = "1234-5678-9012";
  std::string pin = "0000";

  EXPECT_CALL(*mockBank, verifyPin(cardNumber, pin)).WillOnce(Return(false));

  controller->insertCard(cardNumber);
  EXPECT_THROW(controller->enterPin(pin), InvalidPinError);
}

// Exception: Invalid Account Selection
TEST_F(ATMControllerTest, InvalidAccount) {
  std::string cardNumber = "1234-5678-9012";
  std::string pin = "1234";
  std::vector<std::string> accounts = {"ACC-123"};

  EXPECT_CALL(*mockBank, verifyPin(cardNumber, pin)).WillOnce(Return(true));
  EXPECT_CALL(*mockBank, getAccounts(cardNumber)).WillOnce(Return(accounts));

  controller->insertCard(cardNumber);
  controller->enterPin(pin);

  // Trying to select an account that doesn't belong to the card
  EXPECT_THROW(controller->selectAccount("ACC-999"),
               InvalidAccountSelectionError);
}

// Exception: Insufficient ATM Cash
TEST_F(ATMControllerTest, InsufficientAtmCash) {
  std::string cardNumber = "1234-5678-9012";
  std::string pin = "1234";
  std::string accountId = "ACC-123";
  std::vector<std::string> accounts = {accountId};

  EXPECT_CALL(*mockBank, verifyPin(cardNumber, pin)).WillOnce(Return(true));
  EXPECT_CALL(*mockBank, getAccounts(cardNumber)).WillOnce(Return(accounts));

  // ATM only has 20 dollars
  EXPECT_CALL(*mockBin, getAvailableCash()).WillOnce(Return(20));

  controller->insertCard(cardNumber);
  controller->enterPin(pin);
  controller->selectAccount(accountId);

  // User tries to withdraw 50
  EXPECT_THROW(controller->withdraw(50), InsufficientAtmCashError);
}

// Exception: Insufficient Account Balance
TEST_F(ATMControllerTest, InsufficientAccountBalance) {
  std::string cardNumber = "1234-5678-9012";
  std::string pin = "1234";
  std::string accountId = "ACC-123";
  std::vector<std::string> accounts = {accountId};

  EXPECT_CALL(*mockBank, verifyPin(cardNumber, pin)).WillOnce(Return(true));
  EXPECT_CALL(*mockBank, getAccounts(cardNumber)).WillOnce(Return(accounts));

  // ATM has plenty of cash, but account only has 10 dollars
  EXPECT_CALL(*mockBin, getAvailableCash()).WillOnce(Return(5000));
  EXPECT_CALL(*mockBank, getBalance(accountId)).WillRepeatedly(Return(10));

  controller->insertCard(cardNumber);
  controller->enterPin(pin);
  controller->selectAccount(accountId);

  // User tries to withdraw 50
  EXPECT_THROW(controller->withdraw(50), InsufficientAccountBalanceError);
}

// State Machine Violations
TEST_F(ATMControllerTest, StateViolations) {
  // Try to enter PIN without inserting card
  EXPECT_THROW(controller->enterPin("1234"), CardNotInsertedError);

  // Insert card
  controller->insertCard("1234");

  // Try to select account without entering PIN
  EXPECT_THROW(controller->selectAccount("ACC-123"), NotAuthenticatedError);

  // Try to insert card again
  EXPECT_THROW(controller->insertCard("5678"), InvalidStateError);
}
