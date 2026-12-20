
#include <iostream>
#include <vector>
#include <map>
#include <algorithm>
#include <cstddef>

std::vector<int> topKFrequent(const std::vector<int>& nums, int k) {
    std::map<int, int> frequency;

    for (int num : nums) {
        frequency[num]++;
    }

    std::vector<std::pair<int, int>> elements;

    for (const auto& pair : frequency) {
        elements.push_back(pair);
    }

    std::sort(elements.begin(), elements.end(),
        [](const auto& a, const auto& b) {
            return a.second > b.second;
        });

    std::vector<int> result;

    for (size_t i = 0; i < static_cast<size_t>(k) && i < elements.size(); i++) {
        result.push_back(elements[i].first);
    }

    return result;
}

int main() {
    std::vector<int> nums = {1, 1, 1, 2, 2, 3};

    auto result = topKFrequent(nums, 2);

    for (int num : result) {
        std::cout << num << " ";
    }

    std::cout << std::endl;
    return 0;
}
