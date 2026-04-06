struct trieStr{
    static const char base='a';
    static const int limit=26;
    struct node{
        int nxt[limit]={0};
    };
    node temp;
    vector<node> trie;
    void init(){
        trie.assign(1,temp);
    }
    void add(string &s,int i,int v){
        if(i==s.length()){
            return;
        }
        if(trie[v].nxt[s[i]-base]==0){
            trie[v].nxt[s[i]-base]=trie.size();
            trie.push_back(temp);
        }
        add(s,i+1,trie[v].nxt[s[i]-base]);
    }
    int query(string &s,int i,int v){

    }
};
