struct twoSat{
    //even is false, odd is true
    vector<vector<int>> graph;
    vector<vector<int>> grev;
    int n=0;
    void addnode(int k){
        n+=k;
        for(int i=0;i<2*k;i++){
            graph.push_back({});
            grev.push_back({});
        }
    }
    void addedge(int a,int b){
        graph[a^1].push_back(b);
        graph[b^1].push_back(a);
        grev[b].push_back(a^1);
        grev[a].push_back(b^1);
    }
    vector<int> order;
    vector<int> comp;
    void getorder(int u){
        comp[u]=0;
        for(int v:graph[u]){
            if(comp[v]==-1){
                getorder(v);
            }
        }
        order.push_back(u);
    }
    void getcomp(int u,int cc){
        comp[u]=cc;
        for(int v:grev[u]){
            if(comp[v]==0){
                getcomp(v,cc);
            }
        }
    }
    bool solve(vector<bool> &ans){
        order.clear(),order.resize(0);
        comp.assign(2*n,-1);
        for(int i=0;i<2*n;i++){
            if(comp[i]==-1){
                getorder(i);
            }
        }
        int cc=1;
        for(int i=order.size()-1;i>=0;i--){
            if(comp[order[i]]==0){
                getcomp(order[i],cc);
                cc++;
            }
        }
        ans.resize(n);
        for(int i=0;i<n;i++){
            if(comp[2*i]==comp[2*i+1]){
                return false;
            }
            if(comp[2*i]<comp[2*i+1]){
                ans[i]=true;
            }
            else{
                ans[i]=false;
            }
        }
        return true;
    }
};