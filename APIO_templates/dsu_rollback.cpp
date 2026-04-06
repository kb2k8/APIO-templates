struct dsu_rollback{
    struct node{
        int pa=-1;
    };
    struct save{
        int u,v;
        node dsuu,dsuv;
    };
    node Tid;
    vector<node> dsu;
    stack<save> st;
    void init(int n){
        dsu.assign(n+1,Tid);
        while(!st.empty()){
            st.pop();
        }
    }
    int Findset(int i){
        if(dsu[i].pa<0){
            return i;
        }
        return Findset(dsu[i].pa);
    }
    bool unite(int u,int v){
        u=Findset(u),v=Findset(v);
        if(u==v){
            return false;
        }
        save temp;
        temp.u=u,temp.v=v,temp.dsuu=dsu[u],temp.dsuv=dsu[v];
        st.push(temp);
        if(dsu[u].pa<dsu[v].pa){
            swap(u,v);
        }
        dsu[v].pa+=dsu[u].pa,dsu[u].pa=v;
        return true;
    }
    void rollback(int k){
        for(int bruh=0;bruh<k;bruh++){
            save temp=st.top();
            st.pop();
            dsu[temp.u]=temp.dsuu;
            dsu[temp.v]=temp.dsuv;
        }
    }
};
