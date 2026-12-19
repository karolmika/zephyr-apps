#ifndef _CHECKING_ACCOUNT_H_
#define _CHECKING_ACCOUNT_H_
#include "Account.h"

class CheckingAccount: public Account {
    friend std::ostream &operator<<(std::ostream &os, const CheckingAccount &account);
private:
    static constexpr const char *def_name = "Unnamed Checking Account";
    static constexpr double def_balance = 0.0;
    static constexpr double def_fee_rate = 1.50;
protected:
    double fee_rate;
public:
    CheckingAccount(std::string name = def_name, double balance = def_balance, double fee_rate = def_fee_rate);
    bool withdraw(double amount) override;
};
#endif