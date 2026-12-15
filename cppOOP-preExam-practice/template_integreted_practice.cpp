#include<bits/stdc++.h>
using namespace std;

class person{
    protected:
        string name;
        int id;
    public:
        person(string s,int i): name(s), id(i){}
        virtual ~person(){}
        string getName()const{
            return name;
        }
        int getId()const{
            return id;
        }
        virtual double calcScore() const=0;
        virtual void print(ostream &) const=0;

        bool operator>(const person& other) const{
            return calcScore()>other.calcScore();
        }

        friend ostream& operator<< (ostream& os, const person& p);
};

ostream& operator<< (ostream& os, const person& p){
    p.print(os);
    return os;
}

class graduate: public person{
    private:
        double exam; 
        double paper;
    public:
        graduate(string s, int i, double e, double p): person(s,i),exam(e),paper(p){}
        double calcScore() const override{
            return (exam+paper)*0.5;
        }
        void print(ostream &os)const override{
            os<<"graduate "<<name<<" : "<<calcScore();
        }
};

class underGraduate: public person{
    private:
        double exam;
        double homework;
    public:
        underGraduate(string s, int i, double e, double p): person(s,i),exam(e),homework(p){}
        double calcScore() const override{
            return exam*0.7+homework*0.3;
        }
        void print(ostream &os)const override{
            os<<"undegraduate "<<name<<" : "<<calcScore();
        }
        double operator+(const underGraduate& other)const {
            return calcScore()+other.calcScore();
        }
};

template<typename T>
class Table{
    private:
        vector<T> v;
    public:
        
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);

}