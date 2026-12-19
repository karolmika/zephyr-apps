#include <string>
#include "Trust_Account.h"

TrustAccount::TrustAccount(std::string name, double balance, double int_rate)
    : Savings_Account{name, balance, int_rate} {
    withdraw_yearly_limit = def_withdraw_yearly_limit;
}

bool TrustAccount::deposit(double amount) {
    double origin_amount = amount;
    amount += amount * (int_rate/100);
    if (origin_amount >= 5000.00) {
        amount += 50.00;
    }
    return Account::deposit(amount);
}

bool TrustAccount::withdraw(double amount) {
    if (amount >= ( (balance*20)/100 )) {
        return false;
    }

    if (amount <= 0) {
        return false;
    }

    if (withdraw_yearly_limit > 0) {
        if (Account::withdraw(amount)){
            withdraw_yearly_limit -= 1;
            return true;
        }
    } 
    return false;
}

std::ostream &operator<<(std::ostream &os, const TrustAccount &account) {
    os << "[Trust_Account: " << account.name << ": "<< account.balance << ", " << account.int_rate << "%]";
    return os;
}