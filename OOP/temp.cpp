#include<bits/stdc++.h>
using namespace std;

class person{
    private:
        string name;
        int age;
        static int cnt;
    public:
        person(string s, int a): name(s), age(a) {cnt++;}
        ~person(){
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
};

class teacher: virtual public person{
    private:
        int teacherId;
        double salary;
    public:
        teacher(string s, int a, int i, double m): person(s,a), teacherId(i),salary(m){}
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
        void display() const override{
            cout<<"name: "<<getName()<<'\n'<<"age: "<<getAge();
            cout<<"teacherId: "<<studentId<<'\n'<<"salary: "<<scores<<'\n';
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
        
};

int person::cnt=0;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

}