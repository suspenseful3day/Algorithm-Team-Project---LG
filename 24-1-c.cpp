#include <iostream>
#include <vector>
#include <cstring>
#include <algorithm>

using namespace std;

const int MAXK = 800;
const int MAXN = 400;

vector<int> adjTime[MAXK + 1]; // 시간 j -> 찍을 수 있는 돌고래들
int matchDolphin[MAXN + 1];    // 돌고래 i를 찍는 시간 j
int visitedTime[MAXK + 1];     // DFS 방문 체크
int dfsToken = 1;

// u: 시간(왼쪽 정점)
bool dfs(int u) {
    visitedTime[u] = dfsToken;
    for (int dolphin : adjTime[u]) {
        int matchedTime = matchDolphin[dolphin];
        if (matchedTime == 0 ||
            (visitedTime[matchedTime] != dfsToken && dfs(matchedTime))) {
            matchDolphin[dolphin] = u;
            return true;
        }
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    cin >> N >> K;

    // 입력: N x K 행렬
    for (int i = 1; i <= N; i++) {
        for (int j = 1; j <= K; j++) {
            int x;
            cin >> x;
            if (x == 1) {
                // 시간 j에 돌고래 i를 찍을 수 있다
                adjTime[j].push_back(i);
            }
        }
    }

    int ans = 0;
    vector<int> pickedTimes; // 내림차순으로 유지되는 촬영 시각들

    // 시간 K부터 2까지 내려가며 시도
    for (int t = K; t >= 2; t--) {
        bool ok = true;

        // 이 시간을 하나 더 선택한다고 가정하면
        // 총 ans + 1마리를 찍는 셈이므로
        // 스케줄 가능 조건 2k <= t_k (변형된 형태)를 확인
        for (int j = 0; j < (int)pickedTimes.size(); j++) {
            if (2 * (ans + 1 - j) > pickedTimes[j]) {
                ok = false;
                break;
            }
        }
        if (!ok) break; // 앞으로 더 작은 시간들도 사용 불가

        // 이제 실제로 t 시각을 새로운 촬영 시각으로 쓸 수 있는지
        // (아직 안 찍힌 돌고래 하나와 매칭 가능한지) 확인
        dfsToken++;
        if (dfs(t)) {
            ans++;
            pickedTimes.push_back(t); // 내림차순 상태 유지됨 (t는 항상 가장 작음)
        }
    }

    cout << ans << "\n";
    return 0;
}
