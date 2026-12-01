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