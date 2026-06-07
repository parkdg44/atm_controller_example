#include "ATMController.hpp"
#include "ATMExceptions.hpp"

ATMController::ATMController(std::shared_ptr<IBankService> bank,
                             std::shared_ptr<ICashBin> bin)
    : bankService(std::move(bank)),
      cashBin(std::move(bin)),
      currentState(ATMState::Idle) {}

void ATMController::validateState(ATMState requiredState) const {
  if (currentState != requiredState) {
    if (currentState == ATMState::Idle) {
      throw CardNotInsertedError();
    }

    if (currentState == ATMState::PinRequired &&
        requiredState == ATMState::AccountSelectionRequired) {
      throw NotAuthenticatedError();
    }
    throw InvalidStateError("Expected state does not match current state.");
  }
}

void ATMController::insertCard(const std::string& cardNumber) {
  if (currentState != ATMState::Idle) {
    throw InvalidStateError("A card is already inserted.");
  }
  currentCardNumber = cardNumber;
  currentState = ATMState::PinRequired;
}

bool ATMController::enterPin(const std::string& pin) {
  validateState(ATMState::PinRequired);

  if (bankService->verifyPin(currentCardNumber, pin)) {
    currentState = ATMState::AccountSelectionRequired;
    return true;
  } else {
    throw InvalidPinError();
  }
}

void ATMController::selectAccount(const std::string& accountId) {
  validateState(ATMState::AccountSelectionRequired);

  auto accounts = bankService->getAccounts(currentCardNumber);
  bool validAccount = false;
  for (const auto& acc : accounts) {
    if (acc == accountId) {
      validAccount = true;
      break;
    }
  }

  if (!validAccount) {
    throw InvalidAccountSelectionError();
  }

  currentAccountId = accountId;
  currentState = ATMState::Ready;
}

int ATMController::checkBalance() const {
  validateState(ATMState::Ready);
  return bankService->getBalance(currentAccountId);
}

int ATMController::deposit(int amount) const {
  validateState(ATMState::Ready);

  if (amount <= 0) {
    throw InvalidAmountError("Deposit amount must be greater than zero.");
  }

  // Accept cash into ATM hardware first
  cashBin->acceptCash(amount);

  // Call bank API
  if (!bankService->deposit(currentAccountId, amount)) {
    throw BankTransactionError("Rejected the deposit.");
  }

  return bankService->getBalance(currentAccountId);
}

int ATMController::withdraw(int amount) const {
  validateState(ATMState::Ready);

  if (amount <= 0) {
    throw InvalidAmountError("Withdrawal amount must be greater than zero.");
  }

  // Check ATM hardware cash availability
  if (cashBin->getAvailableCash() < amount) {
    throw InsufficientAtmCashError();
  }

  // Check account balance via bank API
  if (bankService->getBalance(currentAccountId) < amount) {
    throw InsufficientAccountBalanceError();
  }

  // Request withdrawal from bank API
  if (!bankService->withdraw(currentAccountId, amount)) {
    throw BankTransactionError("Rejected the withdrawal.");
  }

  // Dispense cash from ATM hardware
  cashBin->dispenseCash(amount);

  return bankService->getBalance(currentAccountId);
}

void ATMController::ejectCard() {
  if (currentState == ATMState::Idle) {
    throw CardNotInsertedError();
  }

  currentState = ATMState::Idle;
  currentCardNumber.clear();
  currentAccountId.clear();
}
