#include<bits/stdc++.h>
using namespace std;

class shape{
    private:
        string name;
        static int cnt;    
    protected:
        double area;
    public:
        shape(const string& s):name(s) { cnt++; }
        
        virtual void calcArea()=0;
        
        virtual void display()const{
            cout<<name<<"'s area is "<<area<<'\n';
        }

        double getArea()const{
            return area;
        }   

        const string& getName() const{
            return name;
        }

        static int getCnt(){
            return cnt;
        }

        virtual ~shape(){
            cnt--;
        }
};

int shape::cnt=0;

class circle: public shape{
    private:
        double radius;
    public:
        circle(string s, double r): shape(s), radius(r){
            calcArea();
        }
        
        void calcArea() override{
            area=radius*radius*numbers::pi;
        }

        void display()const override{
            cout<<getName()<<"'s radius is "<<radius<<'\n';
            cout<<"area: "<<area<<'\n';
        }

        double getR()const {
            return radius;
        }
};

class triangle: public shape{
    private:
        double a;
        double h;
    public:
        triangle(string s, double a, double h): shape(s), a(a), h(h){
            calcArea();
        }

        void calcArea()override{
            area=a*h/2.0;
        }

        void display()const override{
            cout<<getName()<<"'s (a,h) is "<<'('<<a<<','<<h<<')'<<'\n';
            cout<<"area: "<<area<<'\n';
        }

        double getA()const{
            return a;
        }

        double getH()const{
            return h;
        }
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    int n;
    cin>>n;
    vector<unique_ptr<shape>> shapes;
    shapes.emplace_back(make_unique<circle>("circle", 1));
    shapes.emplace_back(make_unique<triangle>("triangle",2,4));
    for(const auto& p: shapes){
        p->display();
    }
    cout<<shape::getCnt();
    return 0;
}