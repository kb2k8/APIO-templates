//first is odd,second is even
//d_even[i] is between i and i+1 character
void manacher(string &s,vector<int> &odd,vector<int> &even){
    string temp="#";
    for(int i=0;i<s.length();i++){
        temp+=s[i];
        temp+='#';
    }
    int n=s.length();
    int d[temp.length()];
    int l=0,r=0;
    d[0]=0;
    for(int i=1;i<temp.length();i++){
        d[i]=0;
        if(i<=r){
            d[i]=min(r-i,d[l+r-i]);
        }
        while(i+d[i]+1<temp.length()&&i-d[i]-1>=0&&temp[i+d[i]+1]==temp[i-d[i]-1]){
            d[i]++;
        }
        if(i+d[i]>r){
           l=i-d[i];
           r=i+d[i];
        }
    }
    odd.reserve(s.length()),even.reserve(s.length()-1);
    for(int i=1;i<temp.length()-1;i++){
        if(i&1){
            odd.push_back(d[i]);
        }
        else{
            even.push_back(d[i]);
        }
    }
}