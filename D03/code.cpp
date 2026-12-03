#include <bits/stdc++.h>
using namespace std;
int main(){
    int a,b,c,d,e,f;
    vector<string>kk;
    string k;
    while(getline(cin,k)){
        kk.push_back(k);
    }
    //silver
    /*int answer=0;
    int size = 141;
    for(int a=1;a<size;a++){
        for(int b=0;b+a<size;b++){
            for(int c=0;c+a<size;c++){
                //cout<<b<<" "<<c<<endl;
                if(kk[b][c]==kk[b+a][c+a] && kk[b][c]==kk[b+a][c] && kk[b][c+a]==kk[b+a][c+a] && kk[b][c]=='#'){
                    answer++;
                }
            }
        }
    }*/
    //gold
    
    int answer=0;
    int size = 141;
    for(int a=1;a<size;a++){
        for(int b=0;b+a<size;b++){
            for(int c=0;c+a<size;c++){
                //cout<<b<<" "<<c<<endl;
                for(int d=0; d<=max(0,a-1); d++){
                    /*if(b==0 && c==2){
                        cout<<"?"<<a<<"?"<<endl;
                        cout<<b<<"|"<<c+d<<endl;
                        cout<<b+a<<"|"<<c+a-d<<endl;
                        cout<<b+a-d<<"|"<<c<<endl;
                        cout<<b+d<<"|"<<c+a<<endl;
                    }*/
                    if(kk[b][c+d]==kk[b+a][c+a-d] && kk[b][c+d]==kk[b+a-d][c] && kk[b+d][c+a]==kk[b+a][c+a-d] && kk[b][c+d]=='#'){
                        /*cout<<b<<" "<<c+d<<endl;
                        cout<<b+a<<" "<<c+a-d<<endl;
                        cout<<b+a-d<<" "<<c<<endl;
                        cout<<b+d<<" "<<c+a<<endl;*/
                        answer++;
                    }
                }
            }
        }
    }
    cout<<answer;
}