#ifndef IBANK_SERVICE_HPP
#define IBANK_SERVICE_HPP

#include <string>
#include <vector>

class IBankService {
 public:
  virtual ~IBankService() = default;

  // The bank only verifies the PIN, it does not return the PIN itself.
  virtual bool verifyPin(const std::string& cardNumber,
                         const std::string& pin) = 0;

  // Returns a list of account IDs associated with the card.
  virtual std::vector<std::string> getAccounts(
      const std::string& cardNumber) = 0;

  // Checks balance and handles deposit/withdraw
  // (using int as there are no cents).
  virtual int getBalance(const std::string& accountId) = 0;
  virtual bool deposit(const std::string& accountId, int amount) = 0;
  virtual bool withdraw(const std::string& accountId, int amount) = 0;
};

#endif  // IBANK_SERVICE_HPP
