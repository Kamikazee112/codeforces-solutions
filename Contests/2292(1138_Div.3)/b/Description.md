# B. Grapefruit Juice

* **Problem Link:** [Codeforces - Contest 2292, Problem B](https://codeforces.com/contest/2292/problem/B)
* **Core Concepts:** Sorting, Greedy

## Problem Overview

We are given an array $v$ of $n$ elements, along with two integers $k$ and $p$. We want to maximize our total score by collecting all elements using two available operations:

* **Option 1 (Group):** Pick $k$ elements at once and gain $p$ points.
* **Option 2 (Single):** Pick $1$ element $v_i$ and gain $v_i$ points.

**Goal:** Determine the maximum possible total points we can achieve after processing all $n$ elements.

## Approach: Sorting & Greedy Grouping

### Intuition

For Option 1 to be better than taking $k$ elements individually via Option 2, two conditions must hold:
1. We must have at least $k$ elements remaining to form a complete group.
2. The flat group reward $p$ must be strictly greater than the sum of those $k$ elements.

To maximize our total score, we want to substitute small individual values with the fixed reward $p$ whenever beneficial, while keeping large elements separate so we can claim their full individual values. Therefore, it is always optimal to **sort the array in ascending order** and greedily group consecutive chunks of $k$ smallest elements together. For each chunk of size $k$, we take $\max(p, \text{sum of chunk})$. Any leftover elements (fewer than $k$ at the end) cannot form a full group, so we simply add their individual values.

### Algorithm

1. Read $n$, $k$, $p$, and the array $v$ of size $n$.
2. Sort the array $v$ in non-decreasing order.
3. Initialize `sum = 0`, `cnt = 0`, and `ans = 0`.
4. Iterate through the sorted array from $i = 0$ to $n - 1$:
   * Add $v_i$ to `sum` and increment `cnt`.
   * Once `cnt == k`, add $\max(p, \text{sum})$ to `ans`, then reset `sum = 0` and `cnt = 0`.
5. After the loop finishes, add any remaining `sum` (from the leftover elements where $\text{cnt} < k$) to `ans`.
6. Output `ans`.

### Complexity

* **Time Complexity:** $\mathcal{O}(n \log n)$ per test case, dominated by sorting the array of length $n$.
* **Space Complexity:** $\mathcal{O}(n)$ to store the input vector.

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
    ll n,k,p;
    cin>>n>>k>>p;
    veclin(v,n);
    sort(all(v));
    ll sum(0),cnt(0),ans(0);
    for(int i=0;i<n;i++){
        sum+=v[i];
        cnt++;
        if(cnt==k){
            ans+=max(p,sum);
            cnt=0;sum=0;
        }
    }
    ans+=sum;
    cout<<ans<<endl;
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