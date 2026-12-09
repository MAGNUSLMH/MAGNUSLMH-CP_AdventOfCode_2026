#include <bits/stdc++.h>
using namespace std;

unordered_map<long long, pair<long long, long long>>relationships; // int = rule number;
unordered_map<long long, pair<long long, long long>>positions;
unordered_map<long long, pair<long long, pair<long long, long long>>>conseq;
unordered_map<long long, vector<long long>>impact;
map<string, long long>trans;
vector<long long>now, nexts;
//Using C++23
bool mapnofind(string k){
    return trans.find(k) == trans.end();
}

bool posnofind(long long k){
    return positions.find(k) == positions.end();
}
int main(){
    string k;
    int ind=1;
    int conseqind = 0;
    while(getline(cin,k)){
        //cout<<k<<"...."<<endl;
        stringstream ss(k);
        if(k.contains("between")){
            string mid, one, two, tmp;
            ss>>mid>>tmp>>tmp>>one>>tmp>>two;
            if(mapnofind(mid)){
                trans[mid] = ind;
                ind++;
            }
            if(mapnofind(one)){
                trans[one] = ind;
                ind++;
            }
            if(mapnofind(two)){
                trans[two] = ind;
                ind++;
            }
            conseq[conseqind] = make_pair(LLONG_MAX, make_pair(trans[one], trans[two]));
            impact[trans[one]].push_back(trans[mid]);
            impact[trans[two]].push_back(trans[mid]);
            relationships[trans[mid]] = make_pair((long long)trans[one]*1000000+trans[two], conseqind);
            conseqind++;
            //cout<<mid<<one<<two<<endl;
        }else if(k.contains("is at")){
            string mid, one, two, tmp;
            int x,y;
            ss>>one>>mid>>mid>>x;
            char ch;
            ss>>ch;
            ss>>y;
            //cout<<x<<" "<<y<<endl;
            if(mapnofind(one)){
                trans[one] = ind;
                ind++;
            }
            now.push_back(trans[one]);
            //cout<<"$"<<one<<"$"<<endl;
            positions[trans[one]] = make_pair(x,y);
        }else{ // k.contains("from")
            string mid, one, tmp;
            int x,y;
            ss>>mid>>tmp>>x;
            char ch;
            ss>>ch;
            ss>>y>>tmp>>one;
            //cout<<x<<" "<<y<<endl;
            //cout<<"!"<<mid<<"$"<<one<<"$"<<endl;
            if(mapnofind(mid)){
                trans[mid] = ind;
                ind++;
            }
            if(mapnofind(one)){
                trans[one] = ind;
                ind++;
            }
            
            impact[trans[one]].push_back(trans[mid]);
            conseq[conseqind] = make_pair(trans[one], make_pair(x, y));
            relationships[trans[mid]] = make_pair(trans[one], conseqind);
            conseqind++;
        }
    }
    while(now.size()!=nexts.size()){
        for(auto x:now){
            for(auto y:impact[x]){
                if(relationships[y].first >= 1000000){
                    if(!posnofind(relationships[y].first%1000000) && !posnofind(relationships[y].first/1000000)){
                        positions[y] = 
                        make_pair((positions[relationships[y].first%1000000].first + positions[relationships[y].first/1000000].first)/2 , 
                            (positions[relationships[y].first%1000000].second + positions[relationships[y].first/1000000].second)/2);
                        nexts.push_back(y);
                    }
                }else{ //single
                    positions[y] = 
                    make_pair(conseq[relationships[y].second].second.first + positions[x].first, 
                        conseq[relationships[y].second].second.second + positions[x].second);
                    nexts.push_back(y);
                }
            }
        }
        now = nexts;
        nexts.clear();
    }
    cout<<positions.size();
    /*for(auto x:trans){
        cout<<x.first<<" ";
        cout<<positions[trans[x.first]].first<<" ";
        cout<<positions[trans[x.first]].second<<endl;
    }*/
}