#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdint>
#include <limits>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    if (!(cin >> N)) return 0;

    vector<long long> A(N);
    long long total = 0;
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
        total += A[i];
    }

    long long target = total / N;  // 각 방의 최종 인원 T

    long long prefix = 0;      // C_i = sum_{j=1}^i (target - A[j])
    long long maxPrefix = 0;   // C_i의 최댓값
    long long sumPrefix = 0;   // 모든 C_i의 합

    for (int i = 0; i < N; ++i) {
        prefix += (target - A[i]);
        if (prefix > maxPrefix) maxPrefix = prefix;
        sumPrefix += prefix;
    }

    long long answer = maxPrefix * (long long)N - sumPrefix;
    cout << answer << '\n';

    return 0;
}
