struct T{

};
struct U{

};
T Tid;
U Uid;
struct segtree{
    T TT(T &le,T &ri){

    }
    T UT(U &app,T &node){

    }
    U UU(U &app,U &node){

    }
    vector<T> seg;
    vector<U> d;
    int n,lg;
    void refresh(int v){
        seg[v]=TT(seg[v<<1],seg[(v<<1)|1]);
    }
    void build(vector<T> &a){
        int siz=a.size();
        n=1;
        while(n<siz){
            n<<=1;
        }
        seg.assign(n<<1,Tid);
        d.assign(n,Uid);
        lg=__lg(n);
        for(int i=0;i<siz;i++){
            seg[n+i]=a[i];
        }
        for(int i=n-1;i>=1;i--){
            refresh(i);
        }
    }
    void apply(int v,U &f){
        seg[v]=UT(f,seg[v]);
        if(v<n){
            d[v]=UU(f,d[v]);
        }
    }
    void push(int v){
        apply(v<<1,d[v]);
        apply((v<<1)|1,d[v]);
        d[v]=Uid;
    }
    void update(int l,int r,U &f){
        l+=n,r+=n;
        if(l>=r){
            return;
        }
        for(int i=lg;i>=1;i--){
            if((l>>i<<i)!=l){
                push(l>>i);
            }
            if((r>>i<<i)!=r){
                push(r>>i);
            }
        }
        int l0=l,r0=r;
        for(;l<r;l>>=1,r>>=1){
            if(l&1){
                apply(l,f);
                l++;
            }
            if(r&1){
                r--;
                apply(r,f);
            }
        }
        l=l0,r=r0;
        for(int i=1;i<=lg;i++){
            if((l>>i<<i)!=l){
                refresh(l>>i);
            }
            if((r>>i<<i)!=r){
                refresh(r>>i);
            }
        }
    }
    T query(int l,int r){
        l+=n,r+=n;
        if(l>=r){
            return Tid;
        }
        for(int i=lg;i>=1;i--){
            if((l>>i<<i)!=l){
                push(l>>i);
            }
            if((r>>i<<i)!=r){
                push(r>>i);
            }
        }
        T le=Tid,ri=Tid;
        for(;l<r;l>>=1,r>>=1){
            if(l&1){
                le=TT(le,seg[l]);
                l++;
            }
            if(r&1){
                r--;
                ri=TT(seg[r],ri);
            }
        }
        return TT(le,ri);
    }
};

