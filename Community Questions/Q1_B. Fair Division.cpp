// Problem: B. Fair Division
// Link: https://codeforces.com/contest/1472/problem/B
// Rating: 800
// Idea: count the numbers
// Complexity: O(n)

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

// the basic idea here in this question is that to divide the weights into
// 2 kids evenly then the total should be even
// and we need to check if there is odd number of 2 grams and no 1 gram candies
// because then we can divide them into 2 kids, (someone will end up with 2 more grams)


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