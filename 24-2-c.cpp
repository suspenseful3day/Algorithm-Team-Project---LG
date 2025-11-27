#include <iostream>
#include <vector>
#include <bitset>
#include <algorithm>
#include <cstring>

using namespace std;

using ll = long long;

// N 최대 12 -> 칸 최대 144
const int MAXZ = 150;

struct City {
    ll val;                    // 도시 가치
    bitset<MAXZ> need;         // 이 도시를 위해 개발해야 할 0칸들
    int cost;                  // need에서 1의 개수 (최소 개발 개수)
};

int N;
int K;
int M[12][12];
ll Vv[12][12];

int zeroId[12][12];            // 해당 0칸의 인덱스 (도시에 쓰이는 0칸만)
vector<City> cities;
ll baseValue = 0;              // 이미 아무 개발 없이 도시인 칸들의 가치 합

ll bestValue = 0;              // 탐색으로 얻을 수 있는 최대 추가 가치
vector<ll> suffixSum;          // 뒤에서부터의 가치 합 (가지치기용)

void dfs(int idx, int usedK, const bitset<MAXZ>& usedMask, ll curValue) {
    if (curValue > bestValue) bestValue = curValue;
    if (idx == (int)cities.size()) return;

    // 가지치기 1: 남은 도시들 전부 다 써도 best 못 넘으면 종료
    if (curValue + suffixSum[idx] <= bestValue) return;

    const City& c = cities[idx];

    // 1) 이 도시를 선택하는 가지
    {
        bitset<MAXZ> extraBits = c.need & (~usedMask);
        int extra = (int)extraBits.count();
        if (usedK + extra <= K) {
            bitset<MAXZ> newMask = usedMask;
            newMask |= c.need;
            dfs(idx + 1, usedK + extra, newMask, curValue + c.val);
        }
    }

    // 2) 이 도시를 건너뛰는 가지
    dfs(idx + 1, usedK, usedMask, curValue);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> K;

    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            cin >> M[i][j];
        }
    }
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            cin >> Vv[i][j];
        }
    }

    // 도시에 쓰이는 0칸 마킹
    memset(zeroId, -1, sizeof(zeroId));
    bool usedZero[12][12] = { false };

    for (int i = 1; i < N - 1; ++i) {
        for (int j = 1; j < N - 1; ++j) {
            int di[5] = { 0, -1, 1, 0, 0 };
            int dj[5] = { 0, 0, 0, -1, 1 };
            for (int k = 0; k < 5; ++k) {
                int ni = i + di[k];
                int nj = j + dj[k];
                if (M[ni][nj] == 0) {
                    usedZero[ni][nj] = true;
                }
            }
        }
    }

    // 도시에 실제로 쓰이는 0칸만 인덱스 부여
    int Z = 0;
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            if (M[i][j] == 0 && usedZero[i][j]) {
                zeroId[i][j] = Z++;
            }
        }
    }

    if (K > Z) K = Z;

    // 도시 후보 생성
    for (int i = 1; i < N - 1; ++i) {
        for (int j = 1; j < N - 1; ++j) {
            ll val = Vv[i][j];
            if (val == 0) continue; // 가치 0인 도시는 생략

            int di[5] = { 0, -1, 1, 0, 0 };
            int dj[5] = { 0, 0, 0, -1, 1 };

            bitset<MAXZ> need;
            need.reset();
            bool possible = true;
            int cntCost = 0;

            for (int k = 0; k < 5; ++k) {
                int ni = i + di[k];
                int nj = j + dj[k];
                if (M[ni][nj] == 0) {
                    int id = zeroId[ni][nj];
                    if (id == -1) {
                        possible = false;
                        break;
                    }
                    if (!need.test(id)) {
                        need.set(id);
                        cntCost++;
                    }
                }
            }

            if (!possible) continue;

            if (cntCost == 0) {
                baseValue += val;
            }
            else {
                if (cntCost <= K) {
                    City c;
                    c.val = val;
                    c.need = need;
                    c.cost = cntCost;
                    cities.push_back(c);
                }
            }
        }
    }

    if (cities.empty()) {
        cout << baseValue << "\n";
        return 0;
    }

    sort(cities.begin(), cities.end(), [](const City& a, const City& b) {
        if (a.val != b.val) return a.val > b.val;
        return a.cost < b.cost;
        });

    suffixSum.assign(cities.size() + 1, 0);
    for (int i = (int)cities.size() - 1; i >= 0; --i) {
        suffixSum[i] = suffixSum[i + 1] + cities[i].val;
    }

    bitset<MAXZ> initMask;
    initMask.reset();
    bestValue = 0;

    dfs(0, 0, initMask, 0LL);

    cout << (baseValue + bestValue) << "\n";
    return 0;
}
