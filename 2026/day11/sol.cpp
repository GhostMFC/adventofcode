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

signed main(){
    IOS

    ll acc=2026;
    string s;
    while(cin>>s){
        // DE(s);
        if(s=="=") cin>>s;
        else cin>>s>>s; // = ?
        
        if(s[0]=='a'){// acc
            char sign; cin>>sign;
            ll x,y; cin>>x;
            cin>>s;
            if(s=="acc"){
                acc += (sign=='+'?1:-1) * x;
                continue;
            }
            cin>>s>>s>>y;
            if(s==">"){
                if(acc > y)
                    acc += (sign=='+'?1:-1) * x;
            } else{
                if(acc < y)
                    acc += (sign=='+'?1:-1) * x;
            }
            // DE(y);
        } else{
            ll x=stoll(s);
            char sign; cin>>sign;
            cin>>s>>s;
            if(s=="acc"){
                acc = x + (sign=='+'?1:-1) * acc;
                continue;
            }
            cin>>s>>s; // acc if acc >/<
            ll y; cin>>y;
            if(s==">"){
                if(acc > y)
                    acc = (sign=='+'?1:-1) * acc + x;
            } else{
                if(acc < y)
                    acc = (sign=='+'?1:-1) * acc + x;
            }
        }
    }
    cout<<acc<<'\n';
}