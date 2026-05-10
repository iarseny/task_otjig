#include <iostream>
#include <vector>
#include <random>

using namespace std;

const int N = 255;

double rnd() { return double(rand()) / RAND_MAX; }
int color[N];
vector<int> g[N];

int f(int v) {
    int cnt = 0;
    for (auto i : g[v])
        if (color[i] == color[v]) cnt++;
    return cnt;
}

int main() {
    ios_base::sync_with_stdio(false);
    cout.tie(0);
    cin.tie(0);

    int n, m;
    cin >> n >> m;

    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }

    while (true) {
        for (int i = 1; i <= n; i++)
            color[i] = rand() % 3 + 1;

        int ans = 0;
        for (int i = 1; i <= n; i++)
            ans += f(i);
        ans /= 2;

        double t = 2.0;
        while (ans > 0 && t > 1e-4) {
            t *= 0.9999;

            int ind = rand() % n + 1;
            int prev = color[ind];
            int nw = rand() % 3 + 1;

            int val = -f(ind);
            color[ind] = nw;
            val += f(ind);

            if (val < 0 || rnd() < exp(-val / t)) {
                ans += val;
            } else {
                color[ind] = prev;
            }
        }

        if (ans > 0) continue;

        for (int i = 1; i <= n; i++)
            cout << color[i] << " ";
        return 0;
    }
}