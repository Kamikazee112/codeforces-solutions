// Problem: B. Multiply by 2, divide by 6
// Link: https://codeforces.com/contest/1374/problem/B
// Rating: 900
// Idea: count certain divisors of a number
// Complexity: O(log(n))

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

// here we have 2 options:
// op1: divide by 6 
// op2: multibly by 2
// and we need to make n=1 after the operation 
// we can see that option 2 will never make the n equal to 1 so we will use op 1

// when does option 1 make the n equal to 1?
// when the n is a pow of 6 as (pow(6,x)=n) then x is the number of operations
// in other words (6*6*6*6)=(2*2*2*2)*(3*3*3*3)
// so we could count the number of divisors equal to 2 and 3 
// and if there are other divisors we print -1, it will never be power of 6
// if the number of 2s are more than 3s then we also can't make it -> -1.
// but it the number of 3s are more than 2s then we can add op1*x 
// here x is equal to difference num(3)-num(2)
// and that's how we are going to solve this question.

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
    // and can'2 be power of 6
    // and if the twos are more than three we can't make it also
    if(n>1 or tows>threes){cout<<-1<<endl;return;}

    // here the answer is (3s) +(3s-2s) we can also write it like 2*num(3)-num(2)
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