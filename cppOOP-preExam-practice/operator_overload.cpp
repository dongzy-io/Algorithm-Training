#include<bits/stdc++.h>
using namespace std;

class shape{
    private:
        string name;
        static int cnt;
    public:
        shape(string s): name(s){
            cnt++;
        }
        virtual ~shape(){
            cnt--;
        }

        shape(const shape&)=delete;
        shape& operator=(const shape&)=delete;

        static int getCnt(){
            return cnt;
        }
        const string& getName()const{
            return name;
        }
        virtual double calcArea()const=0;
        virtual void display(ostream& os)const=0; 
        bool operator<(const shape& other) const{
            return calcArea()<other.calcArea(); 
        }
        bool operator==(const shape& other)const{
            return fabs(calcArea()-other.calcArea())<1e-9;
        }
};

ostream& operator<<(ostream& os, const shape& s){
    s.display(os);
    return os;
}

class circle: public shape{
    private:
        double radius;
    public:
        circle(string s,double r): shape(s), radius(r){}
        double calcArea()const override{
            return numbers::pi*radius*radius;
        }    
        double getR()const{
            return radius;
        }
        void display(ostream& os)const override{
            os<<getName()<<"'s radius is "<<getR()<<". Area is "<<calcArea()<<'\n';
        } 
};

class rectangle: public shape{
    private:
        double a,b;
    public:
        rectangle(string s,double a, double b): shape(s), a(a),b(b){}
        auto getEdge()const{
            return make_pair(a,b);
        }
        double calcArea()const override{
            return a*b;
        }    
        void display(ostream &os)const override{
            auto [x,y]=getEdge();
            os<<getName()<<"'s edges are "<<x<<" and "<<y<<". Area is "<<calcArea()<<'\n';
        }
};

int shape::cnt=0;

int main()
{
    vector<unique_ptr<shape>> shapes;
    shapes.emplace_back(make_unique<circle>("circle",1));
    shapes.emplace_back(make_unique<circle>("circle",2));
    shapes.emplace_back(make_unique<rectangle>("rectangle",2,4));
    for(const auto& p: shapes)
        cout<<*p;
    if(*shapes[0]<*shapes[1])
        cout<<"yes";
    else
        cout<<"no";
    cout<<'\n';
    if(*shapes[0]==*shapes[1])
        cout<<"YES";
    else    
        cout<<"NO";
    cout<<'\n';
    return 0;
}