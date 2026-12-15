#include<bits/stdc++.h>
using namespace std;

template<typename T>struct Node{
    T data;
    Node<T>* l;
    Node<T>* r;
    Node(const T&v =T()): data(v), l(nullptr),r(nullptr);
};

template<typename T>
class biTree{
    private:
        Node<T>* root;
        int cnt;
    
        void destroy(Node* p){
            if(!p)
                return ;
            destroy(p->l);
            destroy(p->r);
            delete p;
        }    
    public:
        biTree():root(nullptr),cnt(0){}
        ~biTree(){
            clear();
        }
        void clear(){
            destroy(root);
            root=nullptr;
            cnt=0;
        }
        void insert(const T& x){
            Node<T>** p=&root;
            while(*p){
                if(x>(*p)->data)
                    p=&((*p)->r);
                else if(x<(*p)->data)
                    p=&((*p)->l);
                else
                    return ;
            }
            *p=new Node<T>(x);
            ++cnt;
        }

        vector<T> postOrder() const{
            vector<T> res;
            stack<const Node<T>*> st;
            Node<T>* cur=root;
            Node<T>* lastVisited=nullptr;
            while(cur||!st.empty()){
                if(cur){
                    st.emplace(cur);
                    cur=cur->l;
                }else{
                    const Node<T>* top=st.top();
                    if(top->r&&top->r!=lastVisited){
                        cur=top->r;
                    }else{
                        res.emplace_back(top->data);
                        st.pop();
                        lastVisited=top;
                    }
                }
            }
            return res;
        }
};

int biSearch(const vector<int>& a, int target){
    int l=0,r=a.size()-1;
    while(l<=r){
        int min=l+(r-l)/2;
        if(a[min]==target)
            return min;
        else if(a[min]<target)
            l=min+1;
        else    
            r=min-1;
    }
    return -1;
}

int main()
{

}