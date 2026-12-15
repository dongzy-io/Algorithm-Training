#include<bits/stdc++.h>
using namespace std;

template<typename T>
struct node{
    T data;
    node<T>*next;
    node(T x): data(x),next(nullptr) {}
};

template<typename T>
class linkedQueue{
    private:
        node<T> *front;
        node<T> *rear;
        int sz;
    public:
        linkedQueue(): front(new node<T>(T())), rear(front),sz(0) {}
        ~linkedQueue(){
            clear();
            delete front;
        }

        linkedQueue(const linkedQueue&)=delete;
        linkedQueue& operator=(const linkedQueue&)=delete;

        void clear(){
            node<T>*p=front->next;
            node<T>*q;
            while(p){
                q=p;
                p=p->next;
                delete q;
            }
            front->next=nullptr;
            rear=front;
            sz=0;
        }

        void push(T &x){
            node<T>*p=new node<T>(x);
            rear->next=p;
            rear=p;
            sz++;
        }

        bool pop(){
            if(isempty())
                return false;
            node<T> *p=front->next;
            front->next=p->next;
            if(p==rear)
                rear=front;        
            delete p;
            sz--;
            return true;
        }

        T getFront() const{
            if(!isempty())  
                return front->next->data;
            else
                throw out_of_range("Queue is empty!");
        }

        T getRear() const{
            if(!isempty())
                return rear->data;
            else
                throw out_of_range("Queue is empty!");
        }

        bool isempty()const{
            return front->next==nullptr;
        }
 
        int size() const{
            return sz;
        }

        void display()const{
            const node<T>*p=front->next;
            while(p){
                cout<<p->data;
                p=p->next;
            }
            cout<<'\n';
        }
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

}