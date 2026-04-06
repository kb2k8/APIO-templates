void FFT(vector<complex<long double>> &a,bool inv) {
    const long double pi=acos(-1);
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
        long double ang=2.0*pi/l;
        if(inv){
            ang*=-1.0;
        }
        complex<long double> wl(cos(ang),sin(ang));
        wl={cos(ang),sin(ang)};
        for(int i=0;i<n;i+=l){
            complex<long double> w;
            w={1.0,0.0};
            for(int j=0;j<l/2;j++){
                complex<long double> x=a[i+j],y=a[i+j+(l>>1)]*w;
                a[i+j]=x+y,a[i+j+(l>>1)]=x-y;
                w*=wl;
            }
        }
    }
    if(inv){
        for(complex<long double> &x:a){
            x/=n;
        }
    }
}
//a[i],b[i] is coefficients of x^i.
//please note that the size of the vector
//returned may not be equal to a.size()+b.size()
vector<long long> convo(vector<int> a, vector<int> b){
    int n=1;
    while(n<a.size()+b.size()){
        n<<=1;
    }
    vector<complex<long double>> a2(n),b2(n);
    for(int i=0;i<a.size();i++){
        a2[i]={a[i],0};
    }
    for(int i=0;i<b.size();i++){
        b2[i]={b[i],0};
    }
    FFT(a2,false);
    FFT(b2,false);
    for(int i=0;i<n;i++){
        a2[i]*=b2[i];
    }
    FFT(a2,true);
    vector<long long> ans(n);
    for (int i=0;i<n;i++){
        ans[i]=round(a2[i].real());
    }
    return ans;
}
