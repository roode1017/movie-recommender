#pragma once
#include <string>
#include <vector>
#include "User.h"

class UserManager {
private:
    std::vector<User> users;

public:
    void        addUser(const User& user);
    User*       findByName(const std::string& name);
    const User* findById(int id) const;
    void        printAll() const;
    int         size() const;
    bool        loadUsersFromFile(const std::string& path);
    bool        saveUsersToFile(const std::string& path) const;
};
