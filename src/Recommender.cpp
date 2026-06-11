#include "Recommender.h"
#include "SimilarityCalculator.h"
#include "Timer.h"
#include <algorithm>
#include <set>
#include <map>
#include <iostream>

Recommender::Recommender(const MovieManager& mmgr, const RatingManager& rmgr)
    : movieMgr(mmgr), ratingMgr(rmgr) {}

int Recommender::calculateSimilarity(const std::vector<Rating>& ratingsA, const std::vector<Rating>& ratingsB) const {
    return SimilarityCalculator::calculate(ratingsA, ratingsB);
}

std::vector<std::pair<int, int>> Recommender::findSimilarUsers(int userId, int k) const {
    std::vector<std::pair<int, int>> similarities;
    std::vector<Rating> targetRatings = ratingMgr.findByUser(userId);

    // 에지 케이스: 대상 사용자의 평점이 0개인 경우
    if (targetRatings.empty() || k <= 0) {
        return similarities;
    }

    std::vector<int> allUsers = ratingMgr.getAllUserIds();
    for (int otherId : allUsers) {
        if (otherId == userId) {
            continue;
        }

        std::vector<Rating> otherRatings = ratingMgr.findByUser(otherId);
        int sim = calculateSimilarity(targetRatings, otherRatings);

        // 에지 케이스: 공통 영화가 0개여서 유사도가 -100인 경우 유사 사용자에서 배제
        if (sim != -100) {
            similarities.push_back({sim, otherId});
        }
    }

    // 유사도가 높은 순으로 내림차순 정렬
    std::sort(similarities.begin(), similarities.end(),
              [](const std::pair<int, int>& a, const std::pair<int, int>& b) {
                  return a.first > b.first;
              });

    // 상위 k명만 선택 (이웃 수가 k명 미만이면 있는 만큼만 사용 - 에지 케이스 처리)
    if (static_cast<int>(similarities.size()) > k) {
        similarities.resize(k);
    }

    return similarities;
}

std::vector<Movie> Recommender::recommend(int userId, int n, const std::string& genre) const {
    Timer timer("Recommender::recommend");
    std::vector<Movie> recommendedMovies;
    if (n <= 0) {
        return recommendedMovies;
    }

    std::vector<Rating> targetRatings = ratingMgr.findByUser(userId);

    // 에지 케이스: 대상 사용자의 평점이 0개인 경우 추천 불가
    if (targetRatings.empty()) {
        std::cout << "  [안내] 해당 사용자는 평점 기록이 없어 추천을 생성할 수 없습니다.\n";
        return recommendedMovies;
    }

    // 대상 사용자가 본 영화 ID 수집 (빠른 탐색을 위해 std::set 사용)
    std::set<int> myMovieIds;
    for (const Rating& r : targetRatings) {
        myMovieIds.insert(r.getMovieId());
    }

    // 유사한 취향의 이웃 K=3명 조회
    int k = 3;
    std::vector<std::pair<int, int>> similarUsers = findSimilarUsers(userId, k);

    // 에지 케이스: 유사한 이웃이 한 명도 없는 경우
    if (similarUsers.empty()) {
        std::cout << "  [안내] 유사한 성향을 가진 사용자를 찾을 수 없어 추천을 생성할 수 없습니다.\n";
        return recommendedMovies;
    }

    // 영화별 평점 누적 (방법 A: 단순 평균 방식 적용)
    std::map<int, double> movieScores;
    std::map<int, int> movieCounts;

    for (const auto& neighbor : similarUsers) {
        int neighborId = neighbor.second;
        std::vector<Rating> neighborRatings = ratingMgr.findByUser(neighborId);

        for (const Rating& r : neighborRatings) {
            int mId = r.getMovieId();
            // 대상 사용자가 아직 보지 않은 영화만 추천 후보로 등록
            if (myMovieIds.find(mId) == myMovieIds.end()) {
                const Movie* movie = movieMgr.findById(mId);
                if (!genre.empty() && (!movie || movie->getGenre() != genre)) {
                    continue;
                }
                movieScores[mId] += r.getScore();
                movieCounts[mId]++;
            }
        }
    }

    // 에지 케이스: 추천 후보 영화가 전혀 없는 경우
    if (movieScores.empty()) {
        std::cout << "  [안내] 추천 가능한 새로운 영화 후보가 없습니다.\n";
        return recommendedMovies;
    }

    // 평균 평점을 계산하고 정렬 후보 벡터로 변환
    // candidates: {평균 추천 점수, movieId}
    std::vector<std::pair<double, int>> candidates;
    for (const auto& pair : movieScores) {
        int mId = pair.first;
        double avgScore = pair.second / movieCounts[mId];
        candidates.push_back({avgScore, mId});
    }

    // 정렬 (1차 기준: 추천 점수 내림차순, 2차 기준: 영화의 평균 평점 내림차순, 3차 기준: 제목 사전순)
    std::sort(candidates.begin(), candidates.end(),
              [this](const std::pair<double, int>& a, const std::pair<double, int>& b) {
                  if (a.first != b.first) {
                      return a.first > b.first;
                  }
                  
                  const Movie* movieA = movieMgr.findById(a.second);
                  const Movie* movieB = movieMgr.findById(b.second);
                  
                  if (movieA && movieB) {
                      if (movieA->getAverageRating() != movieB->getAverageRating()) {
                          return movieA->getAverageRating() > movieB->getAverageRating();
                      }
                      return movieA->getTitle() < movieB->getTitle();
                  }
                  return a.second < b.second;
              });

    // 상위 N개 영화 객체 수집 (후보 영화가 N개 미만이면 있는 만큼만 반환 - 에지 케이스 처리)
    for (const auto& candidate : candidates) {
        if (static_cast<int>(recommendedMovies.size()) >= n) {
            break;
        }

        const Movie* m = movieMgr.findById(candidate.second);
        if (m) {
            recommendedMovies.push_back(*m);
        }
    }

    return recommendedMovies;
}
