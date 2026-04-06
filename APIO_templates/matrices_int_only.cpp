struct matrix{
    int n,m;
    vector<vector<long long>> mat;
    void init(int _n,int _m){
        n=_n,m=_m;
        mat.clear(),mat.resize(n);
        for(int i=0;i<n;i++){
            mat[i].assign(m,0LL);
        }
    }
    long long opeadd(long long a,long long b){

    }
    long long opemul(long long a,long long b){

    }
    matrix matmul(matrix &a,matrix &b){
        matrix res;
        res.init(a.n,b.m);
        for(int i=0;i<a.n;i++){
            for(int k=0;k<a.m;k++){
                for(int j=0;j<b.m;j++){
                    res.mat[i][j]=opeadd(res.mat[i][j],opemul(a.mat[i][k],b.mat[k][j]));
                }
            }
        }
        return res;
    }
    //assume k>0, please remember edge case k=0.
    matrix binpow(matrix n,long long k){
        matrix curr;
        assert(k>0);
        bool flag=false;
        for(;k;k>>=1){
            if(k&1){
                if(!flag){
                    curr=n;
                }
                else{
                    curr=matmul(curr,n);
                }
                flag=true;
            }
            n=matmul(n,n);
        }
        return curr;
    }
};
