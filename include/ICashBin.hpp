#ifndef ICASH_BIN_HPP
#define ICASH_BIN_HPP

class ICashBin {
 public:
  virtual ~ICashBin() = default;

  // Available cash currently stored in the ATM.
  virtual int getAvailableCash() const = 0;

  // Dispenses cash (when a user withdraws).
  virtual bool dispenseCash(int amount) = 0;

  // Accepts cash (when a user deposits).
  virtual void acceptCash(int amount) = 0;
};

#endif  // ICASH_BIN_HPP
