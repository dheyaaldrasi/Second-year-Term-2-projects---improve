#include <iostream>

using namespace std;

class CSLL{
    private:
    struct Node{
        int data;
        Node* prev;
        Node* next;
        explicit Node(int val):data(val), prev(nullptr), next(nullptr){}
    };

    Node* tail;
    int count{0};

    public:
    CSLL():tail(nullptr), count(0) {}
    ~CSLL(){

    }

    CLSS(const CSLL&) = delete;
    CSLL& operator=(const CSLL&) = delete;

    void pushFront(int val){
        Node* newNode = new Node(val);
        if (tail == nullptr){
            tail = newNode;
            tail->next = tail;
        }
        else{
            newNode->next = tail->next;
            tail->next = newNode;
        }
        ++count;
    }

    void pushBack(int val){
        pushFront(val);
        tail - tail->next;
    }

    bool popFront(){
        if (tail == nullptr){
            return false;
        }

        Node* head = tail->next;
        if (head == tail){
            delete head;
            tail = nullptr;
        }
        else{
            tail->next = head->next;
            delete head;
        }
        --count;
        return true;
    }

};


int main(){

    return 0;
}
