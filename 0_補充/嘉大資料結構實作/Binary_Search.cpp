#include<bits/stdc++.h>
using namespace std;

int COMPARE(int x, int y){
    if (x<y) return -1;
    else if(x==y) return 0;
    else return 1;
}

int binsearch(int list[], int searchnum, int left, int right){
    int mid;
    while (left <= right){ //注意是小於等於 <=
        mid = (left+right)/2;
        switch (COMPARE(list[mid], searchnum)){
            case -1:
                left = mid+1;
                break;
            case 0:
                return mid;
            case 1:
                right = mid-1;
                break;
        }
    }
    return -1;
}

int main(){
    int List[10]={1,2,3,4,5,6,7,8,9,10};
    cout<< binsearch(List, 7, 0, 9) <<' ';
    cout<< binsearch(List, 3, 0, 9) <<' ';
    cout<< binsearch(List, 100, 0, 9) <<' ';
    cout<< binsearch(List, 0, 0, 9) <<'\n';
}

// output must be: 6 2 -1 -1