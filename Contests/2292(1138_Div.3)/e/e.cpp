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