#include<bits/stdc++.h>
using namespace std;
void compile(string c){
    int rcode=system(c.c_str());
    if(rcode!=0){
        if(c[0]=='b'){
            cout << "BRUTE ---> RTE" << endl;
        }
        else if(c[0]=='g'){
            cout << "GEN ---> RTE" << endl;
        }
        else if(c[0]=='s'){
            cout << "SOL ---> RTE" << endl;
        }
        exit(0);
    }
}
void run(string c){
    int rcode=system(c.c_str());
    if(rcode!=0){
        cout << "---> WA" << endl;
        exit(0);
    }
    else{
        cout << "---> AC" << endl;
    }
}
void check(string c){
    int rcode=system(c.c_str());
    if(rcode==0){
        cout << "---> AC" << endl;
    }
    else{
        cout << "---> WRONG ANSWER" << endl;
        exit(0);
    }
}
signed main(){
    system("g++ gen.cpp -o gen -Wl,--stack,512000000");
    //system("g++ brute.cpp -o brute -Wl,--stack,512000000");
    system("g++ sol.cpp -o sol -Wl,--stack,512000000 -DLOCAL");
    //system("g++ grader.cpp -o grader -Wl,--stack,512000000");
    for(int i=1;;i++){
        cout << "TEST " << i << ": \n";
        compile("gen > input.txt");
        //run("grader < input.txt > output.txt");
        auto cl=clock();
        //compile("brute < input.txt > answer.txt");
        cout << "BRUTE: " << clock()-cl << endl;
        cl=clock();
        compile("sol < input.txt > output.txt");
        cout << "SOL: " << clock()-cl << endl;
        //check("brute < output.txt");
        //run("fc answer.txt output.txt > status.txt");
        cout << "---------------------------------------\n";
    }
}
