#pragma once
#include <string>
#include <vector>
#include "User.h"
#include "BaseManager.h"

class UserManager : public BaseManager {
private:
    std::vector<User> users;

public:
    void        addUser(const User& user);
    User*       findByName(const std::string& name);
    const User* findById(int id) const;
    void        printAll() const;
    int         size() const override;
    bool        loadFromFile(const std::string& path, const std::string& path2 = "") override;
    bool        saveToFile(const std::string& path, const std::string& path2 = "") const override;
};
