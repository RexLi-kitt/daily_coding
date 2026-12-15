#include"stack.cpp"
#include<vector>
#include<iostream>
#include<string>
#include<unordered_map>
using namespace std;
s<char> test;
string temp;
unordered_map<char, int> pri = {
    {'(', 0},
    {'+', 1},
    {'-', 1},
    {'*', 2},
    {'/', 2}
};
void al(){
    for(int i = 0;i < temp.size();i ++){
        if(temp[i] >= '0' && temp[i] <= '9'){
            cout << temp[i] <<" ";
            continue;
        }
        else if(temp[i] == '('){
            test.push(temp[i]);
        }
        else if(temp[i] == ')'){
            while(test.top() != '('){
                char tem = test.top();
                cout << tem <<" ";
                test.pop();
            }
            test.pop();
        }
        else if(temp[i] == '+' || temp[i] == '-' || temp[i] == '*' || temp[i] == '/'){
            if(test.is_empty() || test.top() == '('){
                test.push(temp[i]);
            }
            else{
                while((!test.is_empty()) && (pri[test.top()] >= pri[temp[i]])){
                    char tem = test.top();
                    cout << tem << " ";
                    test.pop();
                }
                test.push(temp[i]);
            }
        }
    }
    while(!test.is_empty()){
        char tem = test.top();
        cout << tem <<" ";
        test.pop();
    }

}
int main(){
    cin >> temp;
    al();
}