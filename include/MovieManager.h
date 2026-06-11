#pragma once
#include <string>
#include <vector>
#include <map>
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
    const Movie* findById(int id) const;
    void   sortByRating();
    void   printAll() const;
    int    size() const override;
    std::vector<Movie> filterByGenre(const std::string& genre) const;
    double getAverageRating() const;
    std::map<std::string, double> getAverageRatingByGenre() const;
    std::vector<Movie> getTopN(int n) const;
    bool loadFromFile(const std::string& moviePath,
                      const std::string& ratingPath = "") override;
    bool saveToFile(const std::string& moviePath,
                    const std::string& ratingPath = "") const override;

    bool addRatingEntry(int userId, int movieId, double score);
    void printRatingsByMovie(int movieId, const UserManager& userMgr) const;
};
