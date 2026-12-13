#include <iostream>
#include <string>
#include <map>

bool isIsomorphic(const std::string& s, const std::string& t) {
    if (s.size() != t.size()) {
        return false;
    }

    std::map<char, char> mapST;
    std::map<char, char> mapTS;

    for (size_t i = 0; i < s.size(); i++) {
        char a = s[i];
        char b = t[i];

        if (mapST.count(a) && mapST[a] != b) {
            return false;
        }

        if (mapTS.count(b) && mapTS[b] != a) {
            return false;
        }

        mapST[a] = b;
        mapTS[b] = a;
    }

    return true;
}

int main() {
    std::cout << isIsomorphic("egg", "add") << '\n';
    std::cout << isIsomorphic("foo", "bar") << '\n';
    std::cout << isIsomorphic("paper", "title") << '\n';

    return 0;
}