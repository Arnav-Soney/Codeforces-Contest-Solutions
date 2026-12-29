#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
#define ll long long
#define i32 int32_t
#define i64 int_fast64_t
#define lli long long int
#define pb push_back
#define fr(a, b) for (int i = a; i < b; i++)
#define rep(i, a, b) for (int i = a; i < b; i++)
#define repv(i, a, b) for (int i = a; i >= b; i--)
#define mod 1000000007
#define inf (1LL << 60)
const ll mod1 = 998244353ll;
#define all(x) (x).begin(), (x).end()
#define prDouble(x) cout << fixed << setprecision(10) << x
#define triplet pair<ll, pair<ll, ll>>
#define vi vector<int>
#define vll vector<long long>
#define vvi vector<vector<int>>
#define vvll vector<vector<long long>>
#define vbl vector<bool>
#define vvbl vector<vector<bool>>
#define mkp make_pair
#define vpll vector<pair<long long, long long>>
#define vpi vector<pair<int, int>>
#define dsort(a) sort(all(a), greater<ll>())
#define read(a, n)                       \
    for (int_fast64_t i = 0; i < n; i++) \
    cin >> a[i]
#define fast_io                       \
    ios_base::sync_with_stdio(false); \
    cin.tie(NULL)
using namespace std;
using namespace __gnu_pbds;
typedef pair<int, int> pii;
typedef pair<long long, long long> pll;
template <typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
#define maxof(...) max({__VA_ARGS__})
#define minof(...) min({__VA_ARGS__})
#ifdef Arnav
#include <iostream>
#define debug(x) \
    std::cerr << #x << " = " << (x) << std::endl;
#else
#define debug(x)
#endif
#define sumv(arr) accumulate(all(arr), 0LL)

mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());

/*-----------------------------------------------------------------------------------------------------------------------*/

void solve() {
    int n, q;
    cin >> n >> q;
    vector<ll> a(n);
    set<pll> st; // {value, 0-based index}

    for (int i = 0; i < n; i++) {
        cin >> a[i];
        st.insert({a[i], i});
    }

    auto findX = [&](const ll x)-> ll{
        ll mn = st.begin()->second; // min value index
        ll mx = st.rbegin()->second; // max value index
        if(a[mn] > x || a[mx] < x) {
            return -1;
        }
        ll l, r;
        if(mn < mx){
            l = mn;
            r = mx;
        } else{
            l = mx;
            r = mn;
        }

        if(a[l] == x){
            return l;
        }

        while(r-l > 1){
            const ll m = (l+r)/2;
            if (a[m] == x){
                return m;
            }
            const auto midSize = a[m] < x;
            const auto leftSize = a[l] < x;
            if(midSize == leftSize) {
                l = m;
            } else{
                r = m;
            }
        }
        return l;
    };

    while (q--) {
        int op;
        cin >> op;
        if (op == 1) {
            ll p, v;
            cin >> p >> v;
            p--;
            st.erase({a[p], p});
            a[p] = v;
            st.insert({a[p], p});
        } else {
            ll x;
            cin >> x;
            auto it = findX(x);
            if (it == -1){
                cout << -1 << endl;
                continue;
            }
            cout << it+1 << endl;
        }
    }
}

int32_t main(){
    auto begin = std::chrono::high_resolution_clock::now();
    fast_io;
    int_fast64_t t;
    cin >> t;

    while (t--){
        solve();
    }
    auto end = std::chrono::high_resolution_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(end - begin);
    cerr << "Time measured: " << elapsed.count() * 1e-9 << " seconds\n";
    return 0;
}