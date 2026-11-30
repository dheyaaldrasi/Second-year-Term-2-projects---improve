#include <iostream>

using namespace std;

class LinkedList
{
private:
    struct Node
    {
        int data;
        Node *next;
        Node(int val) : data(val), next(nullptr) {}
    };

    Node *head;
    Node *tail;
    int count;

public:
    LinkedList() : head(nullptr), tail(nullptr), count(0) {}

    ~LinkedList()
    {
        clear();
    }

    LinkedList(const LinkedList &) = delete;
    LinkedList &operator=(const LinkedList &) = delete;

    void pushFront(int val)
    {
        Node *newNode = new Node(val);
        newNode->next = head;
        head = newNode;

        if (tail == nullptr)
        {
            tail = newNode;
            // tail = head;
        }
        ++count;
    }

    void pushBack(int val)
    {
        Node *newNode = new Node(val);
        if (tail == nullptr)
        {
            head = tail = newNode;
        }
        tail->next = newNode;
        tail = newNode;
        ++count;
    }

    bool insertAt(int index, int val)
    {
        if (index < 0 || index > count)
        {
            return false;
        }
        if (index == 0)
        {
            // pushFront(val);
            Node *newNode = new Node(val);
            if (head == nullptr)
            {
                head = tail = newNode;
            }
            else
            {
                newNode->next = head;
                head = newNode;
            }
            ++count;
            return true;
        }
        if (index == count)
        {
            // pushBack(val);
            Node *newNode = new Node(val);
            if (tail == nullptr)
            {
                head = tail = newNode;
            }
            else
            {
                tail->next = newNode;
                tail = newNode;
            }
            ++count;
            return true;
        }

        Node *prev = head;
        for (int i = 0; i < index - 1; i++)
        {
            prev = prev->next;
        }
        Node *newNode = new Node(val);
        newNode->next = prev->next;
        prev->next = newNode;
        ++count;
        return true;
    }

    bool popFront()
    {
        if (head == nullptr)
        {
            return false;
        }

        Node *oldHead = head;
        head = head->next;
        delete oldHead;
        --count;

        if (head == nullptr)
        {
            tail = nullptr;
        }
        return true;
    }

    bool popBack()
    {
        if (head == nullptr)
        {
            return false;
        }

        if (head->next == nullptr)
        {
            delete head;
            head = tail = nullptr;
            count = 0;
            return true;
        }

        Node *prev = head;
        while (prev->next != tail)
        {
            prev = prev->next;
        }

        delete tail;
        tail = prev;
        prev->next = nullptr;
        --count;
        return true;
    }

    bool removeByValue(int val)
    {
        if (head == nullptr)
        {
            return false;
        }

        if (head->data == val)
        {
            return popFront();
        }

        Node *prev = head;

        while (prev->next != nullptr && prev->next->data != val)
        {
            prev = prev->next;
        }

        if (prev->next == nullptr)
        {
            return false;
        }

        Node *target = prev->next;
        prev->next = target->next;
        // prev->next = prev->next->next;

        if (target == tail)
        {
            tail = prev;
        }

        delete target;
        --count;
        return false;
    }

    bool removeByIndex(int index)
    {
        if (head == nullptr)
        {
            return false;
        }

        if (index < 0 || index >= count)
        {
            return false;
        }

        if (index == 0)
        {
            popFront();
            return true;
        }

        if (index == count - 1)
        {
            popBack();
            return true;
        }

        Node *prev = head;

        for (int i = 0; i < index - 1; i++)
        {
            prev = prev->next;
        }

        Node *target = prev->next;
        prev->next = target->next;
        delete target;
        --count;
        return true;
    }

    int search(int val) const
    {
        const Node *cur = head;
        int index = 0;
        while (cur != nullptr)
        {
            if (cur->data == val)
            {
                return index;
            }
            cur = cur->next;
            ++index;
        }
    }

    void print()
    {
        const Node *cur = head;
        while (cur != nullptr)
        {
            cout << cur->data << " -> ";
            cur = cur->next;
        }
        cout << "nullptr (size = " << cur << " )\n";
    }

    void clear()
    {
        while (head != nullptr)
        {
            Node *nextNode = head->next;
            delete head;
            head = nextNode;
        }
        tail = nullptr;
        count = 0;
    }

    int size() const
    {
        return count;
    }

    bool empty() const
    {
        return count == 0;
    }
};

int main()
{

    LinkedList list;

    list.pushBack(10);
    list.pushBack(30);
    list.pushFront(5);
    list.insertAt(2, 20);

    list.print();

    list.removeByValue(30);
    list.popFront();
    list.print();

    cout << "The index of 20: " << list.search(20) << endl;

    return 0;
}
