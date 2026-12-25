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

    vector<ll> a(n) ;
    for(auto &it : a) cin>> it ;

    ll odd_sum = 0 ;
    for(ll i = 0 ; i < n ; i+= 2){
        odd_sum += a[i] ;
    }

    ll even_sum = 0 ;
    for(ll i = 1 ; i < n ; i += 2){
        even_sum += a[i] ;
    }

    ll fa = odd_sum - even_sum ;

    
    ll mn_idx = 0 ;
    ll mx_idx = 1 ;
    ll best_gain = 0 ;

    ll best_even_val = LLONG_MAX ;
    ll best_even_idx = -1 ;
    ll best_odd_val = LLONG_MIN ;
    ll best_odd_idx = -1 ;

    for(ll i = 0 ; i < n ; i++){
        if(i % 2 == 0){
            if(best_odd_idx != -1){
                ll gain = best_odd_val - (2 * a[i] - i) ;
                ll dist = abs(i - best_odd_idx) ;
                if(gain > best_gain || (gain == best_gain && dist > abs(mx_idx - mn_idx))){
                    best_gain = gain ;
                    mn_idx = i ;
                    mx_idx = best_odd_idx ;
                }
            }
            ll val = 2 * a[i] + i ;
            if(val < best_even_val){
                best_even_val = val ;
                best_even_idx = i ;
            }
        }
        else{
            if(best_even_idx != -1){
                ll gain = (2 * a[i] + i) - best_even_val ;
                ll dist = abs(i - best_even_idx) ;
                if(gain > best_gain || (gain == best_gain && dist > abs(mx_idx - mn_idx))){
                    best_gain = gain ;
                    mn_idx = best_even_idx ;
                    mx_idx = i ;
                }
            }
            ll val = 2 * a[i] - i ;
            if(val > best_odd_val){
                best_odd_val = val ;
                best_odd_idx = i ;
            }
        }
    }

    ll same_parity_cost = 0;
    if (n % 2 == 1) {
        same_parity_cost = n - 1;
    } else if (n >= 4) {
        same_parity_cost = n - 2;
    }

    if (same_parity_cost > best_gain) {
        cout << fa + same_parity_cost << endl;
        return;
    }
    

    if(best_gain > 0){
        swap(a[mn_idx], a[mx_idx]) ;
    }

    ll cost = (best_gain > 0) ? abs(mx_idx - mn_idx) : 0 ;
    odd_sum = 0 ;
    for(int i = 0 ; i < n ; i+= 2){
        odd_sum += a[i] ;
    }

    even_sum = 0 ;
    for(ll i = 1 ; i < n ; i += 2){
        even_sum += a[i] ;
    }

    ll fa2 = odd_sum - even_sum ;

    cout<< max(fa, fa2 + cost) <<endl ;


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


