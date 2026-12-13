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

bool check(const vector<string>& s){
    int n=s.size(),m=s[0].size();
    // 方向：上、右、下、左
    int dx[]={-1,0,1,0};
    int dy[]={0,1,0,-1};

    map<char,int> mp={
        {'|',5}, {'-',10},
        {'F',6}, {'7',12},
        {'L',3}, {'J',9}
    };

    int tot=0,sx=-1,sy=-1;

    // 检查所有走线是否合法
    for(int i=0;i<n;++i)
        for(int j=0;j<m;++j){
            if(s[i][j]=='#') continue;
            if(!mp.count(s[i][j])) return false;
            ++tot;
            sx=i,sy=j;

            for(int k=0;k<4;++k){
                if(!(mp[s[i][j]]>>k&1)) continue;

                int x=i+dx[k],y=j+dy[k];
                if(x<0||x>=n||y<0||y>=m)
                    return false;

                if(!mp.count(s[x][y]))
                    return false;

                if(!(mp[s[x][y]]>>((k+2)%4)&1))
                    return false;
            }
        }

    if(!tot) return false;

    // BFS 检查是否只有一个连通分量
    vector<vector<bool>> vis(n,vector<bool>(m));
    queue<pair<int,int>> q;
    q.push({sx,sy});
    vis[sx][sy]=true;

    int cnt=0;
    while(q.size()){
        auto [i,j]=q.front();
        q.pop();
        ++cnt;

        for(int k=0;k<4;++k){
            if(!(mp[s[i][j]]>>k&1)) continue;

            int x=i+dx[k],y=j+dy[k];
            if(vis[x][y]) continue;

            vis[x][y]=true;
            q.push({x,y});
        }
    }

    return cnt==tot;
}

signed main(){
    IOS
    string tmp;
    vector<string> s;
    while(getline(cin,tmp))
        s.push_back(tmp);
    cout<<(check(s)?"YES":"NO")<<'\n';
}