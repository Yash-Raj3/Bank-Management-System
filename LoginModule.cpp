#include "LoginModule.h"

#include <iostream>

#include "Utility.h"

LoginModule::LoginModule(BankData& bankData) : bank(bankData) {}

User* LoginModule::loginStaff() {
    Utility::printHeader("STAFF LOGIN");
    String userId = Utility::readNonEmptyLine("User ID: ");
    String password = Utility::readLine("Password: ");
    User* user = bank.userTable.find(userId);
    if (user == nullptr) {
        Utility::printError("Invalid user ID or password.");
        return nullptr;
    }
    if (user->isLocked) {
        Utility::printError("This user is locked. Ask an administrator to reset the password.");
        return nullptr;
    }
    if (user->passwordHash != Utility::hashSecret(password)) {
        ++user->failedLoginAttempts;
        bank.auditLog.record(userId, "Failed login attempt");
        if (user->role != UserRole::Administrator && user->failedLoginAttempts >= MAXIMUM_PIN_ATTEMPTS) {
            user->isLocked = true;
            bank.auditLog.record(userId, "User locked after too many wrong passwords");
            Utility::printError("Too many wrong attempts. This user is now locked.");
        } else {
            Utility::printError("Invalid user ID or password.");
        }
        return nullptr;
    }
    user->failedLoginAttempts = 0;
    Utility::printSuccess("Welcome, " + userId + "!");
    return user;
}

Account* LoginModule::loginCustomer() {
    Utility::printHeader("CUSTOMER LOGIN");
    int accountNumber = Utility::readIntInRange("Account number: ", 1, 999999999);
    String enteredPin = Utility::readLine("PIN: ");
    Account* account = bank.findAccount(accountNumber);
    if (account == nullptr) {
        Utility::printError("Invalid account number or PIN.");
        return nullptr;
    }
    switch (account->status) {
        case AccountStatus::Pending:
            Utility::printWarning("This account is still waiting for administrator approval.");
            return nullptr;
        case AccountStatus::Frozen:
            Utility::printError("This account is frozen. Please contact the bank.");
            return nullptr;
        case AccountStatus::Locked:
            Utility::printError("This account is locked after wrong PIN attempts. Please contact the bank.");
            return nullptr;
        case AccountStatus::Closed:
            Utility::printError("This account has been closed.");
            return nullptr;
        case AccountStatus::Active:
            break;
    }
    String actorName = "customer:" + String::fromInteger(accountNumber);
    if (account->pinHash != Utility::hashSecret(enteredPin)) {
        ++account->failedPinAttempts;
        bank.auditLog.record(actorName, "Failed PIN attempt");
        if (account->failedPinAttempts >= MAXIMUM_PIN_ATTEMPTS) {
            account->status = AccountStatus::Locked;
            bank.auditLog.record(actorName, "Account locked after too many wrong PINs");
            Utility::printError("Too many wrong attempts. The account is now locked.");
        } else {
            Utility::printError("Invalid account number or PIN. Attempts left: " +
                               String::fromInteger(MAXIMUM_PIN_ATTEMPTS - account->failedPinAttempts));
        }
        return nullptr;
    }
    account->failedPinAttempts = 0;
    return account;
}
