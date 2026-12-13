#include <bits/stdc++.h>
#define All(x) x.begin(),x.end()
#define IOS ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
using namespace std;

using ll=long long;

signed main(){
    IOS

    auto get_=[&](auto &self,string s,int n,ll x) -> char {
        // cerr<<x<<'\n';
        if(x<=n) return s[x-1];
        // n + (1 + 2 + 3 + ... + N) < x
        // (1 + N) * N < 2 * (x - n)
        ll L=0,R=1e9;
        while(L<R){
            ll mid=(L+R+1)>>1;
            if((1+mid)*mid<2LL*(x-n)) L=mid;
            else R=mid-1;
        }
        // cerr<<x<<'\n';
        
        ll res=L+1+1-(x-n-(1+L)*L/2);
        return self(self,s,n,L+res);
    };

    string s;
    cin>>s;
    int n=s.length();
    ll st,len;
    ll base=100000000000000LL;
    // ll base=0;
    cin>>st>>len; st+=base;

    // cerr<<get_(get_,s,n,st)<<'\n';

    for(ll x=0;x<len;++x)
        cout<<get_(get_,s,n,x+st);
}