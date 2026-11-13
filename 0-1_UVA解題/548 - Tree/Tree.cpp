#include<bits/stdc++.h>
using namespace std;

string in, post;
int n,ans=INT_MAX, MIN=INT_MAX;

void dfs(int inL, int inR, int postL, int postR, int Sum){
    if ((inR-inL)==1){
        Sum+=in[inL];
        if (Sum<MIN){
            ans=inL;
            MIN=Sum;
        }
        else if(Sum==MIN && inL<ans) ans=inL;
        return;
    }
    else if((inR-inL)==0) return;
    
    char root = post[postR];
    int rootIndex = in.find(root, inL); //inorder
    dfs(inL, rootIndex-1,  postL, postL+(rootIndex-1-inL), Sum+(root-'0')); //左子樹
    dfs(rootIndex+1, inR, postL+(rootIndex-1-inL)+2, postR, Sum+(root-'0')); //右子樹
}

int main(){
    while (getline(cin, in) && getline(cin, post)){
        n = in.size();
        ans = MIN = INT_MAX;
        dfs(0, n-1, 0, n-1, 0);
        cout<<ans<<'\n';;
    }
}
// 未修正