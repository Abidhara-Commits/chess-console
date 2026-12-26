#include <iostream>
#include <limits>
#include <cmath>
#include <string>
using namespace std;

int main(){
    string name1, name2;
    cout<<"Player 1 Enter your name"<<endl;
    getline(cin,name1);
    cout<<"Player 2 Enter your name"<<endl;
    getline(cin, name2);

    cout<<name1<<" "<< name2<<endl;

    return 0;
}