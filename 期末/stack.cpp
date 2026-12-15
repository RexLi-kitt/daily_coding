#include <iostream>
using namespace std;

template <typename T>
struct node {
    T val;
    node* nxt;
    // 用 const T& a = T() 替代 int a = 0，支持任意类型 T
    node(const T& a = T(), node* n = nullptr) : val(a), nxt(n) {}
};

// linked_list 前面也要加上 template <typename T>
template <typename T>
class linked_list {
protected:
    node<T>* head; // 指明模板参数 <T>

public:
    linked_list() {
        head = new node<T>();
    }

    ~linked_list() {
        while (head != nullptr) {
            node<T>* next = head->nxt;
            delete head;
            head = next;
        }
    }

    void insert_head(node<T>* a) {
        a->nxt = head->nxt; // 即使原链表为空，也能把 a->nxt 置为 nullptr
        head->nxt = a;
    }

    void insert_back(node<T>* a) {
        a->nxt = nullptr;
        node<T>* temp = head;
        while (temp->nxt != nullptr) {
            temp = temp->nxt;
        }
        temp->nxt = a;
    }

    void insert_by_index(node<T>* a, int index) {
        node<T>* temp = head;
        for (int i = 0; i < index && temp != nullptr; i++) {
            temp = temp->nxt;
        }
        if (temp == nullptr) return;
        a->nxt = temp->nxt;
        temp->nxt = a;
    }

    void delete_by_index(int index) {
        node<T>* temp = head;
        for (int i = 0; i < index && temp != nullptr; i++) {
            temp = temp->nxt;
        }
        if (temp == nullptr || temp->nxt == nullptr) return;
        node<T>* t = temp->nxt;
        temp->nxt = t->nxt;
        delete t;
    }
    void delete_head(){
        this->delete_by_index(0);
    }
};
template<typename T>
class s : public linked_list<T>{
    public:
        void push(const T& x){
            this->insert_head(new node<T> (x));
        }
        void pop(){
            this->delete_head();
        }
        bool is_empty(){
            return this->head->nxt == nullptr;
        }
        T top(){
            if(is_empty()) return T();
            return this->head->nxt->val;
        }
};
