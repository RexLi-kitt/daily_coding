#include<iostream>
using namespace std;
struct node
{
    int val;
    node* prev;
    node* nxt;
    node(int v = 0, node* a = nullptr, node* b = nullptr): val(v),prev(a),nxt(b){}
};
class dlinked_list{
    private:
        node* head;
        node* tail;
    public:
        dlinked_list(){
            head = new node();
            tail = new node();
            head->nxt = tail;
            tail -> prev = head;
        }
        ~dlinked_list(){
            node* t = head;
            while(t != tail){
                node* k = t;
                t = t-> nxt;
                delete k;
            }
            delete tail;
        }
        void insert_head(int val){
            node* n = new node(val);
            node* next = head->nxt;
            head->nxt = n;
            n->nxt = next;
            n->prev = head;
            next->prev = n;
        }
        void insert_tail(int val){
            node* n = new node(val);
            node* f = tail->prev;
            tail->prev = n;
            n->nxt = tail;
            n->prev = f;
            f->nxt = n;
        }  
        void insert_by_index(int pos, int val){
            node* neww = new node(val,nullptr);
            node* cur = head;
            for(int i = 0;i < pos && cur != nullptr;i ++){
                cur = cur->nxt;
            }
            if(cur == tail) return;
            node* down = cur->nxt;
            cur ->nxt = neww;
            neww->prev = cur;
            neww->nxt = down;
            down->prev = neww;
        }
        void print_forward(){
            node* l = head->nxt;
            while(l->nxt != nullptr){
                cout << l->val << endl;
                l = l->nxt;
            }
        }
};
