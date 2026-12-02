#include <bits/stdc++.h>
using namespace std;
int main(){
    int a;
    map<int,int>b;
    while(cin>>a){
        b[a]++;
    }
    vector<pair<int,int>>test;
    for(auto x:b){
        test.push_back(make_pair(x.second, x.first));
    }
    sort(test.begin(),test.end(),greater<pair<int,int>>());
    cout<<(long long)test[0].second*test[1].second*test[2].second<<endl<<endl;
    cout<<(long long)test[test.size()-1].second*test[test.size()-2].second*test[test.size()-3].second;
}