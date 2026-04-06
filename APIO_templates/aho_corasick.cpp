struct ahoCorasick{
    struct node{
        int pos=-1,child[26]={0};
        int nxt[26]={0},suflink=0,exlink=-1;
    };
    vector<node> trie;
    node temp;
    void init(){
        trie.assign(1,temp);
    }
    void update(int v,int i,string &s){
        if(i==s.length()){
            trie[v].pos=1;
            return;
        }
        if(trie[v].child[s[i]-'a']==0){
            trie[v].child[s[i]-'a']=trie.size();
            trie.push_back(temp);
        }
        update(trie[v].child[s[i]-'a'],i+1,s);
    }
    void setup(){
        queue<int> q;
        q.push(0);
        while(!q.empty()){
            int v=q.front();
            q.pop();
            if(v==0){
                for(int i=0;i<26;i++){
                    if(trie[v].child[i]!=0){
                        int w=trie[v].child[i];
                        for(int j=0;j<26;j++){
                            if(trie[v].child[j]!=0){
                                trie[w].nxt[j]=trie[v].child[j];
                            }
                        }
                    }
                }
            }
            else{
                for(int i=0;i<26;i++){
                    if(trie[v].child[i]!=0){
                        int w=trie[v].child[i];
                        if(trie[trie[v].suflink].child[i]!=0){
                            trie[w].suflink=trie[trie[v].suflink].child[i];
                        }
                        else{
                            trie[w].suflink=trie[trie[v].suflink].nxt[i];
                        }
                        if(trie[trie[w].suflink].pos==-1){
                            trie[w].exlink=trie[trie[w].suflink].exlink;
                        }
                        else{
                            trie[w].exlink=trie[w].suflink;
                        }
                        for(int j=0;j<26;j++){
                            if(trie[trie[w].suflink].child[j]!=0){
                                trie[w].nxt[j]=trie[trie[w].suflink].child[j];
                            }
                            else{
                                trie[w].nxt[j]=trie[trie[w].suflink].nxt[j];
                            }
                        }
                    }
                }
                for(int i=0;i<26;i++){
                    if(trie[v].child[i]!=0){
                        q.push(trie[v].child[i]);
                    }
                }
            }
        }
    }
    vector<vector<int>> query(string &s){
        vector<vector<int>> occu(s.length());
        int v=0;
        for(int i=0;i<s.length();i++){
            if(trie[v].child[s[i]-'a']!=0){
                v=trie[v].child[s[i]-'a'];
            }
            else{
                v=trie[v].nxt[s[i]-'a'];
            }
            for(int w=v;w!=-1;w=trie[w].exlink){
                occu[i].push_back(w);
            }
        }
        return occu;
    }
};
