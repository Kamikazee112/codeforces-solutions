# D. Unexpected Precipitation

* **Problem Link:** [Codeforces - Contest 2292, Problem D](https://codeforces.com/contest/2292/problem/D)
* **Core Concepts:** Game Theory, Dynamic Programming (Suffix / Backward DP)

## Problem Overview

We are given two arrays $a$ and $b$ of length $n$, representing scores or values at each of the $n$ rounds in a two-player game between **Sunny** and **Aubrey**. At each step $i$, the current player has two choices:
1. **Take** the current item, gaining the relative advantage $(a_i - b_i)$ and keeping control of the next state.
2. **Skip** the current item, passing the turn (and control of the optimal future play) to the opponent.

**Goal:** Assuming both players play optimally, determine whether **Sunny** wins, **Aubrey** wins, or the game ends in a **Draw**.

## Approach: Backward Dynamic Programming (Game Theory)

### Intuition

Like most zero-sum game theory problems with sequential decisions, we cannot know whether taking or skipping at index $i$ is better without first knowing the optimal outcome of the subgame starting at index $i + 1$. Therefore, we solve the game **backward from $i = n - 1$ down to $0$**.

Let's track the maximum net score difference ($\text{Current Player} - \text{Opponent}$) achievable from suffix $[i, n-1]$:
* $\text{dp}[0][i]$: The maximum net score difference if the current player **takes** item $i$.
* $\text{dp}[1][i]$: The overall maximum net score difference achievable by the current player starting at index $i$ (choosing the better of **take** or **skip**).

### State Transitions

* **Taking item $i$:** The current player immediately gains $(a_i - b_i)$ relative to the opponent and proceeds to the optimal play from $i + 1$:
  $$\text{dp}[0][i] = \text{dp}[1][i+1] + (a_i - b_i)$$
* **Choosing the optimal move at $i$:** The current player compares taking ($\text{dp}[0][i]$) against skipping. If they skip, the opponent becomes the active player at $i + 1$ and achieves $\text{dp}[1][i+1]$ for themselves, which translates to $-\text{dp}[1][i+1]$ for the current player:
  $$\text{dp}[1][i] = \max(\text{dp}[0][i], -\text{dp}[1][i+1])$$

At the start of the game ($i = 0$), $\text{dp}[1][0]$ gives the final net score difference for **Sunny**:
* If $\text{dp}[1][0] > 0$, **Sunny** wins.
* If $\text{dp}[1][0] < 0$, **Aubrey** wins.
* If $\text{dp}[1][0] = 0$, the game is a **Draw**.

### Algorithm

1. Read $n$ and the two arrays $a$ and $b$ of length $n$.
2. Initialize a $2 \times (n + 1)$ DP table `dp` filled with $0$ (with base case $\text{dp}[1][n] = 0$).
3. Iterate backward from $i = n - 1$ down to $0$:
   * Compute `dp[0][i] = dp[1][i + 1] + (a[i] - b[i])`.
   * Compute `dp[1][i] = max(dp[0][i], -dp[1][i + 1])`.
4. Check the sign of `dp[1][0]` and output `"Draw"`, `"Sunny"`, or `"Aubrey"`.

### Complexity

* **Time Complexity:** $\mathcal{O}(n)$ per test case, as we compute two $\mathcal{O}(1)$ transitions for each of the $n$ indices.
* **Space Complexity:** $\mathcal{O}(n)$ for the $2 \times (n + 1)$ DP table (can also be optimized to $\mathcal{O}(1)$ since each state only depends on $i + 1$).

### Code

```cpp
#include<bits/stdc++.h>
using namespace std;
 
#define ll                  long long int
#define ld                  long double
#define all(v)              ((v).begin()), ((v).end())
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
    veclin(a,n);
    veclin(b,n);
    vector<vector<ll>> dp(2,vector<ll>(n+1));
    for(int i=n-1;i>=0;i--){
        dp[0][i]=dp[1][i+1]+(a[i]-b[i]);
        dp[1][i]=max(dp[0][i],-dp[1][i+1]);
    }
    cout<<(dp[1][0]==0?"Draw":dp[1][0]>0?"Sunny":"Aubrey")<<endl;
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