#pragma once
#include <string>
#include <vector>
#include "Movie.h"
#include "Rating.h"

class UserManager;

class MovieManager {
private:
    std::vector<Movie>  movies;
    std::vector<Rating> ratings;

public:
    void   addMovie(const Movie& movie);
    Movie* findByTitle(const std::string& title);
    Movie* findById(int id);
    void   sortByRating();
    void   printAll() const;
    int    size() const;
    // std::vector<Movie> recommend(int movieId, int topN) const; // Removed movie-to-movie recommendation which is incompatible with user similarity
    bool loadFromFile(const std::string& moviePath,
                      const std::string& ratingPath);
    bool saveToFile(const std::string& moviePath,
                    const std::string& ratingPath) const;

    bool addRatingEntry(int userId, int movieId, double score);
    void printRatingsByMovie(int movieId, const UserManager& userMgr) const;
};
