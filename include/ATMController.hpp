#ifndef ATM_CONTROLLER_HPP
#define ATM_CONTROLLER_HPP

#include <memory>
#include <string>

#include "ATMState.hpp"
#include "IBankService.hpp"
#include "ICashBin.hpp"

class ATMController {
 public:
  ATMController(std::shared_ptr<IBankService> bank,
                std::shared_ptr<ICashBin> bin);

  // Flow control
  void insertCard(const std::string& cardNumber);
  bool enterPin(const std::string& pin);
  void selectAccount(const std::string& accountId);

  // Transaction
  [[nodiscard]] int checkBalance() const;
  [[nodiscard]] int deposit(int amount) const;
  [[nodiscard]] int withdraw(int amount) const;

  void ejectCard();

 private:
  void validateState(ATMState requiredState) const;

  std::shared_ptr<IBankService> bankService;
  std::shared_ptr<ICashBin> cashBin;

  ATMState currentState;
  std::string currentCardNumber;
  std::string currentAccountId;
};

#endif  // ATM_CONTROLLER_HPP
