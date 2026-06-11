#include "MovieManager.h"
#include "Timer.h"
#include "UserManager.h"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <iterator>
#include <map>
#include <numeric>
#include <stdexcept>
#include <sstream>

void MovieManager::addMovie(const Movie& movie) {
    movies.push_back(movie);
}

Movie* MovieManager::findByTitle(const std::string& title) {
    for (Movie& m : movies) {
        if (m.getTitle() == title)
            return &m;
    }
    return nullptr;
}

Movie* MovieManager::findById(int id) {
    for (Movie& m : movies) {
        if (m.getId() == id)
            return &m;
    }
    return nullptr;
}

const Movie* MovieManager::findById(int id) const {
    for (const Movie& m : movies) {
        if (m.getId() == id)
            return &m;
    }
    return nullptr;
}

void MovieManager::sortByRating() {
    Timer timer("MovieManager::sortByRating");
    std::sort(movies.begin(), movies.end());
}

void MovieManager::printAll() const {
    Timer timer("MovieManager::printAll");
    if (movies.empty()) {
        std::cout << "  (등록된 영화가 없습니다)\n";
        return;
    }
    for (const Movie& m : movies)
        std::cout << "  " << m << "\n";
}

int MovieManager::size() const {
    return static_cast<int>(movies.size());
}

std::vector<Movie> MovieManager::filterByGenre(const std::string& genre) const {
    Timer timer("MovieManager::filterByGenre");
    std::vector<Movie> result;
    std::copy_if(movies.begin(), movies.end(),
                 std::back_inserter(result),
                 [&genre](const Movie& movie) {
                     return movie.getGenre() == genre;
                 });
    return result;
}

double MovieManager::getAverageRating() const {
    Timer timer("MovieManager::getAverageRating");
    if (movies.empty()) {
        throw std::runtime_error("영화 데이터가 없습니다.");
    }

    double sum = std::accumulate(movies.begin(), movies.end(), 0.0,
                                 [](double acc, const Movie& movie) {
                                     return acc + movie.getAverageRating();
                                 });
    return sum / movies.size();
}

std::map<std::string, double> MovieManager::getAverageRatingByGenre() const {
    Timer timer("MovieManager::getAverageRatingByGenre");
    std::map<std::string, double> sumByGenre;
    std::map<std::string, int> countByGenre;

    for (const Movie& movie : movies) {
        sumByGenre[movie.getGenre()] += movie.getAverageRating();
        countByGenre[movie.getGenre()]++;
    }

    std::map<std::string, double> avgByGenre;
    for (const auto& entry : sumByGenre) {
        const std::string& genre = entry.first;
        avgByGenre[genre] = entry.second / countByGenre[genre];
    }
    return avgByGenre;
}

std::vector<Movie> MovieManager::getTopN(int n) const {
    Timer timer("MovieManager::getTopN");
    if (n <= 0) {
        return {};
    }

    std::vector<Movie> sorted = movies;
    if (n > static_cast<int>(sorted.size())) {
        n = static_cast<int>(sorted.size());
    }

    std::partial_sort(sorted.begin(), sorted.begin() + n, sorted.end(),
                      [](const Movie& a, const Movie& b) {
                          if (a.getAverageRating() != b.getAverageRating()) {
                              return a.getAverageRating() > b.getAverageRating();
                          }
                          return a.getTitle() < b.getTitle();
                      });
    return std::vector<Movie>(sorted.begin(), sorted.begin() + n);
}

bool MovieManager::loadFromFile(const std::string& moviePath,
                                const std::string& ratingPath) {
    Timer timer("MovieManager::loadFromFile");
    std::ifstream movieFile(moviePath);
    if (!movieFile.is_open()) {
        std::cerr << "Error: " << moviePath << " 열 수 없습니다.\n";
        return false;
    }

    std::vector<Movie> loadedMovies;
    std::string line;
    getline(movieFile, line);
    while (getline(movieFile, line)) {
        if (line.empty()) {
            continue;
        }

        std::stringstream ss(line);
        std::string idText;
        std::string title;
        std::string genre;
        std::string yearText;

        getline(ss, idText, ',');
        getline(ss, title, ',');
        getline(ss, genre, ',');
        getline(ss, yearText, ',');

        if (idText.empty() || title.empty() || genre.empty() || yearText.empty()) {
            continue;
        }

        loadedMovies.push_back(Movie(std::stoi(idText), title, genre, std::stoi(yearText)));
    }
    movieFile.close();

    movies = loadedMovies;
    ratings.clear();

    std::ifstream ratingFile(ratingPath);
    if (!ratingFile.is_open()) {
        std::cerr << "Error: " << ratingPath << " 열 수 없습니다.\n";
        return true;
    }

    getline(ratingFile, line);
    while (getline(ratingFile, line)) {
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

        addRatingEntry(std::stoi(userIdText), std::stoi(movieIdText), std::stod(scoreText));
    }
    ratingFile.close();

    return true;
}

bool MovieManager::saveToFile(const std::string& moviePath,
                              const std::string& ratingPath) const {
    std::ofstream movieFile(moviePath);
    if (!movieFile.is_open()) {
        std::cerr << "Error: " << moviePath << " 저장 실패\n";
        return false;
    }

    movieFile << "id,title,genre,releaseYear\n";
    for (const Movie& movie : movies) {
        movieFile << movie.getId() << ","
                  << movie.getTitle() << ","
                  << movie.getGenre() << ","
                  << movie.getReleaseYear() << "\n";
    }
    movieFile.close();

    std::ofstream ratingFile(ratingPath);
    if (!ratingFile.is_open()) {
        std::cerr << "Error: " << ratingPath << " 저장 실패\n";
        return false;
    }

    ratingFile << "userId,movieId,score\n";
    for (const Rating& rating : ratings) {
        ratingFile << rating.getUserId() << ","
                   << rating.getMovieId() << ","
                   << rating.getScore() << "\n";
    }
    ratingFile.close();

    return true;
}

bool MovieManager::addRatingEntry(int userId, int movieId, double score) {
    for (Movie& m : movies) {
        if (m.getId() == movieId) {
            m.addRating(score);
            ratings.push_back(Rating(userId, movieId, score));
            return true;
        }
    }
    return false;
}

void MovieManager::printRatingsByMovie(int movieId, const UserManager& userMgr) const {
    std::string movieTitle;
    for (const Movie& m : movies) {
        if (m.getId() == movieId) {
            movieTitle = m.getTitle();
            break;
        }
    }
    if (movieTitle.empty()) {
        std::cout << "  해당 ID의 영화를 찾을 수 없습니다.\n";
        return;
    }
    std::cout << "  [" << movieTitle << "] 평점 목록:\n";
    bool found = false;
    for (const Rating& r : ratings) {
        if (r.getMovieId() == movieId) {
            const User* u = userMgr.findById(r.getUserId());
            std::string name = u ? u->getName() : "알 수 없음";
            std::cout << "  " << name << " : " << r.getScore() << "점\n";
            found = true;
        }
    }
    if (!found)
        std::cout << "  (등록된 평점이 없습니다)\n";
}
