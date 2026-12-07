#include<bits/stdc++.h>
using namespace std;

class stu{
    private:
        int age;
        int grade;
        double height;
        double scores;
        static int cnt;
    public:
        stu(int a, int g, double h, double s): age(a), grade(g), height(h), scores(s) {
            cnt++;
        }

        ~stu(){
            cnt--;
        }

        stu(const stu& other): age(other.age),grade(other.grade), height(other.height), scores(other.scores){
            cnt++;
        }
        stu& operator=(const stu& other){
            age=other.age;
            grade=other.grade;
            height=other.height;
            scores=other.scores;
            return *this;
        }

        static int getCnt(){
            return cnt;
        }
};

int stu::cnt=0;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    
}