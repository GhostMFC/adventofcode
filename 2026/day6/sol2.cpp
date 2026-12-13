#include <bits/stdc++.h>
using namespace std;

int dx[4]={1,0,-1,0},dy[4]={0,1,0,-1};

signed main(){
    int u,n=2026;
    vector<int> _in(2027);
    vector<vector<int>> G(2027);
    while(scanf("%d-",&u)!=EOF){
        int v; bool END=false;
        while(!END&&scanf("%d",&v)){
            _in[u]++,_in[v]++;
            G[u].push_back(v);
            G[v].push_back(u);
            char ch;
            if(scanf("%c",&ch)==EOF) END=true;
            if(ch=='#') END=true;// for test
            if(ch=='\n') break;
        }
        if(END) break;
    }
    
    vector<vector<int>> dis(n+1,vector<int>(n+1,-1));
    for(int i=1;i<=n;++i){
        dis[i][i]=0;
        queue<int> q;
        q.push(i);
        while(q.size()){
            int u=q.front();
            q.pop();
            for(auto &v:G[u])
                if(dis[i][v]==-1){
                    dis[i][v]=dis[i][u]+1;
                    q.push(v);
                }
        }
    }

    auto m_dis=[&](array<int,2> A,array<int,2> B) -> int {
        return abs(A[0]-B[0])+abs(A[1]-B[1]);
    };

    vector<pair<int,array<int,2>>> pt;
    pt.push_back({1,{47,30}});
    pt.push_back({2,{29,59}});
    pt.push_back({3,{56,35}});

    vector<int> corner;
    for(int i=1;i<=n;++i)
        if(_in[i]==2)
            corner.push_back(i);
    
    vector<array<int,2>> cor(n+1,{-1,-1});
    // for(int i=0;i<4;++i)
    //     for(int j=i+1;j<4;++j)
    //         cerr<<corner[i]<<' '<<corner[j]<<": "<<dis[corner[i]][corner[j]]<<'\n';
    // 33  640
    //1252 801
    // total = 1681 = 41 ^ 2
    cor[33]={1,1};
    cor[640]={1,41};
    cor[1252]={41,1};
    cor[801]={41,41};

    auto check=[&](int id,array<int,2> o) -> bool {
        for(auto &c:corner)
            if(m_dis(o,cor[c])!=dis[id][c])
                return false;
        return true;
    };

    vector<vector<int>> mAp(n+1,vector<int>(n+1));
    mAp[1][1]=33,mAp[1][41]=640,mAp[41][1]=1252,mAp[41][41]=801;
    auto dfs=[&](auto &self,int u,int x,int y) -> void {
        mAp[x][y]=u;
        for(auto &v:G[u])
            if(cor[v][0]==-1){
                for(int k=0;k<4;++k){
                    array<int,2> npt={x+dx[k],y+dy[k]};
                    if(check(v,npt)){
                        cor[v]=npt;
                        self(self,v,npt[0],npt[1]);
                    }
                }
            }
    };

    dfs(dfs,33,1,1);
    for(int i=1;i<=41;++i,cout<<'\n')
        for(int j=1;j<=41;++j)
            cout<<setw(4)<<mAp[i][j]<<' ';
}