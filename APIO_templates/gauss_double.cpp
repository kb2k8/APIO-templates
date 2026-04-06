int gaussDouble(vector<vector<double>> equa,vector<double> &ans) {
    const double eps=1e-9;
    int n=equa.size(),m=equa[0].size()-1;
    vector<int> pos(m, -1);
    double val=1;
    int cnt=0,currC=0,currR=0;
    while(currC<m&&currR<n){
        int bstidx=currR;
        for(int i=currR;i<n;i++){
            if(abs(equa[i][currC])>abs(equa[bstidx][currC])){
                bstidx=i;
            }
        }
        if(abs(equa[bstidx][currC])<eps){
            val=0;
            currC++;
            continue;
        }
        for(int i=currC;i<=m;i++){
            swap(equa[currR][i],equa[bstidx][i]);
        }
        if(currR!=bstidx){
            val=-val;
        }
        val*=equa[currR][currC];
        pos[currC]=currR;
        for(int i=0;i<n;i++){
            if(i!=currR&&abs(equa[i][currC])>eps){
                double temp=equa[i][currC]/equa[currR][currC];
                for(int j=currC;j<=m;j++){
                    equa[i][j]-=(equa[currR][j]*temp);
                }
            }
        }
        currC++,currR++,cnt++;
    }
    ans.assign(m,0);
    for(int i=0;i<m;i++){
        if(pos[i]!=-1){
            ans[i]=equa[pos[i]][m]/equa[pos[i]][i];
        }
    }
    for(int i=0;i<n;i++){
        double sum=0;
        for(int j=0;j<m;j++){
            sum+=(ans[j]*equa[i][j]);
        }
        if(abs(sum-equa[i][m])>eps){
            return -1;
        }
    }
    for(int i=0;i<m;i++){
        if(pos[i]==-1){
            return -2;
        }
    }
    return 1;
}
