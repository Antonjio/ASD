#ifndef GAS_HPP
#define GAS_HPP

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

class Activity{
public:
    int s;  //start time
    int f;  //finish time

    Activity(int s, int f){
        this->s = s;
        this->f = f;
    }
};

void printActivities(vector<Activity> A){
    vector<Activity>::iterator it;
    int i = 1;
    for(it = A.begin(); it != A.end(); it++){
        cout << "Activity " << i++ << ":\ts: " << it->s << "\tf: " << it->f << endl;
    }
    cout<<endl;
}

bool finishTimeCompare(Activity a, Activity b){
    return (a.f < b.f);
}

vector<Activity> GreedyActivitySelector(vector<Activity> A){
    sort(A.begin(), A.end(), finishTimeCompare); //ordina risp. tempo fine
    vector<Activity> S;
    S.push_back(A[0]);
    int j = 0;
    for(int i=1; i<A.size(); i++){
        if(A[i].s >= A[j].f){
            S.push_back(A[i]);
            j = i;
        }
    }
    return S;
}


#endif