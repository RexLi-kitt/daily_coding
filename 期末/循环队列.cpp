#include<iostream>
#include<vector>
using namespace std;
class queee{
    public:
        int arr[10];
        int front = 0,rear = 0;
        int count = 0;
        bool is_empty(){
            return front == rear;
        }
        bool is_full(){
            return (rear + 1) % 10 == front;
        }
        int size(){
            return (rear - front + 10) % 10;
        }
        void push(int val){
            if(this->is_full()){
                return;
            }
            arr[rear] = val;
            rear = (rear + 1) % 10;
        }
        void pop(){
            if(!is_empty()){
                front = (front + 1) % 10;
            }
        }
        int get_front(){
            if(is_empty()) return -1;
            return arr[front];
        }
        void print(){
            int cur = front;
            while(cur != rear){
                cout << arr[cur] <<" ";
                cur = (cur + 1) % 10;
            }
        }
    };