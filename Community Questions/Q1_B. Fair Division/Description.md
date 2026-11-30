# B. Fair Division

* **Platform:** Codeforces
* **Problem Link:** [B. Fair Division](https://codeforces.com/contest/1472/problem/B)
* **Rating:** 800
* **Core Idea:** Count the numbers
* **Time Complexity:** $O(n)$

## Approach & Explanation

The basic idea in this question is that to divide the weights into 2 kids evenly, the total weight must be even. 

Additionally, we need to check if there is an odd number of 2-gram candies and no 1-gram candies—if that is the case, we cannot divide them evenly between the 2 kids (someone will end up with 2 more grams).

## Solution (C++)

```cpp
#include<bits/stdc++.h>
using namespace std;
 
#define ll                  long long int
#define ld                  long double
#define all(v)              ((v).begin()), ((v).end())
// #define sz(v)               ((int)((v).size()))
#define pb                  push_back
typedef pair<int,int>       iPair;
typedef pair<ll,ll>         lPair;
#define INF                 (ll)(2e18+18)
#define MOD                 (ll)(998244353)
#define veclin(name, len) vector<ll> name(len); for (auto &_ : name) cin >> _;
#define vecin(name, len) vector<int> name(len); for (auto &_ : name) cin >> _;
#define vecout(v) for (auto _ : v) cout << _ << " "; cout << endl;
 
int dxk[]={1,-1,2,-2, 1,-1,2 ,-2};
int dyk[]={2,2 ,1, 1,-2,-2,-1,-1};

void solve(){
    int n;
    cin>>n;
    int tows(0),threes(0);
    while(n%2==0){
        tows++;
        n/=2;
    }
    while(n%3==0){
        threes++;
        n/=3;
    }
    if(n>1 or tows>threes){cout<<-1<<endl;return;}
    cout<<(2*threes-tows)<<endl;
}
 
int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    
    #ifndef ONLINE_JUDGE
    freopen("input.txt","r",stdin);
    freopen("output.txt","w",stdout);
    #endif
    
    int t(1);
    cin>>t;
    while(t--) solve();
}
```