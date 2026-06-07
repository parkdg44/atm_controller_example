#ifndef ATM_EXCEPTIONS_HPP
#define ATM_EXCEPTIONS_HPP

#include <stdexcept>
#include <string>

// Base ATM exception class
class ATMException : public std::runtime_error {
 public:
  explicit ATMException(const std::string& message)
      : std::runtime_error(message) {}
};

// Specific exceptions
class CardNotInsertedError : public ATMException {
 public:
  CardNotInsertedError() : ATMException("Card is not inserted.") {}
};

class InvalidPinError : public ATMException {
 public:
  InvalidPinError() : ATMException("Invalid PIN number.") {}
};

class NotAuthenticatedError : public ATMException {
 public:
  NotAuthenticatedError() : ATMException("Session is not authenticated.") {}
};

class InsufficientAtmCashError : public ATMException {
 public:
  InsufficientAtmCashError() : ATMException("Insufficient cash in the ATM.") {}
};

class InsufficientAccountBalanceError : public ATMException {
 public:
  InsufficientAccountBalanceError()
      : ATMException("Insufficient balance in the account.") {}
};

class InvalidStateError : public ATMException {
 public:
  explicit InvalidStateError(const std::string& msg)
      : ATMException("Invalid state for this action: " + msg) {}
};

class InvalidAccountSelectionError : public ATMException {
 public:
  InvalidAccountSelectionError()
      : ATMException("Invalid account selection for this card.") {}
};

class InvalidAmountError : public ATMException {
 public:
  explicit InvalidAmountError(const std::string& msg)
      : ATMException("Invalid amount: " + msg) {}
};

class BankTransactionError : public ATMException {
 public:
  explicit BankTransactionError(const std::string& msg)
      : ATMException("Bank transaction failed: " + msg) {}
};

#endif  // ATM_EXCEPTIONS_HPP
