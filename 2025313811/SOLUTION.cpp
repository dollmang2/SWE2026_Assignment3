#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M, K;
    cin >> N >> M >> K;

    vector<vector<int>> grid(N, vector<int>(M));
    for (int i = 0; i < N; i++)
        for (int j = 0; j < M; j++)
            cin >> grid[i][j];


    vector<vector<int>> height(N, vector<int>(M, 0));
    for (int j = 0; j < M; j++) {
        for (int i = 0; i < N; i++) {
            if (grid[i][j] >= K)
                height[i][j] = (i > 0 ? height[i-1][j] : 0) + 1;
            else
                height[i][j] = 0;
        }
    }


    vector<vector<long long>> pc(N + 1, vector<long long>(M, 0));
    for (int i = 0; i < N; i++)
        for (int j = 0; j < M; j++)
            pc[i+1][j] = pc[i][j] + grid[i][j];

    long long ans = 0;

    
    for (int i = 0; i < N; i++) {
        for (int r1 = i; r1 >= 0; r1--) {
            int rows = i - r1 + 1;
            long long cur = 0;
            for (int j = 0; j < M; j++) {
                if (height[i][j] >= rows) {
                    long long cs = pc[i+1][j] - pc[r1][j];
                    cur += cs;
                    if (cur > ans) ans = cur;
                    if (cur < 0) cur = 0;
                } else {
                    cur = 0;
                }
            }
        }
    }

    cout << ans << "\n";
    return 0;
}
