int sz[MAXN+1];
bool del[MAXN+1];
vector<vector<int>> graph(MAXN+1);
void setup(int u,int p){
    sz[u]=1;
    for(int v:graph[u]){
        if(v!=p&&!del[v]){
            setup(v,u);
            sz[u]+=sz[v];
        }
    }
}
int getcen(int u,int p,int n){
    for(int v:graph[u]){
        if(v!=p&&!del[v]&&2*sz[v]>n){
            return getcen(v,u,n);
        }
    }
    return u;
}
void decom(int u){
    setup(u,-1);
    u=getcen(u,-1,sz[u]);
    for(int v:graph[u]){

    }
    del[u]=true;
    for(int v:graph[u]){
        if(!del[v]){
            decom(v);
        }
    }
}