#include <bits/stdc++.h>
#define All(x) x.begin(),x.end()
#define IOS ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
using namespace std;

#define DEBUG_ENABLE 0 // 1 open, 0 close

#if DEBUG_ENABLE
    #define DE(...) std::cerr << "DEBUG: " << __VA_ARGS__ << std::endl
#else
    #define DE(...) ((void)0)
#endif

using ll=long long;

int dx[4]={1,0,-1,0},dy[4]={0,1,0,-1};

ll final_ans=1;

void solve(vector<string> &mp){
    int n=mp.size()-1,m=mp[1].size()-1;
    auto match=[&](int x,int y,char ch) -> bool {
        if(x<=0||y<=0||x>n||y>m||mp[x][y]!=ch) return false;
        return true;
    };

    using arr2=array<int,2>;
    vector<vector<int>> dis(n+1,vector<int>(m+1));
    vector<vector<bool>> vis(n+1,vector<bool>(m+1));
    auto bfs=[&](int sx,int sy) -> int {
        queue<arr2> q;
        q.push({sx,sy});
        dis[sx][sy]=0;
        vis[sx][sy]=true;
        while(q.size()){
            auto [x,y]=q.front(); q.pop();
            if(mp[x][y]=='S')
                return dis[x][y];
            for(int k=0;k<4;++k){
                int tx=x+dx[k],ty=y+dy[k];
                if(vis[tx][ty]) continue;
                if(match(tx,ty,'.')||match(tx,ty,'S')){
                    dis[tx][ty]=dis[x][y]+1;
                    q.push({tx,ty});
                    vis[x][y]=true;
                }
            }
        }
        return 0;
    };

    ll ans=0;
    for(int i=1;i<=n;++i)
        for(int j=1;j<=m;++j)
            if(mp[i][j]=='@')
                ans+=bfs(i,j);
    cout<<ans<<'\n';
    final_ans*=ans;
}

signed main(){
    IOS

    string s;
    vector<string> mp(1);
    while(getline(cin,s)){
        if(s.empty()){
            solve(mp);
            // cout<<mp.size()<<": \n";
            mp.clear();
        }
        s=" "+s;
        mp.push_back(s);
    }
    // cout<<mp.size()<<'\n';
    cout<<"Final Ans = "<<final_ans<<'\n';
}