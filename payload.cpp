#include <algorithm>
#include <iomanip>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

struct Instrument {
    int weight;
    int volume;
    int value;
};

string describe(const Instrument& it) {
    return "(" + to_string(it.weight) + ", " + to_string(it.volume) + ", " +
           to_string(it.value) + ")";
}

void printTable(const vector<vector<int>>& dp, const string& title) {
    cout << title << "\n  w\\v";
    for (size_t v = 0; v < dp[0].size(); v++) {
        cout << " " << setw(3) << v;
    }
    cout << "\n";
    for (size_t w = 0; w < dp.size(); w++) {
        cout << "  " << setw(3) << w;
        for (int x : dp[w]) {
            cout << " " << setw(3) << x;
        }
        cout << "\n";
    }
    cout << "\n";
}

pair<int, vector<int>> bestPayload(const vector<Instrument>& items,
                                   int W, int V, bool show = false) {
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
        if (show) {
            printTable(dp, "dp after instrument " + to_string(i + 1) + " " +
                               describe(items[i]));
        }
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
        cout << "  " << i + 1 << ": " << describe(items[i]) << "\n";
    }
    cout << "Limits: W = " << W << ", V = " << V << "\n\n";

    auto [value, chosen] = bestPayload(items, W, V, true);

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
