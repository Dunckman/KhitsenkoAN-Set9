#include <iostream>
#include <string>
#include <vector>
#include <map>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s = "";
    if (!std::getline(std::cin, s)) {
        return 0;
    }

    std::map<std::string, int> dict;
    for (int i = 0; i < 128; i++) {
        std::string ch = "";
        ch += static_cast<char>(i);
        dict[ch] = i;
    }

    std::string current_string = "";
    std::vector<int> result;
    int dict_size = 128;

    for (char c : s) {
        std::string temp = current_string + c;
        
        if (dict.find(temp) != dict.end()) {
            current_string = temp;
        } else {
            result.push_back(dict[current_string]);
            dict[temp] = dict_size;
            dict_size++;
            current_string = c;
        }
    }

    if (!current_string.empty()) {
        result.push_back(dict[current_string]);
    }

    std::cout << result.size() << "\n";
    
    for (int code : result) {
        std::cout << code << " ";
    }
    
    std::cout << "\n";

    return 0;
}