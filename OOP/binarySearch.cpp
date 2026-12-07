#include<bits/stdc++.h>
using namespace std;

int binarySearch(vector<int>& a,int target)
{       
    int num,min,left=0,right=a.size()-1;
    while(left<=right){
        min=left+(right-left)/2;
        num=a[min];
        if(num==target)
            return min;
        else if(num<target)
            left=min+1;
        else
            right=min-1;
    }
    return -1;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    vector<int> nums(5);
    for(auto &x: nums)  
        cin>>x;
    sort(nums.begin(),nums.end());
    int x;
    cin>>x;
    cout<<binarySearch(nums,x)<<'\n';
    if(binary_search(nums.begin(),nums.end(),x))
        cout<<"YES"<<'\n';
    cout<<lower_bound(nums.begin(),nums.end(),x)-nums.begin()<<'\n';
    cout<<upper_bound(nums.begin(),nums.end(),x)-nums.begin();
    
}