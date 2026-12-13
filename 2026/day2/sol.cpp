#include <bits/stdc++.h>
using namespace std;

signed main(){
    string s;
    cin>>s;
    vector<int> tot(6);
    for(auto &ch:s){
        if(ch=='r') tot[0]++;
        else if(ch=='o') tot[1]++;
        else if(ch=='y') tot[2]++;
        else if(ch=='g') tot[3]++;
        else if(ch=='b') tot[4]++;
        else if(ch=='v') tot[5]++;
    }

    int cur=0;
    for(int i=0;i<s.length();++i){
        int mx=0,k=-1;
        for(int j=0;j<6;++j){
            if(tot[j]){
                int p=cur+1,t=1;
                while(p%6!=j) ++t,++p;
                if(mx<t) mx=t,k=j;
            }
        }
        tot[k]--;
        cur+=mx;
        cerr<<mx<<' '<<k<<'\n';
    }
    cout<<cur<<'\n';
}