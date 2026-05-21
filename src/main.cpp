#include <iostream>
#include <vector>
#include "MovieManager.h"
#include "UserManager.h"
#include "RatingManager.h"
#include "Recommender.h"

int main() {
    std::cout << "================================================\n";
    std::cout << "         영화 추천 시스템 M3 테스트 프로그램\n";
    std::cout << "================================================\n";

    // 1. 매니저 객체 생성
    MovieManager movieMgr;
    UserManager userMgr;
    RatingManager ratingMgr;

    // 2. CSV 파일로부터 데이터 로드 (BaseManager 다형성 인터페이스 연동)
    std::cout << "[데이터 로드 단계]\n";
    
    // BaseManager 포인터를 통한 다형성 입출력 검증
    BaseManager* bmMovie = &movieMgr;
    BaseManager* bmUser = &userMgr;
    BaseManager* bmRating = &ratingMgr;

    bool moviesLoaded = bmMovie->loadFromFile("data/movies.csv", "data/ratings.csv");
    bool usersLoaded = bmUser->loadFromFile("data/users.csv");
    bool ratingsLoaded = bmRating->loadFromFile("data/ratings.csv");

    if (moviesLoaded && usersLoaded && ratingsLoaded) {
        std::cout << "  CSV 데이터가 성공적으로 로드되었습니다.\n";
        std::cout << "  - 영화 수: " << bmMovie->size() << "편\n";
        std::cout << "  - 사용자 수: " << bmUser->size() << "명\n";
        std::cout << "  - 평점 수: " << bmRating->size() << "개\n";
    } else {
        std::cout << "  [Warning] CSV 파일을 로드할 수 없어 대체 하드코딩 데이터를 생성합니다.\n";
        
        // CSV 로드 실패 시 대체 샘플 데이터 생성
        movieMgr.addMovie(Movie(101, "인터스텔라", "Sci-Fi", 2014));
        movieMgr.addMovie(Movie(102, "기생충", "Thriller", 2019));
        movieMgr.addMovie(Movie(103, "아바타", "Sci-Fi", 2009));
        movieMgr.addMovie(Movie(105, "어벤져스", "Action", 2012));
        movieMgr.addMovie(Movie(106, "노트북", "Romance", 2004));

        userMgr.addUser(User(1, "Alice", "alice@example.com"));
        userMgr.addUser(User(2, "Bob", "bob@example.com"));
        userMgr.addUser(User(3, "Charlie", "charlie@example.com"));

        ratingMgr.addRating(Rating(1, 101, 5.0));
        ratingMgr.addRating(Rating(1, 102, 4.0));
        ratingMgr.addRating(Rating(1, 103, 3.0));

        ratingMgr.addRating(Rating(2, 101, 5.0));
        ratingMgr.addRating(Rating(2, 102, 5.0));
        ratingMgr.addRating(Rating(2, 105, 4.0));

        ratingMgr.addRating(Rating(3, 101, 1.0));
        ratingMgr.addRating(Rating(3, 102, 2.0));
        ratingMgr.addRating(Rating(3, 106, 5.0));
    }

    // 3. Recommender 객체 생성
    Recommender recommender(movieMgr, ratingMgr);

    // 4. PDF 19페이지 유사도 값 검증 (User1-2 = 19, User1-3 = 14)
    std::cout << "\n===== [검증 단계] PDF 19페이지 유사도 검증 =====\n";
    std::vector<Rating> verifyUser1 = {
        Rating(1, 101, 5.0),
        Rating(1, 102, 4.0),
        Rating(1, 103, 3.0)
    };
    std::vector<Rating> verifyUser2 = {
        Rating(2, 101, 5.0),
        Rating(2, 102, 5.0),
        Rating(2, 105, 4.0)
    };
    std::vector<Rating> verifyUser3 = {
        Rating(3, 101, 1.0),
        Rating(3, 102, 2.0),
        Rating(3, 106, 5.0)
    };

    int sim12 = recommender.calculateSimilarity(verifyUser1, verifyUser2);
    int sim13 = recommender.calculateSimilarity(verifyUser1, verifyUser3);

    std::cout << "  User 1 <-> User 2 유사도 (기대값: 19) -> 결과: " << sim12 << "\n";
    std::cout << "  User 1 <-> User 3 유사도 (기대값: 14) -> 결과: " << sim13 << "\n";
    
    if (sim12 == 19 && sim13 == 14) {
        std::cout << "  => 유사도 계산 검증 성공!\n";
    } else {
        std::cout << "  => [Error] 계산 결과가 기대값과 일치하지 않습니다.\n";
    }

    // 5. 로드된 실 데이터를 바탕으로 영화 추천 실행
    std::cout << "\n===== [추천 단계] 사용자 기반 협업 필터링 추천 =====\n";
    int testUserId = 1; // Alice
    const User* targetUser = userMgr.findById(testUserId);
    
    if (targetUser) {
        std::cout << "  추천 대상 사용자: " << targetUser->getName() << " (ID: " << testUserId << ")\n";
        
        // Alice(ID: 1)가 안 본 영화 중에서 이웃(Bob 등)들의 평점을 토대로 상위 2개 영화 추천
        std::vector<Movie> recommendations = recommender.recommend(testUserId, 2);
        
        if (recommendations.empty()) {
            std::cout << "  추천 영화 목록이 비어 있습니다.\n";
        } else {
            std::cout << "  추천 결과 (최대 2개):\n";
            for (size_t i = 0; i < recommendations.size(); ++i) {
                std::cout << "    " << i + 1 << ". " << recommendations[i].getTitle() 
                          << " (장르: " << recommendations[i].getGenre()
                          << ", 개봉년도: " << recommendations[i].getReleaseYear()
                          << ", 평균 평점: " << recommendations[i].getAverageRating() << ")\n";
            }
        }
    } else {
        std::cout << "  [Error] ID가 " << testUserId << "인 사용자를 찾을 수 없습니다.\n";
    }

    std::cout << "================================================\n";
    return 0;
}
