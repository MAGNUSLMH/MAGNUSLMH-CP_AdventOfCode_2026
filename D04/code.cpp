#include <bits/stdc++.h>
using namespace std;
int main(){
    string k;
    int answer=0;
    while(getline(cin,k)){
        int mini = 1;
        bool fail = false;
        while(mini<=k.size()){
            
            string l(mini, '.');
            int i;
            fail = false;
            for(i=0; i<k.size(); i++){
                //cout<<l<<endl;
                //cout<<mini<<l[i%mini]<<"|||"<<k[i]<<endl;
                if(k[i] != '?'){
                    if(l[i%mini] == '.'){
                        l[i%mini] = k[i];
                    }else if(l[i%mini] != k[i]){
                        fail = true;
                        break;
                    }
                }
            }
            if(!fail){
                break;
            }
            mini++;
            //cout<<mini<<endl;;
        }
        answer+=mini;
    }
    cout<<answer;
}