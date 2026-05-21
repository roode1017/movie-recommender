#include "UserManager.h"
#include <fstream>
#include <iostream>
#include <sstream>

void UserManager::addUser(const User& user) {
    users.push_back(user);
}

User* UserManager::findByName(const std::string& name) {
    for (User& u : users) {
        if (u.getName() == name)
            return &u;
    }
    return nullptr;
}

const User* UserManager::findById(int id) const {
    for (const User& u : users) {
        if (u.getId() == id)
            return &u;
    }
    return nullptr;
}

void UserManager::printAll() const {
    if (users.empty()) {
        std::cout << "  (등록된 사용자가 없습니다)\n";
        return;
    }
    for (const User& u : users)
        std::cout << "  " << u << "\n";
}

int UserManager::size() const {
    return static_cast<int>(users.size());
}

bool UserManager::loadFromFile(const std::string& path, const std::string& path2) {
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "Error: " << path << " 열 수 없습니다.\n";
        return false;
    }

    std::vector<User> loadedUsers;
    std::string line;
    getline(file, line);
    while (getline(file, line)) {
        if (line.empty()) {
            continue;
        }

        std::stringstream ss(line);
        std::string idText;
        std::string name;
        std::string email;

        getline(ss, idText, ',');
        getline(ss, name, ',');
        getline(ss, email, ',');

        if (idText.empty() || name.empty() || email.empty()) {
            continue;
        }

        loadedUsers.push_back(User(std::stoi(idText), name, email));
    }
    file.close();

    users = loadedUsers;
    return true;
}

bool UserManager::saveToFile(const std::string& path, const std::string& path2) const {
    std::ofstream file(path);
    if (!file.is_open()) {
        std::cerr << "Error: " << path << " 저장 실패\n";
        return false;
    }

    file << "id,name,email\n";
    for (const User& user : users) {
        file << user.getId() << ","
             << user.getName() << ","
             << user.getEmail() << "\n";
    }
    file.close();

    return true;
}
