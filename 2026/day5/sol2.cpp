#include <bits/stdc++.h>
#define All(x) x.begin(),x.end()
using namespace std;

signed main(){
    
    int ans=0;
    unordered_map<int,bool> tag;
    auto dfs=[&](auto &self,int round,int number) -> void {
        if(number>9999) return ;
        if(!tag.count(number)){
            tag[number]=true;
            ans+=number;
        } else return ;
        // if(round<=0) return ;

        self(self,round-1,number/3);// /3
        self(self,round-1,number*5);
        self(self,round-1,number*8);
        self(self,round-1,number/10);// bksp
        self(self,round-1,number*10+9);
        self(self,round-1,number*10+2);
        //0->3
        if(!number) self(self,round-1,3);
        else{
            int tmp=number,res=0,_10=1;
            while(tmp){
                int p=tmp%10;
                if(p==0) p=3;
                res+=_10*p;
                _10*=10;
                tmp/=10;
            }
            self(self,round-1,res);
        }

        //1->9
        {
            int tmp=number,res=0,_10=1;
            while(tmp){
                int p=tmp%10;
                if(p==1) p=9;
                res+=_10*p;
                _10*=10;
                tmp/=10;
            }
            self(self,round-1,res);
        }

        {
            int tmp=number,res=0,_10=1;
            while(tmp){
                int p=tmp%8;
                res=res+p*_10;
                tmp/=8;
                _10*=10;
            }
            self(self,round-1,res);
        }
    };

    dfs(dfs,3,0);
    // vector<int> a;
    // for(auto &[x,y]:tag)
    //     a.push_back(x);
    // sort(All(a));
    // for(auto &x:a) cerr<<x<<'\n';
    cout<<ans<<'\n';
}