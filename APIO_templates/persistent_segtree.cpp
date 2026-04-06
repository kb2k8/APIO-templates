struct persistent{
    T Tid;
    T TT(T &le,T &ri){
        T pa;
        pa.sum=(1LL*le.sum*power[ri.sz]+ri.sum)%mod;
        pa.sz=le.sz+ri.sz;
        return pa;
    }
    vector<T> seg;
    int init(int le,int ri){
        int v=seg.size();
        seg.push_back(Tid);
        if(le==-1){
            seg[v].sum=ri;
        }
        else{
            seg[v]=TT(seg[le],seg[ri]);
            seg[v].le=le,seg[v].ri=ri;
        }
        return v;
    }
    int build(int TL,int TR){
        if(TL==TR){
            return init(-1,0);
        }
        int TM=((TL+TR)>>1);
        return init(build(TL,TM),build(TM+1,TR));
    }
    T query(int v,int TL,int TR,int l,int r){
        if(l>TR||r<TL){
            return Tid;
        }
        if(l<=TL&&TR<=r){
            return seg[v];
        }
        int TM=((TL+TR)>>1);
        return TT(query(seg[v].le,TL,TM,l,r),query(seg[v].ri,TM+1,TR,l,r));
    }
    int walk(int TL,int TR){

    }
};

