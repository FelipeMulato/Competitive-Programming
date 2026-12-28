using T = long double;

const T PI = acosl(-1.0L);

struct pt{
    T x,y;

    pt operator+(pt p) const { return {x+p.x,y+p.y}; }
    pt operator-(pt p) const { return {x-p.x,y-p.y}; }
    pt operator*(T k) const { return {x*k,y*k}; }
    pt operator/(T k) const { return {x/k,y/k}; }

    pt& operator+=(pt p){ x+=p.x; y+=p.y; return *this; }
    pt& operator-=(pt p){ x-=p.x; y-=p.y; return *this; }
    pt& operator*=(T k){ x*=k; y*=k; return *this; }
    pt& operator/=(T k){ x/=k; y/=k; return *this; }

    bool operator==(pt p) const { return x==p.x && y==p.y; }
    bool operator!=(pt p) const { return !(*this==p); }
};

pt operator*(T k, pt p){ return p*k; }

template<class U> int sgn(U x){ return (U(0)<x)-(x<U(0)); }

T sq(pt p){ return p.x*p.x+p.y*p.y; }
T abs(pt p){ return sqrtl(sq(p)); }

pt translate(pt v, pt p){ return p+v; }
pt scale(pt c, T k, pt p){ return c+(p-c)*k; }
pt perp(pt p){ return {-p.y,p.x}; }

pt rot(pt p, T a){
    return {p.x*cosl(a)-p.y*sinl(a),p.x*sinl(a)+p.y*cosl(a)};
}

pt rot(pt c, pt p, T a){ return c+rot(p-c,a); }

T dot(pt a, pt b){ return a.x*b.x+a.y*b.y; }
T cross(pt a, pt b){ return a.x*b.y-a.y*b.x; }
T orient(pt a, pt b, pt c){ return cross(b-a,c-a); }

bool isPerp(pt a, pt b){ return dot(a,b)==0; }

T angle(pt a, pt b){
    T co=dot(a,b)/abs(a)/abs(b);
    return acos(clamp(co,T(-1),T(1)));
}

T orientedAngle(pt a, pt b, pt c){
    return orient(a,b,c)>=0 ? angle(b-a,c-a) : 2*PI-angle(b-a,c-a);
}

bool inAngle(pt a, pt b, pt c, pt p){
    assert(orient(a,b,c)!=0);
    if(orient(a,b,c)<0) swap(b,c);
    return orient(a,b,p)>=0 && orient(a,c,p)<=0;
}

bool isConvex(const vector<pt>& p){
    bool pos=0,neg=0;
    int n=p.size();
    for(int i=0;i<n;i++){
        T o=orient(p[i],p[(i+1)%n],p[(i+2)%n]);
        pos|=o>0; neg|=o<0;
    }
    return !(pos&&neg);
}

pt linearTransfo(pt p, pt q, pt r, pt fp, pt fq){
    pt pq=q-p;
    assert(sq(pq)!=0);
    pt z={cross(pq,fq-fp),dot(pq,fq-fp)};
    return fp+pt{cross(r-p,z),dot(r-p,z)}/sq(pq);
}

bool half(pt p){
    assert(p.x!=0 || p.y!=0);
    return p.y>0 || (p.y==0 && p.x<0);
}

void polarSort(vector<pt>& v){
    sort(v.begin(),v.end(),[](pt a, pt b){
        return make_tuple(half(a),T(0),sq(a)) <
               make_tuple(half(b),cross(a,b),sq(b));
    });
}

void polarSortAround(pt o, vector<pt>& v){
    sort(v.begin(),v.end(),[o](pt a, pt b){
        a-=o; b-=o;
        return make_tuple(half(a),T(0),sq(a)) <
               make_tuple(half(b),cross(a,b),sq(b));
    });
}

bool halfFrom(pt s, pt p){
    T cr=cross(s,p);
    return cr<0 || (cr==0 && dot(s,p)<0);
}

void polarSortFrom(pt s, vector<pt>& v){
    sort(v.begin(),v.end(),[s](pt a, pt b){
        return make_tuple(halfFrom(s,a),T(0),sq(a)) <
               make_tuple(halfFrom(s,b),cross(a,b),sq(b));
    });
}