struct frac{
    //assumes that a*b never goes past 1e18.
    long long a=0,b=1;
    void init(long long A,long long B){
        assert(B!=0);
        long long g=__gcd(abs(A),abs(B));
        a=(A/g),b=(B/g);
    }
    frac plu(frac &x,frac &y){
        frac z;
        z.init(x.a*y.b+x.b*y.a,x.b*y.b);
        return z;
    }
    frac mul(frac &x,frac &y){
        frac z;
        z.init(x.a*y.a,x.b*y.b);
        return z;
    }
    int cmp(frac &x,frac &y){
        long long a=x.a*y.b,b=x.b*y.a;
        if(a==b){
            return 1;
        }
        else if(a>b){
            return 0;
        }
        return 2;
    }
};

