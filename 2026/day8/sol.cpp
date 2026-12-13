#include <bits/stdc++.h>
#define All(x) x.begin(),x.end()
#define IOS ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
using namespace std;

signed main(){
    string s;
    cin>>s;
    int st,len;
    cin>>st>>len;
    int N=1;
    while(s.size()<st+len){
        string t="";
        for(int i=N-1+N-1;i>=N-1;--i)
            t+=s[i];
        s+=t;
        ++N;
    }

    // cout<<s<<'\n';
    cout<<s.substr(st-1,len)<<'\n';
}