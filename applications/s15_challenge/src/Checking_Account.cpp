#include "Checking_Account.h"

CheckingAccount::CheckingAccount(std::string name, double balance, double fee_rate)
    :Account{name, balance}, fee_rate{fee_rate} {
}

bool CheckingAccount::withdraw(double amount) {
    if (amount <= 0) {
        return false;
    }
    if (amount > (balance - fee_rate)) {
        return false;
    }
    balance = balance - fee_rate;
    return Account::withdraw(amount);
}

std::ostream &operator<<(std::ostream &os, const CheckingAccount &account) {
    os << "[Checking_Account: " << account.name << ": "<< account.balance << ", " << account.fee_rate << "$]";
    return os;
}