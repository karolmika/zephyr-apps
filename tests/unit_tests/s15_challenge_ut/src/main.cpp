#include <zephyr/ztest.h>
#include <cstring>
#include <string>
#include <utility>
#include <iostream>
#include "Account.h"
#include "Savings_Account.h"
#include "Checking_Account.h"
#include "Trust_Account.h"

ZTEST(s15_challenge_test, test_account_constructor) {
    Account* karols_account = new Account{"Karol", 5000.00};
    zassert_true(karols_account->get_name() == "Karol", "Incorrect name");
    zassert_equal(karols_account->get_balance(), 5000.00, "Incorrect balance");
    delete karols_account;
}

ZTEST(s15_challenge_test, test_account_withdraw) {
    Account* karols_account = new Account{"Karol", 5000.00};
    karols_account->withdraw(1000.00);
    zassert_equal(karols_account->get_balance(), 4000.00, "Incorrect balance after withdraw");
    delete karols_account;
}

ZTEST(s15_challenge_test, test_checking_account_withdraw) {
    Account* karols_checking_account = new CheckingAccount{"Karol checking", 6000.00, 1.50};
    int res = karols_checking_account->withdraw(1000.00);
    zassert_true(res, "Withdraw failed");
    zassert_equal(karols_checking_account->get_balance(), 4998.50, "Incorrect balance after withdraw with $1,50 fee");
    delete karols_checking_account;
}

ZTEST(s15_challenge_test, test_savings_account_deposit) {
    Savings_Account* karols_saving_account = new Savings_Account{"Karol checking", 1000.00, 5.0};
    int res = karols_saving_account->deposit(1000.00);
    zassert_true(res, "Deposit failed");
    zassert_equal(karols_saving_account->get_balance(), 2050.00, "Incorrect balance after deposit with intrest rate of 10%");
    delete karols_saving_account;
}

/* Any depostit of `$5000.00` or more will receive a `$50.00` bonus deposited to the account.*/
ZTEST(s15_challenge_test, test_trust_account_deposit) {
    Savings_Account* karol_trust_account = new TrustAccount("Karol trust account", 1000.00, 20);
    zassert_true(karol_trust_account->deposit(5000.00), "Deposit to trust account failed.");
    double account_balance = karol_trust_account->get_balance();
    zassert_equal(account_balance, 7050.00, "Incorrect balance after deposit to trust account.");
}

/* The trust account withdrawal should only allow 3 withdrawals per year .*/
ZTEST(s15_challenge_test, test_trust_account_withdraw_limit) {
    TrustAccount* karol_trust_account = new TrustAccount("Karol Trust Account", 0.0, 5);
    zassert_true(karol_trust_account->deposit(4000.00), "Deposit to trust account failed.");
    int limit = 3;
    for (int i=0; i<limit; i++) {
        zassert_true(karol_trust_account->withdraw(100.00), "Withdraw should pass");
    }
    zassert_equal(karol_trust_account->get_balance(), 3900, "Balans after 3 withdraws is incorrect.");
    zassert_false(karol_trust_account->withdraw(100), "Withdraw should failed");
}

/* The trust account withdrawal must be less than `20%` of the account balance*/
ZTEST(s15_challenge_test, test_trust_account_withdraw_amount_limit) {
    TrustAccount* karol_trust_account = new TrustAccount("Karol Trust Account", 0.0, 5);
    zassert_true(karol_trust_account->deposit(1000.00), "Deposit to trust account failed.");
    zassert_false(karol_trust_account->withdraw(500), "Withdraw should failed - limit is 20 percent.");
}

ZTEST(s15_challenge_test, test_trust_account_withdraw_equals_amount_limit) {
    TrustAccount* karol_trust_account = new TrustAccount("Karol Trust Account", 0.0, 5);
    zassert_true(karol_trust_account->deposit(1000.00), "Deposit to trust account failed.");
    zassert_false(karol_trust_account->withdraw(210), "Withdraw equal 20 percent limit is not allowed.");
}

ZTEST_SUITE(s15_challenge_test, NULL, NULL, NULL, NULL, NULL);