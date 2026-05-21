#include <iostream>
#include <string>
#include <vector>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int k = 0;
    if (!(std::cin >> k)) {
        return 0;
    }

    if (k == 0) {
        return 0;
    }

    std::vector<std::string> dict;
    for (int i = 0; i < 128; i++) {
        std::string ch = "";
        ch += static_cast<char>(i);
        dict.push_back(ch);
    }

    int code = 0;
    std::cin >> code;
    
    std::string prev_string = dict[code];
    std::cout << prev_string;

    for (int i = 1; i < k; i++) {
        std::cin >> code;
        std::string current_string = "";
        
        if (code < dict.size()) {
            current_string = dict[code];
        } else {
            current_string = prev_string + prev_string[0];
        }
        
        std::cout << current_string;
        
        std::string new_dict_entry = prev_string + current_string[0];
        dict.push_back(new_dict_entry);
        
        prev_string = current_string;
    }
    
    std::cout << "\n";

    return 0;
}