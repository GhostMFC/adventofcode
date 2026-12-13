#include <bits/stdc++.h>
#define All(x) x.begin(),x.end()
using namespace std;

using ll=long long;

struct NTT{
    static constexpr int P=998244353;
    static constexpr int G=3,GI=332748118;

    int q_Pow(ll a,int b){
        ll res=1;
        for(;b;b>>=1,a=a*a%P)
            if(b&1) res=res*a%P;
        return res;
    }

    void ntt(vector<int>& a,int op){
        int n=a.size();
        for(int i=1,j=0;i<n;++i){
            int bit=n>>1;
            for(;j&bit;bit>>=1) j^=bit;
            j^=bit;
            if(i<j) swap(a[i],a[j]);
        }

        for(int len=2;len<=n;len<<=1){
            int mid=len>>1;
            ll wn=q_Pow(op==1?G:GI,(P-1)/len);
            for(int i=0;i<n;i+=len){
                ll wk=1;
                for(int j=0;j<mid;++j,wk=wk*wn%P){
                    int x=a[i+j];
                    int y=wk*a[i+j+mid]%P;
                    a[i+j]=(x+y)%P;
                    a[i+j+mid]=(x-y+P)%P;
                }
            }
        }

        if(op==-1){
            ll inv_n=q_Pow(n,P-2);
            for(auto &x:a) x=x*inv_n%P;
        }
    }

    vector<int> mul(vector<int> a,vector<int> b){
        if(a.empty()||b.empty()) return {};
        int m=a.size()+b.size()-1,n=1;
        while(n<m) n<<=1;
        assert(n<=(1<<23));

        a.resize(n);
        b.resize(n);

        ntt(a,1);
        ntt(b,1);
        for(int i=0;i<n;++i)
            a[i]=1ll*a[i]*b[i]%P;
        ntt(a,-1);

        a.resize(m);
        return a;
    }
}ntt;

#define DEBUG_ENABLE 1 // 1 open, 0 close

#if DEBUG_ENABLE
  #define DE(...) std::cerr << "DEBUG: " << __VA_ARGS__ << std::endl
#else
  #define DE(...) ((void)0)
#endif

signed main(){
    string ss,s="";
    while(getline(cin,ss)) s+=ss;

    int len=s.length();
    vector<int> a(len),b(len);

    auto get_ab=[&](char ch,bool type) -> void {
        for(int i=0;i<len;++i)
            a[i]=((s[i]==ch)==type);
        b=a; reverse(All(b));
    };

    vector<vector<int>> f;
    get_ab('?',0);
    f.push_back(ntt.mul(a,b));
    for(auto &ch:string("roygbv")){
        get_ab(ch,1);
        f.push_back(ntt.mul(a,b));
    }

    // DE(len);

    vector<int> bad(len+1);
    for(int d=1;d<len;++d){
        // DE(d);
        bad[d]=f[0][len-d-1];
        for(int i=1;i<=6;++i)
            bad[d]-=f[i][len-d-1];
    }

    // DE("");

    for(int d=1;d<=len;++d){
        bool tag=true;
        for(int j=d;j<=len;j+=d)
            if(bad[j]){
                tag=false;
                break;
            }
        if(tag){
            cout<<d<<'\n';
            break;
        }
    }
}