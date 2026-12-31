// جزيرة الألوان: ثلاث جزر طافية وهاتف، مبنية كلها هندسيًا.
// اصطلاح: rough=1 و metal=1 معًا تعني سطحًا مضيئًا (نوافذ ومصابيح وبلورات).
#include "engine/saql.hpp"
#include <functional>
#include <string>
using namespace saql;using std::string;using F2=std::function<double(double,double)>;
static V turn(V v,double a){return {v.x*cos(a)+v.z*sin(a),v.y,-v.x*sin(a)+v.z*cos(a)};}
static double hsh(double a,double b){double s=sin(a*127.1+b*311.7)*43758.5453;return s-floor(s);}
static double noi(double x,double z){double i=floor(x),j=floor(z),u=x-i,v=z-j;u=u*u*(3-2*u);v=v*v*(3-2*v);
    return (hsh(i,j)*(1-u)+hsh(i+1,j)*u)*(1-v)+(hsh(i,j+1)*(1-u)+hsh(i+1,j+1)*u)*v;}
static double sm(double a,double b,double x){x=fmin(1,fmax(0,(x-a)/(b-a)));return x*x*(3-2*x);}
struct B:Mesh{
    V o{0,0,0};double a=0,k=1;                       // موضع ودوران وقياس محلي
    B& at(V p,double r=0,double s=1){o=p;a=r;k=s;return *this;}
    V T(V v){return turn(v*k,a)+o;}
    void box(V c,V h){V q[8];for(int i=0;i<8;i++)q[i]=T({c.x+(i&1?h.x:-h.x),c.y+(i&2?h.y:-h.y),c.z+(i&4?h.z:-h.z)});
        face(q[4],q[5],q[7],q[6]);face(q[1],q[0],q[2],q[3]);face(q[5],q[1],q[3],q[7]);face(q[0],q[4],q[6],q[2]);face(q[6],q[7],q[3],q[2]);face(q[0],q[1],q[5],q[4]);}
    void gable(V c,double w,double h,double d,double ov){ // سقف جملوني بسماكة
        double t=.022;V l0{c.x-w-ov,c.y-ov*h/w,0},r0{c.x+w+ov,c.y-ov*h/w,0},top{c.x,c.y+h,0};
        double z0=c.z-d-ov,z1=c.z+d+ov;auto P=[&](V v,double z,double u=0){return T({v.x,v.y+u,z});};
        face(P(r0,z1,t),P(r0,z0,t),P(top,z0,t),P(top,z1,t));face(P(l0,z0,t),P(l0,z1,t),P(top,z1,t),P(top,z0,t));
        face(P(r0,z0),P(r0,z1),P(top,z1),P(top,z0));face(P(l0,z1),P(l0,z0),P(top,z0),P(top,z1));
        for(int s=0;s<2;s++){double z=s?z0:z1;V A=P(l0,z),A2=P(l0,z,t),C=P(r0,z),C2=P(r0,z,t),D=P(top,z),D2=P(top,z,t);
            if(s){face(D,A,A2,D2);face(C,D,D2,C2);}else{face(A,D,D2,A2);face(D,C,C2,D2);}}
        face(P(r0,z1),P(r0,z0),P(r0,z0,t),P(r0,z1,t));face(P(l0,z0),P(l0,z1),P(l0,z1,t),P(l0,z0,t));}
    void lathe(V c,int n,std::vector<V> pr){ // x=نصف القطر, y=الارتفاع. من الأسفل إلى الأعلى
        for(size_t s=0;s+1<pr.size();s++){V A=pr[s],C=pr[s+1];if(fabs(A.x-C.x)+fabs(A.y-C.y)<1e-9)continue;double nr=C.y-A.y,ny=A.x-C.x;int q=(int)p.size();
            for(int i=0;i<=n;i++){double t=tau*i/n,x=sin(t),z=cos(t);V N=turn({x*nr,ny,z*nr},a);
                add(T({c.x+x*A.x,c.y+A.y,c.z+z*A.x}),N);add(T({c.x+x*C.x,c.y+C.y,c.z+z*C.x}),N);}
            for(int i=0;i<n;i++){int e=q+2*i;if(A.x>1e-6)tri(e,e+2,e+1);if(C.x>1e-6)tri(e+1,e+2,e+3);}}}
    void cyl(V c,double r0,double r1,double h,int n=12){lathe(c,n,{{0,0,0},{r0,0,0},{r1,h,0},{0,h,0}});}
    void ball(V c,V r,int n=12,int m=8,double wob=0){int q=(int)p.size();
        for(int j=0;j<=m;j++)for(int i=0;i<=n;i++){double t=tau*(i%n)/n,f=(.5-double(j)/m)*tau/2,x=cos(f)*sin(t),y=sin(f),z=cos(f)*cos(t);if(j==0||j==m)x=z=0;
            double w=1+wob*(noi(x*3+c.x*9+5,z*3+y*4+c.z*9)-.5);V N=turn(V{x/r.x,y/r.y,z/r.z}.unit(),a);add(T({c.x+x*r.x*w,c.y+y*r.y*w,c.z+z*r.z*w}),N);}
        for(int j=0;j<m;j++)for(int i=0;i<n;i++){int e=q+j*(n+1)+i,g=e+n+1;if(j)tri(e,g,e+1);if(j<m-1)tri(e+1,g,g+1);}}
    void tube(std::vector<V> s,double r0,double r1,int n=7){int q=(int)p.size(),L=(int)s.size();
        for(int j=0;j<L;j++){V d=(s[j+1<L?j+1:j]-s[j?j-1:0]).unit(),x=fabs(d.y)>.95?V{1,0,0}:V{0,1,0};V u=x.cross(d).unit(),w=d.cross(u);double r=r0+(r1-r0)*j/(L-1.);
            for(int i=0;i<=n;i++){double t=tau*i/n;V N=u*cos(t)+w*sin(t);add(T(s[j]+N*r),turn(N,a));}}
        for(int j=0;j+1<L;j++)for(int i=0;i<n;i++){int e=q+j*(n+1)+i,g=e+n+1;tri(e,e+1,g);tri(g,e+1,g+1);}}
    void ring(V c,double R,double r,int n=40,int m=10){int q=(int)p.size();for(int j=0;j<=n;j++)for(int i=0;i<=m;i++){double t=tau*j/n,f=tau*i/m;V e{cos(t),sin(t),0},N=e*cos(f)+V{0,0,1}*sin(f);add(T(c+e*R+N*r),turn(N,a));}
        for(int j=0;j<n;j++)for(int i=0;i<m;i++){int e=q+j*(m+1)+i,g=e+m+1;tri(e,g,e+1);tri(e+1,g,g+1);}}
    void gem(V c,double r){V t{c.x,c.y+r*1.5,c.z},b{c.x,c.y-r*1.5,c.z};for(int i=0;i<6;i++){double A=tau*i/6,C=tau*(i+1)/6;V u{c.x+sin(A)*r,c.y,c.z+cos(A)*r},w{c.x+sin(C)*r,c.y,c.z+cos(C)*r};face3(T(u),T(w),T(t));face3(T(w),T(u),T(b));}}
    // لوح مدوّر الأركان في مستوى xy
    void slab(V c,double w,double h,double r,double d,int n=6){std::vector<V> e;for(int s=0;s<4;s++)for(int i=0;i<=n;i++){double t=tau/4*(s+double(i)/n);double x=(s==0||s==3?w-r:r-w),y=(s<2?h-r:r-h);e.push_back({x+cos(t)*r,y+sin(t)*r,0});}
        int L=(int)e.size();for(int f=0;f<2;f++){double z=f?-d:d;V N=turn({0,0,f?-1.:1.},a);int q=add(T({c.x,c.y,c.z+z}),N);for(auto&v:e)add(T({c.x+v.x,c.y+v.y,c.z+z}),N);for(int i=0;i<L;i++){int g=q+1+i,h2=q+1+(i+1)%L;f?tri(q,h2,g):tri(q,g,h2);}}
        for(int i=0;i<L;i++){V A=e[i],C=e[(i+1)%L];if((A-C).x==0&&(A-C).y==0)continue;V s=C-A;if(s.x*s.x+s.y*s.y<1e-14)continue;face(T({c.x+A.x,c.y+A.y,c.z-d}),T({c.x+C.x,c.y+C.y,c.z-d}),T({c.x+C.x,c.y+C.y,c.z+d}),T({c.x+A.x,c.y+A.y,c.z+d}));}}
};
// أرض دائرية مقسّمة حسب المادة، وقاعدة صخرية مدببة
static double edge(double t){return 1.5+.07*sin(3*t+1)+.05*sin(7*t)+.03*sin(13*t+2);}
static void ground(Scene&s,string p,F2 H,std::function<int(double,double)> cls,std::vector<std::pair<string,unsigned>> mats,unsigned rock,unsigned rock2){
    const int R=44,N=128;auto P=[&](int j,int i){double t=tau*(i%N)/N,r=edge(t)*j/R,x=sin(t)*r,z=cos(t)*r;return V{x,H(x,z)-.05*sm(.93,1,double(j)/R),z};};
    auto nn=[&](V v){double h=.012;return V{H(v.x-h,v.z)-H(v.x+h,v.z),2*h,H(v.x,v.z-h)-H(v.x,v.z+h)}.unit();};
    for(size_t m=0;m<mats.size();m++){B b;std::vector<int> id((R+1)*(N+1),-1);auto g=[&](int j,int i){int&k=id[j*(N+1)+i];if(k<0){V v=P(j,i);k=b.add(v,nn(v));}return k;};
        for(int j=0;j<R;j++)for(int i=0;i<N;i++){V c=(P(j,i)+P(j+1,i+1))*.5;if(cls(c.x,c.z)!=(int)m)continue;int A=g(j,i),C=g(j+1,i),D=g(j+1,i+1),E=g(j,i+1);b.tri(A,C,D);if(j)b.tri(A,D,E);}
        if(!b.i.empty())s.mesh((p+mats[m].first).c_str(),mats[m].second,.92,0,b);}
    for(int m=0;m<2;m++){B b;const int L=9;auto Q=[&](int j,int i){double t=tau*(i%N)/N,f=double(j)/L,e=edge(t),n=noi(t*3.2+(i%N==0?0:0),f*5+2);double w=pow(1-f,.72)*(1-.1*sin(f*9));double r=j==0?e:e*w*(.86+.26*hsh(i%N/4,j));r*=1-.02*n;return V{sin(t)*r,H(sin(t)*e,cos(t)*e)*(1-f)-.05-1.25*f*(1+.16*hsh(i%N/8,j+3)),cos(t)*r};};
        for(int j=0;j<L;j++)for(int i=0;i<N;i+=2){if((j<2)!=(m==0))continue;V A=Q(j,i),C=Q(j,i+2),D=Q(j+1,i+2),E=Q(j+1,i);if(j==L-1)b.face3(A,E,C);else b.face(E,D,C,A);}
        s.mesh((p+(m?"rock2":"rock")).c_str(),m?rock2:rock,.95,0,b);}
}
struct House{V p;double a,s;};
static void houses(Scene&s,string p,F2 H,std::vector<House> v,unsigned wall,unsigned roof){B w,r,g,d,c;
    for(auto&h:v){V o{h.p.x,H(h.p.x,h.p.z)-.01,h.p.z};for(B*b:{&w,&r,&g,&d,&c})b->at(o,h.a,h.s);
        w.box({0,.11,0},{.17,.12,.13});{V a{-.17,.23,.13},b{.17,.23,.13},t{0,.37,.13};w.face3(w.T(a),w.T(b),w.T(t));a.z=b.z=t.z=-.13;w.face3(w.T(b),w.T(a),w.T(t));}
        r.gable({0,.23,0},.17,.145,.13,.035);d.box({0,.075,.132},{.032,.075,.008});c.box({.09,.36,-.04},{.024,.07,.024});
        for(double x:{-.1,.1})g.box({x,.13,.131},{.03,.032,.007});for(int k=0;k<2;k++)g.box({k?.171:-.171,.13,0},{.006,.032,.03});}
    s.mesh((p+"wall").c_str(),wall,.9,0,w);s.mesh((p+"roof").c_str(),roof,.75,0,r);s.mesh((p+"win").c_str(),0xffcf6b,1,1,g);s.mesh((p+"door").c_str(),0x5a3826,.85,0,d);s.mesh((p+"chim").c_str(),0x9b8f82,.9,0,c);}
static void palms(B&t,B&l,F2 H,double x,double z,double h,double k){V b{x,H(x,z)-.02,z};std::vector<V> s;double a=k*2.4;for(int i=0;i<=6;i++){double f=i/6.;s.push_back(b+V{sin(a)*.13*f*f,h*f,cos(a)*.13*f*f});}
    t.at({0,0,0});t.tube(s,.027,.017,7);V T=s.back();l.at({0,0,0});
    for(int i=0;i<8;i++){double q=tau*i/8+k,L=.25+.04*hsh(i,k);V d{sin(q),0,cos(q)},w{cos(q),0,-sin(q)};const int M=5;for(int j=0;j<M;j++){auto C=[&](double f){return T+d*(L*f)+V{0,.09*sin(f*2.2)-.21*f*f,0};};double f0=double(j)/M,f1=double(j+1)/M,w0=.036*sin(.35+2.6*f0),w1=j==M-1?.002:.036*sin(.35+2.6*f1);V A=C(f0),D=C(f1),dn{0,-.022,0};
        l.face(A+w*w0+dn,D+w*w1+dn,D,A);l.face(A,D,D-w*w1+dn,A-w*w0+dn);l.face(A,D,D+w*w1+dn,A+w*w0+dn);l.face(A-w*w0+dn,D-w*w1+dn,D,A);}}}
// شخصية صغيرة: ثوب أو بنطال
static void person(B&top,B&leg,B&skin,B&hair,V p,double a,double k,bool robe){for(B*b:{&top,&leg,&skin,&hair})b->at(p,a,k);
    if(robe)leg.lathe({0,0,0},10,{{.034,0,0},{.027,.085,0}});else for(double x:{-.011,.011})leg.cyl({x,0,0},.009,.01,.08,8);
    top.lathe({0,.075,0},10,{{.026,0,0},{.028,.035,0},{.018,.062,0},{0,.066,0}});for(double x:{-1.,1.})top.tube({{x*.024,.128,0},{x*.036,.1,.004},{x*.035,.076,.012}},.009,.007,6);
    skin.ball({0,.162,0},{.022,.025,.022},10,8);hair.ball({0,.17,-.004},{.0245,.022,.0245},10,8);}
static void gems(Scene&s,string p,F2 H,const unsigned*c){for(int i=0;i<7;i++){double t=tau*(i+.5)/7,x=sin(t)*1.22,z=cos(t)*1.22;B b;b.gem({x,H(x,z)+.27,z},.048);s.mesh((p+"gem"+std::to_string(i)).c_str(),c[i],1,1,b,{x,H(x,z)+.27,z},{0,.16,0},{0,1,0},tau);}}
static void clouds(Scene&s,string p,unsigned c,double y){B b;const double q[5][3]={{.35,1.72,.95},{1.75,1.95,.7},{3.1,1.8,1},{4.5,1.95,.75},{5.5,1.8,.9}};for(auto&e:q){V o{sin(e[0])*e[1],-.5+.0*y+.12*sin(e[0]*3),cos(e[0])*e[1]};b.at(o,e[0],e[2]);b.ball({0,0,0},{.17,.075,.09},12,7);b.ball({.13,-.015,.01},{.11,.055,.07},10,6);b.ball({-.14,-.01,0},{.12,.06,.075},10,6);b.ball({.02,.05,-.01},{.1,.07,.075},10,6);}
    s.mesh((p+"cloud").c_str(),c,1,0,b,{0,0,0},{0,0,0},{0,1,0},tau);}

static void island(Scene&s){ // المرحلة ١
    F2 H=[](double x,double z){double d=hypot(x+.5,z+.62),m=fmax(0,1-d/.78);double k=1.12*pow(m,1.55)*(.86+.34*noi(x*7+3,z*7+9))+.1*m*(noi(x*17,z*17)-.4);double r=hypot(x,z);return k+.05*noi(x*2.4+7,z*2.4)*sm(1.5,.9,r)+.02;};
    auto cls=[&](double x,double z){double h=H(x,z),r=hypot(x,z)/edge(atan2(x,z));if(h>.86)return 3;if(h>.24+.08*noi(x*9,z*9))return 2;{double t=atan2(x,z),k=sm(-.35,.15,t)*sm(2.05,1.45,t);if(r>1.02-.13*k&&k>.02)return 4;}
        double w=fabs(z-.38-.16*sin(x*3.1));double q=hypot(x*.9,z-.42);if((w<.05&&x>-1.05&&x<1.1)||q<.19)return 1;return 0;};
    ground(s,"a_",H,cls,{{"grass",0x5fae3c},{"path",0xb98a55},{"cliff",0x8d8578},{"snow",0xf4f3ee},{"sand",0xecd39a}},0x8a5f3f,0x6e5a50);
    houses(s,"a_",H,{{{-.52,0,.12},.35,1},{{.47,0,.02},-.35,1.08},{{-.72,0,.72},.9,.9},{{.36,0,.86},2.6,.86}},0xf3dfb6,0xd8452c);
    B tr,le,le2,pn,wl,ws,wr;const double T[][3]={{.95,-.35,1},{1.12,-.05,.8},{.72,-.62,1.05},{.98,-.75,.85},{-1.12,.28,.95},{-1.2,.62,.8},{.2,-.42,.8},{.05,1.12,.85},{-.38,1.12,.9},{.78,.62,.72}};
    int n=0;for(auto&t:T){V o{t[0],H(t[0],t[1])-.01,t[1]};tr.at(o,n,t[2]);tr.cyl({0,0,0},.02,.014,.16,7);B&b=n++%2?le:le2;b.at(o,n*1.3,t[2]);b.ball({0,.23,0},{.105,.095,.105},12,8,.35);b.ball({.07,.19,.03},{.07,.065,.07},10,7,.3);b.ball({-.06,.2,-.04},{.075,.065,.07},10,7,.3);}
    const double Q[][3]={{-1.05,-.3,1.1},{-1.22,-.08,.9},{.02,-1.2,1},{.3,-1.05,1.15},{.48,-1.2,.85},{-1.02,-.62,.9},{-.92,.02,.8},{.18,-.85,.9}};for(auto&t:Q){V o{t[0],H(t[0],t[1])-.01,t[1]};tr.at(o,0,t[2]);tr.cyl({0,0,0},.015,.012,.08,6);pn.at(o,t[0],t[2]);for(int i=0;i<3;i++)pn.lathe({0,.06+i*.085,0},9,{{0,0,0},{.1-.026*i,0,0},{.004,.15-.012*i,0}});}
    s.mesh("a_trunk",0x7a4f2f,.9,0,tr);s.mesh("a_leaf",0x3f8f35,.95,0,le);s.mesh("a_leaf2",0x7bbb3e,.95,0,le2);s.mesh("a_pine",0x2c6e4a,.95,0,pn);
    V w{0,H(0,.42),.42};wl.at(w);wl.lathe({0,0,0},14,{{.062,0,0},{.066,.07,0},{.05,.07,0},{.05,.03,0}});s.mesh("a_well",0xb7ab9a,.95,0,wl);ws.at(w);ws.box({-.056,.12,0},{.007,.075,.007});ws.box({.056,.12,0},{.007,.075,.007});s.mesh("a_post",0x6b4427,.9,0,ws);wr.at(w,tau/4);wr.gable({0,.185,0},.06,.045,.075,.012);s.mesh("a_wroof",0xc23b28,.8,0,wr);
    // المنارة
    double lx=1.08,lz=.55,ly=H(lx,lz);B a,b,c,d;for(B*k:{&a,&b,&c,&d})k->at({lx,ly-.02,lz});for(int i=0;i<5;i++){double r0=.088-i*.0085,r1=r0-.0085;(i%2?b:a).lathe({0,i*.115,0},18,{{r0,0,0},{r1,.115,0}});}c.lathe({0,.575,0},18,{{.03,0,0},{.072,0,0},{.072,.018,0},{0,.018,0}});c.lathe({0,.675,0},16,{{.055,0,0},{.0,.06,0}});d.cyl({0,.593,0},.035,.035,.08,14);
    s.mesh("a_tower",0xf6f1e6,.7,0,a);s.mesh("a_stripe",0xdb3d2c,.7,0,b);s.mesh("a_cap",0x33424a,.6,0,c);s.mesh("a_lamp",0xffe08a,1,1,d);
    // صخور طافية نحو القمة، وعلم
    B st,fg,fl;for(int i=0;i<8;i++){double t=.25+i*.46,r=.7-.045*i,x=-.5+sin(t)*r,z=-.62+cos(t)*r,y=.36+i*.13;st.at({x,y,z},t);st.lathe({0,0,0},8,{{0,-.075,0},{.045,-.05,0},{.075,0,0},{.066,.018,0},{0,.018,0}});}
    V pk{-.5,H(-.5,-.62),-.62};fg.at(pk);fg.cyl({0,-.02,0},.006,.006,.26,7);fl.at(pk);for(int k=0;k<2;k++){V q[4]={{.005,.235,0},{.13,.21,.02},{.13,.15,.02},{.005,.155,0}};k?fl.face(fl.T(q[0]),fl.T(q[1]),fl.T(q[2]),fl.T(q[3])):fl.face(fl.T(q[3]),fl.T(q[2]),fl.T(q[1]),fl.T(q[0]));}
    s.mesh("a_step",0x9c9384,.95,0,st);s.mesh("a_pole",0xe8e2d2,.6,0,fg);s.mesh("a_flag",0xff5a36,.8,0,fl);
    // حلقات ذهبية وطيار بالشراع يدور حول الجزيرة
    B r;for(int i=0;i<3;i++){double t=.95+i*.62;r.at({sin(t)*1.28,1.02-.13*i,cos(t)*1.28},t+tau/4);r.ring({0,0,0},.15,.014);}s.mesh("a_ring",0xffb52e,1,1,r);
    B k1,k2,k3,ln;V fo{0,.93,1.28};const int M=9;for(int j=0;j<M;j++){double q0=-.95+1.9*j/M,q1=-.95+1.9*(j+1)/M;auto E=[&](double q,double x){return V{x,.23*cos(q)-.0,.24*sin(q)};};B&b2=j%3==0?k1:j%3==1?k2:k3;b2.at(fo);
        V A=E(q0,-.055),C=E(q1,-.055),D=E(q1,.055),G=E(q0,.055),u{0,.014,0};b2.face(b2.T(A+u),b2.T(C+u),b2.T(D+u),b2.T(G+u));b2.face(b2.T(G),b2.T(D),b2.T(C),b2.T(A));b2.face(b2.T(G+u),b2.T(D+u),b2.T(D),b2.T(G));b2.face(b2.T(A),b2.T(C),b2.T(C+u),b2.T(A+u));}
    ln.at(fo);for(double q:{-.85,-.35,.35,.85})ln.tube({{0,.23*cos(q),.24*sin(q)},{0,.0,.012*(q>0?1:-1)}},.0022,.0022,4);
    double hx=.16,hz=.66;V hp{hx,H(hx,hz),hz};B tp2,lg2,sk2,hr2,bp2;person(tp2,lg2,sk2,hr2,fo+V{0,-.13,0},tau/4,1,false);bp2.at(fo+V{0,-.13,0},tau/4);bp2.box({0,.108,-.032},{.019,.025,.012});
    B tp3,lg3,sk3,hr3,bp3;person(tp3,lg3,sk3,hr3,hp,.15,1.25,false);bp3.at(hp,.15,1.25);bp3.box({0,.108,-.032},{.019,.025,.012});
    V O{0,0,0},Y{0,1,0};s.mesh("a_fk1",0xff6a3d,.8,0,k1,O,O,Y,tau);s.mesh("a_fk2",0xffc23e,.8,0,k2,O,O,Y,tau);s.mesh("a_fk3",0x2f8fd0,.8,0,k3,O,O,Y,tau);s.mesh("a_fln",0xe9e4d6,.8,0,ln,O,O,Y,tau);
    s.mesh("a_ftop",0x118a96,.85,0,tp2,O,O,Y,tau);s.mesh("a_fleg",0x22335a,.85,0,lg2,O,O,Y,tau);s.mesh("a_fskin",0xd49a72,.8,0,sk2,O,O,Y,tau);s.mesh("a_fhair",0x241812,.9,0,hr2,O,O,Y,tau);s.mesh("a_fbag",0xd2322a,.8,0,bp2,O,O,Y,tau);
    V sp{-.2,H(-.2,.6),.6};B rt,rl,rs,rh;person(rt,rl,rs,rh,sp,.5,1.45,true);s.mesh("a_htop",0x118a96,.85,0,tp3);s.mesh("a_hleg",0x22335a,.85,0,lg3);s.mesh("a_hskin",0xd49a72,.8,0,sk3);s.mesh("a_hhair",0x241812,.9,0,hr3);s.mesh("a_hbag",0xd2322a,.8,0,bp3);
    s.mesh("a_stop",0x2f6b52,.85,0,rt);s.mesh("a_srobe",0xf1ead8,.9,0,rl);s.mesh("a_sskin",0xc08a62,.8,0,rs);s.mesh("a_scap",0x8c2f28,.9,0,rh);
    const unsigned g[7]={0xffb52e,0x35c1ff,0x9b6bff,0xff7a3d,0x3ddc84,0xff5470,0xffe45c};gems(s,"a_",H,g);clouds(s,"a_",0xffffff,.95);
}
static void city(Scene&s){ // المرحلة ٢
    F2 H=[](double x,double z){return .03+.0*x*z;};
    auto cls=[&](double x,double z){double r=hypot(x,z),R=edge(atan2(x,z));if(r<.36)return 1;if(fabs(x)<.085||fabs(z)<.085){double u=fabs(x)<.085?z:x,v=fabs(x)<.085?x:z;if(fabs(v)<.008&&fmod(fabs(u)*9,1)<.5)return 3;return 2;}if(r>R*.93)return 4;return 0;};
    ground(s,"b_",H,cls,{{"pave",0x9aa3b5},{"plaza",0xd9c7a2},{"road",0x47506a},{"dash",0xf2ead0},{"park",0x4f9a58}},0x5a607a,0x474c66);
    struct T{double x,z,w,d,h;int c;};const T t[]={{-.62,-.62,.19,.17,.95,0},{-.25,-.72,.12,.13,.62,1},{-.95,-.3,.15,.14,.55,2},{.35,-.6,.17,.2,1.12,1},{.8,-.55,.18,.15,.7,2},{1.08,-.24,.12,.11,.46,0},{-.42,-1.12,.16,.12,.8,2},{.45,-1.12,.17,.12,.86,0},{-1.05,.35,.15,.15,.48,1},{-.55,.45,.15,.13,.36,0},{.62,.45,.15,.14,.4,2},{1.05,.42,.13,.14,.56,1},{-.42,.98,.15,.12,.28,2},{.45,1.0,.15,.12,.3,0}};
    B w[3],rf,gl,sh;int n=0;for(auto&q:t){B&b=w[q.c];V o{q.x,.03,q.z};b.at(o);b.box({0,q.h/2,0},{q.w,q.h/2,q.d});rf.at(o);rf.box({0,q.h+.012,0},{q.w+.014,.016,q.d+.014});rf.box({q.w*.35,q.h+.05,0},{.035,.03,.035});gl.at(o);sh.at(o);
        int fl=int((q.h-.1)/.105),cx=int(q.w/.052),cz=int(q.d/.052);for(int f=0;f<fl;f++){double y=.15+f*.105;if(y+.03>q.h)break;for(int i=0;i<cx;i++){double x=(i-(cx-1)/2.)*.095;for(int e=0;e<2;e++)if(hsh(n++,3)>.16)gl.box({x,y,e?q.d:-q.d},{.026,.031,.004});}for(int i=0;i<cz;i++){double z=(i-(cz-1)/2.)*.095;for(int e=0;e<2;e++)if(hsh(n++,3)>.16)gl.box({e?q.w:-q.w,y,z},{.004,.031,.026});}}
        sh.box({0,.075,q.z>0&&q.z<.7?-q.d-.03:q.d+.03},{q.w*.8,.008,.035});}
    s.mesh("b_wa",0xd98a5b,.9,0,w[0]);s.mesh("b_wb",0x4f86a8,.9,0,w[1]);s.mesh("b_wc",0xe0c27a,.9,0,w[2]);s.mesh("b_top",0x7c5a48,.9,0,rf);s.mesh("b_win",0xffd36e,1,1,gl);s.mesh("b_awn",0xd9472a,.8,0,sh);
    B a,c,r,h;for(B*k:{&a,&c,&r,&h})k->at({0,.03,0});a.lathe({0,0,0},24,{{.2,0,0},{.2,.03,0},{.15,.03,0},{.15,.06,0},{.09,.06,0}});a.box({0,.4,0},{.078,.36,.078});a.box({0,.8,0},{.1,.1,.1});a.box({0,.71,0},{.094,.014,.094});
    for(int i=0;i<4;i++){c.at({0,.03,0},tau*i/4);h.at({0,.03,0},tau*i/4);c.slab({0,.8,.102},.074,.074,.0739,.005,10);h.box({0,.822,.109},{.005,.026,.002});h.box({.018,.8,.109},{.02,.004,.002});}
    r.lathe({0,.9,0},4,{{.0,0,0},{.165,0,0},{0,.2,0}});s.mesh("b_tower",0xc9a679,.92,0,a);s.mesh("b_face",0xfff6dc,1,1,c);s.mesh("b_hand",0x2a2230,.8,0,h);s.mesh("b_spire",0xc23b28,.75,0,r,{0,0,0});
    B p,l;for(int i=0;i<12;i++){double k=(i%3-1)*.42+(i%3==1?.0:0),x,z;int e=i/3;double u=.45+.36*(i%3);(void)k;if(e==0){x=.115;z=u;}else if(e==1){x=-.115;z=-u;}else if(e==2){x=u;z=-.115;}else{x=-u;z=.115;}p.at({x,.03,z});p.cyl({0,0,0},.007,.005,.2,6);l.at({x,.03,z});l.ball({0,.212,0},{.02,.02,.02},8,6);}
    s.mesh("b_pole",0x2b3142,.6,0,p);s.mesh("b_lamp",0xffdf9a,1,1,l);
    B tr,lf;palms(tr,lf,H,.25,.25,.34,1);palms(tr,lf,H,-.26,.24,.32,2);palms(tr,lf,H,.26,-.25,.34,3);palms(tr,lf,H,-.25,-.26,.32,4);palms(tr,lf,H,1.12,.78,.36,5);palms(tr,lf,H,-1.0,.86,.36,6);s.mesh("b_trunk",0x7a5a3c,.9,0,tr);s.mesh("b_leaf",0x3f8f4a,.9,0,lf);
    B c1,c2,cg;auto car=[&](B&b,double x,double z,double a){b.at({x,.035,z},a);b.box({0,.03,0},{.03,.018,.06});b.box({0,.056,-.005},{.025,.014,.032});cg.at({x,.035,z},a);cg.box({.018,.03,.061},{.006,.005,.002});cg.box({-.018,.03,.061},{.006,.005,.002});};car(c1,.042,.75,0);car(c1,-.8,-.042,-tau/4);car(c2,-.042,-.7,tau/2);car(c2,.75,.042,tau/4);s.mesh("b_car1",0xd2322a,.4,0,c1);s.mesh("b_car2",0x2f8fd0,.4,0,c2);s.mesh("b_light",0xfff1c4,1,1,cg);
    B tp,lg,sk,hr,bg;V hp{.1,.06,.3};person(tp,lg,sk,hr,hp,.2,1.2,false);bg.at(hp,.2,1.2);bg.box({0,.108,-.032},{.019,.025,.012});B t2,l2,s2,h2;person(t2,l2,s2,h2,{-.06,.06,.31},.4,1.25,true);s.mesh("b_htop",0x118a96,.85,0,tp);s.mesh("b_hleg",0x22335a,.85,0,lg);s.mesh("b_hskin",0xd49a72,.8,0,sk);s.mesh("b_hhair",0x241812,.9,0,hr);s.mesh("b_hbag",0xd2322a,.8,0,bg);s.mesh("b_etop",0x5a6b52,.85,0,t2);s.mesh("b_erobe",0xe6dfcc,.9,0,l2);s.mesh("b_eskin",0xc08a62,.8,0,s2);s.mesh("b_ecap",0xffffff,.9,0,h2);
    const unsigned g[7]={0x35c1ff,0xffb52e,0xff5470,0x3ddc84,0xff7a3d,0x9b6bff,0xffe45c};gems(s,"b_",H,g);clouds(s,"b_",0xc9d2ea,1.35);
}
static void oasis(Scene&s){ // المرحلة ٣
    F2 H=[](double x,double z){double r=hypot(x,z),d=hypot(x+.15,z-.2);double u=.20*pow(.5+.5*sin(x*2.3-z*3.4+1.2+.8*noi(x*2,z*2)),2.2)*sm(.55,1.05,r)*sm(1.55,1.2,r)*(z<.3?1.5:.55);return .05+u-.06*sm(.46,.2,d);};
    auto cls=[&](double x,double z){double d=hypot(x+.15,z-.2)+.05*noi(x*8,z*8);if(d<.58&&d>.27)return 1;return 0;};
    ground(s,"c_",H,cls,{{"sand",0xeec27a},{"green",0x6fae45}},0xb87a45,0x94603a);
    B w;w.at({-.15,.028,.2});w.lathe({0,0,0},48,{{.375,0,0},{0,.0001,0}});s.mesh("c_water",0x2fa9c9,.12,0,w);
    B t,l;const double P[][4]={{-.58,.05,.5,1},{-.6,.42,.42,2},{.3,.05,.52,3},{.34,.4,.4,4},{-.2,-.28,.5,5},{.06,-.3,.4,6},{-.32,.74,.36,7},{.12,.72,.44,8},{1.02,.3,.38,9},{-1.12,-.1,.4,10}};for(auto&q:P)palms(t,l,H,q[0],q[1],q[2],q[3]);s.mesh("c_trunk",0x8a6138,.9,0,t);s.mesh("c_leaf",0x3c9440,.9,0,l);
    B m,g,d,bm;auto hut=[&](double x,double z,double a,double k){V o{x,H(x,z)-.03,z};for(B*b:{&m,&g,&d,&bm})b->at(o,a,k);m.box({0,.13,0},{.18,.13,.14});for(int i=0;i<4;i++)m.box({(i&1?.165:-.165),.28,(i&2?.125:-.125)},{.02,.03,.02});m.box({0,.268,.13},{.16,.012,.01});m.box({0,.268,-.13},{.16,.012,.01});m.box({.15,.2,-.19},{.09,.2,.08});g.box({-.1,.16,.141},{.024,.028,.004});g.box({.1,.16,.141},{.024,.028,.004});d.box({0,.08,.141},{.036,.08,.006});for(int i=0;i<5;i++)bm.cyl({-.12+i*.06,.225,.14},.008,.008,.0001,6),bm.box({-.12+i*.06,.225,.15},{.008,.008,.018});};
    hut(-.82,-.55,.5,1.15);hut(.62,-.72,-.35,1.25);hut(.95,-.2,-.9,.85);s.mesh("c_mud",0xc98247,.95,0,m);s.mesh("c_win",0xffd36e,1,1,g);s.mesh("c_door",0x5b3820,.9,0,d);s.mesh("c_beam",0x6d4526,.9,0,bm);
    B tn,tq,tp;V o{-.98,H(-.98,.52),.52};tn.at(o,1.1);tp.at(o,1.1);tq.at(o,1.1);{V e[5]={{-.2,.13,0},{-.1,.2,0},{0,.17,0},{.1,.2,0},{.2,.13,0}};for(int i=0;i<4;i++){V A=e[i],C=e[i+1],z0{0,0,-.13},z1{0,0,.13};B&b=i%2?tq:tn;b.face(b.T(A+z1),b.T(C+z1),b.T(C+z0),b.T(A+z0));b.face(b.T(A+z0),b.T(C+z0),b.T(C+z1),b.T(A+z1));}for(double x:{-.2,-.1,.1,.2})for(double z:{-.125,.125})tp.cyl({x,0,z},.006,.006,fabs(x)>.15?.13:.2,6);}
    s.mesh("c_tent",0xb3202c,.95,0,tn);s.mesh("c_tent2",0xf0e2c0,.95,0,tq);s.mesh("c_pole",0x6d4526,.9,0,tp);
    // جمل وراكب
    B cm,sd,ey;V q{.62,H(.62,.86),.86};double a=-1.15,k=1.5;cm.at(q,a,k);sd.at(q,a,k);ey.at(q,a,k);cm.ball({0,.165,0},{.042,.045,.085},14,10);cm.ball({0,.205,-.005},{.026,.035,.034},10,8);
    for(double x:{-.022,.022})for(double z:{-.055,.055})cm.tube({{x,.155,z},{x*1.1,.085,z+(z>0?.006:-.008)},{x*1.1,0,z}},.0125,.008,7);cm.tube({{0,.165,.075},{0,.15,.115},{0,.19,.142},{0,.245,.15}},.02,.012,8);cm.ball({0,.255,.163},{.014,.015,.028},10,7);cm.ball({0,.247,.187},{.010,.0095,.012},8,6);for(double x:{-.01,.01})cm.ball({x,.273,.147},{.004,.009,.004},6,5);cm.tube({{0,.17,-.082},{0,.13,-.098},{0,.1,-.096}},.005,.004,5);
    sd.ball({0,.196,-.004},{.0455,.024,.05},12,7);for(double x:{-.0125,.0125})ey.ball({x,.259,.168},{.0028,.0028,.0028},6,5);s.mesh("c_camel",0xd2a05c,.95,0,cm);s.mesh("c_saddle",0xc23b28,.9,0,sd);s.mesh("c_eye",0x1c120c,.3,0,ey);
    B t1,l1,s1,h1,b1;V rp=cm.T({0,.178,-.005});person(t1,l1,s1,h1,rp,a,1.15,false);b1.at(rp,a,1.15);b1.box({0,.108,-.032},{.019,.025,.012});s.mesh("c_htop",0x118a96,.85,0,t1);s.mesh("c_hleg",0x22335a,.85,0,l1);s.mesh("c_hskin",0xd49a72,.8,0,s1);s.mesh("c_hhair",0x241812,.9,0,h1);s.mesh("c_hbag",0xd2322a,.8,0,b1);
    B t2,l2,s2,h2;V up{.42,H(.42,.62),.62};person(t2,l2,s2,h2,{-.5,H(-.5,.66),.66},.6,1.4,true);person(t2,l2,s2,h2,{-.72,H(-.72,.6),.6},.9,1.35,true);(void)up;s.mesh("c_utop",0x7a3b52,.85,0,t2);s.mesh("c_urobe",0x4b3a55,.9,0,l2);s.mesh("c_uskin",0xd9a57e,.8,0,s2);s.mesh("c_uscarf",0xe0b15c,.9,0,h2);
    B rk;for(int i=0;i<9;i++){double t0=i*2.399,r=1.02+.3*hsh(i,2),x=sin(t0)*r,z=cos(t0)*r;rk.at({x,H(x,z),z},t0,1);rk.ball({0,.01,0},{.03+.03*hsh(i,5),.022,.03},7,5,.5);}s.mesh("c_stone",0xa8794e,.95,0,rk);
    const unsigned g7[7]={0x35c1ff,0xffb52e,0x3ddc84,0xff5470,0xff7a3d,0x9b6bff,0xffe45c};gems(s,"c_",H,g7);clouds(s,"c_",0xfff3dc,1.15);
}
static void phone(Scene&s){ // هاتف يشرح التثبيت
    B b,sc,bt,ar,cd,ok,cx,pb,pf,tg,kn,ic;b.slab({0,0,0},.62,1.24,.13,.055,8);s.mesh("p_body",0x17262c,.35,0,b);sc.slab({0,0,.056},.565,1.185,.095,.003,8);s.mesh("p_screen",0xf3e8cf,.6,0,sc);
    bt.slab({0,-.62,.085},.42,.13,.129,.022,10);s.mesh("p_btn",0xffb23e,.55,0,bt,{0,0,0},{0,0,-.035});ar.slab({0,.2,.1},.055,.2,.02,.03);{V z0{0,0,.07},z1{0,0,.13};V A{-.19,.03,0},C{.19,.03,0},D{0,-.2,0};ar.face3(A+z1,D+z1,C+z1);ar.face3(A+z0,C+z0,D+z0);ar.face(A+z0,D+z0,D+z1,A+z1);ar.face(D+z0,C+z0,C+z1,D+z1);ar.face(C+z0,A+z0,A+z1,C+z1);}ar.slab({0,-.32,.1},.24,.03,.029,.03);s.mesh("p_arrow",0x1f8f52,.55,0,ar,{0,0,0},{0,-.09,0});
    cd.slab({0,.05,.12},.5,.42,.09,.02,8);s.mesh("p_card",0xffffff,.7,0,cd);B ln;ln.slab({.08,.29,.143},.32,.032,.031,.004);ln.slab({.02,.15,.143},.38,.02,.019,.004);ln.slab({.12,.07,.143},.28,.02,.019,.004);s.mesh("p_text",0x9fb0b5,.9,0,ln);
    ok.slab({-.18,-.22,.155},.25,.085,.084,.018,10);s.mesh("p_ok",0x1d5fa8,.5,0,ok,{0,0,0},{0,0,-.028});cx.slab({.29,-.22,.145},.13,.05,.049,.006,8);s.mesh("p_no",0xdfe6e8,.8,0,cx);
    pb.slab({0,-.75,.09},.45,.045,.044,.012,8);s.mesh("p_bar",0xcbd5d8,.8,0,pb);for(int i=0;i<8;i++){B f;f.slab({.394-i*.1125,-.75,.105},.05,.034,.02,.012,6);s.mesh(("p_fill"+std::to_string(i)).c_str(),0x1f8f52,.5,0,f,{0,0,0},{0,0,.03});}
    tg.slab({-.02,-.16,.15},.2,.105,.104,.014,12);s.mesh("p_track",0xaab4b8,.7,0,tg);kn.slab({.075,-.16,.185},.078,.078,.0779,.024,14);s.mesh("p_knob",0xffffff,.4,0,kn,{0,0,0},{-.19,0,0});
    ic.slab({0,.62,.09},.2,.2,.06,.02,8);s.mesh("p_icon",0x35a7c9,.6,0,ic);B hs,hr;hs.at({0,.5,.13},0,1);hs.box({0,.06,0},{.07,.055,.02});hr.at({0,.5,.13});hr.gable({0,.115,0},.07,.075,.02,.02);s.mesh("p_hw",0xf3dfb6,.8,0,hs);s.mesh("p_hr",0xd8452c,.7,0,hr);
}
void product(Scene&s){island(s);city(s);oasis(s);phone(s);}
