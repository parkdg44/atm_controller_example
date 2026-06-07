#ifndef ATM_STATE_HPP
#define ATM_STATE_HPP

enum class ATMState {
  Idle,                      // Waiting state with no card inserted
  PinRequired,               // Card is inserted, waiting for PIN input
  AccountSelectionRequired,  // PIN authenticated, waiting for account selection
  Ready  // Account selected, ready for transactions (balance/deposit/withdraw)
};

#endif   // ATM_STATE_HPP
