#include <bits/stdc++.h>
#define All(x) x.begin(),x.end()
#define IOS ios::sync_with_stdio(false),cin.tie(0),cout.tie(0);
using namespace std;

#define DEBUG_ENABLE 1 // 1 open, 0 close

#if DEBUG_ENABLE
  #define DE(...) std::cerr << "DEBUG: " << __VA_ARGS__ << std::endl
#else
  #define DE(...) ((void)0)
#endif

signed main(){
    IOS
    int cnt=0;
    map<string,int> mp;
    map<int,string> name;
    vector<array<double,2>> cor(1);

    const int N=3000;

    vector<bool> sure(N+5);
    vector<vector<array<int,4>>> G(N+5);

    auto new_name=[&](string &s) -> void {
        if(!mp.count(s)){
            mp[s]=++cnt;
            name[cnt]=s;
            cor.push_back({0,0});
            sure[cnt]=false;
        }
    };

    string b;

    vector<map<pair<int,int>,int>> tag(N+5);

    while(cin>>b){
        new_name(b);

        string s; cin>>s;//is
        char ch; cin>>ch;
        if(ch=='+'||ch=='-'){
            int sign=(ch=='+'?1:-1);
            array<int,4> a; a[0]=mp[b];
            cin>>a[1]>>ch>>a[2]; a[1]*=sign;
            a[3]=1;//type
            cin>>s;// from
            string A; cin>>A;
            new_name(A);
            G[mp[A]].push_back(a);
            G[mp[b]].push_back({mp[A],-a[1],-a[2],1});
        } else if(ch=='a'){//at
            cin>>ch;
            cin>>cor[mp[b]][0];
            cin>>ch;// ,
            cin>>cor[mp[b]][1];
            sure[mp[b]]=true;
        } else{
            cin>>s;// between
            string A,B; cin>>A>>B>>B;
            new_name(A); new_name(B);
            G[mp[A]].push_back({mp[b],0,0,2});
            G[mp[B]].push_back({mp[b],0,0,2});

            G[mp[b]].push_back({mp[A],0,0,3});
            G[mp[B]].push_back({mp[A],0,0,4});

            G[mp[b]].push_back({mp[B],0,0,3});
            G[mp[A]].push_back({mp[B],0,0,4});

            tag[mp[b]][{mp[A],mp[B]}]=1;
            tag[mp[A]][{mp[B],mp[b]}]=2;
            tag[mp[B]][{mp[A],mp[b]}]=2;
        }
    }

    // for(auto &[name,id]:mp) cerr<<id<<' '<<name<<'\n';
    
    // cerr<<"in_deg: \n";
    // for(int i=1;i<=cnt;++i) cerr<<i<<" "<<_in[i]<<'\n';

    // int max_in=0;
    // for(int i=1;i<=cnt;++i)
    //     max_in=max(max_in,_in[i]);;
    // cerr<<max_in<<'\n';
    //
    // -> max_in = 6

    queue<int> q;
    for(int i=1;i<=cnt;++i)
        if(sure[i])
            q.push(i);
    
    vector<vector<int>> rec(cnt+1);
    vector<int> div2(cnt+1);
    while(q.size()){
        int u=q.front();
        q.pop();
        // cerr<<u<<' '<<name[u]<<' '<<cor[u][0]<<' '<<cor[u][1]<<'\n';
        for(auto &[v,x,y,tp]:G[u]){
            if(sure[v]) continue;
            if(tp==1){
                sure[v]=true;
                q.push(v);
                cor[v]={cor[u][0]+x,cor[u][1]+y};
            } else{
                // cerr<<u<<' '<<name[u]<<" "<<v<<' '<<name[v]<<' '<<div2[v]<<'\n';
                if(rec[v].empty()) rec[v].push_back(u);
                else{
                    for(auto &u2:rec[v]){
                        if(tag[v].count({u2,u})){
                            sure[v]=true;
                            q.push(v);
                            if(tag[v][{u2,u}]==1)
                                cor[v]={(cor[u2][0]+cor[u][0])/2,(cor[u2][1]+cor[u][1])/2};
                            else
                                cor[v]={2*cor[u][0]-cor[u2][0],2*cor[u][1]-cor[u2][1]};
                            // cerr<<"HERE!\n";
                            break;
                        } else if(tag[v].count({u,u2})){
                            sure[v]=true;
                            q.push(v);
                            if(tag[v][{u,u2}]==1)
                                cor[v]={(cor[u2][0]+cor[u][0])/2,(cor[u2][1]+cor[u][1])/2};
                            else
                                cor[v]={2*cor[u2][0]-cor[u][0],2*cor[u2][1]-cor[u][1]};
                            break;
                        }
                    }

                    rec[v].push_back(u);
                }
            }
        }
    }

    // for(auto &[name,id]:mp){
    //     cerr<<id<<" "<<name<<": "<<cor[id][0]<<" "<<cor[id][1]<<'\n';
    // }
    string g="X";
    if(sure[mp[g]]) cout<<cor[mp[g]][0]<<" "<<cor[mp[g]][1]<<'\n';
    else cout<<"NOT FOUND!\n";
}