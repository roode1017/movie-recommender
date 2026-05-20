#include "similarity_calculator.h"
#include <cstdlib>

int SimilarityCalculator::calculate(const Movie& base, const Movie& candidate) {
    int score = 0;

    if (base.getGenre() == candidate.getGenre()) {
        score += 100;
    }

    int yearDiff = std::abs(base.getReleaseYear() - candidate.getReleaseYear());
    if (yearDiff <= 5) {
        score += 30;
    } else if (yearDiff <= 10) {
        score += 15;
    }

    return score;
}
