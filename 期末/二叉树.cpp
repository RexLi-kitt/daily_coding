#include<iostream>
#include<string>
using namespace std;
struct node
{
    char val;
    node* left,* right;
    node(char v = ' '):val(v), left(nullptr),right(nullptr){}
};
class tree{
    public:
        node* root = nullptr;
        void link_left(node* tar,node* aux){
            tar->left = aux;
        }
        void link_right(node* tar,node* aux){
            tar->right = aux;
        }
        void link_root(node* a){
            this->root = a;
        }
        ~tree(){
            destroy(root);
        }
        node* build(string pre,string in,int preL,int preR,int inL,int inR){
            if(preL > preR || inL > inR) return nullptr;
            char stem = pre[preL];
            node* a = new node(stem);
            int stem_idx_in = 0;
            for(int i = inL;i <= inR;i ++){
                if(in[i] == stem){
                    stem_idx_in = i;
                    break;
                }
            }
            int left_child_len = stem_idx_in - inL;
            link_left(a,build(pre,in,preL + 1,preL + left_child_len,inL,stem_idx_in - 1));
            link_right(a,build(pre,in,preL + left_child_len + 1,preR,stem_idx_in + 1,inR));
            if(preR - preL + 1== (int)pre.size()){
                link_root(a);
            }
            return a;
        }
        void pre_traverse(node* stem){
            if(stem == nullptr) return;
            cout << stem->val <<" ";
            pre_traverse(stem->left);
            pre_traverse(stem->right);
        }
        void in_traverse(node* stem){
            if(stem == nullptr) return;
            in_traverse(stem->left);
            cout << stem->val <<" ";
            in_traverse(stem->right);
        }
        void post_traverse(node* stem){
            if(stem == nullptr) return;
            post_traverse(stem->left);
            post_traverse(stem->right);
            cout << stem->val <<" ";
        }
        int node_count(node* stem){
            if(stem == nullptr) return 0;
            return 1 + node_count(stem->left) + node_count(stem->right);
        }
        int height(node* a){
            if(a == nullptr) return 0;
            return 1 + max(height(a->left),height(a->right));
        }
        bool is_leaf(node* a){
            return a->left == nullptr && a->right == nullptr;
        }
        void destroy(node*& stem) {
            if (stem == nullptr) return;
            destroy(stem->left);
            destroy(stem->right);
            delete stem;
            stem = nullptr;
        }
};
