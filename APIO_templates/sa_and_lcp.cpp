//all elements need to be >0
vector<int> getsa(vector<int> &a){
    a.push_back(0);
    int n=a.size();
    int Max=0;
    for(int i=0;i<a.size();i++){
        Max=max(Max,a[i]);
    }
    int cnt[max(Max,n-1)+1]={0};
    for(int i=0;i<n;i++){
        cnt[a[i]]++;
    }
    for(int i=1;i<=Max;i++){
        cnt[i]+=cnt[i-1];
    }
    vector<int> p(n);
    for(int i=n-1;i>=0;i--){
        cnt[a[i]]--;
        p[cnt[a[i]]]=i;
    }
    int val[n],idx=0;
    for(int i=0;i<n;i++){
        if(i>0&&a[p[i]]!=a[p[i-1]]){
            idx++;
        }
        val[p[i]]=idx;
    }
    for(int h=1;h<n;h<<=1){
        int p2[n];
        for(int i=0;i<n;i++){
            p2[i]=(p[i]-h+n)%n;
        }
        for(int i=0;i<=idx;i++){
            cnt[i]=0;
        }
        for(int i=0;i<n;i++){
            cnt[val[p2[i]]]++;
        }
        for(int i=1;i<=idx;i++){
            cnt[i]+=cnt[i-1];
        }
        for(int i=n-1;i>=0;i--){
            cnt[val[p2[i]]]--;
            p[cnt[val[p2[i]]]]=p2[i];
        }
        idx=0;
        int bruh[n];
        for(int i=0;i<n;i++){
            if(i>0&&make_pair(val[p[i-1]],val[(p[i-1]+h)%n])!=make_pair(val[p[i]],val[(p[i]+h)%n])){
                idx++;
            }
            bruh[p[i]]=idx;
        }
        for(int i=0;i<n;i++){
            val[i]=bruh[i];
        }
    }
    p.erase(p.begin());
    a.pop_back();
    return p;
}
vector<int> getlcp(vector<int> &sa,vector<int> &a){
    int n=a.size();
    int idx[n];
    for(int i=0;i<n;i++){
        idx[sa[i]]=i;
    }
    vector<int> lcp(n-1);
    int curr=0;
    for(int i=0;i<n;i++){
        if(idx[i]==n-1){
            curr=0;
            continue;
        }
        while(i+curr<n&&sa[idx[i]+1]+curr<n&&a[i+curr]==a[sa[idx[i]+1]+curr]){
            curr++;
        }
        lcp[idx[i]]=curr;
        if(curr>0){
            curr--;
        }
    }
    return lcp;
}
vector<int> ToVector(string &s){
    int n=s.length();
    vector<int> v(n);
    for(int i=0;i<n;i++){
        v[i]=((int)s[i]);
    }
    return v;
}