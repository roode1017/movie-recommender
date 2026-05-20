#include "movie_manager.h"
#include "similarity_calculator.h"
#include "user_manager.h"
#include <algorithm>
#include <iostream>
#include <utility>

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

void MovieManager::sortByRating() {
    std::sort(movies.begin(), movies.end());
}

void MovieManager::printAll() const {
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

std::vector<Movie> MovieManager::recommend(int movieId, int topN) const {
    std::vector<Movie> result;
    if (topN <= 0) {
        return result;
    }

    const Movie* baseMovie = nullptr;
    for (const Movie& m : movies) {
        if (m.getId() == movieId) {
            baseMovie = &m;
            break;
        }
    }

    if (!baseMovie) {
        return result;
    }

    std::vector<std::pair<int, Movie>> candidates;
    for (const Movie& candidate : movies) {
        if (candidate.getId() == movieId) {
            continue;
        }
        int score = SimilarityCalculator::calculate(*baseMovie, candidate);
        candidates.push_back(std::make_pair(score, candidate));
    }

    std::sort(candidates.begin(), candidates.end(),
              [](const std::pair<int, Movie>& a,
                 const std::pair<int, Movie>& b) {
                  if (a.first != b.first) {
                      return a.first > b.first;
                  }
                  if (a.second.getAverageRating() != b.second.getAverageRating()) {
                      return a.second.getAverageRating() > b.second.getAverageRating();
                  }
                  return a.second.getTitle() < b.second.getTitle();
              });

    for (const std::pair<int, Movie>& item : candidates) {
        if (static_cast<int>(result.size()) >= topN) {
            break;
        }
        result.push_back(item.second);
    }

    return result;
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
