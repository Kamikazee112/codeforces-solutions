# E. Blush

* **Problem Link:** [Codeforces - Contest 2292, Problem E](https://codeforces.com/contest/2292/problem/E)

* **Core Concepts:** Binary Search, Greedy, Mathematics, Bit Manipulation

## Problem Overview

Two players are competing in a race over a sequence of discrete steps:

* The **first player** starts at position $a$ and advances at a constant rate of $x$ units per step. After $\text{op}$ steps, their position is $a + x \cdot \text{op}$.

* The **second player** starts at position $0$, and can reset their step multiplier up to $k$ times (forming $k + 1$ independent geometric sequences of step sizes $1, 2, 4, 8, \dots, 2^j$).

**Goal:** Find the maximum position the first player can reach while still staying strictly ahead of the second player's minimum achievable distance after the same number of steps.

## Approach: Greedy Distribution & Binary Search

### Intuition

Suppose the race lasts for a fixed total of $\text{op}$ steps.

1. **First Player's Distance:** The first player moves linearly, reaching:
   $$\text{dist}_1(\text{op}) = a + x \cdot \text{op}$$

2. **Second Player's Minimum Distance:** The second player has $k + 1$ available tracks (or rows), each starting with a step size of $1$ and doubling ($1, 2, 4, 8, \dots$) with every consecutive step taken on that track. To **minimize** the total distance traveled across $\text{op}$ steps, it is always optimal to distribute the steps as evenly as possible across all $k + 1$ rows (filling column by column rather than letting any single power of $2$ grow unnecessarily large).

   For example, with $k = 4$ ($5$ rows) and $\text{op} = 22$ steps, the optimal step sizes look like:
   $$\begin{aligned}
   \text{Row 1:} &\quad 1 + 2 + 4 + 8 + 16 \\
   \text{Row 2:} &\quad 1 + 2 + 4 + 8 + 16 \\
   \text{Row 3:} &\quad 1 + 2 + 4 + 8 \\
   \text{Row 4:} &\quad 1 + 2 + 4 + 8 \\
   \text{Row 5:} &\quad 1 + 2 + 4 + 8
   \end{aligned}$$

   In general, for any $\text{op}$ steps across $k + 1$ rows:
   * Every row gets $y = \lfloor \frac{\text{op}}{k + 1} \rfloor$ complete steps, contributing $1 + 2 + \dots + 2^{y-1} = 2^y - 1$ per row.
   * The remaining $z = \text{op} \bmod (k + 1)$ steps are placed in the $(y + 1)$-th column, each contributing $2^y$.

   Thus, the minimum distance the second player can achieve in $\text{op}$ steps is:
   $$\text{dist}_2(\text{op}) = (2^y - 1)(k + 1) + 2^y \cdot z$$

3. **Binary Search on Steps:** Since exponential growth ($2^y$) quickly overtakes linear growth ($a + x \cdot \text{op}$), the condition $\text{dist}_1(\text{op}) > \text{dist}_2(\text{op})$ is monotonic. Furthermore, $y$ will never exceed $\approx 30$ (or up to $60$ depending on constraints, here bounded by $30(k + 1)$). Instead of iterating step-by-step in $\mathcal{O}(30 \cdot k)$, we can binary search for the smallest $\text{op}$ where the first player is no longer ahead, and then evaluate the first player's position at $\text{op} - 1$.

### Algorithm

1. Define a helper function `check(a, x, k, op)`:
   * Compute the first player's distance: `ans = a + x * op`.
   * Compute `y = op / (k + 1)` and `z = op % (k + 1)`.
   * Compute the second player's minimum distance: `val = ((1LL << y) - 1) * (k + 1) + (1LL << y) * z`.
   * Return `ans > val`.
2. Initialize binary search bounds `l = 0` and `r = 30 * (k + 1)`.
3. While `l < r`:
   * Let `mid = (l + r) / 2`.
   * If `check(a, x, k, mid)` is true, set `l = mid + 1`; otherwise, set `r = mid`.
4. Since `l` converges to the first invalid step count, the maximum valid step count is `l - 1`. Output `a + (l - 1) * x`.

### Complexity

* **Time Complexity:** $\mathcal{O}(\log(30 \cdot k))$ per test case, as each binary search iteration performs $\mathcal{O}(1)$ arithmetic operations.
* **Space Complexity:** $\mathcal{O}(1)$ auxiliary space.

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

bool check(ll a,ll x,ll k,ll op){
    ll ans=a+x*op;
    ll y=op/(k+1);
    ll z=op%(k+1);
    ll val=((1ll<<y)-1)*(k+1)+(1ll<<y)*z;
    return ans>val;
}
 
void solve(){
    ll a,x,k;
    cin>>a>>x>>k;
    ll l(0),r(30*(k+1));
    while(l<r){
        ll mid=(l+r)/2;
        if(check(a,x,k,mid)){l=mid+1;}
        else{r=mid;}
    }
    cout<<a+(l-1)*x<<endl;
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