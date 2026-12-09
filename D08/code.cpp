#include <bits/stdc++.h>
using namespace std;
vector<long long>v;

string seed = "scqtfwkp";
//string seed = "abcde";
long long start = 1323+100000000000000, length = 16;

//long long start = 100000000000000ll+59, length = 8;
void thecutoffs(){
    long long ind = seed.size(); //0-based;
    long long accel = 1; //first round 1;
    long long velo = 1;
    while(ind < (long long)1324+100100000000000ll){
        v.push_back(ind);
        ind+=velo;
        velo+=accel;
    }   
}

string recurrer(long long rangel, long long ranger){
    int g;
    //cin>>g;
    cout<<"we start recurrer "<<rangel <<" to "<<ranger<<endl<<endl;
    auto it = std::upper_bound(v.begin(), v.end(), rangel);
    cout<<*it<<endl;
    if(*it > ranger){
        if(it == v.begin()){
            //cout<<"gugu";
            return seed.substr(rangel, ranger-rangel + 1);
        }else{
            // belongs to (*prev(it) - (*it - 1))

            int ref = distance(v.begin() ,prev(it));  //also starting from ith character (0-based);
            //(*it - 1) - ranger + *prev(it)
            //(*it - 1) - rangel + *prev(it)
            cout<<"I am short branch, I am branching...\n";
            string l = recurrer((*it - 1) - ranger + ref, (*it - 1) - rangel + ref);
            reverse(l.begin(),l.end());
            return l;
        }        
    }else{
        auto reit = it;
        string returner = "";
        long long llb = rangel, uub = (long long)(*reit) - 1;
        bool de = false;
        long long waiter;
        while(1){
            //cout<<*it<<"jkjk"<<endl;
            //cin>>waiter;
            //cout<<(long long)(*reit)<<<"rounds"<<endl;
            if(uub > ranger){
                uub = ranger;
                de = true;
                if(llb > ranger){
                    break;
                }
            }
            // rangel -> (long long)(*reit) - 1
            if(reit == v.begin()){
                returner += seed.substr(llb, uub - llb + 1);
            }else{
                int ref = distance(v.begin(), prev(reit));
                //((long long)(*reit) - 1) absolute ub, uub my ub;
                cout<<"I am long branch, I am branching from "<<llb<<" "<<uub<<"\n";
                string l = recurrer(((long long)(*reit) - 1) - uub + ref, ((long long)(*reit) - 1) - llb + ref);
                reverse(l.begin(),l.end());
                returner += l;
            }
            llb = uub + 1;
            reit++;
            uub = (long long)(*reit) - 1;
            //cout<<llb<<" "<<uub<<endl;
            //cin>>waiter;
            if(de){
                break;
            }
        }
        return returner;
    }

}
int silver(){
    int minlistlen = start+length;
    int ind = 0;
    int inc = 1;
    while(seed.size() < minlistlen){
        string y = seed.substr(ind, inc);
        reverse(y.begin(),y.end());
        seed += y;
        ind++;
        inc++;
    }
    cout<<seed.substr(start-1, length);
}

void gold(){
    thecutoffs();
    cout<<*std::upper_bound(v.begin(), v.end(), 100000000000059ll)<<endl;
    cout<<*prev(v.end())<<endl;
    
    cout<<recurrer(start, start+length-1);
}
int main(){
    gold();
}