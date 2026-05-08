#define ll long long
ll euclid(ll a,ll b,ll &x,ll &y){
    if(b==0){
        x=1,y=0;
        return a;
    }
    ll g=euclid(b,a%b,y,x);
    y-=((a/b)*x);
    return g;
}
pair<ll,ll> CRT(ll a1,ll m1,ll a2,ll m2){
    ll p,q;
    ll g=euclid(m1,m2,p,q);
    if((a1-a2)%g!=0){
        return {-1,-1};
    }
    ll x=(a2-a1)%m2*p%m2/g*m1+a1;
    if(x<0){
        x+=((m1*m2)/g);
    }
    return {x,m1*m2/g};
}