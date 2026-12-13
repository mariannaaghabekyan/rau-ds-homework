#include <iostream>
#include <string>
#include <map>
#include <cstddef>

int firstUniqueChar(const std::string& s) {
    std::map<char, int> frequency;

    for (char c : s) {
        frequency[c]++;
    }

    for (size_t i = 0; i < s.size(); i++) {
        if (frequency[s[i]] == 1) {
            return i;
        }
    }

    return -1;
}

int main() {
    std::string s = "leetcode";
    std::cout << firstUniqueChar(s) << '\n';

    std::string s2 = "loveleetcode";
    std::cout << firstUniqueChar(s2) << '\n';

    return 0;
}