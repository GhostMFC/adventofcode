#include <bits/stdc++.h>
#define All(x) x.begin(),x.end()

signed main(){
    int x;
    std::vector<std::pair<int,int>> a(1001);
    for(int i=1;i<=1000;++i)
        a[i]={0,i};
    while(scanf("%d",&x)!=EOF)
        a[x].first++;
    sort(All(a),std::greater<std::pair<int,int>>());
    // for(int i=0;i<3;++i)
    //     std::cout<<a[i].second<<" ";
    
    sort(All(a));
    for(int i=0;i<=1000;++i)
        if(a[i].first!=0){
            for(int j=0;j<3;++j)
                std::cout<<a[i+j].second<<" ";
            break;
        }
}