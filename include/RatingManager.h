#pragma once
#include <string>
#include <vector>
#include "Rating.h"

class RatingManager {
private:
    std::vector<Rating> ratings;

public:
    void addRating(const Rating& rating);
    void printAll() const;
    int  size() const;
    bool loadFromFile(const std::string& path);
    bool saveToFile(const std::string& path) const;

    std::vector<Rating> findByUser(int userId) const;
    std::vector<int> getAllUserIds() const;
};

