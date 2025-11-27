#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdint>
#include <limits>
using namespace std;
using ll = long long;

const ll INF = (1LL << 60);

string solve_one(int N, const string& S, bool maximize) {
    int M = 2 * N;                 // 전체 길이
    // 1-based 인덱싱을 위해 앞에 공백 하나 추가
    string T = " " + S;

    // DP 배열 및 부모 정보
    vector<vector<ll>> dp(M + 1, vector<ll>(N + 1));
    vector<vector<int>> prevA(M + 1, vector<int>(N + 1, -1));
    vector<vector<char>> choice(M + 1, vector<char>(N + 1, '?'));

    // 초기화
    for (int i = 0; i <= M; ++i) {
        for (int a = 0; a <= N; ++a) {
            dp[i][a] = maximize ? -INF : INF;
        }
    }
    dp[0][0] = 0;

    for (int i = 1; i <= M; ++i) {
        for (int a_prev = 0; a_prev <= min(i - 1, N); ++a_prev) {
            if (maximize) {
                if (dp[i - 1][a_prev] == -INF) continue;
            }
            else {
                if (dp[i - 1][a_prev] == INF) continue;
            }

            auto relax = [&](char c) {
                int a = a_prev + (c == 'A' ? 1 : 0);
                if (a < 0 || a > N) return;
                int b = i - a;
                if (b < 0 || b > N) return;

                ll add = 0;
                if (i < M) {
                    ll P = a;        // A의 개수
                    ll Q = i - a;    // B의 개수
                    add = P * (N - P) + Q * (N - Q);
                }
                ll cand = dp[i - 1][a_prev] + add;

                if (maximize) {
                    if (cand > dp[i][a]) {
                        dp[i][a] = cand;
                        prevA[i][a] = a_prev;
                        choice[i][a] = c;
                    }
                }
                else {
                    if (cand < dp[i][a]) {
                        dp[i][a] = cand;
                        prevA[i][a] = a_prev;
                        choice[i][a] = c;
                    }
                }
                };

            if (T[i] == 'A') {
                relax('A');
            }
            else if (T[i] == 'B') {
                relax('B');
            }
            else { // 'X'
                relax('A');
                relax('B');
            }
        }
    }

    // 역추적
    string res(M, 'A');
    int a = N;
    for (int i = M; i >= 1; --i) {
        char c = choice[i][a];
        res[i - 1] = c;
        a = prevA[i][a];
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    string S;
    if (!(cin >> N)) return 0;
    cin >> S;

    string minStr = solve_one(N, S, false);
    string maxStr = solve_one(N, S, true);

    cout << minStr << '\n';
    cout << maxStr << '\n';
    return 0;
}
