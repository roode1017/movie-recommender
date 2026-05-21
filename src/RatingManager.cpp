#include "RatingManager.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <algorithm>


void RatingManager::addRating(const Rating& rating) {
    ratings.push_back(rating);
}

void RatingManager::printAll() const {
    if (ratings.empty()) {
        std::cout << "  (등록된 평점이 없습니다)\n";
        return;
    }
    for (const Rating& rating : ratings) {
        rating.display();
    }
}

int RatingManager::size() const {
    return static_cast<int>(ratings.size());
}

bool RatingManager::loadFromFile(const std::string& path, const std::string& path2) {
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "Error: " << path << " 열 수 없습니다.\n";
        return false;
    }

    std::vector<Rating> loadedRatings;
    std::string line;
    getline(file, line);
    while (getline(file, line)) {
        if (line.empty()) {
            continue;
        }

        std::stringstream ss(line);
        std::string userIdText;
        std::string movieIdText;
        std::string scoreText;

        getline(ss, userIdText, ',');
        getline(ss, movieIdText, ',');
        getline(ss, scoreText, ',');

        if (userIdText.empty() || movieIdText.empty() || scoreText.empty()) {
            continue;
        }

        loadedRatings.push_back(Rating(std::stoi(userIdText),
                                       std::stoi(movieIdText),
                                       std::stod(scoreText)));
    }
    file.close();

    ratings = loadedRatings;
    return true;
}

bool RatingManager::saveToFile(const std::string& path, const std::string& path2) const {
    std::ofstream file(path);
    if (!file.is_open()) {
        std::cerr << "Error: " << path << " 저장 실패\n";
        return false;
    }

    file << "userId,movieId,score\n";
    for (const Rating& rating : ratings) {
        file << rating.getUserId() << ","
             << rating.getMovieId() << ","
             << rating.getScore() << "\n";
    }
    file.close();

    return true;
}

std::vector<Rating> RatingManager::findByUser(int userId) const {
    std::vector<Rating> result;
    for (const Rating& r : ratings) {
        if (r.getUserId() == userId) {
            result.push_back(r);
        }
    }
    return result;
}

std::vector<int> RatingManager::getAllUserIds() const {
    std::vector<int> result;
    for (const Rating& r : ratings) {
        if (std::find(result.begin(), result.end(), r.getUserId()) == result.end()) {
            result.push_back(r.getUserId());
        }
    }
    return result;
}

