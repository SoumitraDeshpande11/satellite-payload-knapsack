#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

using namespace std;

struct Instrument {
    int weight;
    int volume;
    int value;
};

pair<int, vector<int>> bestPayload(const vector<Instrument>& items,
                                   int W, int V) {
    vector<vector<int>> dp(W + 1, vector<int>(V + 1, 0));
    vector<vector<vector<bool>>> took;

    for (size_t i = 0; i < items.size(); i++) {
        auto [wt, vol, val] = items[i];
        vector<vector<bool>> t(W + 1, vector<bool>(V + 1, false));
        for (int w = W; w >= wt; w--) {
            for (int v = V; v >= vol; v--) {
                int withIt = dp[w - wt][v - vol] + val;
                if (withIt > dp[w][v]) {
                    dp[w][v] = withIt;
                    t[w][v] = true;
                }
            }
        }
        took.push_back(t);
    }

    vector<int> chosen;
    int w = W, v = V;
    for (int i = (int)items.size() - 1; i >= 0; i--) {
        if (took[i][w][v]) {
            chosen.push_back(i);
            w -= items[i].weight;
            v -= items[i].volume;
        }
    }
    reverse(chosen.begin(), chosen.end());

    return {dp[W][V], chosen};
}

int main() {
    vector<Instrument> items = {{2, 3, 10}, {3, 1, 8}, {4, 4, 15}};
    int W = 5, V = 5;

    cout << "Instruments (weight, volume, value):\n";
    for (size_t i = 0; i < items.size(); i++) {
        cout << "  " << i + 1 << ": (" << items[i].weight << ", " << items[i].volume << ", "
             << items[i].value << ")\n";
    }
    cout << "Limits: W = " << W << ", V = " << V << "\n\n";

    auto [value, chosen] = bestPayload(items, W, V);

    int totalW = 0, totalV = 0;
    for (int i : chosen) {
        totalW += items[i].weight;
        totalV += items[i].volume;
    }
    cout << "Best value: " << value << "\n";
    cout << "Take instruments: [";
    for (size_t k = 0; k < chosen.size(); k++) {
        cout << (k ? ", " : "") << chosen[k] + 1;
    }
    cout << "]\n";
    cout << "Uses weight " << totalW << "/" << W << ", volume " << totalV << "/" << V << "\n";
    return 0;
}
