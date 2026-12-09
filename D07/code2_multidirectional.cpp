#include <bits/stdc++.h>
using namespace std;

unordered_map<long long, pair<long long, long long>>relationships; // int = rule number;
unordered_map<long long, pair<long long, long long>>positions;
unordered_map<long long, pair<long long, pair<long long, long long>>>conseq;
unordered_map<long long, vector<long long>>impact;
vector<vector<long long>>chains;
map<string, long long>trans;
map<long long, string>antitrans;
unordered_map<long long, bool>inset,inset2;
vector<long long>now, nexts;
//Using C++23
vector<string>keystring;

void digger2(long long at){
    inset2[at] = 1;
    keystring.push_back(antitrans[at]);
    for(auto x:impact[at]){
        if(!inset2[x]){
            digger2(x);
        }
    }
}

string digger(long long at){
    if(at==trans["X"]){
        return "X";
    }else{
        return ":(";
    }
    for(auto x:impact[at]){
        if(!inset[x]){
            string jj=digger(x);
            if(jj!=":("){
                return antitrans[at]+" -> "+jj;
            }
        }
    }
}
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
    int thecounter =0;
    int chainsind = 0;
    while(getline(cin,k)){

        //cout<<k<<"...."<<endl;
        stringstream ss(k);
        if(k.contains("between")){
            string mid, one, two, tmp;
            ss>>mid>>tmp>>tmp>>one>>tmp>>two;
            if(mapnofind(mid)){
                trans[mid] = ind;
                antitrans[ind] = mid;
                ind++;
            }
            if(mapnofind(one)){
                trans[one] = ind;
                antitrans[ind] = one;
                ind++;
            }
            if(mapnofind(two)){
                trans[two] = ind;
                antitrans[ind] = two;
                ind++;
            }
            chains.push_back(vector<long long>(0));
            chains[chainsind].push_back(trans[mid]);
            chains[chainsind].push_back(trans[one]);
            chains[chainsind].push_back(trans[two]);
            chainsind++;
            conseq[conseqind] = make_pair(LLONG_MAX, make_pair(trans[one], trans[two]));
            impact[trans[one]].push_back(trans[mid]);
            impact[trans[two]].push_back(trans[mid]);
            relationships[trans[mid]] = make_pair((long long)trans[one]*1000000+trans[two], conseqind);
            conseqind++;

            conseq[conseqind] = make_pair(LLONG_MIN, make_pair(trans[mid], trans[two]));
            impact[trans[mid]].push_back(trans[one]);
            impact[trans[two]].push_back(trans[one]);
            relationships[trans[one]] = make_pair((long long)trans[mid]*1000000+trans[two], conseqind);
            conseqind++;

            conseq[conseqind] = make_pair(LLONG_MIN, make_pair(trans[mid], trans[one]));
            impact[trans[one]].push_back(trans[two]);
            impact[trans[mid]].push_back(trans[two]);
            relationships[trans[two]] = make_pair((long long)trans[mid]*1000000+trans[one], conseqind);
            conseqind++;
            //cout<<mid<<one<<two<<endl;
        }else if(k.contains("is at")){
            thecounter++;
            string mid, one, two, tmp;
            int x,y;
            ss>>one>>mid>>mid>>x;
            char ch;
            ss>>ch;
            ss>>y;
            //cout<<x<<" "<<y<<endl;
            if(mapnofind(one)){
                trans[one] = ind;
                antitrans[ind] = one;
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
                antitrans[ind] = mid;
                ind++;
            }
            if(mapnofind(one)){
                trans[one] = ind;
                antitrans[ind] = one;
                ind++;
            }
            
            impact[trans[one]].push_back(trans[mid]);
            conseq[conseqind] = make_pair(trans[one], make_pair(x, y));
            relationships[trans[mid]] = make_pair(trans[one], conseqind);
            conseqind++;
            
            impact[trans[mid]].push_back(trans[one]);
            conseq[conseqind] = make_pair(trans[mid], make_pair(-x, -y));
            relationships[trans[one]] = make_pair(trans[mid], conseqind);
            conseqind++;
        }
    }

    
    digger2(trans["X"]);
    vector<long long>now_copy = now;
    while(posnofind(trans["X"])){
        for(auto x:now){
            inset[x] = 1;
            for(auto y:impact[x]){
                if(inset[y]){
                    continue;
                }
                if(relationships[y].first >= 1000000){
                    if(!posnofind(relationships[y].first%1000000) && !posnofind(relationships[y].first/1000000)){
                        if(conseq[relationships[y].second].first == LLONG_MAX){
                            positions[y] = 
                            make_pair((positions[relationships[y].first%1000000].first + positions[relationships[y].first/1000000].first)/2 , 
                                (positions[relationships[y].first%1000000].second + positions[relationships[y].first/1000000].second)/2);
                            nexts.push_back(y);
                        }else{
                            positions[y] = 
                            make_pair((positions[relationships[y].first/1000000].first*2 - positions[relationships[y].first%1000000].first) , 
                                (positions[relationships[y].first/1000000].second*2 - positions[relationships[y].first%1000000].second));
                            nexts.push_back(y);
                        }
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
        cout<<now.size() << " "<<nexts.size()<<endl;
        if(now.size() == nexts.size() && nexts.size()==0){
            // ABCD mode
            vector<long long>keystring2ind;
            for(auto x:trans){
                cout<<x.first<<" ";
                if(find(keystring.begin(), keystring.end(), x.first) != keystring.end()){
                    if(posnofind(trans[x.first])){
                        keystring2ind.push_back(trans[x.first]);
                    }
                }
            }
            int it1,it2;
            for(it1=0; it1<keystring2ind.size(); it1++){
                for(it2=it1+1; it2<keystring2ind.size(); it2++){
                    int score=0;
                    vector<long long>oddball;
                    for(auto x:chains){
                        if(find(x.begin(), x.end(), keystring2ind[it1]) != x.end() && find(x.begin(), x.end(), keystring2ind[it2]) != x.end()){
                            int summer=0;
                            for(auto y:x){
                                summer+=y;
                            }
                            oddball.push_back(summer-it1-it2);
                            score++;
                        }
                    }

                    if(score==2){
                        cout<<antitrans[keystring2ind[it1]]<<" "<<antitrans[keystring2ind[it2]]<<" "<<score<<" ";
                        if(!posnofind(oddball[0]) && !posnofind(oddball[1])){
                            cout<<relationships[oddball[0]].first<<" "<<!posnofind(keystring2ind[it1])<<endl;
                            cout<<relationships[oddball[1]].first<<" "<<!posnofind(keystring2ind[it2])<<endl;
                            cout<<"-------------\n";
                        }else{
                            
                        }
                    }
                }
            }







            exit(0);
        }
    }



}