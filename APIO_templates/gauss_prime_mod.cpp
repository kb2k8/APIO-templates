struct gaussPrimeMod{
    //mod*mod need to not go over long long limit
    int mod=1e9+7;
    int binpow(int n){
        int k=mod-2;
        int ans=1;
        if(mod==1){
            ans=0;
        }
        n%=mod,n=(n+mod)%mod;
        for(;k;k>>=1){
            if(k&1){
                ans=1LL*ans*n%mod;
            }
            n=1LL*n*n%mod;
        }
        return ans;
    }
    int solveEqua(vector<vector<int>> equa,vector<int> &ans,int M){
        mod=M;
        for(int i=0;i<equa.size();i++){
            for(int j=0;j<equa[i].size();j++){
                equa[i][j]%=mod;
                equa[i][j]=(equa[i][j]+mod)%mod;
            }
        }
        int n=equa.size(),m=equa[0].size()-1;
        vector<int> pos(m, -1);
        int val=1,cnt=0,currC=0,currR=0;
        while(currC<m&&currR<n){
            int bstidx=currR;
            for(int i=currR;i<n;i++){
                if(equa[i][currC]>equa[bstidx][currC]){
                    bstidx=i;
                }
            }
            if(equa[bstidx][currC]==0){
                currC++;
                val=0;
                continue;
            }
            for(int i=currC;i<=m;i++){
                swap(equa[bstidx][i],equa[currR][i]);
            }
            if(currR!=bstidx){
                val=(mod-val)%mod;
            }
            val=1LL*val*equa[currR][currC]%mod;
            pos[currC]=currR;
            int inv=binpow(equa[currR][currC]);
            for(int i=0;i<n;i++){
                if(i!=currR&&equa[i][currC]){
                    int temp=1LL*equa[i][currC]*inv%mod;
                    for(int j=currC;j<=m;j++){
                        if(equa[currR][j]){
                            equa[i][j]=(1LL*mod*mod+equa[i][j]-(1LL*equa[currR][j]*temp))%mod;
                        }
                    }
                }
            }
            currR++,currC++,cnt++;
        }
        ans.assign(m,0);
        int counter=0;
        for(int i=0;i<m;i++){
            if(pos[i]==-1){
                counter++;
            }
            else{
                ans[i]=(1LL*equa[pos[i]][m]*binpow(equa[pos[i]][i])%mod);
            }
        }
        for(int i=0;i<n;i++) {
            long long sum=0;
            for(int j=0;j<m;j++){
                sum+=(1LL*ans[j]*equa[i][j]%mod);
                sum%=mod;
            }
            if(sum!=equa[i][m]){
                return -1;
            }
        }
        //Number of solution is mod^counter
        return counter;
    }
};
