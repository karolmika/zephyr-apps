#ifndef _TRUST_ACCOUNT_H
#define _TRUST_ACCOUNT_H

#include "Savings_Account.h"

class TrustAccount: public Savings_Account {
    friend std::ostream &operator<<(std::ostream &os, const TrustAccount &account);
private:
    static constexpr const char *def_name = "Unknown trust account";
    static constexpr const double def_balance = 0.0;
    static constexpr const double def_int_rate = 2.0;
    static constexpr const int def_withdraw_yearly_limit = 3;
protected:
    int withdraw_yearly_limit;
public:
    TrustAccount(std::string name = def_name, double balance = def_balance, double int_rate = def_int_rate);
    bool deposit(double amount) override;
    bool withdraw(double amount) override;
};

#endif /*_TRUST_ACCOUNT_H*/