
#include "PackedVec.h"
#include <iostream>
#include <algorithm>

int main() {
    PackedVector<int, 5> vec; 

    std::cout << "empty: " << vec.empty() << "\n";

    //vec[0] = 31; // макс
    //vec[1] = 10;
    
    //vec.reserve(15);

    //vec[15] = 15;
    //vec.at(14) = 14;
    //vec1 = vec;

    for (int i = 0; i < 14; ++i) {
        vec.push_back(i);
    }
    
    for (const auto item : vec) {
        std::cout << item << " ";
    }
    std::cout << "\n";

    //vec.reserve(20);

    // vec.push_back(15);
    // std::cout << "push_back: vec[15] = " << vec.at(15) << "\n";
    //std::cout << "push_back: vec[31] = " <<  vec.at(20) << "\n"; 
    std::cout << "size = " <<  vec.size() << "\n";

    std::reverse(vec.begin(), vec.end());
    std::cout << "reverse: ";
    for (const auto item : vec) {
        std::cout << item << " ";
    }
    std::cout << "\n";

    std::sort(vec.begin(), vec.end());
    std::cout << "sort: ";
    for (const auto item : vec) {
        std::cout << item << " ";
    }
    std::cout << "\n";

    vec.reserve(20);
    std::cout << "reserve: ";
    for (const auto item : vec) {
        std::cout << item << " ";
    }
    std::cout << "\n";

    vec.insert(1, 15);
    std::cout << "insert vec[1] = 15: ";
    for (auto x : vec) std::cout << x << " "; 
    std::cout << "\n";
    std::cout << "size: " << vec.size() << " | cap: " << vec.capacity() << "\n";

    vec.erase(2);
    std::cout << "erase vec2[2]: ";
    for (auto x : vec) std::cout << x << " ";
    std::cout << "\n";

    vec.shrink_to_fit();
    std::cout << "shrink size: " << vec.size() << " | cap: " << vec.capacity() << "\n";

    return 0;
}