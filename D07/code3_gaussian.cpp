#include <bits/stdc++.h>
using namespace std;

unordered_map<long long, pair<long long, long long>>relationships; // int = rule number;
unordered_map<long long, pair<long long, long long>>positions;
unordered_map<long long, pair<long long, pair<long long, long long>>>conseq;
unordered_map<long long, vector<long long>>impact;
vector<vector<long long>>chains;
map<string, long long>trans, trans2;
map<long long, string>antitrans, antitrans2;
unordered_map<long long, bool>inset,inset2;
vector<long long>now, nexts;
//Using C++23
vector<string>keystring;
vector<string>archive;
int trans2ind = 0;

void digger2(long long at){
    inset2[at] = 1;
    trans2[antitrans[at]] = trans2ind;
    antitrans2[trans2ind] = antitrans[at];
    trans2ind++;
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
        archive.push_back(k);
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
        if(now.size() == nexts.size()){
            break;
        }
    }

    
    digger2(trans["X"]);
    vector<vector<long double>> mat(0, vector<long double>(keystring.size() + 2, 0.0L));

    for(auto row: archive){
        stringstream ss(row);
        string firstword;
        ss>>firstword;
        if(!trans2.contains(firstword)){
            continue;
        }
        ss.seekg(0);
        /*bool ok = false;
        for(auto item:keystring){
            if(row.find(item) != std::string::npos){
                ok=true;
                break;
            }
        }*/
        if(row.contains("between")){
            string mid, one, two, tmp;
            ss>>mid>>tmp>>tmp>>one>>tmp>>two;
            mat.push_back(vector<long double>(keystring.size() + 2, 0.0L));
            mat[mat.size()-1][trans2[mid]] = -2;
            mat[mat.size()-1][trans2[one]] = 1;
            mat[mat.size()-1][trans2[two]] = 1;
            mat[mat.size()-1][keystring.size()] = 0;
            mat[mat.size()-1][keystring.size()+1] = 0;
            
        }else if(row.contains("is at")){
            thecounter++;
            string mid, one, two, tmp;
            int x,y;
            ss>>one>>mid>>mid>>x;
            char ch;
            ss>>ch;
            ss>>y;
            mat.push_back(vector<long double>(keystring.size() + 2, 0.0L));
            mat[mat.size()-1][trans2[one]] = 1;
            mat[mat.size()-1][keystring.size()] = x;
            mat[mat.size()-1][keystring.size()+1] = y;
        }else{ // k.contains("from")
            string mid, one, tmp;
            int x,y;
            ss>>mid>>tmp>>x;
            char ch;
            ss>>ch;
            ss>>y>>tmp>>one;

            mat.push_back(vector<long double>(keystring.size() + 2, 0.0L));
            mat[mat.size()-1][trans2[one]] = -1;
            mat[mat.size()-1][trans2[mid]] = 1;
            mat[mat.size()-1][keystring.size()] = x;
            mat[mat.size()-1][keystring.size()+1] = y;
        }
    }



    int rows = mat.size(), cols = keystring.size();


    // what the ??
    int r = 0;
    for (int c = 0; c < cols && r < rows; ++c) {
        int pivot = r;
        for (int i = r + 1; i < rows; ++i)
            if (fabsl(mat[i][c]) > fabsl(mat[pivot][c])) pivot = i;
        if (fabsl(mat[pivot][c]) < 1e-9L) continue;
        swap(mat[r], mat[pivot]);

        long double div = mat[r][c];
        for (int j = c; j < cols + 2; ++j) mat[r][j] /= div;

        for (int i = 0; i < rows; ++i) {
            if (i != r && fabsl(mat[i][c]) > 1e-9L) {
                long double factor = mat[i][c];
                for (int j = c; j < cols + 2; ++j)
                    mat[i][j] -= factor * mat[r][j];
            }
        }
        ++r;
    }

    int x_col = trans2["X"];
    for (int i = 0; i < rows; ++i) {
        if (fabsl(mat[i][x_col] - 1.0L) < 1e-7L) {
            cout << llroundl(mat[i][cols]) << "," << llroundl(mat[i][cols + 1]) << "\n";
            break;
        }
    }


}