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


//what a great question!!
const int MAXN=1e5+5;
vector<int> edges[2][MAXN];
int vis1[MAXN],color[MAXN];
bool vis2[MAXN];
 
bool dfs(int inx,int cant){
    if(vis1[inx]==2)return 0;
    if(vis1[inx]==1 and color[inx]==cant)return 1;
    vis1[inx]=1;
    color[inx]=cant;
    if(cant!=0){
        for(auto x:edges[1][inx]){
            if(dfs(x,0))return 1;
        }
    }
    if(cant!=1){
        for(auto x:edges[0][inx]){
            if(dfs(x,1))return 1;
        }
    }
    vis1[inx]=2;
    return 0;
}
 
void visit(int inx){
    vis2[inx]=1;
    for(auto x:edges[1][inx]){
        if(!vis2[x])visit(x);
    }
    for(auto x:edges[0][inx]){
        if(!vis2[x])visit(x);
    }
}
 
void solve(){
    int n,m;
    cin>>n>>m;
    for(int i=0;i<m;i++){
        int u,v,w;
        cin>>u>>v>>w;
        w--;
        edges[w][u].pb(v);
        edges[w][v].pb(u);
    }
    int ans(0);
    for(int i=1;i<=n;i++){
        if(vis2[i])continue;
        if(vis1[i])continue;
        if(dfs(i,0)){
            ans++;
            visit(i);
        }
        else if(dfs(i,1)){
            ans++;
            visit(i);
        }
    }
    cout<<ans<<endl;
    for(int i=1;i<=n;i++){
        edges[0][i].clear();
        edges[1][i].clear();
        vis1[i]=0;
        vis2[i]=0;
    }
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