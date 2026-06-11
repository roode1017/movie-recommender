#pragma once
#include <string>
#include <vector>
#include <utility>
#include "MovieManager.h"
#include "RatingManager.h"

class Recommender {
private:
    const MovieManager& movieMgr;
    const RatingManager& ratingMgr;

public:
    // 생성자: MovieManager와 RatingManager의 참조를 전달받아 참조 멤버 변수 초기화
    Recommender(const MovieManager& mmgr, const RatingManager& rmgr);

    // 유사도 계산 (두 사용자의 평점 목록 비교)
    int calculateSimilarity(const std::vector<Rating>& ratingsA, const std::vector<Rating>& ratingsB) const;

    // 유사 사용자 찾기 (K명) -> 반환값은 {유사도, userId} 쌍의 벡터
    std::vector<std::pair<int, int>> findSimilarUsers(int userId, int k) const;

    // 영화 추천 (상위 N개)
    std::vector<Movie> recommend(int userId, int n = 5, const std::string& genre = "") const;
};
