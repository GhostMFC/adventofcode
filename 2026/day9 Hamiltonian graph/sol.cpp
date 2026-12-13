#include <bits/stdc++.h>
#define All(x) x.begin(),x.end()
#define IOS ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
using namespace std;

#define DEBUG_ENABLE 1 // 1 open, 0 close

#if DEBUG_ENABLE
    #define DE(...) std::cerr << "DEBUG: " << __VA_ARGS__ << std::endl
#else
    #define DE(...) ((void)0)
#endif

using ll=long long;

int dx[4]={1,0,-1,0},dy[4]={0,1,0,-1};

signed main(){
    IOS

    string s;
    vector<string> mp(1);
    while(getline(cin,s)){
        s=" "+s;
        mp.push_back(s);
    }
    
    int n=mp.size()-1,m=mp[1].size()-1;

    using arr2=array<int,2>;
    queue<arr2> q;
    for(int i=1;i<=n;++i)
        for(int j=1;j<=m;++j)
            if(mp[i][j]!='.')
                q.push({i,j});
    //corners :
    if(mp[1][1]=='.') mp[1][1]='F',q.push({1,1});
    if(mp[n][m]=='.') mp[n][m]='J',q.push({n,m});
    if(mp[n][1]=='.') mp[n][1]='L',q.push({n,1});
    if(mp[1][m]=='.') mp[1][m]='7',q.push({1,m});

    auto match=[&](int x,int y,string ch) -> bool {
        if(x<=0||y<=0||x>n||y>m) return false;
        return ch.find(mp[x][y])!=string::npos;
    };

    auto check=[&](int x,int y) -> bool {
        if(x<=0||y<=0||x>n||y>m||mp[x][y]!='.') return false;
        bool in_q=false;;
        int link=match(x+1,y,"|LJ")+match(x,y+1,"-J7")+match(x-1,y,"|7F")+match(x,y-1,"-FL");
        int dead=!match(x+1,y,"|LJ.")+!match(x,y+1,"-J7.")+!match(x-1,y,"|7F.")+!match(x,y-1,"-FL.");
        if(!link){
            if(dead<2) return false;// else dead = 2
            if(match(x+1,y,".")&&match(x-1,y,".")) mp[x][y]='|',in_q=true;
            if(match(x,y+1,".")&&match(x,y-1,".")) mp[x][y]='-',in_q=true;
            if(match(x+1,y,".")&&match(x,y+1,".")) mp[x][y]='F',in_q=true;
            if(match(x,y+1,".")&&match(x-1,y,".")) mp[x][y]='L',in_q=true;
            if(match(x-1,y,".")&&match(x,y-1,".")) mp[x][y]='J',in_q=true;
            if(match(x+1,y,".")&&match(x,y-1,".")) mp[x][y]='7',in_q=true;
        } else if(link==2){
            if(match(x+1,y,"|LJ")&&match(x-1,y,"|F7")) mp[x][y]='|',in_q=true;
            if(match(x,y-1,"-FL")&&match(x,y+1,"-7J")) mp[x][y]='-',in_q=true;
            if(match(x+1,y,"|LJ")&&match(x,y+1,"-7J")) mp[x][y]='F',in_q=true;
            if(match(x,y+1,"-7J")&&match(x-1,y,"|F7")) mp[x][y]='L',in_q=true;
            if(match(x-1,y,"|F7")&&match(x,y-1,"-FL")) mp[x][y]='J',in_q=true;
            if(match(x+1,y,"|LJ")&&match(x,y-1,"-FL")) mp[x][y]='7',in_q=true;
        } else{// link==1
            if(dead<2) return false;//dead==2
            if(match(x+1,y,"|LJ.")&&match(x-1,y,"|F7.")) mp[x][y]='|',in_q=true;
            if(match(x,y-1,"-FL.")&&match(x,y+1,"-7J.")) mp[x][y]='-',in_q=true;
            if(match(x+1,y,"|LJ.")&&match(x,y+1,"-7J.")) mp[x][y]='F',in_q=true;
            if(match(x,y+1,"-7J.")&&match(x-1,y,"|F7.")) mp[x][y]='L',in_q=true;
            if(match(x-1,y,"|F7.")&&match(x,y-1,"-FL.")) mp[x][y]='J',in_q=true;
            if(match(x+1,y,"|LJ.")&&match(x,y-1,"-FL.")) mp[x][y]='7',in_q=true;
        }

        return in_q;
    };

    ll cost=0;
    while(q.size()){
        auto [x,y]=q.front();
        q.pop();

        for(int k=0;k<4;++k){
            if(check(x+dx[k],y+dy[k]))
                q.push({x+dx[k],y+dy[k]});
        }
    }

    map<char,int> t;
    t['|']=2,t['-']=3,t['F']=5,t['7']=7,t['L']=11,t['J']=13;
    for(int i=1;i<=n;++i){
        for(int j=1;j<=m;++j){
            cout<<mp[i][j];
            int c=i+1000*(j-1);
            cost+=1LL*c*t[mp[i][j]];
            // if(mp[i][j]=='.'){
            //     cout<<"WRONG\n";
            //     return 0;
            // }
        }
        cout<<'\n';
    }
    cout<<cost<<'\n';
}