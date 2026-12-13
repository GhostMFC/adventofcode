#include <bits/stdc++.h>
using namespace std;

signed main(){
    int u,n=0;
    vector<int> _in(2027);
    vector<vector<int>> G(2027);
    while(scanf("%d-",&u)!=EOF){
        int v; bool END=false;
        n=max(n,u);
        while(!END&&scanf("%d",&v)){
            _in[u]++,_in[v]++;
            G[u].push_back(v);
            G[v].push_back(u);
            char ch;
            if(scanf("%c",&ch)==EOF) END=true;
            if(ch=='#') END=true;// for test
            if(ch=='\n') break;
            n=max(n,v);
        }
        if(END) break;
    }

    // cerr<<n<<'\n';
    vector<int> corner;
    int total=0;
    for(int i=1;i<=n;++i){
        if(_in[i]==2)
            corner.push_back(i);
        total+=(!!_in[i]);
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

    for(int i=1;i<=n;++i){
        int lst=-1;
        for(int c:corner){
            if(lst==-1) lst=dis[c][i];
            else if(lst!=dis[c][i]){
                lst=-1;
                break;
            }
        }
        if(lst!=-1){
            cout<<i<<'\n';
            break;
        }
    }

    cout<<total<<'\n';
}