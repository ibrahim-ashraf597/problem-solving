// ويتمني لو تاتي مرة

#include "bits/stdc++.h"

#define el '\n'
#define ll long long
#define int  long long
#define ld  long double
#pragma GCC optimize ("O3")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx")
#pragma GCC optimize ("unroll-loops")

using namespace std;
const int N = 2e5 + 5;
const int Log = 23;
int anc[N][Log], mx[N][Log], mn[N][Log], lvl[N];
vector<array<int, 2> > ad[N];

void build_ancestor(int node, int par, int w = 0) {
    lvl[node] = lvl[par] + 1;
    anc[node][0] = par;
    mx[node][0] = w;
    mn[node][0] = w;
    for (int i = 1; i < Log; i++) {
        int p = anc[node][i - 1];
        anc[node][i] = anc[p][i - 1];
        mx[node][i] = max(mx[node][i - 1], mx[p][i - 1]);
        mn[node][i] = min(mn[node][i - 1], mn[p][i - 1]);
    }

    for (auto [x, weight]: ad[node]) {
        if (x != par) {
            build_ancestor(x, node, weight);
        }
    }
}

int kthancestor(int node, int k) {
    for (int i = Log - 1; i >= 0; i--) {
        if ((k >> i) & 1)
            node = anc[node][i];
    }
    return node;
}

int LCA(int u, int v) {
    if (lvl[u] < lvl[v]) {
        swap(u, v);
    }
    u = kthancestor(u, lvl[u] - lvl[v]);
    if (u == v)return v;
    for (int i = Log - 1; i >= 0; i--) {
        if (anc[u][i] != anc[v][i]) {
            u = anc[u][i];
            v = anc[v][i];
        }
    }
    return anc[v][0];
}

int query_max(int u, int v) {
    int ans = -2e18;
    if (lvl[u] < lvl[v]) {
        swap(u, v);
    }
    int k = lvl[u] - lvl[v];
    for (int i = Log - 1; i >= 0; i--) {
        if ((k >> i) & 1) {
            ans = max(ans, mx[u][i]);
            u = anc[u][i];
        }
    }
    if (u == v) return ans;
    for (int i = Log - 1; i >= 0; i--) {
        if (anc[u][i] != anc[v][i]) {
            ans = max({ans, mx[u][i], mx[v][i]});
            u = anc[u][i];
            v = anc[v][i];
        }
    }
    return max({ans, mx[u][0], mx[v][0]});
}

int query_min(int u, int v) {
    int ans = 2e18;
    if (lvl[u] < lvl[v]) {
        swap(u, v);
    }
    int k = lvl[u] - lvl[v];
    for (int i = Log - 1; i >= 0; i--) {
        if ((k >> i) & 1) {
            ans = min(ans, mn[u][i]);
            u = anc[u][i];
        }
    }
    if (u == v) return ans;
    for (int i = Log - 1; i >= 0; i--) {
        if (anc[u][i] != anc[v][i]) {
            ans = min({ans, mn[u][i], mn[v][i]});
            u = anc[u][i];
            v = anc[v][i];
        }
    }
    return min({ans, mn[u][0], mn[v][0]});
}

int dis(int u, int v) {
    int lca = LCA(u, v);
    return lvl[u] + lvl[v] - 2 * lvl[lca];
}

struct DSU {
private:
public:
    vector<int> par, size;

    DSU(int n) {
        par.resize(n + 5);
        size.resize(n + 5, 1);
        std::iota(par.begin(), par.end(), 0);
    }

    int getRoot(int u) {
        if (u == par[u])return u;
        return par[u] = getRoot(par[u]);
    }

    bool sameSet(int u, int v) {
        return getRoot(u) == getRoot(v);
    }

    void merge(int u, int v) {
        u = getRoot(u);
        v = getRoot(v);
        if (u == v)
            return;
        if (size[u] > size[v]) swap(u, v);
        par[u] = v;
        size[v] += size[u];
    }
};

void solve() {
    int n, m;
    cin >> n >> m;
    int sum = 0;
    DSU d(n);
    vector<array<int, 4> > e;
    for (int i = 0; i < m; i++) {
        int x, y, c;
        cin >> x >> y >> c;
        e.push_back({c, x, y, i});
    }
    sort(e.begin(), e.end());
    vector<bool> b(m);
    for (int i = 0; i < m; i++) {
        auto &[c,x,y,idx] = e[i];
        if (!d.sameSet(x, y)) {
            d.merge(x, y);
            b[i] = 1;
            ad[x].push_back({y, c});
            ad[y].push_back({x, c});
            sum += c;
        }
    }
    build_ancestor(1, 0);

    vector<int> ans(m);
    for (int i = 0; i < m; i++) {
        auto &[c,x,y,idx] = e[i];
        if (b[i]) {
            ans[idx] = sum;
        } else {
            auto mx = query_max(x, y);
            ans[idx] = sum - mx + c;
        }
    }
    for (int i = 0; i < m; i++)cout << ans[i] << el;
}

/*

3 3
2 1 2


*/
int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T = 1;

    // freopen("happycity.in", "r", stdin);
    //freopen("output.txt", "w", stdout);


    // cin >> T;

    for (int i = 1; i <= T; i++)
        solve();
}
