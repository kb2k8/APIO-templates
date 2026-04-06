int sz[MAXN+1];
vector<vector<int>> graph(MAXN+1);
int in[MAXN+1],out[MAXN+1],tim=0;
int head[MAXN+1],big[MAXN+1],pa[MAXN+1];
void setup(int u,int p){
    sz[u]=1;
    big[u]=0;
    for(int v:graph[u]){
        if(v!=p){
            pa[v]=u;
            setup(v,u);
            sz[u]+=sz[v];
            if(sz[v]>sz[big[u]]){
                big[u]=v;
            }
        }
    }
}
void DFS(int u,int p,int h){
    in[u]=tim;
    tim++;
    head[u]=h;
    if(big[u]!=0){
        DFS(big[u],u,h);
    }
    for(int v:graph[u]){
        if(v!=p&&v!=big[u]){
            DFS(v,u,v);
        }
    }
    out[u]=tim-1;
}