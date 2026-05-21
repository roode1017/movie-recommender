#include <iostream>
#include <vector>
#include "Rating.h"
#include "SimilarityCalculator.h"

int main() {
    std::cout << "[테스트 데이터 사용]\n";
    std::cout << "User 1: 인터스텔라(5), 기생충(4), 아바타(3)\n";
    std::cout << "User 2: 인터스텔라(5), 기생충(5), 어벤져스(4)\n";
    std::cout << "User 3: 인터스텔라(1), 기생충(2), 노트북(5)\n";

    // 영화 ID 매핑
    // 인터스텔라: 101, 기생충: 102, 아바타: 103, 어벤져스: 105, 노트북: 106
    std::vector<Rating> user1 = {
        Rating(1, 101, 5.0),
        Rating(1, 102, 4.0),
        Rating(1, 103, 3.0)
    };
    std::vector<Rating> user2 = {
        Rating(2, 101, 5.0),
        Rating(2, 102, 5.0),
        Rating(2, 105, 4.0)
    };
    std::vector<Rating> user3 = {
        Rating(3, 101, 1.0),
        Rating(3, 102, 2.0),
        Rating(3, 106, 5.0)
    };

    std::cout << "--- 유사도 계산 ---\n";
    int sim12 = SimilarityCalculator::calculate(user1, user2);
    int sim13 = SimilarityCalculator::calculate(user1, user3);

    std::cout << "User 1 <-> User 2 : " << sim12 << "\n";
    std::cout << "User 1 <-> User 3 : " << sim13 << "\n";

    int bestUser = -1;
    if (sim12 > sim13) {
        bestUser = 2;
    } else if (sim13 > sim12) {
        bestUser = 3;
    }

    if (bestUser != -1) {
        std::cout << "-> User 1과 가장 비슷한 사람: User " << bestUser << "\n";
    }

    return 0;
}
