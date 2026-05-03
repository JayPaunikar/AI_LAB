#include <iostream>
#include <vector>
using namespace std;

bool safe(vector<int>&b,int r,int c){
    for(int i=0;i<r;i++)
        if(b[i]==c||abs(b[i]-c)==abs(i-r)) return false;
    return true;
}

bool dls(vector<int>&b,int depth,int limit){
    if(depth>limit) return false;
    if(depth==8){
        for(int i=0;i<8;i++){
            for(int j=0;j<8;j++)
                cout<<(b[i]==j?"Q ":". ");
            cout<<endl;
        }
        cout<<"------\n";
        return true;
    }
    for(int c=0;c<8;c++){
        if(safe(b,depth,c)){
            b.push_back(c);
            if(dls(b,depth+1,limit)) return true;
            b.pop_back();
        }
    }
    return false;
}

int main(){
    vector<int> b;
    if(!dls(b,0,3))
        cout<<"No solution within depth\n";
}