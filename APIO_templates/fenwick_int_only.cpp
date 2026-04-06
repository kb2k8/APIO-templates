struct fenwick{
    vector<int> bit;
    int TT(int le,int ri){
        return min(le,ri);
    }
    int Tid=1e9;
    void build(int siz){
        bit.assign(siz+1,Tid);
        for(int i=1;i<=siz;i++){
            bit[i]=Tid;
        }
    }
    void update(int i,int x){
        for(;i<bit.size();i+=(i&(-i))){
            bit[i]=TT(bit[i],x);
        }
    }
    int query(int i){
        int curr=Tid;
        for(;i;i-=(i&(-i))){
            curr=TT(curr,bit[i]);
        }
        return curr;
    }
};
