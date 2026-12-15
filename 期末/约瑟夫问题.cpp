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
            tail->nxt = head;
            head->prev = tail;
        }
        ~dlinked_list(){
            node* t = head->nxt;
            while(t != tail){
                node* k = t;
                t = t-> nxt;
                delete k;
            }
            delete tail;
            delete head;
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
        void delete_by_index(int pos){
            node* tar = head;
            for(int i = 0;i < pos && tar != nullptr;i ++){
                tar = tar->nxt;
                if(tar == head || tar == tail) tar = tar->nxt;
            }
            if(tar == tail) return;
            node* previ = tar->prev;
            node* nextt = tar->nxt;
            previ->nxt = nextt;
            nextt->prev = previ;
            delete tar;
        }
        void print_forward(){
            node* l = head->nxt;
            while(l != tail){
                cout << l->val << endl;
                l = l->nxt;
            }
        }
bool is_empty() {
    return head->nxt == tail;
}

int size() {
    int cnt = 0;
    node* start = head->nxt; // 从首元结点开始数
    while (start != tail) {
        cnt++;
        start = start->nxt;
    }
    return cnt;
}

void joseph(int m) {
    if (m <= 0) return;
    node* starter = head; // 始终指向“下一轮报数 1 的人”的前驱
    while (this->size() > 1) {
        for (int i = 0; i < m; i++) {
            starter = starter->nxt;
            while (starter == head || starter == tail) { // 同时跳过两个哨兵
                starter = starter->nxt;
            }
        }
        node* tar = starter;
        node* former = tar->prev;
        node* nextt = tar->nxt;
        former->nxt = nextt;
        nextt->prev = former;
        cout << "出列: " << tar->val << " "; // 顺手打印出列顺序方便核对
        delete tar;
        starter = former; // 退回前驱，下一轮走 m 步刚好对上
    }
    cout << endl;
}

};
int main(){
    int len,m;
    cin >> len >> m;
    dlinked_list j;
    for(int i = 0;i < len;i ++){
        int temp;
        cin >> temp;
        j.insert_tail(temp);
    }
    j.joseph(m);
    j.print_forward();
}