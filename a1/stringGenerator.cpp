#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <algorithm>

class StringGenerator {
private:
    std::string alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#%:;^&*()-";
    std::mt19937 rng;

    std::string generateRandomString() {
        std::uniform_int_distribution<int> lenDist(10, 200);
        std::uniform_int_distribution<int> charDist(0, 73);
        
        int length = lenDist(rng);
        std::string result = "";
        
        for (int i = 0; i < length; i++) {
            result += alphabet[charDist(rng)];
        }
        
        return result;
    }

public:
    StringGenerator() {
        std::random_device rd;
        rng.seed(rd());
    }

    std::vector<std::string> generateRandom(int size) {
        std::vector<std::string> res;
        
        for (int i = 0; i < size; i++) {
            res.push_back(generateRandomString());
        }
        
        return res;
    }

    std::vector<std::string> generateReverseSorted(int size) {
        std::vector<std::string> res = generateRandom(size);
        std::sort(res.rbegin(), res.rend());
        
        return res;
    }

    std::vector<std::string> generateAlmostSorted(int size, int swapCount) {
        std::vector<std::string> res = generateRandom(size);
        std::sort(res.begin(), res.end());
        
        std::uniform_int_distribution<int> idxDist(0, size - 1);
        
        for (int i = 0; i < swapCount; i++) {
            int idx1 = idxDist(rng);
            int idx2 = idxDist(rng);
            std::swap(res[idx1], res[idx2]);
        }
        
        return res;
    }

    std::vector<std::string> generateWithPrefix(int size, std::string prefix) {
        std::vector<std::string> res;
        
        for (int i = 0; i < size; i++) {
            std::string suffix = generateRandomString();
            std::string fullString = prefix + suffix;
            
            if (fullString.length() > 200) {
                fullString = fullString.substr(0, 200);
            }
            
            res.push_back(fullString);
        }
        
        return res;
    }
};

// int main() {
//     StringGenerator generator;
//
//     int maxSize = 3000;
//
//     std::vector<std::string> randomArray = generator.generateRandom(maxSize);
//     std::vector<std::string> reverseArray = generator.generateReverseSorted(maxSize);
//     std::vector<std::string> almostSortedArray = generator.generateAlmostSorted(maxSize, 150);
//     std::vector<std::string> prefixArray = generator.generateWithPrefix(maxSize, "TestPrefix_");
//
//     std::cout << randomArray[0] << "\n";
//     std::cout << reverseArray[0] << "\n";
//
//     return 0;
// }