#include<iostream>
using namespace std;
struct node
{
    int val;
    node* left,* right;
    node(int v = 0):val(v), left(nullptr),right(nullptr){}
};

class bst{
    public:
    node* root = nullptr;
    bool search(int v,node* cur){
        if(cur == nullptr) return false;
        if(cur->val == v) return true;
        if(cur->val < v){
            return search(v,cur->right);
        }
        else{
            return search(v,cur->left);
        }
    }
    void insert(node*& a,int k){
        if(a == nullptr){
            a = new node(k);
            return;
        } 
        if(a->val < k){
            return insert(a->right,k);
        }
        if(a->val > k){
            return insert(a->left,k);
        }
    }
    void inOrder(node* stem){
        if(stem == nullptr) return;
        inOrder(stem->left);
        cout << stem->val;
        inOrder(stem->right);
    }
    bool is_leaf(node* a){
        return a->left == nullptr && a->right == nullptr;
    }
    void remove(node*& r, int v) {
        if (r == nullptr) return; // 1. 走到空位说明没找到 v
        if (v < r->val) {
            remove(r->left, v);   // 下一层的 r 就是当前节点的 left 指针本尊
        } else if (v > r->val) {
            remove(r->right, v);  // 下一层的 r 就是当前节点的 right 指针本尊
        } else {
            // 2. 确认 r->val == v 了，分情况处理
            if (r->left == nullptr && r->right == nullptr) {      // 情况 1：叶子节点
                delete r;
                r = nullptr;      // 直接把父节点的孩子指针置空
            } else if (r->left == nullptr) {                      // 情况 2a：只有右子树
                node* old = r;
                r = r->right;     // 直接把父节点的孩子指针改指向右子树
                delete old;
            } else if (r->right == nullptr) {                     // 情况 2b：只有左子树
                node* old = r;
                r = r->left;      // 直接把父节点的孩子指针改指向左子树
                delete old;
            } else {                                              // 情况 3：左右子树都有
                node* succ = r->right;
                while (succ->left != nullptr) succ = succ->left;  // 找右子树最小节点
                r->val = succ->val;                               // 值覆盖过来
                remove(r->right, succ->val);                      // 去右子树删掉替身
            }
        }
    }
};
