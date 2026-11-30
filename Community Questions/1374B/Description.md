# B. Multiply by 2, divide by 6

* **Platform:** Codeforces
* **Problem Link:** [B. Multiply by 2, divide by 6](https://codeforces.com/contest/1374/problem/B)
* **Rating:** 900
* **Core Idea:** Count certain divisors of a number
* **Time Complexity:** $O(\log n)$

## Approach & Explanation

Here we have 2 options:
* **Operation 1:** Divide by $6$
* **Operation 2:** Multiply by $2$

We need to make $n = 1$ after performing these operations. We can see that Option 2 will never make $n = 1$ on its own, so we must rely on Option 1.

**When does Option 1 make $n = 1$?**
When $n$ is a power of $6$ (i.e., $6^x = n$), where $x$ is the number of operations. In other words:
$$6 \times 6 \times 6 \times 6 = (2 \times 2 \times 2 \times 2) \times (3 \times 3 \times 3 \times 3)$$

So, we can count the number of prime factors equal to $2$ and $3$:
1. If there are any other prime divisors ($n > 1$ after dividing out all $2$s and $3$s), we print `-1` because it can never become a power of $6$.
2. If the number of $2$s is greater than the number of $3$s, we also print `-1` because we can only multiply by $2$, never divide by $2$ independently.
3. If the number of $3$s is greater than or equal to the number of $2$s, we can apply the "multiply by $2$" operation $x$ times, where $x = \text{count}(3) - \text{count}(2)$, to balance the factors.

The total number of operations is $\text{count}(3) + (\text{count}(3) - \text{count}(2))$, which simplifies to:
$$2 \times \text{count}(3) - \text{count}(2)$$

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
    // 2 variables to count 2s and 3s divisors out of number:
    int tows(0),threes(0);

    // while loop to count 2s works in O(log2(n))
    while(n%2==0){
        tows++;
        n/=2;
    }
    // while loop to count 3s works in O(log3(n))
    while(n%3==0){
        threes++;
        n/=3;
    }
    // now if the n is more than 1 then it has other divisors than 2 and 3
    // and can't be power of 6
    // and if the twos are more than three we can't make it also
    if(n>1 or tows>threes){cout<<-1<<endl;return;}

    // here the answer is (3s) + (3s-2s) we can also write it like 2*num(3)-num(2)
    // simple math huh?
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