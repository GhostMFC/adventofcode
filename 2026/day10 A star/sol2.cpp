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

int solve(vector<string> &mp){
    int n=mp.size()-1,m=mp[1].size()-1;
    auto valid=[&](int x,int y) -> bool {
        if(x<=0||y<=0||x>n||y>m||mp[x][y]=='#') return false;
        return true;
    };

    vector<vector<int>> a_dis(n+1,vector<int>(m+1,-1));
    auto bfs=[&](int gx,int gy) -> void {
        queue<array<int,2>> q;
        q.push({gx,gy});
        a_dis[gx][gy]=0;
        while(q.size()){
            auto [sx,sy]=q.front();
            q.pop();
            for(int k=0;k<4;++k){
                int x=sx+dx[k],y=sy+dy[k];
                if(valid(x,y)&&a_dis[x][y]==-1){
                    a_dis[x][y]=a_dis[sx][sy]+1;
                    q.push({x,y});
                }
            }
        }
    };

    for(int i=1;i<=n;++i)
        for(int j=1;j<=m;++j)
            if(mp[i][j]=='S')
                bfs(i,j);

    auto h=[&](vector<array<int,2>> pt) -> int {
        int res=0;
        for(auto &[x,y]:pt)
            res=max(res,a_dis[x][y]);
        return res;
    };

    vector<array<int,2>> st;
    for(int i=1;i<=n;++i)
        for(int j=1;j<=m;++j)
            if(mp[i][j]=='@')
                st.push_back({i,j});

    map<vector<array<int,2>>,int> dist;
    dist[st]=0;
    priority_queue<pair<int,vector<array<int,2>>>> pq;
    pq.push({-h(st),st});
    while(pq.size()){
        auto [dis,cur]=pq.top(); pq.pop();
        dis=-dis;
        if(dis!=dist[cur]+h(cur)) continue;

        bool all_S=true;
        for(auto &[sx,sy]:cur){
            if(mp[sx][sy]!='S'){
                all_S=false;
                break;
            }
        }
        if(all_S) return dist[cur];
        for(int k=0;k<4;++k){
            vector<array<int,2>> nxt;
            for(auto &[x,y]:cur){
                if(valid(x+dx[k],y+dy[k]))
                    nxt.push_back({x+dx[k],y+dy[k]});
                else nxt.push_back({x,y});
            }
            if(!dist.count(nxt)||dist[nxt]>dist[cur]+1){
                dist[nxt]=dist[cur]+1;
                pq.push({-(dist[nxt]+h(nxt)),nxt});
            }
        }
    }
    return -1;
}

signed main(){
    IOS

    string s;
    vector<string> mp(1);
    while(getline(cin,s)){
        if(s.empty()){
            int res=solve(mp);
            cout<<res<<'\n';
            final_ans*=res;
            mp.clear();
        }
        s=" "+s;
        mp.push_back(s);
    }
    // cout<<mp.size()<<'\n';
    cout<<"Final Ans = "<<final_ans<<'\n';
}
/*
458
*/