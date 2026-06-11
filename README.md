# Movie Recommender

사용자 평점 데이터를 바탕으로 비슷한 취향의 사용자를 찾고, 아직 보지 않은 영화를 추천하는 C++ 콘솔 프로그램입니다.

## Build

```bash
make
```

`Makefile`은 C++17과 `-O2` 최적화 옵션을 사용합니다.

## Run

```bash
./main
```

프로그램은 `data/movies.csv`, `data/users.csv`, `data/ratings.csv`를 읽고 종료 시 다시 저장합니다.

## Main Features

- 영화와 사용자 추가
- 제목 검색과 전체 영화 출력
- 영화별 평점 등록 및 조회
- 사용자 기반 영화 추천
- 장르 필터
- 전체 평균 평점, 장르별 평균 평점, Top N 영화 통계
- `Timer` 클래스를 이용한 주요 함수 실행 시간 측정

## Class Structure

- `Movie`: 영화 ID, 제목, 장르, 개봉 연도, 평점 평균 관리
- `User`: 사용자 ID, 이름, 이메일 관리
- `Rating`: 사용자별 영화 평점 데이터
- `MovieManager`: 영화/평점 파일 I/O, 장르 필터, 통계 기능
- `UserManager`: 사용자 파일 I/O와 조회
- `RatingManager`: 평점 파일 I/O와 사용자별 평점 조회
- `SimilarityCalculator`: 두 사용자의 공통 영화 평점 기반 유사도 계산
- `Recommender`: 유사 사용자 기반 추천 생성
- `Timer`: RAII 방식으로 함수 실행 시간 출력

## M4 Extensions

- `MovieManager::filterByGenre()`로 원하는 장르만 조회합니다.
- `Recommender::recommend()`는 선택 장르를 받아 추천 후보를 제한할 수 있습니다.
- `MovieManager::getAverageRating()`, `getAverageRatingByGenre()`, `getTopN()`으로 발표용 통계를 제공합니다.
- 컨테이너 순회는 `const&`를 사용하고, 필터와 통계에는 STL 알고리즘을 활용했습니다.

## Author

student
