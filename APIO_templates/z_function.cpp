vector<int> zfunc(string t){
    int l=0,r=0;
    int n=t.length();
    vector<int> z(n);
    int start=0;
    for(int i=1;i<n;i++){
        z[i]=0;
        if(i<=r){
            z[i]=min(z[i-l],r-i+1);
        }
        while(i+z[i]<n&&t[z[i]]==t[i+z[i]]){
            z[i]++;
        }
        if(i+z[i]-1>r){
            l=i;
            r=i+z[i]-1;
        }
    }
    z[0]=n;
    return z;
}