#include <iostream>
using namespace std;

int main(){
    for(int s=1;s<=9;s++)
    for(int e=0;e<=9;e++)
    for(int n=0;n<=9;n++)
    for(int d=0;d<=9;d++)
    for(int m=1;m<=9;m++)
    for(int o=0;o<=9;o++)
    for(int r=0;r<=9;r++)
    for(int y=0;y<=9;y++){

        if(s==e||s==n||s==d||s==m||s==o||s==r||s==y) continue;
        if(e==n||e==d||e==m||e==o||e==r||e==y) continue;
        if(n==d||n==m||n==o||n==r||n==y) continue;
        if(d==m||d==o||d==r||d==y) continue;
        if(m==o||m==r||m==y) continue;
        if(o==r||o==y) continue;
        if(r==y) continue;

        int send = 1000*s + 100*e + 10*n + d;
        int more = 1000*m + 100*o + 10*r + e;
        int money = 10000*m + 1000*o + 100*n + 10*e + y;

        if(send + more == money){
            cout<<"SEND="<<send<<"\nMORE="<<more<<"\nMONEY="<<money<<endl;
            return 0;
        }
    }
}