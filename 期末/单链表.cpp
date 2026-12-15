#include<iostream>
using namespace std;
struct node{
    int val;
    node* nxt;
    node(int a=0,node* n=0) : val(a),nxt(n){}
};
class linked_list{
    private:
        node* head;
    public:
        linked_list(){
            head = new node();
        }
        ~linked_list(){
            node* temp = head;
            while(temp->nxt!= nullptr){
                node* a = temp;
                temp = temp->nxt;
                delete a;
            }
            delete temp;
        }
        void insert_head(node* a){
            node* temp = head->nxt;
            head->nxt = a;
            if(temp != nullptr){
                a->nxt = temp;
            }
        }
        void insert_back(node* a){
            node* temp = head;
            while(temp->nxt != nullptr){
                temp = temp->nxt;
            }
            temp->nxt = a;
        }
        void insert_by_index(node* a,int val){
            node* temp = head;
            for(int i = 0;i < val && temp != nullptr;i ++){
                temp = temp->nxt;
            }
            if (temp == nullptr) return;
            node* n = temp->nxt;
            temp->nxt = a;
            a->nxt = n;
        }
        void delete_by_index(int val){
            node* temp = head;
            for(int i = 0;i < val && temp != nullptr;i ++){
                temp = temp -> nxt;
            }
            if (temp == nullptr || temp->nxt == nullptr) return;
            node* t = temp->nxt;
            temp -> nxt = t->nxt;
            delete t;
        }
};