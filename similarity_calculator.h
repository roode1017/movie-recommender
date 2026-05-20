#pragma once
#include "movie.h"

class SimilarityCalculator {
public:
    static int calculate(const Movie& base, const Movie& candidate);
};
