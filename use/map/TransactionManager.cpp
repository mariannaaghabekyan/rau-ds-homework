
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>

class Transaction {
public:
    std::string category;
    double amount;
    int timestamp;

    Transaction(const std::string& c, double a, int t)
        : category(c), amount(a), timestamp(t) {}

    bool operator<(const Transaction& other) const {
        return timestamp < other.timestamp;
    }
};

class TransactionManager {
private:
    std::map<std::string, std::set<Transaction>> transactions;

public:
    void addTransaction(const Transaction& t) {
        transactions[t.category].insert(t);
    }

    double getTotalByCategory(const std::string& category) const {
        auto it = transactions.find(category);

        if (it == transactions.end()) {
            return 0.0;
        }

        double total = 0.0;

        for (const Transaction& t : it->second) {
            total += t.amount;
        }

        return total;
    }

    double getTotalByCategoryInTimeRange(
        const std::string& category, int start, int end) const {

        auto it = transactions.find(category);

        if (it == transactions.end()) {
            return 0.0;
        }

        double total = 0.0;

        for (const Transaction& t : it->second) {
            if (t.timestamp >= start && t.timestamp <= end) {
                total += t.amount;
            }
        }

        return total;
    }

    std::vector<std::string> getAllCategories() const {
        std::vector<std::string> result;

        for (const auto& pair : transactions) {
            result.push_back(pair.first);
        }

        return result;
    }
};

int main() {
    TransactionManager manager;

    manager.addTransaction(Transaction("Food", 50.0, 1000));
    manager.addTransaction(Transaction("Transport", 20.0, 1001));
    manager.addTransaction(Transaction("Food", 30.0, 1002));
    manager.addTransaction(Transaction("Food", 25.0, 1500));

    std::cout << "Food total: "
              << manager.getTotalByCategory("Food") << '\n';

    std::cout << "Food in range: "
              << manager.getTotalByCategoryInTimeRange("Food", 1000, 1002)
              << '\n';

    std::cout << "Categories: ";

    for (const std::string& category : manager.getAllCategories()) {
        std::cout << category << " ";
    }

    std::cout << '\n';

    return 0;
}
