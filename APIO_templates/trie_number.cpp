struct trieNum{
    struct node{
        int nxt[2]={0};
    };
    node temp;
    vector<node> trie;
    void init(){
        trie.assign(1,temp);
    }
    void add(int i,int x,int v){
        if(i==-1){
            return;
        }
        if(trie[v].nxt[(x&(1<<i))>>i]==0){
            trie[v].nxt[(x&(1<<i))>>i]=trie.size();
            trie.push_back(temp);
        }
        add(i-1,x,trie[v].nxt[(x&(1<<i))>>i]);
    }
    int query(int i,int x,int v){

    }
};
