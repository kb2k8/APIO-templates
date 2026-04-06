struct NTT_998244353{
    const int mod=998244353,root=15311432,invR=469870224,rootP=(1<<23);
    int binpow(int n){
        int k=mod-2,curr=1;
        for(;k;k>>=1){
            if(k&1){
                curr=(1LL*curr*n)%mod;
            }
            n=(1LL*n*n)%mod;
        }
        return curr;
    }
    void NTT(vector<int> &a,bool inv){
        int n=a.size();
        int mask=0;
        for(int i=1;i<n;i++){
            int bit =(n>>1);
            for(;mask&bit;bit>>=1){
                mask^=bit;
            }
            mask^=bit;
            if(i<mask){
                swap(a[i],a[mask]);
            }
        }
        for(int l=2;l<=n;l<<=1){
            int wl=root;
            if(inv){
                wl=invR;
            }
            for(int i=l;i<rootP;i<<=1){
                wl=(1LL*wl*wl)%mod;
            }
            for(int i=0;i<n;i+=l){
                int w=1;
                for(int j=0;j<(l>>1);j++){
                    int x=a[i+j],y=(1LL*a[i+j+(l>>1)]*w)%mod;
                    a[i+j]=(x+y)%mod,a[i+j+(l>>1)]=(x-y+mod)%mod;
                    w=(1LL*w*wl)%mod;
                }
            }
        }
        if(inv){
            int temp=binpow(n);
            for(int &x:a){
                x=(1LL*x*temp)%mod;
            }
        }
    }
    //a[i],b[i] is coefficients of x^i.
    //please note that the size of the vector
    //returned may not be equal to a.size()+b.size()
    vector<int> convo(vector<int> a, vector<int> b){
        int n=1;
        while(n<a.size()+b.size()){
            n<<=1;
        }
        a.reserve(n),b.reserve(n);
        while(a.size()<n){
            a.push_back(0);
        }
        while(b.size()<n){
            b.push_back(0);
        }
        NTT(a,false);
        NTT(b,false);
        for(int i=0;i<n;i++){
            a[i]=1LL*a[i]*b[i]%mod;
        }
        NTT(a,true);
        return a;
    }
};