# B. Fair Division

* **Platform:** Codeforces
* **Problem Link:** [B. Fair Division](https://codeforces.com/contest/1472/problem/B)
* **Rating:** 800
* **Core Idea:** Count the numbers
* **Time Complexity:** $O(n)$

## Approach & Explanation

The basic idea in this question is that to divide the weights into 2 kids evenly, the total weight must be even. 

Additionally, we need to check if there is an odd number of $2$-gram candies and no $1$-gram candies. If that is the case, we cannot divide them evenly between the 2 kids (one child would end up with $2$ more grams than the other).

### Steps:
1. Count the number of $1$-gram candies (`ones`) and $2$-gram candies (`twos`).
2. Calculate the total weight: $\text{total} = \text{ones} + 2 \times \text{twos}$.
3. If `total` is odd (`total & 1`), output `NO`.
4. If the count of $2$-gram candies is odd (`twos & 1`) and there are no $1$-gram candies (`!ones`), output `NO`.
5. Otherwise, output `YES`.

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
    vecin(v,n);
    // here we need 2 variables to count how many one and two gram candies
    int ones(0),twos(0);
    
    for(int i=0;i<n;i++){
        // we add 1 to ones when this candy is 1 gram
        ones+=(v[i]==1);

        // we add 1 to twos when this candy is 2 gram
        twos+=(v[i]==2);
    }

    // here we count the total grams to check if they can be divided
    int total=(ones+2*twos);

    // (total&1) checks if the total is odd
    if(total&1){cout<<"NO"<<endl;return;}
    // (twos&1) checks if the twos are odd
    // !ones checks if there is no one gram candy
    // when the 2 option above are true then we can't divide them
    if(twos&1 and !ones){cout<<"NO"<<endl;return;}

    cout<<"YES"<<endl;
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