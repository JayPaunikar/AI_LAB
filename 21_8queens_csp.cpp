#include <iostream>
#include <vector>
using namespace std;

bool safe(vector<int>& b,int r,int c){
    for(int i=0;i<r;i++)
        if(b[i]==c||abs(b[i]-c)==abs(i-r)) return false;
    return true;
}

bool solve(vector<int>& b,int r){
    if(r==8){
        for(int i=0;i<8;i++){
            for(int j=0;j<8;j++)
                cout<<(b[i]==j?"Q ":". ");
            cout<<endl;
        }
        return true;
    }
    for(int c=0;c<8;c++){
        if(safe(b,r,c)){
            b.push_back(c);
            if(solve(b,r+1)) return true;
            b.pop_back();
        }
    }
    return false;
}

int main(){
    vector<int> b;
    solve(b,0);
}