const long long INF=-1e18;
struct line{
    long long a=0,b=-INF;
};
struct CHT{
    bool Max=true;
    struct node{
        line l;
        int le=-1,ri=-1;
    };
    node temp;
    long long eval(line &l,long long x){
        return (l.a*x+l.b);
    }
    vector<node> lichao;
    void init(bool MaxOrNot){
        lichao.assign(1,temp);
        Max=MaxOrNot;
    }
    bool cmpINT(long long curr1,long long curr2){
        if((curr1>curr2&&Max)||(curr1<curr2&&!Max)){
            return true;
        }
        return false;
    }
    bool cmp(line &a,line &b,long long x){
        long long curr1=eval(a,x),curr2=eval(b,x);
        return cmpINT(curr1,curr2);
    }
    void add(int v,long long TL,long long TR,line &l){
        long long TM=((TL+TR)>>1);
        if(!cmp(lichao[v].l,l,TM)){
            swap(lichao[v].l,l);
        }
        if(TL==TR){
            return;
        }
        if(cmp(l,lichao[v].l,TL)){
            if(lichao[v].le==-1){
                lichao[v].le=lichao.size();
                lichao.push_back(temp);
                lichao.back().l=l;
                return;
            }
            add(lichao[v].le,TL,TM,l);
        }
        else{
            if(lichao[v].ri==-1){
                lichao[v].ri=lichao.size();
                lichao.push_back(temp);
                lichao.back().l=l;
                return;
            }
            add(lichao[v].ri,TM+1,TR,l);
        }
    }
    long long query(int v,long long TL,long long TR,long long x){
        long long curr=eval(lichao[v].l,x);
        if(TL==TR){
            return curr;
        }
        long long TM=((TL+TR)>>1);
        long long curr2=-INF;
        if(TL<=x&&x<=TM&&lichao[v].le!=-1){
            curr2=query(lichao[v].le,TL,TM,x);
        }
        if(TM<=x&&x<=TR&&lichao[v].ri!=-1){
            curr2=query(lichao[v].ri,TM+1,TR,x);
        }
        if(cmpINT(curr,curr2)){
            return curr;
        }
        return curr2;
    }
};
