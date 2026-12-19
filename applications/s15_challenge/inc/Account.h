#ifndef _ACCOUNT_H_
#define _ACCOUNT_H_
#include <ostream>
#include <string>

class Account {
    friend std::ostream &operator<<(std::ostream &os, const Account &account);
private:
    static constexpr const char *def_name = "Unnamed Account";
    static constexpr double def_balance = 0.0;
protected:
    std::string name;
    double balance;
public:
    Account(std::string name = def_name, double balance = def_balance);
    virtual bool deposit(double amount);
    virtual bool withdraw(double amount);
    const std::string &get_name() const;
    double get_balance() const;
    virtual ~Account();
};
#endif