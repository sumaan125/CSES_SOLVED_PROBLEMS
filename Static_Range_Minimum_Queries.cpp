#include<bits/stdc++.h>
using namespace std;
vector<vector<int>> SparseTree;
void build(vector<int>& A,int n){
    int m=(int)log2(n)+1;
    SparseTree.resize(m,vector<int>(n));
    SparseTree[0]=A;
    for(int i=1;i<m;i++){
        for(int j=0;j<=n-(1<<i);j++){
            SparseTree[i][j]=min(SparseTree[i-1][j],SparseTree[i-1][j+(1<<(i-1))]);
        }
    }
}
int query(int l,int r){
    int cnt=r-l+1;
    int i=log2(cnt);
    return min(SparseTree[i][l],SparseTree[i][r-(1<<i)+1]);
}
int main(){
    int n,q;
    cin>>n>>q;
    vector<int> A(n);
    for(int i=0;i<n;i++){
        cin>>A[i];
    }
    build(A,n);
    for(int i=0;i<q;i++){
        int a,b;
        cin>>a>>b;
        a--; b--;
        cout<<query(a,b)<<endl;
    }
}