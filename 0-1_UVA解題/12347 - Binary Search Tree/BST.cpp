#include<bits/stdc++.h>
using namespace std;

struct node{
    int value;
    node* L = nullptr;
    node* R = nullptr;
};

// post-order 左右中
void Traversal(node* now){
    if (now->L!=nullptr) Traversal(now->L);
    if (now->R!=nullptr) Traversal(now->R);
    cout<<now->value<<'\n';
}

int main(){
    int num;
    node* root = nullptr;
    while (cin>>num){
        // Create new node
        node* newNode = new node;
        newNode->value = num;

        // Insert to the tree
        if (root==nullptr) root=newNode;
        else{
            node* now = root;
            while (true){
                if (num < now->value){
                    if (now->L==nullptr){
                        now->L = newNode;
                        break;
                    }
                    else now = now->L;
                }
                else if(num > now->value){
                    if (now->R==nullptr){
                        now->R = newNode;
                        break;
                    }
                    else now = now->R;
                }
            }
        }
    }

    if (root!=nullptr) 
        Traversal(root);
}

// Created by B.J. Wang 20261113