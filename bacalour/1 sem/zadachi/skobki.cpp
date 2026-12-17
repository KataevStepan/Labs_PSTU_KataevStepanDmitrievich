#include <iostream>
#include <string>
using namespace std;

struct Node
{
    char data;
    Node* next;
};

struct Stack
{
    Node* head;
    int size;
    Stack()
    {
        head = nullptr;
        size = 0;
    }
    ~Stack()
    {
        while(head != nullptr) 
            pop();
    }

    void pop()
    {
        if(head == nullptr) 
            return;
        Node* temp = head;
        head = head->next;
        delete temp;
        --size;
    }

    void push(char t)
    {
        Node* temp = new Node;
        temp->data = t;
        temp->next = head;
        head = temp;
        ++size;
    }

    char top()
    {
        return head->data;
    }
};

int main()
{
    string s;
    getline(cin, s);
    Stack m;
    for(int i = 0; i < s.size(); ++i)
    {
        if(s[i] == '(') 
            m.push('(');
        else if(s[i] == '[') 
            m.push('[');
        else if(s[i] == '{') 
            m.push('{');
        else if(s[i] == ')' && i != 0 && m.top() == '(') 
            m.pop();
        else if(s[i] == ']' && i != 0 && m.top() == '[') 
            m.pop();
        else if(s[i] == '}' && i != 0 && m.top() == '{') 
            m.pop();
    }
    if(m.size) 
        cout << "False";
    else 
        cout << "True";
    return 0;
}