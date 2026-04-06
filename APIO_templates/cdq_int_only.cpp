struct cube{
    int a,b,c,idx;
};
struct cdq{
    vector<long long> ans;
    static bool cmp(cube &x,cube &y){
        if(x.a!=y.a){
            return (x.a<y.a);
        }
        return (x.idx>y.idx);
    }
    static bool cmp2(cube &x,cube &y){
        return (x.b<y.b);
    }
    void add(cube &x){

    }
    void del(cube &x){

    }
    void query(cube &x){

    }
    void dnc(vector<cube> &v){
        if(v.size()<=1){
            return;
        }
        int mid=v.size()/2;
        vector<cube> vle,vri;
        for(int i=0;i<mid;i++){
            vle.push_back(v[i]);
        }
        for(int i=mid;i<v.size();i++){
            vri.push_back(v[i]);
        }
        dnc(vle);
        dnc(vri);
        sort(vle.begin(),vle.end(),cmp2);
        sort(vri.begin(),vri.end(),cmp2);
        int ptr=vri.size();
        for(int i=vle.size()-1;i>=0;i--){
            while(ptr>0&&vri[ptr-1].b>=vle[i].b){
                ptr--;
                if(vri[ptr].idx==-1){
                    add(vri[ptr]);
                }
            }
            if(vle[i].idx!=-1){
                query(vle[i]);
            }
        }
        for(int i=ptr;i<vri.size();i++){
            if(vri[i].idx==-1){
                del(vri[i]);
            }
        }
    }
    //Each cube x takes into account all cube y such that
    //x.a<=y.a,x.b<=y.b,x.c<=y.c (kinda weird but too lazy to modify)
    vector<long long> solve(vector<cube> &v){
        int Max=0;
        for(int i=0;i<v.size();i++){
            Max=max(Max,v[i].idx);
        }
        ans.resize(Max+1);
        sort(v.begin(),v.end(),cmp);
        dnc(v);
        return ans;
    }
};
