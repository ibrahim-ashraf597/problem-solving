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
// @prefix LazySegment
// @description

class SegmentTree {
private:
    int size = 1;

    struct Node {
        bool lazy;
        int sum,premx,premn,sumn,sumx,mx,mn,one,zero;
        Node() : sum(0), lazy(0),premx(-1e9),premn(1e9),sumx(-1e9),sumn(1e9) ,
        mx(-1e9),mn(1e9),one(0),zero(0){}
        Node(ll val) : sum(val), lazy(0),premx(val),premn(val),sumx(val),sumn(val) ,
        mx(val),mn(val) {
            if (val==1)
                one=1,zero=0;
            else zero=1,one=0;
        }

        void apply(int lx, int rx, ll val) {
            swap(zero,one);
            sum=one-zero;
            swap(mx,mn);
            mn*=-1,mx*=-1;
            swap(sumn,sumx);
            sumn*=-1;
            sumx*=-1;
            swap(premx, premn);
            premx*=-1;
            premn*=-1;
            lazy ^= val;
        }

        void merge(const Node& a, const Node& b) {
            sum = a.sum + b.sum;
            one=a.one+b.one;
            zero=a.zero+b.zero;
            ///
            ///mx,mn
            premx=max(a.premx,a.sum+b.premx);//
            premn=min(a.premn,a.sum+b.premn);//
            sumx=max(b.sumx,a.sumx+b.sum);//
            sumn=min(b.sumn,a.sumn+b.sum);
            mx=max({a.mx,b.mx,a.sumx+b.premx});
            mn=min({a.mn,b.mn,a.sumn+b.premn});
        }
    };

    vector<Node> seg;

    void propagate(int nd, int lx, int rx) {
        if (seg[nd].lazy == 0) return;

        if (lx != rx) {
            int mid = (lx + rx) >> 1, lf = 2 * nd + 1, ri = 2 * nd + 2;
            seg[lf].apply(lx, mid, seg[nd].lazy);
            seg[ri].apply(mid + 1, rx, seg[nd].lazy);
        }
        seg[nd].lazy = 0;
    }

    void build(int nd, int lx, int rx, vector<int>& a) {
        if (lx == rx) {
            if (lx < a.size()) {
                seg[nd] = Node(a[lx]);
            }
            return;
        }

        int mid = (lx + rx) >> 1, lf = 2 * nd + 1, ri = 2 * nd + 2;
        build(lf, lx, mid, a);
        build(ri, mid + 1, rx, a);
        seg[nd].merge(seg[lf], seg[ri]);
    }

    void update(int nd, int lx, int rx, int l, int r, ll val) {
        if (lx > r || rx < l) return;
        if (lx >= l && rx <= r) {
            seg[nd].apply(lx, rx, val);
            return;
        }

        propagate(nd, lx, rx);
        int mid = (lx + rx) >> 1, lf = 2 * nd + 1, ri = 2 * nd + 2;
        update(lf, lx, mid, l, r, val);
        update(ri, mid + 1, rx, l, r, val);
        seg[nd].merge(seg[lf], seg[ri]);
    }

    Node query(int nd, int lx, int rx, int l, int r) {
        if (lx > r || rx < l) return Node();
        if (lx >= l && rx <= r) return seg[nd];

        propagate(nd, lx, rx);
        int mid = (lx + rx) >> 1, lf = 2 * nd + 1, ri = 2 * nd + 2;

        Node ret;
        ret.merge(query(lf, lx, mid, l, r), query(ri, mid + 1, rx, l, r));
        return ret;
    }

public:
    SegmentTree(vector<int>& a) {
        while (size < a.size())
            size <<= 1;
        seg.assign(2 * size, Node());
        build(0, 0, size - 1, a);
    }

    void update(int l, int r, ll val) {
        update(0, 0, size - 1, l, r, val);
    }

    Node query(int l, int r) {
        return query(0, 0, size - 1, l, r);
    }
};
void solve() {

    // int n;cin>>n;
    // vector<int>a(n);
    // for (int i=0;i<n;i++)
    //     cin>>a[i];
    // SegmentTree sg(a);
    // int q;cin>>q;
    // while (q--) {
    //     int op;cin>>op;
    //     if (op==1) {int l,r;cin>>l>>r;l--,r--;
    //         cout<<sg.query(l,r).mn<<el;
    //     }
    //     else {
    //         int l,r;cin>>l>>r;l--,r--;
    //         sg.update(l,r,1);
    //     }
    // }
    int n;
    cin>>n; int q;cin>>q;
    vector<int>a;
    string x;cin>>x;
    for (auto f:x)if (f=='1')a.push_back(1);else a.push_back(-1);
    SegmentTree sg(a);
   while (q--) {
       int op;
       cin>>op;
       if (op==1) {
           int l,r;cin>>l>>r;
           l--,r--;
           sg.update(l,r,1);
       }
       else {
           int l,r;cin>>l>>r;
           l--,r--;
       auto no=sg.query(l,r);
           // cout<<no.sum<<' '<<no.mx<<' '<<no.mn<<el;
       cout<<max({abs(no.sum-no.mx),abs(no.sum-no.mn),abs(no.sum)})<<'\n';

       }
   }

}

/*


ones,mxOnes,preOne,sufOne
zeros,mxOnes,preOne,sufOne
10100
-1 -1

5
1 -1 -1 -1 1
3
1 1 4
2 2 3
1 1 5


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
