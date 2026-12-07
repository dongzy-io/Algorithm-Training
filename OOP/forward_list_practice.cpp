#include<bits/stdc++.h>
using namespace std;

template<typename T>
struct node{
    T data;
    node* next;
    
    node(T num): data(num),next(nullptr) {}
};

template<typename T>
class linkedList{
    private:
        node<T>* head;
        node<T>* tail;
        int sz;
    public:
        linkedList() : head(new node<T>(T())), tail(head),sz(0) {}
        ~linkedList(){
            clear();
            delete head;
        }

        void clear(){
            node<T>* p=head->next;
            node<T> *q;
            while(p){
                q=p;
                p=p->next;
                delete q;                
            } 
            head->next=nullptr;
            tail=head;
            size++;
        }

        void display()const{
            node<T>*p=head->next;
            while(p){
                cout<<p->data<<" ";
                p=p->next;
            }
            cout<<'\n';
        }

        int size()const{
            /*int cnt=0;
            node*p=head->next;
            while(p){
                cnt++;
                p=p->next;
            }
            cout<<cnt;*/
            return size;
        }

        bool isempty()const{
            return head->next==nullptr;
        }

        void insertHead(T num){
            node<T>* p=new node<T>(num);
            p->next=head->next;
            head->next=p;
            if(tail==head)
                tail=p;
            size++;
        }

        void insertTail(T num){
            node<T>* p=new node<T>(num);
            tail->next=p;
            tail=p;
            size++;
        }

        void push(const vector<T> &nums){
            for(const auto &x: nums)
                insertTail(x);
        }

        bool insert(int pos,T x){
            if(pos<1||pos>sz+1)
                return false;
            node<T>*p=head;
            node<T>*q=new node<T>(x);
            for(int i=1;i<pos;i++){
                p=p->next;
            }
            q->next=p->next;
            p->next=q;
            if(p==tail)
                tail=q;
            return true;
        } 

        bool erase(int pos){
            if(pos<1||pos>sz())
                return false;
            node<T>* p=head;
            for(int i=0;i<pos;i++)
                p=p->next;
            node<T>* q=p->next;
            p->next=q->next;
            if(q==tail)
                tail=p;
            delete q;
            return true;
        }

        int find(T x){
            node<T>* p=head->next;
            int id=1;
            while(p){
                if(p->data==x)
                    return id++;
                p=p->next;
            }
            return -1;
        }

        int get(int pos){
            if(pos<1||pos>sz)
                return -1;
            node<T>* p=head;
            for(int i=1;i<pos;i++)
                p=p->next;
            return p->next->data;            
        }

        bool set(int pos, T x){
            if(pos<1||pos>sz())
                return false;
            node<T>*p=head;
            for(int i=1;i<pos;i++)
                p=p->next;
            p->next->data=x;
            return true;
        }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    vector<int> nums(4);
    for(auto& x : nums)
        cin >> x;
    linkedList<int> L;
    L.push(nums);
    cout << "Original list: ";
    L.display();
    cout << "Size: " << L.size() << '\n';
    L.insertHead(10);
    L.insertTail(50);
    cout << "After insertion: ";
    L.display();
    L.insert(3, 100);
    cout << "After insert(3, 100): ";
    L.display();
    L.erase(2);

    cout << "After erase(2): ";
    L.display();

    // 查找
    cout << "Position of 100: " << L.find(100) << '\n';

    // 获取
    cout << "Element at position 3: " << L.get(3) << '\n';

    // 修改
    L.set(3, 999);

    cout << "After set(3, 999): ";
    L.display();

    // 清空
    L.clear();

    cout << "After clear: ";
    L.display();

    cout << "Empty: " << L.isempty() << '\n';

    return 0;
}