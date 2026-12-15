#include<bits/stdc++.h>
using namespace std;

class Account;

class Auditor{
    public:
        void showAccount(const Account& other)const;
};

class Account{
    private:
        string name;
        double balance;
        int id;
        friend class Bank;
    public:
        Account(string s, double b, int i):name(s), balance(b), id(i) {}
        void deposit(double x){
            balance+=x;
        }
        void withdraw(double x){
            balance-=x;
        }      
        friend void Auditor::showAccount(const Account& )const;
        friend void compare(const Account& a, const Account& b);
};

class Bank{
    public:
        void transfer(Account& a, Account& b, double num)const{ //a->b
            if(a.balance>=num){
                a.withdraw(num);
                b.deposit(num);
                cout<<a.name<<"'s balance: "<<a.balance<<'\n';
                cout<<a.name<<"'s balance: "<<a.balance<<'\n';
            }else{
                cout<<"余额不足";
            }
        }
};

void Auditor::showAccount(const Account& other)const{
    cout<<"id: "<<other.id<<'\n';
    cout<<"name: "<<other.name<<'\n';
    cout<<"balance: "<<other.balance<<'\n';
}

void compare(const Account& a, const Account& b){
    if(a.balance>b.balance)
        cout<<a.name;
    else
        cout<<b.name;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    
}