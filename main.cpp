

#include <iostream>
#include <vector>
#include <list>
#include <functional>
#include <cstddef>
#include <stdexcept>

template <
    typename T,
    typename Hash = std::hash<T>
>
class HashSet {
private:
    using Element = T;
    using Bucket = std::list<Element>;

    std::vector<Bucket> table;
    Hash hasher;
    size_t num_buckets;

    size_t getBucketIndex(const T& element) const {
        return hasher(element) % num_buckets;
    }

public:
    explicit HashSet(size_t initial_buckets = 101)
        : table(initial_buckets),
          num_buckets(initial_buckets) {
        if (num_buckets == 0) {
            throw std::invalid_argument(
                "Number of buckets cannot be zero"
            );
        }
    }

    bool contains(const T& element) const {
        size_t index = getBucketIndex(element);

        for (const auto& item : table[index]) {
            if (item == element) {
                return true;
            }
        }

        return false;
    }

    void insert(const T& element) {
        if (contains(element)) {
            return;
        }

        size_t index = getBucketIndex(element);
        table[index].push_back(element);
    }
    void remove(const T& element) {
        size_t index = getBucketIndex(element);

        for (auto it = table[index].begin();
             it != table[index].end(); ++it) {

            if (*it == element) {
                table[index].erase(it);
                return;
            }
        }
    }
};

int main() {
    HashSet<int> set;

    set.insert(10);
    set.insert(20);
    set.insert(30);
    set.insert(10);

    set.remove(20);

    std::cout << set.contains(10) << std::endl;
    std::cout << set.contains(20) << std::endl;
    std::cout << set.contains(30) << std::endl;

    return 0;
}
