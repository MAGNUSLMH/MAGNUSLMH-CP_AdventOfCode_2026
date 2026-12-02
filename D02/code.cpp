#include <bits/stdc++.h>
using namespace std;
int silver(string k){
    unordered_map<char,int>color={
        {'r',1},
        {'o',2},
        {'y',3},
        {'g',4},
        {'b',5},
        {'v',6}
    };
    int answer=color[k[0]];
    int prev=color[k[0]];
    if(k[0]=='r'){
        answer = 6;
    }
    for(int i=1; i<k.size(); i++){
        if(color[k[i]] - prev <= 0){
            answer += 6-(prev - color[k[i]]);
        }else{
            answer += color[k[i]] - prev;
        }
        prev = color[k[i]];
    }
    cout<<answer-1;
}

int gold(string k){
    int stock[7]={};
    unordered_map<char,int>color={
        {'r',1},
        {'o',2},
        {'y',3},
        {'g',4},
        {'b',5},
        {'v',6}
    };
    for(auto x:k){
        stock[color[x]]++;
    };
    int answer=0;
    int at = 1;
    while(1){
        int now = at;
        int a;
        for(a=1;a<=6;a++){
            if(stock[a]){
                break;
            }
        }
        if(a==7){
            break;
        }
        int steps=6;
        while(1){
            if(stock[now]){
                break;
            }else{
                steps--;
                now = ((now-1-1+6)%6)+1;
            }
        }
        answer+=steps;
        stock[now]-=1;
        answer+=6*stock[now];
        stock[now] = 0;
        at = now;

    }
    cout<<answer;
}

int main(){
    string k;
    getline(cin, k);
    // silver(k);
    gold(k);
}