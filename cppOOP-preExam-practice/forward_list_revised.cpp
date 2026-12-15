#include<bits/stdc++.h>
using namespace std;

template<typename T>
struct Node{
    T data;
    Node* next;
    Node(const T& v=T()): data(v),next(nullptr) {}
};

template<typename T>
class linkedList{
    private:
        Node<T>* head;
        Node<T>* tail;
        int sz;
    public:
        linkedList(): head(new Node<T>()),tail(head),sz(0) {}
        ~linkedList(){
            clear();
            delete head;
        }

        void clear(){
            Node<T> *p=head->next;
            while(p){   
                Node<T> *q=p;
                p=p->next;
                delete q;
            }
            head->next=nullptr;
            tail=head;
            sz=0;
        }

        void display(){
            Node<T> *p=head->next;
            while(p){
                cout<<p->data<<" ";
                p=p->next;
            }
            cout<<'\n';
        }

        int size(){
            return sz;
        }

        bool empty(){
            return sz==0;            
        }

        void insertHead(const T& x){
            Node<T>* p=new Node<T>(x);
            p->next=head->next;
            head->next=p;
            if(tail==head)
                tail=p;
            sz++;
        }

        void insertTail(const T& x){
            Node<T> *p=new Node<T>(x);
            tail->next=p;
            tail=p;
            sz++;
        }

        bool insert(int pos, const T& x){
            if(pos<1||pos>sz)
                return false;
            Node<T>* q=new Node<T>(x);
            Node<T>* p=head;
            for(int i=1;i<pos;i++){
                p=p->next;
            }
            q->next=p->next;
            p->next=q;
            if(tail==p)
                tail=q;
            sz++;
            return true;
        }

        bool eraseByPos(int pos){
            if(pos<1||pos>sz+1)
                return false;
            Node<T> *p=head;
            for(int i=1;i<pos;i++){
                p=p->next;
            }
            Node<T>*q=p->next;
            p->next=q->next;
            if(q==tail)
                tail=p;
            delete q;
            return true;
        }

        bool eraseHead(){
            if(!sz)
                return false;
            Node<T>*p=head->next;
            head->next=q->next;
            if(tail==q)
                tail==head;
            delete q;
            sz--;    
            return true;
        }

        bool eraseTail(){
            if(!sz)
                return false;
            Node<T>* p=head;
            while(p->next->next){
                p=p->next;
            }
            delete p->next;
            p->next=nullptr;
            tail=p;
            sz--;
            return true;
        }

        void eraseByValue(const T& x){
            if(!sz) 
                return ;
            Node<T> *p=head;
            while(p->next){
                if(p->next->data==x){
                    Node<T>* q=p->next;
                    p->next=q->next;
                    if(q==tail)
                        tail=p;
                    delete q;
                }else   
                    p=p->next;
            }
            sz--;
        }
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

}