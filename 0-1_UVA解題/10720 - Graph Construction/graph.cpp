#include<bits/stdc++.h>
using namespace std;

bool cmp(int a, int b){
    return a>b;
}

int main(){
    int n;
    while (cin>>n && n!=0){
        bool possible=1;
        vector<int> v(n);
        for (int i=0;i<n;i++) cin>>v[i];
        while (possible && v.size()>0){
            //for (auto i:v) cout<<i<<' ';cout<<'\n';
            sort(v.begin(), v.end(), cmp);
            //for (auto i:v) cout<<i<<' ';cout<<'\n';
            
            if (v[0] >= n){
                //cout<<"point 1\n";
                possible=0;
                break;
            };
            for (int i=1; i<=v[0]; i++){
                v[i]--;
                if (v[i]<0){
                    possible=0;
                    //cout<<"point 2\n";
                    break;
                }
            }
            v.erase(v.begin());
            //for (auto i:v) cout<<i<<' ';cout<<"\n\n";

            if (!possible) break;
        }

        if (possible) cout<<"Possible\n";
        else cout<<"Not possible\n";
    }
}