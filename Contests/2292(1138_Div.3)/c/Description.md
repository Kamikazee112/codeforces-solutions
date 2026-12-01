# C. Finding Shapes in the Clouds

* **Problem Link:** [Codeforces - Contest 2292, Problem C](https://codeforces.com/contest/2292/problem/C)

* **Core Concepts:** Constructive Algorithms, Observations, Strings

## Problem Overview

We are given a binary string $s$ of length $n$. In a single operation, we can choose two indices $i < j$ such that $s_i = s_j$, remove both $s_i$ and $s_j$ from the string, and invert all characters strictly between them (turning `0` into `1` and `1` into `0`).

**Goal:** Determine whether it is possible to make the string completely empty using any number of operations (`YES` or `NO`).

## Approach: Parity & Alternating String Observation

### Intuition

We can break down the feasibility of emptying the string into two key observations:

1. **Length Parity:** Each operation removes **exactly $2$ characters** from the string. Therefore, if the initial length $n$ is **odd**, it is impossible to reach length $0$, and the answer is immediately `NO`.
2. **Adjacent Identical Characters vs. Alternating Strings:** 
   * If two identical characters are adjacent (`00` or `11`), there are no characters between them to invert, so we can remove them directly without affecting the rest of the string.
   * What about alternating substrings like `101` or `01010`? Whenever an alternating substring of odd length starts and ends with the same character, applying the operation to its endpoints removes them and flips the inner alternating sequence—which leaves another shorter alternating sequence with the same boundary characters! For example:
     * `101` $\rightarrow$ `1`
     * `01010` $\rightarrow$ `010` $\rightarrow$ `0`
   * However, if the **entire** string of even length is strictly alternating (e.g., `1010` or `010101`), there are no two identical characters whose removal leaves a solvable configuration—any operation on `1010` reduces it to `10`, from which no further moves can be made.
   * Conversely, as long as $n$ is even and **at least one pair of adjacent characters is identical** ($s_i = s_{i-1}$), we can always collapse the string down to adjacent matching pairs and empty it completely.

### Algorithm

1. Read the integer $n$ and the binary string $s$.
2. If $n$ is odd (`n & 1`), output `NO` and return.
3. Iterate from $i = 1$ to $n - 1$ to check if any adjacent characters match ($s_i == s_{i-1}$):
   * If a match is found, output `YES` and return.
4. If the loop finishes without finding any adjacent identical characters (meaning the entire string is alternating), output `NO`.

### Complexity

* **Time Complexity:** $\mathcal{O}(n)$ per test case, as we perform a single linear pass over the string of length $n$.
* **Space Complexity:** $\mathcal{O}(n)$ to store the input string.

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
    string s;
    cin>>s;
    if(n&1){cout<<"NO"<<endl;return;}

    for(int i=1;i<n;i++){
        if(s[i]==s[i-1]){cout<<"YES"<<endl;return;}
    }
    cout<<"NO"<<endl;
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