#include <bits/stdc++.h>
using namespace std;
int main(){
    set<long long int>past;
    set<long long int>round,nextround;
    past.insert(0);
    round.insert(0);
    
    long long a;
    int rrrr=3;
    while(round.size()!=0){
        for(auto x:round){
            if(x*10+5 < 10000){
                if(past.insert(x*10+5).second){
                    nextround.insert(x*10+5);
                }
            }
            if(x*6 < 10000){
                if(past.insert(x*6).second){
                    nextround.insert(x*6);
                }
            }
            long long modified01 = x;
            for(a=0; (long long)pow(10,a)<=x; a++){
                if((modified01/(long long)pow(10,a))%10 == 1){
                    modified01 -= pow(10,a) * 1;
                    modified01 += pow(10,a) * 9;
                }
            }
            if(modified01 < 10000){
                if(past.insert(modified01).second){
                    nextround.insert(modified01);
                }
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
            if(newvalue < 10000){
                if(past.insert(newvalue).second){
                    nextround.insert(newvalue);
                }
            }
            if(x/3 < 10000){
                if(past.insert(x/3).second){
                    nextround.insert(x/3);
                }
            }
            if(x*10+3 < 10000){
                if(past.insert(x*10+3).second){
                    nextround.insert(x*10+3);
                }
            }
            if(x*7 < 10000){
                if(past.insert(x*7).second){
                    nextround.insert(x*7);
                }
            }
            if(x/10 < 10000){
                if(past.insert(x/10).second){
                    nextround.insert(x/10);
                }
            }
            long long modified02 = x;
            for(a=0; (long long)pow(10,a)<=x; a++){
                if(((modified02/(long long)pow(10,a)))%10 == 0){
                    //modified02 -= pow(10,a) * 0;
                    modified02 += pow(10,a) * 9;
                }
            }
            if(modified02 < 10000){
                if(past.insert(modified02).second){
                    nextround.insert(modified02);
                }else if(x == 0){
                    if(past.insert(9).second){
                        nextround.insert(9);
                    }
                }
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