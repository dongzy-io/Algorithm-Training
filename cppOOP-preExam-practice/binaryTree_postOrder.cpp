#include<bits/stdc++.h>
using namespace std;

template<typename T>
class binaryTree{
    private:
        struct node{
            T data;
            node* left;
            node* right;
            explicit node(const T& x): data(x), left(nullptr), right(nullptr) {}
        };
        node* root;
        int nodeCnt;

        void destroy(node* p){
            if(!p)
                return ;
            destroy(p->left);
            destroy(p->right);
            delete p;           
        }
    public:
        binaryTree() :root(nullptr), nodeCnt(0) {}
        ~binaryTree(){
            clear();
        }
        
        binaryTree(const binaryTree&)=delete;
        binaryTree& operator=(const binaryTree&)=delete;

        void insert(const T& value){
            node**p=&root;
            while(*p){
                if(value>(*p)->data)
                    p=&((*p)->right);
                else if(value<(*p)->data)
                    p=&((*p)->left);
                else
                    return ;
            }
            *p=new node(value);
            ++nodeCnt;
        }

        vector<T> postOrder() const{
            vector<T> res;
            stack<const node*> st;
            const node*cur=root;
            const node*lastVisited=nullptr;
            while(cur||!st.empty()){
                if(cur){
                    st.emplace(cur);
                    cur=cur->left;
                }else{
                    const node*top=st.top();
                    if(top->right&&top->right!=lastVisited){
                        cur=top->right;
                    }else{
                        res.emplace_back(top->data);
                        lastVisited=top;
                        st.pop();
                    }
                }
            }           
            return res;
        }

        void printPostOrder() const{
            vector<T> res=postOrder();
            for(const auto& x: res) 
                cout<<x<<" ";
            cout<<'\n';
        }

        int size()const {
            return nodeCnt;
        }

        bool empty()const {
            return root==nullptr;
        }

        void clear(){
            destroy(root);
            root=nullptr;
            nodeCnt=0;
        }
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

}