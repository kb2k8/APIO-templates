struct ope{
    int l,r,u,v;
};
struct info{
    int tim,ans,idx;
};
struct segtree_time{
    vector<vector<ope>> group;
    void init(int tim){
        group.clear(),group.resize(4*tim+1);
    }
    void update(int v,int TL,int TR,ope &x){
        if(x.r<TL||x.l>TR){
            return;
        }
        if(x.l<=TL&&TR<=x.r){
            group[v].push_back(x);
            return;
        }
        int TM=((TL+TR)>>1);
        update(v<<1,TL,TM,x);
        update((v<<1)|1,TM+1,TR,x);
    }
    void query(info &x){

    }
    bool add(ope &x){

    }
    void rollback(int counter){

    }
    //make sure queries are sorted in decreasing order by time
    void DFS(int v,int TL,int TR,vector<info> &que){
        int counter=0;
        for(ope &x:group[v]){
            if(add(x)){
                counter++;
            }
        }
        if(TL!=TR){
            int TM=((TL+TR)>>1);
            DFS(v<<1,TL,TM,que);
            DFS((v<<1)|1,TM+1,TR,que);
        }
        else{
            while(!que.empty()&&que.back().tim==TL){
                query(que.back());
                que.pop_back();
            }
        }
        rollback(counter);
    }
};
