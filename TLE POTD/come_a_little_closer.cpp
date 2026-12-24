#include <bits/stdc++.h>
// #include<ext/pb_ds/assoc_container.hpp>
// #include<ext/pb_ds/tree_policy.hpp>
using namespace std;
// using namespace __gnu_pbds;
typedef long long ll;
typedef unsigned long long ull;
typedef long double lld;
ll expo(ll a, ll b, ll mod) {ll res = 1; while (b > 0) {if (b & 1)res = (res * a) % mod; a = (a * a) % mod; b = b >> 1;} return res;}
ll mminvprime(ll a, ll b) {return expo(a, b - 2, b);}
ll mod_mul(ll a, ll b, ll m) {a = a % m; b = b % m; return (((a * b) % m) + m) % m;}
ll mod_sub(ll a, ll b, ll m) {a = a % m; b = b % m; return (((a - b) % m) + m) % m;}
ll mod_div(ll a, ll b, ll m) {a = a % m; b = b % m; return (mod_mul(a, mminvprime(b, m), m) + m) % m;}  //only for prime m
#define fr(i,n) for (ll i=0;i<n;i++)
#define pb push_back
#define sz(x) (int)x.size()
#define ff first
#define ss second
#define all(v) v.begin(), v.end()
// typedef tree<long long, null_type, less_equal<long long>, rb_tree_tag, tree_order_statistics_node_update> pbds; // find_by_order, order_of_key
#define fastio() ios_base::sync_with_stdio(false);cin.tie(NULL);cout.tie(NULL)
#ifndef ONLINE_JUDGE
#define debug(x) cerr << #x <<" "; _print(x); cerr << endl;
#else
#define debug(x)
#endif
void _print(ll t) {cerr << t;}
void _print(int t) {cerr << t;}
void _print(string t) {cerr << t;}
void _print(char t) {cerr << t;}
void _print(lld t) {cerr << t;}
void _print(double t) {cerr << t;}
void _print(ull t) {cerr << t;}

/*
**************************************************************************************************
**************************************************************************************************


                    ***        **************
                    ***        **************
                    ***  ***   ***   ***
                    ***  ***   ***   ***
                    ***        ***
                    *************************
                    *************************
                               ***        ***
                         ***   ***   ***  ***
                         ***   ***   ***  ***
                    **************        ***
                    **************        ***

**************************************************************************************************
**************************************************************************************************
*/
template <class T, class V> void _print(pair <T, V> p);
template <class T> void _print(vector <T> v);
template <class T> void _print(set <T> v);
template <class T, class V> void _print(map <T, V> v);
template <class T> void _print(multiset <T> v);
template <class T, class V> void _print(pair <T, V> p) {cerr << "{"; _print(p.ff); cerr << ","; _print(p.ss); cerr << "}";}
template <class T> void _print(vector <T> v) {cerr << "[ "; for (T i : v) {_print(i); cerr << " ";} cerr << "]";}
template <class T> void _print(set <T> v) {cerr << "[ "; for (T i : v) {_print(i); cerr << " ";} cerr << "]";}
template <class T> void _print(multiset <T> v) {cerr << "[ "; for (T i : v) {_print(i); cerr << " ";} cerr << "]";}
template <class T, class V> void _print(map <T, V> v) {cerr << "[ "; for (auto i : v) {_print(i); cerr << " ";} cerr << "]";}
template <class T, class V> void _print(unordered_map <T, V> v) {cerr << "[ "; for (auto i : v) {_print(i); cerr << " ";} cerr << "]";}
#pragma GCC optimize("unroll-loops,O3,Ofast") //even 10^8+ also works with this
#pragma GCC target("avx2,avx,fma,bmi,bmi2,lzcnt,popcnt")

int knightx[8] = { -1, -2, -2, -1, 1, 2, 2, 1};
int knighty[8] = { -2, -1, 1, 2, 2, 1, -1, -2};





void solve() {
    ll n ;
    cin>> n ;

    vector<ll> x(n) , y(n) ;
    for(ll i = 0 ; i < n ; i++){
        cin>> x[i] >> y[i] ;
    }

    if(n == 1){
        std::cout << 1 << endl ;
        return;
    }

    vector<ll> pref_min_x(n) , pref_max_x(n) ;
    vector<ll> pref_min_y(n) , pref_max_y(n) ;
    vector<ll> suff_min_x(n) , suff_max_x(n) ;
    vector<ll> suff_min_y(n) , suff_max_y(n) ;

    pref_min_x[0] = x[0] ;
    pref_max_x[0] = x[0] ;
    pref_min_y[0] = y[0] ;
    pref_max_y[0] = y[0] ;

    suff_min_x[n - 1] = x[n - 1] ;
    suff_max_x[n - 1] = x[n - 1] ;
    suff_min_y[n - 1] = y[n - 1] ;
    suff_max_y[n - 1] = y[n - 1] ;

    for(ll i = 1 ; i < n ; i++){
        pref_max_x[i] = max(pref_max_x[i - 1], x[i]) ;
        pref_min_x[i] = min(pref_min_x[i - 1], x[i]) ;
        pref_max_y[i] = max(pref_max_y[i - 1], y[i]) ;
        pref_min_y[i] = min(pref_min_y[i - 1], y[i]) ;
    }

    for(ll i = n - 2 ; i >= 0 ; i--){
        suff_max_x[i] = max(suff_max_x[i + 1], x[i]) ;
        suff_min_x[i] = min(suff_min_x[i + 1], x[i]) ;
        suff_max_y[i] = max(suff_max_y[i + 1], y[i]) ;
        suff_min_y[i] = min(suff_min_y[i + 1], y[i]) ;
    }

    ll ans = 1e18 ;
    for(ll i = 0 ; i < n ; i++){
        ll mn_x , mx_x , mn_y, mx_y ;

        if(i == 0){
            mn_x = suff_min_x[1] ;    
            mx_x = suff_max_x[1] ;    
            mn_y = suff_min_y[1] ;    
            mx_y = suff_max_y[1] ;    
        } else if(i == n - 1){
            mn_x = pref_min_x[n - 2] ;
            mx_x = pref_max_x[n - 2] ;
            mn_y = pref_min_y[n - 2] ;
            mx_y = pref_max_y[n - 2] ;
        } else {
            mn_x = min(pref_min_x[i - 1], suff_min_x[i + 1]) ;
            mx_x = max(pref_max_x[i - 1], suff_max_x[i + 1]) ;
            mn_y = min(pref_min_y[i - 1], suff_min_y[i + 1]) ;
            mx_y = max(pref_max_y[i - 1], suff_max_y[i + 1]) ;
        }

        ll width = mx_y - mn_y + 1 ;
        ll height = mx_x - mn_x + 1 ;
        ll area = width * height ;

        if(area == n - 1)
            area = min((height + 1) * width, (width + 1) * height) ;

        ans = min(ans , area) ;
    }

    std::cout<< ans <<endl ;



}






int main() {
#ifndef ONLINE_JUDGE
    freopen("C:/Users/puneet saxena/OneDrive/Desktop/Codeforces/Error.txt", "w", stderr);
    
#endif
    fastio();

    int t = 1;
    cin >> t;
    while (t--) {
        solve();
    }
}


