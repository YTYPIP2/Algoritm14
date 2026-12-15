#include <algorithm>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;

struct Item {
    int weight, value;
};

int best(const vector<Item>& items, int n, int capacity, vector<vector<int>>& memo) {
    if (n == 0)
        return 0;
    int& answer = memo[n][capacity];
    if (answer == -1) {
        // сравниваем два решения
        answer = best(items, n - 1, capacity, memo);
        const auto& item = items[n - 1];
        if (item.weight <= capacity)
            answer = max(answer, item.value + best(items, n - 1, capacity - item.weight, memo));
    }
    return answer;
}

// читаем символы целиком
vector<string> letters(const string& text) {
    vector<string> result;
    for (size_t i = 0; i < text.size();) {
        auto lead = static_cast<unsigned char>(text[i]);
        size_t length = lead < 128 ? 1 : lead >= 194 && lead <= 223 ? 2 :
                        lead >= 224 && lead <= 239 ? 3 : lead >= 240 && lead <= 244 ? 4 : 0;
        if (length == 0 || i + length > text.size())
            throw invalid_argument("UTF-8");
        for (size_t j = 1; j < length; ++j)
            if ((static_cast<unsigned char>(text[i + j]) & 0xC0) != 0x80)
                throw invalid_argument("UTF-8");
        result.push_back(text.substr(i, length));
        i += length;
    }
    return result;
}

void showLcs(const vector<string>& a, const vector<string>& b) {
    vector<vector<int>> dp(a.size() + 1, vector<int>(b.size() + 1));
    for (size_t i = 1; i <= a.size(); ++i)
        for (size_t j = 1; j <= b.size(); ++j)
            dp[i][j] = a[i - 1] == b[j - 1] ? dp[i - 1][j - 1] + 1
                                             : max(dp[i - 1][j], dp[i][j - 1]);
    // восстанавливаем ответ с конца
    vector<string> result;
    size_t i = a.size(), j = b.size();
    while (i > 0 && j > 0) {
        if (a[i - 1] == b[j - 1]) {
            result.push_back(a[--i]);
            --j;
        } else if (dp[i - 1][j] >= dp[i][j - 1])
            --i;
        else
            --j;
    }
    cout << "LCS " << result.size() << ':';
    for (auto it = result.rbegin(); it != result.rend(); ++it)
        cout << (it == result.rbegin() ? " " : "") << *it;
    cout << "\nLCS DP:\n";
    for (size_t row = 0; row <= min(a.size(), size_t{8}); ++row) {
        for (size_t col = 0; col <= min(b.size(), size_t{8}); ++col)
            cout << (col == 0 ? "" : " ") << dp[row][col];
        cout << '\n';
    }
}

int main() {
    try {
        int n, capacity;
        if (!(cin >> n >> capacity) || n < 0 || n > 100 || capacity < 0 || capacity > 1000)
            throw invalid_argument("Size");
        vector<Item> items(n);
        for (auto& item : items)
            if (!(cin >> item.weight >> item.value) || item.weight < 1 || item.value < 0 || item.value > 1000000)
                throw invalid_argument("Item");

        vector<vector<int>> memo(n + 1, vector<int>(capacity + 1, -1));
        cout << "Value: " << best(items, n, capacity, memo) << '\n';
        vector<int> chosen;
        int remaining = capacity;
        for (int i = n; i > 0; --i)
            if (best(items, i, remaining, memo) != best(items, i - 1, remaining, memo)) {
                chosen.push_back(i);
                remaining -= items[i - 1].weight;
            }
        cout << "Items:";
        for (auto it = chosen.rbegin(); it != chosen.rend(); ++it)
            cout << ' ' << *it;
        cout << "\nKnapsack DP:\n";
        for (int i = 0; i <= min(n, 6); ++i) {
            for (int c = 0; c <= min(capacity, 12); ++c)
                cout << (c == 0 ? "" : " ") << best(items, i, c, memo);
            cout << '\n';
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        string a, b;
        if (!getline(cin, a) || !getline(cin, b) || a.size() > 1000 || b.size() > 1000)
            throw invalid_argument("Text");
        showLcs(letters(a), letters(b));
    } catch (const exception& error) {
        cerr << error.what() << '\n';
        return 1;
    }
}
