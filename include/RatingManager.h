#pragma once
#include <string>
#include <vector>
#include "Rating.h"
#include "BaseManager.h"

class RatingManager : public BaseManager {
private:
    std::vector<Rating> ratings;

public:
    void addRating(const Rating& rating);
    void printAll() const;
    int  size() const override;
    bool loadFromFile(const std::string& path, const std::string& path2 = "") override;
    bool saveToFile(const std::string& path, const std::string& path2 = "") const override;

    std::vector<Rating> findByUser(int userId) const;
    std::vector<int> getAllUserIds() const;
};

