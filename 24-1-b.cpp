#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    vector<ll> results;
    results.reserve(T);

    while (T--) {
        int N;
        ll K;
        cin >> N >> K;

        vector<int> C(N + 1);
        vector<ll> W(N + 1);
        for (int i = 1; i <= N; ++i) cin >> C[i];
        for (int i = 1; i <= N; ++i) cin >> W[i];

        vector<ll> count(N + 1, 0), diff(N + 1, 0);
        for (int i = 1; i <= N; ++i) {
            count[i] = count[i - 1];
            diff[i] = diff[i - 1];
            if (C[i] == 1) {
                count[i] += 1;
                diff[i] += W[i];
            }
            else {
                count[i] -= 1;
                diff[i] -= W[i];
            }
        }

        vector<pair<ll, ll>> a;
        a.reserve(N + 1);
        for (int i = 0; i <= N; ++i) {
            a.push_back({ count[i], diff[i] });
        }

        sort(a.begin(), a.end(), [](const auto& x, const auto& y) {
            if (x.first != y.first) return x.first < y.first;
            return x.second < y.second;
            });

        ll ans = 0;
        int i = 0;
        int size = N + 1;

        while (i < size) {
            int j = i + 1;
            while (j < size && a[j].first == a[i].first) ++j;

            int r = i;
            for (int l = i; l < j; ++l) {
                while (r < j && a[r].second - a[l].second <= K) {
                    ++r;
                }
                ans += (r - l - 1);
            }

            i = j;
        }

        results.push_back(ans);
    }

    for (ll x : results) {
        cout << x << "\n";
    }

    return 0;
}
