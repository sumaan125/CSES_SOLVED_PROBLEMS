#include<bits/stdc++.h>
using namespace std;
int main(){
    int n,q,ch,a,b,k,u;
    cin>>n>>q;
    vector<int> A(n);
    for(int i=0;i<n;i++){
        cin>>A[i];
    }
    vector<long long> FT(n+1,0);
    auto built=[&]()->void{
        for(int i=1;i<=n;i++){
            FT[i]+=A[i-1];
            int j=i+(-i&i);
            if(j<=n){
                FT[j]+=FT[i];
            }
        }
    };
    auto update=[&](int idx,int val)->void{
        int delta=val-A[idx-1];
        A[idx-1]=val;
        for(int i=idx;i<=n;i+=-i&i){
            FT[i]+=delta;
        }
    };
    auto query=[&](int idx)->long long{
        long long ans=0;
        for(int i=idx;i>0;i-=(-i&i)){
            ans+=FT[i];
        }
        return ans;
    };
    built();
    for(int i=0;i<q;i++){
        cin>>ch;
        if(ch==1){
            cin>>k>>u;
            update(k,u);
        } else{
            cin>>a>>b;
            cout<<query(b)-query(a-1)<<endl;
        }
    }
}