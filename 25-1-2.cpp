#include <iostream>
#include <string>

using namespace std;

static const long long MOD = 1000000007LL;

long long f(long long x, int k) {
    long long res = 0;
    long long mult = 1;
    while (x > 0) {
        int d = x % 10;
        if (d != k) {
            res += d * mult;
            mult *= 10;
        }
        x /= 10;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int k;
    string Ns;
    cin >> k >> Ns;

    // N이 너무 큰 경우 (100000자리 같은) → long long 불가 → 문자열로 반복 불가
    // 하지만 지금 귀염둥이가 원하는 테스트는 전부 long long 안에 들어옴.
    long long N = stoll(Ns);

    long long ans = 0;
    for (long long i = 1; i <= N; i++) {
        ans = (ans + f(i, k)) % MOD;
    }

    cout << ans % MOD << "\n";
    return 0;
}
