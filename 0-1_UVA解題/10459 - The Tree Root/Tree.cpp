#include<bits/stdc++.h>
using namespace std;

int BFS(int start, vector<int>& dist, const vector<vector<int>>& v){
    int n=v.size(),now;
    int max_dist=0,far=start;

    queue<int> q;
    dist = vector<int>(n,-1);

    q.push(start);
    dist[start] = 0;

    while (!q.empty()){
        now = q.front();
        q.pop();

        for (const auto j:v[now]){
            if (dist[j]==-1){
                q.push(j);
                dist[j] = dist[now]+1;

                if (dist[j]>max_dist){
                    max_dist = dist[j];
                    far = j;
                }
            }
        }
    }

    return far;
}

int main(){
    int n,t;
    while(cin>>n){
        vector<vector<int>> v(n);
        for (int i=0; i<n; i++){
            cin>>t;
            v[i] = vector<int>(t);
            for (int j=0; j<t; j++){
                cin>>v[i][j];
                v[i][j]-=1;
            }
        }

        vector<int> ans(n);
        vector<int> distA(n),distB(n);

        int A = BFS(0,distA,v);
        int B = BFS(A,distA,v);
        BFS(B,distB,v);

        for (int i=0; i<n; i++){
            ans[i] = max(distA[i],distB[i]);
        }

        int Max=INT_MIN,Min=INT_MAX;
        for (const auto i:ans){
            Max = max(Max,i);
            Min = min(Min,i);
        }

        vector<int> Best,Worst;
        for (int i=0; i<n; i++){
            if (ans[i]==Min) Best.push_back(i);
            if (ans[i]==Max) Worst.push_back(i);
        }

        cout<<"Best Roots  : ";
        for (const auto i:Best){
            cout<<i+1;
            if (i!=Best.back()) cout<<' ';
        }cout<<'\n';

        cout<<"Worst Roots : ";
        for (const auto i:Worst){
            cout<<i+1;
            if (i!=Worst.back()) cout<<' ';
        }cout<<'\n';
    }
}