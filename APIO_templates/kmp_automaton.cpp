vector<int> buildpi(string s){
    int n=s.length();
    vector<int> pi(n);
    pi[0]=0;
    for(int i=1;i<n;i++){
        int temp=pi[i-1];
        while(temp>0&&s[temp]!=s[i]){
            temp=pi[temp-1];
        }
        pi[i]=temp+(s[temp]==s[i]);
    }
    return pi;
}
vector<vector<int>> automat(string &s,vector<char> &candi){
    vector<int> pi=buildpi(s);
    int n=s.length();
    vector<vector<int>> match(n+1);
    match[0].assign(candi.size(),0);
    for(int i=0;i<=n;i++){
        if(i>0){
            match[i]=match[pi[i-1]];
        }
        if(i<n){
            for(int j=0;j<candi.size();j++){
                if(candi[j]==s[i]){
                    match[i][j]=i+1;
                }
            }
        }
    }
    return match;
}
