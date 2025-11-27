#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdint>

using namespace std;

const long long MOD = 998244353;

// a^e mod
long long modpow(long long a, long long e) {
    long long r = 1;
    a %= MOD;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

// ctz32 (가장 낮은 1비트 위치 찾기) ? 표준 기반 직접 구현
int ctz32(int x) {
    int cnt = 0;
    while ((x & 1) == 0) {
        x >>= 1;
        cnt++;
    }
    return cnt;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int P;
    cin >> P;

    vector<long long> A(P), B(P);

    for (int pi = 0; pi < P; ++pi) {
        int N, M;
        cin >> N >> M;

        vector<int> S(N);
        for (int i = 0; i < N; ++i) cin >> S[i];

        vector<vector<int>> dep(N, vector<int>(N, 0));
        for (int i = 0; i < M; ++i) {
            int x, y;
            cin >> x >> y;
            --x; --y;
            dep[x][y] = 1;
        }

        // transitive closure
        for (int k = 0; k < N; ++k)
            for (int i = 0; i < N; ++i)
                if (dep[i][k])
                    for (int j = 0; j < N; ++j)
                        if (dep[k][j])
                            dep[i][j] = 1;

        // need[j] = j를 선택했을 때 반드시 포함해야 하는 서브태스크 집합(mask)
        vector<int> need(N);
        for (int j = 0; j < N; ++j) {
            int mask = (1 << j);
            for (int i = 0; i < N; ++i)
                if (dep[i][j]) mask |= (1 << i);
            need[j] = mask;
        }

        int FULL = (1 << N);
        vector<int> sumScore(FULL, 0);

        // 부분집합 점수 합 계산
        for (int mask = 1; mask < FULL; ++mask) {
            int lsb = mask & -mask;
            int idx = ctz32(lsb);
            sumScore[mask] = sumScore[mask ^ lsb] + S[idx];
        }

        long long Ai = 0, Bi = 0;

        // 유효한 부분집합 개수와 점수 합 계산
        for (int mask = 0; mask < FULL; ++mask) {
            bool ok = true;
            int tmp = mask;
            while (tmp && ok) {
                int lsb = tmp & -tmp;
                int idx = ctz32(lsb);
                if ((mask & need[idx]) != need[idx]) ok = false;
                tmp ^= lsb;
            }
            if (ok) {
                Ai++;
                Bi += sumScore[mask];
            }
        }

        A[pi] = Ai % MOD;
        B[pi] = Bi % MOD;
    }

    long long F1 = 1;
    for (int i = 0; i < P; ++i) {
        F1 = (F1 * A[i]) % MOD;
    }

    long long part = 0;
    for (int i = 0; i < P; ++i) {
        long long Ai = A[i];
        long long Bi = B[i];
        long long invAi = modpow(Ai, MOD - 2);
        part = (part + Bi % MOD * invAi) % MOD;
    }

    long long ans = F1 * part % MOD;
    cout << ans << "\n";

    return 0;
}
