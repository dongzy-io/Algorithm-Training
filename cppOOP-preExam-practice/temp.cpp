#include <bits/stdc++.h>
using namespace std;

template<typename T>
struct node {
    T data;
    node* next;
    node(const T& v = T()) : data(v), next(nullptr) {}
};

template<typename T>
class linkedList {
private:
    node<T>* head;   // 哨兵头结点
    node<T>* tail;
    int sz;

    // 返回第 pos 个位置的前驱结点（pos 从 1 开始，pos=1 时返回 head）
    node<T>* prevOf(int pos) const {
        node<T>* p = head;
        for (int i = 1; i < pos; i++) p = p->next;
        return p;
    }

public:
    linkedList() : head(new node<T>()), tail(head), sz(0) {}

    linkedList(const linkedList& other) : linkedList() {
        for (node<T>* p = other.head->next; p; p = p->next)
            insertTail(p->data);
    }

    linkedList& operator=(linkedList other) {   // copy-and-swap
        swap(head, other.head);
        swap(tail, other.tail);
        swap(sz, other.sz);
        return *this;
    }

    ~linkedList() {
        clear();
        delete head;
    }

    void clear() {
        node<T>* p = head->next;
        while (p) {
            node<T>* q = p;
            p = p->next;
            delete q;
        }
        head->next = nullptr;
        tail = head;
        sz = 0;
    }

    void display() const {
        for (node<T>* p = head->next; p; p = p->next)
            cout << p->data << " ";
        cout << '\n';
    }

    int  size()    const { return sz; }
    bool isempty() const { return sz == 0; }

    void insertHead(const T& x) {
        node<T>* p = new node<T>(x);
        p->next = head->next;
        head->next = p;
        if (tail == head) tail = p;
        sz++;
    }

    void insertTail(const T& x) {
        node<T>* p = new node<T>(x);
        tail->next = p;
        tail = p;
        sz++;
    }

    void push(const vector<T>& nums) {
        for (const auto& x : nums) insertTail(x);
    }

    bool insert(int pos, const T& x) {
        if (pos < 1 || pos > sz + 1) return false;
        node<T>* p = prevOf(pos);
        node<T>* q = new node<T>(x);
        q->next = p->next;
        p->next = q;
        if (p == tail) tail = q;
        sz++;
        return true;
    }

    bool erase(int pos) {
        if (pos < 1 || pos > sz) return false;
        node<T>* p = prevOf(pos);
        node<T>* q = p->next;
        p->next = q->next;
        if (q == tail) tail = p;
        delete q;
        sz--;
        return true;
    }

    int find(const T& x) const {
        int id = 1;
        for (node<T>* p = head->next; p; p = p->next, id++)
            if (p->data == x) return id;
        return -1;
    }

    T& get(int pos) const {
        if (pos < 1 || pos > sz) throw out_of_range("get: position out of range");
        return prevOf(pos)->next->data;
    }

    bool set(int pos, const T& x) {
        if (pos < 1 || pos > sz) return false;
        prevOf(pos)->next->data = x;
        return true;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<int> nums(4);
    for (auto& x : nums) cin >> x;

    linkedList<int> L;
    L.push(nums);
    cout << "Original list: "; L.display();
    cout << "Size: " << L.size() << '\n';

    L.insertHead(10);
    L.insertTail(50);
    cout << "After insertion: "; L.display();

    L.insert(3, 100);
    cout << "After insert(3, 100): "; L.display();

    L.erase(2);
    cout << "After erase(2): "; L.display();

    cout << "Position of 100: " << L.find(100) << '\n';
    cout << "Element at position 3: " << L.get(3) << '\n';

    L.set(3, 999);
    cout << "After set(3, 999): "; L.display();

    L.clear();
    cout << "After clear: "; L.display();
    cout << "Empty: " << L.isempty() << '\n';
    return 0;
}