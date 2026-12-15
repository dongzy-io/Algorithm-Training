#include<bits/stdc++.h>
using namespace std;

class person{
    private:
        string name;
        int age;
        static int cnt;
    public:
        person(string s, int a): name(s), age(a) {cnt++;}
        virtual ~person(){
            cnt--;
        }
        virtual void display() const{
            cout<<"name: "<<name<<'\n';
            cout<<"age: "<<age<<'\n';
        }
        int getAge() const{
            return age;
        }
        string getName() const{
            return name;
        }
        static int getCnt(){
            return cnt;
        }
};
int person::cnt=0;

class teacher: virtual public person{
    private:
        int teacherId;
        double salary;
    public:
        teacher(string s, int a, int i, double m): person(s,a), teacherId(i),salary(m){}
        // ~teacher() override=default;
        void display() const override{
            cout<<"name: "<<getName()<<'\n'<<"age: "<<getAge();
            cout<<"teacherId: "<<teacherId<<'\n'<<"salary: "<<salary<<'\n';
        }
        int getTeacherId() const{
            return teacherId;
        }
        double getSalary(){
            return salary;
        }
};

class student: virtual public person{
    private:
        int studentId;
        double scores;
    public:
        student(string s, int a, int i, double m): person(s,a), studentId(i), scores(m){}
        //~student() override=default;
        void display() const override{
            cout<<"name: "<<getName()<<'\n'<<"age: "<<getAge();
            cout<<"studentId: "<<studentId<<'\n'<<"scores: "<<scores<<'\n';
        }
        int getStudentId() const{
            return studentId;
        }
        double getScores(){
            return scores;
        }
};

class graduate: public teacher, public student{
    public:
        graduate(string s, int a, int stui, int teai, double scor, double sal):
            person(s,a),teacher(s,a,teai,sal),student(s,a,stui,scor) {}
        //~graduate() override=default;
        void display() const override{
            cout<<" hidden items";
        } 
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    int n;
    cin>>n;
    vector<unique_ptr<person>> lst(n);
    for(auto &p: lst){
        p=make_unique<teacher>("Eric",35,1,14000);
    }
    lst.emplace_back(make_unique<student>("Tom",13,1,98.5));
    for(const auto&p: lst){
        p->display();
    }
}