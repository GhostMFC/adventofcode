#include <bits/stdc++.h>
using namespace std;

signed main(){
    string ss,s=""; int ans=0;
    while(getline(cin,ss)) s+=ss;
    {
        int len=s.length();
        string t=s;
        for(int i=0;i<len;++i){
            bool tag=true;
            s=t;
            for(int j=i+1;j<len;++j){
                if(s[j]=='?') continue;
                if(s[j%(i+1)]=='?') s[j%(i+1)]=s[j];
                else if(s[j]!=s[j%(i+1)]){ tag=false; break;}
            }
            if(tag){
                // cerr<<i+1<<'\n';
                ans+=i+1;
                break;
            }
        }
    }
    cout<<ans<<'\n';
}