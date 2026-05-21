#pragma once
#include <string>
#include <vector>
#include "Movie.h"
#include "Rating.h"
#include "BaseManager.h"

class UserManager;

class MovieManager : public BaseManager {
private:
    std::vector<Movie>  movies;
    std::vector<Rating> ratings;

public:
    void   addMovie(const Movie& movie);
    Movie* findByTitle(const std::string& title);
    Movie* findById(int id);
    const Movie* findById(int id) const; // Added const overload for Recommender
    void   sortByRating();
    void   printAll() const;
    int    size() const override;
    // std::vector<Movie> recommend(int movieId, int topN) const; // Removed movie-to-movie recommendation which is incompatible with user similarity
    bool loadFromFile(const std::string& moviePath,
                      const std::string& ratingPath = "") override;
    bool saveToFile(const std::string& moviePath,
                    const std::string& ratingPath = "") const override;

    bool addRatingEntry(int userId, int movieId, double score);
    void printRatingsByMovie(int movieId, const UserManager& userMgr) const;
};

