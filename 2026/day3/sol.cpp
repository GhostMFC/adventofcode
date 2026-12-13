#include <bits/stdc++.h>
using namespace std;

signed main(){
    vector<string> mp;
    string tmp;
    while(getline(cin,tmp)) mp.push_back(tmp);
    int n=mp.size(),m=mp[0].size();
    
    int ans=0;
    int mx=max(n,m);
    for(int i=0;i<n-1;++i)
        for(int j=0;j<m-1;++j)
            if(mp[i][j]=='#'){
                for(int x=1;x<mx;++x)
                    for(int y=1;y<mx;++y){
                        if(!x&&!y) continue;
                        if(i+x>=n||j+y>=m||mp[i+x][j+y]=='.') continue;
                        if(i+x+y>=n||j+y-x<0||mp[i+x+y][j+y-x]=='.') continue;
                        if(i+y>=n||j-x<0||mp[i+y][j-x]=='.') continue;
                        ++ans;
                        // cerr<<i<<" "<<j<<" "<<x<<" "<<y<<"\n"; 
                    }
            }

    for(int i=0;i<n-1;++i)
        for(int j=0;j<m-1;++j)
            for(int a=1;i+a<n&&j+a<m;++a)
                if(mp[i][j]=='#'&&mp[i+a][j]=='#'&&mp[i][j+a]=='#'&&mp[i+a][j+a]=='#')
                    ans++;
                
    cout<<ans<<'\n';
}