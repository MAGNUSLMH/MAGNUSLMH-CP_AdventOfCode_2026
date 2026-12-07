#include <bits/stdc++.h>
using namespace std;
void breadthmid(int me);
int breadthsize(int me);

void maximum(){
    string sser;
    int maximum = 0, backint;
    char ch;
    unordered_set<int>uniq;
    while(getline(cin, sser)){
        stringstream myin(sser);
        string front,back;
        getline(myin, front, '-');
        getline(myin, back);
        uniq.insert(stoi(front));
        maximum = max(maximum, stoi(front));
        backint = 0;
        stringstream nextin(back);
        while(1){
            cout<<"before"<<backint<<endl;
            nextin>>backint;
            uniq.insert(backint);
            cout<<back<<endl;
            cout<<backint<<endl;
            maximum = max(maximum, backint);
            if (!(nextin >> ch)) {
                break;
            }
        }
    }
    cout<<maximum<<endl;
    cout<<uniq.size();
}

map<int, vector<int>>adj;
unordered_map<int, int>nodesizes(2027);

int target; //for breadth
void silver(){
    string sser;
    int maximum = 0, backint;
    char ch;
    while(getline(cin, sser)){
        stringstream myin(sser);
        string front,back;
        getline(myin, front, '-');
        getline(myin, back);
        backint = 0;
        stringstream nextin(back);
        while(1){
            nextin >> backint;
            cout<<backint<<" to "<<stoi(front)<<endl;
            //cout<<backint<<" from "<<stoi(front)<<endl;*/
            adj[backint].push_back(stoi(front));
            adj[stoi(front)].push_back(backint);
            if (!(nextin >> ch)) {
                break;
            }
        }
    }
    vector<int>corners;
    for(auto x:adj){
        if(x.second.size() == 2){
            corners.push_back(x.first);
        }
    }
    
    cout<<corners.size()<<endl;
    
    // distance between corners[2] and corners[0] is 81.
    // mid point between corners[0] and corners[1] is 1352.
    // mid point between corners[2] and corners[3] is 733.
    // mid point between 733 and 1352 is 1625.
    target = 733;
    breadthmid(1352);
}

void gold(){
    string sser;
    int maximum = 0, backint;
    char ch;
    while(getline(cin, sser)){
        stringstream myin(sser);
        string front,back;
        getline(myin, front, '-');
        getline(myin, back);
        backint = 0;
        stringstream nextin(back);
        while(1){
            nextin >> backint;
            //cout<<backint<<" from "<<stoi(front)<<endl;*/
            adj[backint].push_back(stoi(front));
            adj[stoi(front)].push_back(backint);
            if (!(nextin >> ch)) {
                break;
            }
        }
    }
    vector<int>corners;
    for(auto x:adj){
        if(x.second.size() == 2){
            corners.push_back(x.first);
        }
    }
    
    
    
    /*My inputs:
    The light with ID 1 goes at coordinates 47,30.
    The light with ID 2 goes at coordinates 29,59.
    The light with ID 3 goes at coordinates 56,35.*/
    //Suppose the top left corner was (1,1)
    //Then the position of light with ID 1 would be (yy,xx)
    //Then the position of light with ID 3 would be (yy+9,xx+5) i.e 14 extra steps
    //Only one light ID in array corners would satisfy this condition.
    
    
    //Suppose the top right corner was (1,41)
    //Then the position of light with ID 1 would be (yy,xx)
    //Then the position of light with ID 3 would be (yy+9,xx+5) i.e 4 extra steps
    //Only one light ID in array corners would satisfy this condition.
    for(auto x:corners){
        target = 1;
        int one = breadthsize(x);
        target = 3;
        int three = breadthsize(x);
        if(three-one == 4){
            cout<<x<<endl;
        }
    }
    
    //light with ID 628 is at the top left corner.
    //light with ID 1332 is at the top right corner.
    
    target = 1;
    int tl = breadthsize(628);
    int tr = breadthsize(1332);
    
    // left + down * 2 + right = tl + tr
    int down = (tl + tr - 40)/2;
    pair<int,int> shifted = make_pair(47-down,30-(tl-down));
    
    cout<<shifted.first<<" "<<shifted.second<<endl;
    target = 2026;
    tl = breadthsize(628);
    tr = breadthsize(1332);
    
    down = (tl + tr - 40)/2;
    cout<<shifted.first+down <<" "<<shifted.second+(tl-down);
    
}

void breadthmid(int me){
    vector<int>now,next;
    unordered_map<int,int>visited;
    now.push_back(me);
    int steps = 1;
    bool done=0;
    while(now.size() && !done){
        for(auto x:now){
            if(!visited[x]){
                visited[x] = steps;
                if(x == target){
                    done = 1;
                    break;
                }
                for(auto y:adj[x]){
                    next.push_back(y);
                }
            }
        }
        now = next;
        next.clear();
        steps++;
    }
    if(visited[target] == 41){ //vertical line
        int current = target;
        int turns = 20;
        int stepsmin = INT_MAX;
        while(turns--){
            for(auto x:adj[current]){
                if(visited[x]!=0 && stepsmin > visited[x]){
                    stepsmin = visited[x];
                    current = x;
                }
            }
        }
        cout<<current;
    }
}

int breadthsize(int me){
    vector<int>now,next;
    unordered_map<int,int>visited;
    now.push_back(me);
    int steps = 1;
    bool done=0;
    while(now.size() && !done){
        for(auto x:now){
            if(!visited[x]){
                visited[x] = steps;
                if(x == target){
                    return visited[x];
                    done = 1;
                    break;
                }
                for(auto y:adj[x]){
                    next.push_back(y);
                }
            }
        }
        now = next;
        next.clear();
        steps++;
    }
    
}

int main(){
    //maximum(); //maxnode = 2026, square elements = 1861, side = 41
    //silver();
    gold();
}