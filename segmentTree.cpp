#include <bits/stdc++.h>
using namespace std;

class Node{
    public:
        int data;
        int st;
        int end;
        Node* left;
        Node* right;
        Node(int st,int end){
            this->st=st;
            this->end=end;
        }
};

class SegmentTree{
    public:
        Node* Build(vector<int> &v,int l,int r){
            if(l==r){
                Node* leaf=new Node(l,r);
                leaf->data=v[l];
                return leaf;
            }
            Node* root=new Node(l,r);
            int mid=(l+r)/2;
            root->left=Build(v,l,mid);
            root->right=Build(v,mid+1,r);
            root->data=root->left->data+root->right->data;
            return root;
        }
        int query(Node *root,int l,int r){
            if(root->st>=l&&root->end<=r){
                return root->data;
            }
            if(r<root->st||root->end<l)
            return 0;
            int mid=(root->st+root->end)/2;
            int x=query(root->left,l,r);
            int y=query(root->right,l,r);
            return x+y;
        }
        int update(Node* root,int ind,int val){
            if(root->st<=ind&&root->end>=ind){
                if(root->st==ind&&root->end==ind){
                    root->data=val;
                    return val;
                }
                int mid=(root->st+root->end)/2;
                int x=update(root->left,val,ind);
                int y=update(root->right,val,ind);
                root->data=x+y;
                return x+y;
            }
            return root->data;
        }
};

int main() {
    int arr[] = {1, 2, 3, 4, 5, 6, 7, 8};
    vector<int> v(arr, arr + 8);
    SegmentTree sg;
    Node* root=sg.Build(v,0,7);
    cout<<sg.query(root,2,7);
    sg.update(root,0,8);
    cout<<sg.query(root,2,7);    
    return 0;
}
