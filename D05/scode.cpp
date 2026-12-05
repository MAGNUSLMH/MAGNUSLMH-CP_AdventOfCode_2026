#include <bits/stdc++.h>
using namespace std;
int main(){
    set<long long int>past;
    set<long long int>round,nextround;
    past.insert(0);
    round.insert(0);
    
    long long a;
    int rrrr=3;
    while(rrrr--){
        for(auto x:round){
            if(past.insert(x*10+9).second){
                nextround.insert(x*10+9);
            }
            if(past.insert(x*9).second){
                nextround.insert(x*9);
            }
            long long modified01 = x;
            for(a=0; pow(10,a)<=x; a++){
                if((long long)(modified01/pow(10,a))%10 == 1){
                    modified01 -= pow(10,a) * 1;
                    modified01 += pow(10,a) * 9;
                }
            }
            if(past.insert(modified01).second){
                nextround.insert(modified01);
            }
            long long newvalue = 0;
            long long looping = x;
            long long scoper = 1;
            while(looping){
                int me = looping%8;
                newvalue += scoper * me;
                scoper *= 10;
                looping/=8;
            }
            
            if(past.insert(newvalue).second){
                nextround.insert(newvalue);
            }
            
            if(past.insert(x/2).second){
                nextround.insert(x/2);
            }
            
            if(past.insert(x/10).second){
                nextround.insert(x/10);
            }
        }
        round = nextround;
        nextround.clear();
    }
    long long answer=0;
    for(auto x:past){
        cout<<x<<endl;
        answer+=x;
    }
    cout<<answer;
}