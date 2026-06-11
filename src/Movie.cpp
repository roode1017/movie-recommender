#include "Movie.h"
#include <iostream>

Movie::Movie()
    : id(0), releaseYear(0),
      totalRating(0.0), ratingCount(0) {}

Movie::Movie(int id, const std::string& title,
             const std::string& genre, int year)
    : id(id), title(title), genre(genre),
      releaseYear(year),
      totalRating(0.0), ratingCount(0) {}

int                Movie::getId()          const { return id; }
const std::string& Movie::getTitle()       const { return title; }
const std::string& Movie::getGenre()       const { return genre; }
int                Movie::getReleaseYear() const { return releaseYear; }
int                Movie::getRatingCount() const { return ratingCount; }

double Movie::getAverageRating() const {
    if (ratingCount == 0) return 0.0;
    return totalRating / ratingCount;
}

void Movie::addRating(double r) {
    if (r < 0.0 || r > 5.0) return;
    totalRating += r;
    ratingCount++;
}

void Movie::display() const {
    std::cout << id << ". " << title
              << " (" << releaseYear << ")"
              << "  장르: " << genre
              << "  평점: " << getAverageRating()
              << " (" << ratingCount << "건)"
              << std::endl;
}

bool Movie::operator==(const Movie& other) const {
    return title == other.title && releaseYear == other.releaseYear;
}

bool Movie::operator!=(const Movie& other) const {
    return !(*this == other);
}

bool Movie::operator<(const Movie& other) const {
    if (getAverageRating() != other.getAverageRating())
        return getAverageRating() < other.getAverageRating();
    return title < other.title;
}

std::ostream& operator<<(std::ostream& os, const Movie& m) {
    os << m.id << ". [" << m.title << "] "
       << m.releaseYear
       << " ★" << m.getAverageRating();
    return os;
}
