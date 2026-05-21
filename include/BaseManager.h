#pragma once
#include <string>

class BaseManager {
public:
    virtual ~BaseManager() = default;

    // 디폴트 매개변수를 지정하여 1개 인자(User, Rating)와 2개 인자(Movie) 입출력을 모두 수용
    virtual bool loadFromFile(const std::string& path1, const std::string& path2 = "") = 0;
    virtual bool saveToFile(const std::string& path1, const std::string& path2 = "") const = 0;
    virtual int size() const = 0;
};
