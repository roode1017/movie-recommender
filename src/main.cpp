#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <exception>
#include <iomanip>
#include <map>
#include "Movie.h"
#include "User.h"
#include "MovieManager.h"
#include "UserManager.h"
#include "RatingManager.h"
#include "Recommender.h"

// ── 입력 헬퍼 ───────────────────────────────────────────────

// 정수 입력 검증 (cin.fail() + clear + ignore 패턴)
int getValidInt(const std::string& prompt) {
    int val;
    while (true) {
        std::cout << prompt;
        std::cin >> val;
        if (!std::cin.fail()) {
            std::cin.ignore(1000, '\n');
            return val;
        }
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cout << "  숫자를 입력하세요.\n";
    }
}

// 실수 입력 검증
double getValidDouble(const std::string& prompt) {
    double val;
    while (true) {
        std::cout << prompt;
        std::cin >> val;
        if (!std::cin.fail()) {
            std::cin.ignore(1000, '\n');
            return val;
        }
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cout << "  숫자를 입력하세요.\n";
    }
}

// 한 줄 문자열 입력
std::string getLine(const std::string& prompt) {
    std::string s;
    std::cout << prompt;
    std::getline(std::cin, s);
    return s;
}

// ── 메뉴 함수 ────────────────────────────────────────────────

// 1. 영화 추가
void menuAddMovie(MovieManager& mgr) {
    std::cout << "\n-- 영화 추가 --\n";
    std::string title = getLine("  제목: ");
    if (title.empty()) { std::cout << "  제목을 입력해야 합니다.\n"; return; }
    std::string genre = getLine("  장르: ");
    if (genre.empty()) { std::cout << "  장르를 입력해야 합니다.\n"; return; }
    int year = getValidInt("  개봉 연도 (1888~2100): ");
    if (year < 1888 || year > 2100) { std::cout << "  유효하지 않은 연도입니다.\n"; return; }
    int id = mgr.size() + 1;
    mgr.addMovie(Movie(id, title, genre, year));
    std::cout << "  영화가 추가되었습니다.\n";
}

// 2. 제목으로 영화 검색
void menuFindMovie(MovieManager& mgr) {
    std::cout << "\n-- 영화 검색 --\n";
    std::string title = getLine("  검색할 제목: ");
    if (title.empty()) { std::cout << "  제목을 입력해야 합니다.\n"; return; }
    Movie* found = mgr.findByTitle(title);
    if (found)
        std::cout << "  찾았습니다: " << *found << "\n";
    else
        std::cout << "  \"" << title << "\" 을(를) 찾을 수 없습니다.\n";
}

// 3. 전체 영화 출력
void menuPrintAll(MovieManager& mgr) {
    std::cout << "\n-- 전체 영화 목록 (" << mgr.size() << "편) --\n";
    mgr.printAll();
}

// 4. 평점순 정렬 출력 (내부 순서를 바꾸지 않고 복사본을 정렬하여 출력)
void menuSortAndPrint(MovieManager& mgr) {
    std::cout << "\n-- 평점순 정렬 (낮은 → 높은) --\n";
    if (mgr.size() == 0) { std::cout << "  (등록된 영화가 없습니다)\n"; return; }
    // sortByRating()은 내부 벡터를 영구 변경하므로 직접 호출하지 않고
    // 영화 목록 복사본을 lambda로 정렬하여 출력한다
    std::vector<int> ids;
    ids.reserve(mgr.size());
    for (int i = 1; i <= mgr.size(); ++i) {
        const Movie* m = mgr.findById(i);
        if (m) ids.push_back(i);
    }
    std::sort(ids.begin(), ids.end(), [&mgr](int a, int b) {
        const Movie* ma = mgr.findById(a);
        const Movie* mb = mgr.findById(b);
        return (ma && mb) ? *ma < *mb : false;
    });
    for (int id : ids) {
        const Movie* m = mgr.findById(id);
        if (m) std::cout << "  " << *m << "\n";
    }
}

// 5. 장르로 영화 필터링
void menuFilterByGenre(const MovieManager& mgr) {
    std::cout << "\n-- 장르 필터 --\n";
    std::string genre = getLine("  장르: ");
    if (genre.empty()) { std::cout << "  장르를 입력해야 합니다.\n"; return; }

    std::vector<Movie> result = mgr.filterByGenre(genre);
    if (result.empty()) {
        std::cout << "  해당 장르의 영화가 없습니다.\n";
        return;
    }

    std::cout << "  [" << genre << "] 영화 목록:\n";
    for (const Movie& movie : result) {
        std::cout << "  " << movie << "\n";
    }
}

// 6. 사용자 추가
void menuAddUser(UserManager& umgr) {
    std::cout << "\n-- 사용자 추가 --\n";
    std::string name = getLine("  이름: ");
    if (name.empty()) { std::cout << "  이름을 입력해야 합니다.\n"; return; }
    std::string email = getLine("  이메일: ");
    if (email.empty()) { std::cout << "  이메일을 입력해야 합니다.\n"; return; }
    int id = umgr.size() + 1;
    umgr.addUser(User(id, name, email));
    std::cout << "  사용자가 추가되었습니다.\n";
}

// 7. 전체 사용자 출력
void menuPrintUsers(UserManager& umgr) {
    std::cout << "\n-- 전체 사용자 목록 (" << umgr.size() << "명) --\n";
    umgr.printAll();
}

// 8. 평점 입력 (MovieManager + RatingManager 동기화)
void menuAddRating(MovieManager& mmgr, UserManager& umgr, RatingManager& rmgr) {
    std::cout << "\n-- 평점 입력 --\n";
    if (umgr.size() == 0) { std::cout << "  등록된 사용자가 없습니다. 먼저 사용자를 추가하세요.\n"; return; }
    if (mmgr.size() == 0) { std::cout << "  등록된 영화가 없습니다. 먼저 영화를 추가하세요.\n"; return; }

    std::cout << "[ 사용자 목록 ]\n";
    umgr.printAll();
    int userId = getValidInt("  사용자 ID: ");
    if (!umgr.findById(userId)) { std::cout << "  해당 ID의 사용자를 찾을 수 없습니다.\n"; return; }

    std::cout << "[ 영화 목록 ]\n";
    mmgr.printAll();
    int movieId = getValidInt("  영화 ID: ");
    if (!mmgr.findById(movieId)) { std::cout << "  해당 ID의 영화를 찾을 수 없습니다.\n"; return; }

    double score;
    while (true) {
        score = getValidDouble("  평점 (0.0 ~ 5.0): ");
        if (score >= 0.0 && score <= 5.0) break;
        std::cout << "  0.0 ~ 5.0 사이의 값을 입력하세요.\n";
    }

    // MovieManager 내부 평균 평점 갱신 + RatingManager에 동기화 저장
    mmgr.addRatingEntry(userId, movieId, score);
    rmgr.addRating(Rating(userId, movieId, score));
    std::cout << "  평점이 입력되었습니다.\n";
}

// 9. 영화별 평점 보기
void menuRatingsByMovie(MovieManager& mmgr, UserManager& umgr) {
    std::cout << "\n-- 영화별 평점 보기 --\n";
    if (mmgr.size() == 0) { std::cout << "  등록된 영화가 없습니다.\n"; return; }
    mmgr.printAll();
    int movieId = getValidInt("  영화 ID: ");
    mmgr.printRatingsByMovie(movieId, umgr);
}

// 10. 사용자 기반 영화 추천 (Week 11 핵심 기능)
void menuRecommendForUser(MovieManager& mmgr, UserManager& umgr,
                          RatingManager& rmgr) {
    std::cout << "\n-- 사용자 기반 영화 추천 --\n";
    if (umgr.size() == 0) { std::cout << "  등록된 사용자가 없습니다.\n"; return; }
    if (rmgr.size() == 0) { std::cout << "  등록된 평점이 없습니다. 먼저 평점을 입력하세요.\n"; return; }

    std::cout << "[ 사용자 목록 ]\n";
    umgr.printAll();
    int userId = getValidInt("  추천받을 사용자 ID: ");
    if (!umgr.findById(userId)) { std::cout << "  해당 ID의 사용자를 찾을 수 없습니다.\n"; return; }

    int topN = getValidInt("  추천받을 영화 개수: ");
    if (topN <= 0) { std::cout << "  1 이상의 숫자를 입력하세요.\n"; return; }

    std::string genre = getLine("  장르 제한 (전체 추천은 Enter): ");

    Recommender recommender(mmgr, rmgr);
    std::vector<Movie> result = recommender.recommend(userId, topN, genre);

    if (result.empty()) {
        std::cout << "  추천 가능한 영화가 없습니다.\n";
        return;
    }

    const User* u = umgr.findById(userId);
    std::cout << "  [" << (u ? u->getName() : "사용자") << "] 님을 위한 추천 영화:\n";
    for (size_t i = 0; i < result.size(); ++i) {
        std::cout << "    " << i + 1 << ". "
                  << result[i].getTitle()
                  << " (" << result[i].getGenre() << ", "
                  << result[i].getReleaseYear() << "년) "
                  << "★" << result[i].getAverageRating() << "\n";
    }
}

// 11. 통계 메뉴
void menuStatistics(const MovieManager& mgr) {
    while (true) {
        std::cout << "\n=== 통계 메뉴 ===\n"
                  << "  1. 전체 평균 평점\n"
                  << "  2. 장르별 평균 평점\n"
                  << "  3. Top N 영화\n"
                  << "  0. 돌아가기\n"
                  << "선택 > ";

        int choice = getValidInt("");
        try {
            switch (choice) {
                case 1:
                {
                    double average = mgr.getAverageRating();
                    std::cout << "  전체 평균 평점: "
                              << std::fixed << std::setprecision(2)
                              << average << "\n";
                    break;
                }
                case 2: {
                    std::map<std::string, double> byGenre = mgr.getAverageRatingByGenre();
                    if (byGenre.empty()) {
                        std::cout << "  통계로 볼 영화가 없습니다.\n";
                        break;
                    }
                    for (const auto& entry : byGenre) {
                        std::cout << "  " << entry.first << ": "
                                  << std::fixed << std::setprecision(2)
                                  << entry.second << "\n";
                    }
                    break;
                }
                case 3: {
                    int n = getValidInt("  출력할 개수: ");
                    std::vector<Movie> topMovies = mgr.getTopN(n);
                    if (topMovies.empty()) {
                        std::cout << "  출력할 영화가 없습니다.\n";
                        break;
                    }
                    for (size_t i = 0; i < topMovies.size(); ++i) {
                        std::cout << "  " << i + 1 << ". "
                                  << topMovies[i].getTitle()
                                  << " (" << topMovies[i].getGenre() << ", "
                                  << topMovies[i].getReleaseYear() << "년) "
                                  << "★" << topMovies[i].getAverageRating() << "\n";
                    }
                    break;
                }
                case 0:
                    return;
                default:
                    std::cout << "  0~3 사이의 번호를 선택하세요.\n";
            }
        } catch (const std::exception& e) {
            std::cerr << "  오류: " << e.what() << "\n";
        }
    }
}

// ── main ─────────────────────────────────────────────────────

int main() {
    MovieManager  movieMgr;
    UserManager   userMgr;
    RatingManager ratingMgr;

    // CSV 파일 로드 (없으면 기본 샘플 데이터 사용)
    bool moviesLoaded  = movieMgr.loadFromFile("data/movies.csv", "data/ratings.csv");
    bool usersLoaded   = userMgr.loadFromFile("data/users.csv");
    bool ratingsLoaded = ratingMgr.loadFromFile("data/ratings.csv");

    if (!moviesLoaded) {
        movieMgr.addMovie(Movie(1, "Inception",    "Sci-Fi",   2010));
        movieMgr.addMovie(Movie(2, "Parasite",     "Thriller", 2019));
        movieMgr.addMovie(Movie(3, "Interstellar", "Sci-Fi",   2014));
        movieMgr.addRatingEntry(1, 1, 4.8);
        movieMgr.addRatingEntry(2, 1, 4.5);
        movieMgr.addRatingEntry(1, 2, 5.0);
        movieMgr.addRatingEntry(2, 3, 4.0);
    }
    if (!usersLoaded) {
        userMgr.addUser(User(1, "Alice", "alice@example.com"));
        userMgr.addUser(User(2, "Bob",   "bob@example.com"));
    }
    if (!ratingsLoaded) {
        ratingMgr.addRating(Rating(1, 1, 4.8));
        ratingMgr.addRating(Rating(2, 1, 4.5));
        ratingMgr.addRating(Rating(1, 2, 5.0));
        ratingMgr.addRating(Rating(2, 3, 4.0));
    }

    int choice;
    do {
        std::cout << "\n=== Movie Recommender ===\n"
                  << "\n[ 영화 ]\n"
                  << "  1. 영화 추가\n"
                  << "  2. 제목으로 검색\n"
                  << "  3. 전체 목록 출력\n"
                  << "  4. 평점순 정렬 출력\n"
                  << "  5. 장르 필터\n"
                  << "\n[ 사용자 ]\n"
                  << "  6. 사용자 추가\n"
                  << "  7. 사용자 목록 출력\n"
                  << "\n[ 평점 ]\n"
                  << "  8. 평점 입력\n"
                  << "  9. 영화별 평점 보기\n"
                  << "\n[ 추천 ]\n"
                  << " 10. 사용자 기반 영화 추천\n"
                  << "\n[ 통계 ]\n"
                  << " 11. 통계 메뉴\n"
                  << "\n  0. 종료\n"
                  << "선택 > ";

        choice = getValidInt("");

        switch (choice) {
            case 1: menuAddMovie(movieMgr);                              break;
            case 2: menuFindMovie(movieMgr);                             break;
            case 3: menuPrintAll(movieMgr);                              break;
            case 4: menuSortAndPrint(movieMgr);                          break;
            case 5: menuFilterByGenre(movieMgr);                         break;
            case 6: menuAddUser(userMgr);                                break;
            case 7: menuPrintUsers(userMgr);                             break;
            case 8: menuAddRating(movieMgr, userMgr, ratingMgr);         break;
            case 9: menuRatingsByMovie(movieMgr, userMgr);               break;
            case 10: menuRecommendForUser(movieMgr, userMgr, ratingMgr); break;
            case 11: menuStatistics(movieMgr);                           break;
            case 0: std::cout << "종료합니다.\n";                        break;
            default: std::cout << "  0~11 사이의 번호를 선택하세요.\n";
        }
    } while (choice != 0);

    // 종료 전 CSV 저장
    movieMgr.saveToFile("data/movies.csv", "data/ratings.csv");
    userMgr.saveToFile("data/users.csv");
    ratingMgr.saveToFile("data/ratings.csv");

    return 0;
}
