//note that the graph is 1-indexed
struct sparseLCA{
    int n,lg;
    vector<int> loga;
    vector<vector<int>> sparse;
    vector<int> depth,fir;
    vector<vector<int>> graph;
    int tim=0;
    void DFS(int u,int p){
        sparse[0][tim]=u;
        fir[u]=tim;
        tim++;
        for(int v:graph[u]){
            if(v!=p){
                depth[v]=depth[u]+1;
                DFS(v,u);
            }
        }
        if(p!=-1){
            sparse[0][tim]=p;
            tim++;
        }
    }
    int cmpLCA(int a,int b){
        if(depth[a]<depth[b]){
            return a;
        }
        return b;
    }
    int LCA(int u,int v){
        int l=fir[u],r=fir[v];
        if(l>r){
            swap(l,r);
        }
        return cmpLCA(sparse[loga[r-l+1]][l],sparse[loga[r-l+1]][r-(1<<loga[r-l+1])+1]);
    }
    void init(vector<vector<int>> adj){
        graph=adj;
        n=graph.size()-1;
        loga.clear(),depth.clear(),fir.clear(),sparse.clear();
        loga.resize(2*n),depth.resize(n+1),fir.resize(n+1);
        loga[1]=0;
        for(int i=2;i<2*n;i++){
            loga[i]=loga[i>>1]+1;
        }
        lg=loga.back()+1;
        sparse.resize(lg);
        for(int i=0;i<lg;i++){
            sparse[i].resize(2*n);
        }
        depth[1]=0;
        DFS(1,-1);
        for(int i=1;i<lg;i++){
            for(int j=0;j+(1<<i)<=tim;j++){
                sparse[i][j]=cmpLCA(sparse[i-1][j],sparse[i-1][j+(1<<(i-1))]);
            }
        }
    }
};