struct MaxFowDinic{
    //cannot handle non-int capacity.
    //can only do one getFlow() per init
    //REMINDER: O(E*sqrt(V)) in unit network
    //(for every vertex, either incoming or outgoing edge is unique and has unit capacity)
    struct edge{
        int u,v;
        long long limit,curr=0;
    };
    const long long INF=1e18;
    vector<edge> e;
    vector<vector<int>> graph;
    int n,m,s,t;
    vector<int> depth,ptr;
    void init(int _n,int _s,int _t){
        n=_n,s=_s,t=_t,m=0;
        graph.clear(),depth.clear(),ptr.clear();
        graph.resize(n),depth.resize(n),ptr.resize(n);
    }
    void addedge(int u,int v,long long limit){
        e.push_back({u,v,limit,0});
        e.push_back({v,u,0,0});
        graph[u].push_back(m);
        graph[v].push_back(m+1);
        m+=2;
    }
    bool BFS(){
        queue<int> q;
        depth[s]=0;
        q.push(s);
        while(!q.empty()){
            int u=q.front();
            q.pop();
            for(int idx:graph[u]){
                if(e[idx].limit-e[idx].curr>=1&&depth[e[idx].v]==-1){
                    depth[e[idx].v]=depth[u]+1;
                    q.push(e[idx].v);
                }
            }
        }
        if(depth[t]!=-1){
            return true;
        }
        return false;
    }
    long long DFS(int u,long long curr){
        if(curr==0||u==t){
            return curr;
        }
        for(;ptr[u]<graph[u].size();ptr[u]++){
            int idx=graph[u][ptr[u]];
            if(depth[u]+1!=depth[e[idx].v]||e[idx].limit-e[idx].curr==0){
                continue;
            }
            long long tr=DFS(e[idx].v,min(curr,e[idx].limit-e[idx].curr));
            if(tr>0){
                e[idx].curr+=tr,e[idx^1].curr-=tr;
                return tr;
            }
        }
        return 0;
    }
    long long getFlow(){
        long long ans=0;
        for(int i=0;i<depth.size();i++){
            depth[i]=-1;
        }
        for(int i=0;i<ptr.size();i++){
            ptr[i]=0;
        }
        while(BFS()){
            while(true){
                long long curr=DFS(s,INF);
                if(curr==0){
                    break;
                }
                ans+=curr;
            }
            for(int i=0;i<depth.size();i++){
                depth[i]=-1;
            }
            for(int i=0;i<ptr.size();i++){
                ptr[i]=0;
            }
        }
        return ans;
    }
    void resiDFS(int u,vector<bool> &vis){
        vis[u]=true;
        for(int idx:graph[u]){
            if (!vis[e[idx].v]&&e[idx].limit-e[idx].curr){
                resiDFS(e[idx].v,vis);
            }
        }
    }
    vector<pair<int,int>> getMincut(){
        vector<bool> vis;
        vis.assign(n,false);
        resiDFS(s,vis);
        vector<pair<int,int>> ans;
        for(int i=0;i<e.size();i+=2){
            if(vis[e[i].u]&&!vis[e[i].v]){
                ans.push_back({e[i].u,e[i].v});
            }
        }
        return ans;
    }
};
