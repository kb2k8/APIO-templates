struct hash2D{
    //mod needs to be prime
    //use 1-indexed grid
    int n,m;
    vector<vector<long long>> pre;
    long long base,mod;
    vector<long long> power,revpow;
    long long binpow(long long n,int k){
        long long curr=1;
        for(;k;k>>=1){
            if(k&1){
                curr*=n,curr%=mod;
            }
            n*=n,n%=mod;
        }
        return curr;
    }
    void init(long long _base,long long _mod,vector<vector<char>> &grid){
        base=_base,mod=_mod;
        n=grid.size()-1,m=grid[1].size()-1;
        power.clear(),pre.clear(),revpow.clear();
        power.resize(n*m),revpow.resize(n*m);
        pre.resize(n+1);
        for(int i=0;i<=n;i++){
            pre[i].resize(m+1);
        }
        power[0]=1;
        for(int i=1;i<n*m;i++){
            power[i]=power[i-1]*base%mod;
        }
        revpow[n*m-1]=binpow(power[n*m-1],mod-2);
        for(int i=n*m-2;i>=0;i--){
            revpow[i]=revpow[i+1]*base%mod;
        }
        for(int i=0;i<=n;i++){
            pre[i][0]=0;
        }
        for(int j=0;j<=m;j++){
            pre[0][j]=0;
        }
        for(int i=1;i<=n;i++){
            for(int j=1;j<=m;j++){
                long long val=(grid[i][j])*power[(i-1)*m+j-1]%mod;
                pre[i][j]=pre[i-1][j]+pre[i][j-1]-pre[i-1][j-1]+val;
                pre[i][j]%=mod,pre[i][j]=(pre[i][j]+mod)%mod;
            }
        }
    }
    long long query(int x1,int y1,int x2,int y2){
        long long curr=pre[x2][y2]-pre[x2][y1-1]-pre[x1-1][y2]+pre[x1-1][y1-1];
        curr%=mod,curr=(curr+mod)%mod;
        curr=(curr*revpow[(x1-1)*m+y1-1])%mod;
        return curr;
    }
};