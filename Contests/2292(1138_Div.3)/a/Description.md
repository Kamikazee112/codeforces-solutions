# A. Picnic for Two

* **Problem Link:** [Codeforces - Contest 2292, Problem A](https://codeforces.com/contest/2292/problem/A)
* **Core Concepts:** Simulation, Number Theory, Greatest Common Divisor ($\gcd$), Least Common Multiple ($\text{lcm}$)

## Problem Overview

We are given a circle of length $n$ (with positions indexed from $0$ to $n-1$) and two people starting at the same point (position $0$).

* The first person moves $a$ steps at a time around the circle.
* The second person moves $b$ steps at a time around the circle.

**Goal:** Determine the total number of distinct points on the circle that **both** people can visit.

---

## Approach 1: Simulation with Visited Arrays

### Intuition
Since the circle has a finite size of $n$, each person will eventually loop back to position $0$ and repeat their path. We can directly simulate the movement of each person until they hit a point they have already visited.

### Algorithm
1. Create two boolean arrays (`x` and `y`) of size $n$, initialized to `false`, to track the visited positions for the first and second person, respectively.
2. Start at `cur = 0` for the first person. While `!x[cur]`, mark `x[cur] = true` and update `cur = (cur + a) % n`.
3. Repeat the exact same process for the second person using array `y` and step size `b`.
4. Iterate from $0$ to $n - 1$ and count how many indices $i$ have both `x[i] == true` and `y[i] == true`.

### Complexity
* **Time Complexity:** $\mathcal{O}(n)$ per test case, as each `while` loop visits at most $n$ states, followed by a linear scan of size $n$.
* **Space Complexity:** $\mathcal{O}(n)$ to store the two boolean vectors.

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
    int n,a,b;
    cin>>n>>a>>b;
    vector<bool> x(n),y(n);

    int cur(0);
    while(!x[cur]){
        x[cur]=1;
        cur=(cur+a)%n;
    }

    cur=0;
    while(!y[cur]){
        y[cur]=1;
        cur=(cur+b)%n;
    }

    int ans(0);
    for(int i=0;i<n;i++){
        ans+=(x[i] and y[i]);
    }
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

---

## Approach 2: Mathematical Optimization ($\gcd$ & $\text{lcm}$)

### Intuition
Taking steps of size $a$ on a circle of length $n$ is equivalent to visiting every multiple of $\gcd(a, n)$. In other words, the effective step size for the first person is $g_a = \gcd(a, n)$, and for the second person, it is $g_b = \gcd(b, n)$.

Once reduced to their effective step sizes, the problem simplifies to finding how many positions in $\{0, 1, \dots, n-1\}$ are divisible by **both** $g_a$ and $g_b$. A number is divisible by both $g_a$ and $g_b$ if and only if it is divisible by their Least Common Multiple, $\text{lcm}(g_a, g_b)$.

### Algorithm
1. Compute the effective step size for the first person: $a' = \gcd(a, n)$.
2. Compute the effective step size for the second person: $b' = \gcd(b, n)$.
3. The number of common multiples of $a'$ and $b'$ in the range $[0, n-1]$ is given directly by:
   $$\text{Answer} = \frac{n}{\text{lcm}(a', b')}$$

### Complexity
* **Time Complexity:** $\mathcal{O}(\log(\min(n, a, b)))$ per test case, which is the time required to compute the $\gcd$.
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

void solve(){
    int n,a,b;
    cin>>n>>a>>b;
    a=__gcd(a,n);
    b=__gcd(b,n);
    cout<<n/lcm(a,b)<<endl;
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

---

## Comparison Summary

| Metric | Approach 1 (Simulation) | Approach 2 (Math / GCD) | 
| ----- | ----- | ----- | 
| **Time Complexity** | $\mathcal{O}(n)$ | $\mathcal{O}(\log n)$ | 
| **Space Complexity** | $\mathcal{O}(n)$ | $\mathcal{O}(1)$ | 
| **Best Used When** | $n$ is small ($n \le 10^6$) | $n$ is very large ($n \le 10^{18}$) | 