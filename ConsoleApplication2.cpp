#include <iostream>
using namespace std;


class Point 
{
public:
    double x, y;

    Point(double x = 0, double y = 0) : x(x), y(y) {}

    void Print() const 
    {
        cout << "(" << x << ", " << y << ")";
    }
};


template <typename T>
class List 
{
private:
    struct Node 
    {
        T data;
        Node* next;
        Node(const T& data) : data(data), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    int _size;

public:
    List() : head(nullptr), tail(nullptr), _size(0) {}

    ~List() 
    {
        while (head) 
        {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    void push_back(const T& value) 
    {
        Node* node = new Node(value);
        if (!head) 
        {
            head = tail = node;
        }
        else 
        {
            tail->next = node;
            tail = node;
        }
        _size++;
    }

    void push_front(const T& value) 
    {
        Node* node = new Node(value);
        node->next = head;
        head = node;
        if (!tail) tail = head;
        _size++;
    }

    void pop_front() 
    {
        if (!head) return;
        Node* temp = head;
        head = head->next;
        delete temp;
        if (!head) tail = nullptr;
        _size--;
    }

    int size() const { return _size; }

    Node* get_head() const { return head; }
};

class Vector 
{
private:
    List<Point> points;

public:
    Vector() {}

    void AddToEnd(const Point& p) 
    {
        points.push_back(p);
    }

    void AddToStart(const Point& p) 
    {
        points.push_front(p);
    }

    void RemoveFromStart() 
    {
        points.pop_front();
    }

    void Print() const 
    {
        auto node = points.get_head();
        while (node) {
            node->data.Print();
            cout << " ";
            node = node->next;
        }
        cout << endl;
    }
};

int main() 
{
    Vector vec;

    vec.AddToEnd(Point(1, 2));
    vec.AddToEnd(Point(3, 4));
    vec.AddToStart(Point(0, 0));

    cout << "Vector: ";
    vec.Print();

    vec.RemoveFromStart();
    cout << "After removing from start: ";
    vec.Print();

    return 0;
}