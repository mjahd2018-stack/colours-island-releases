#pragma once
// C++17. A scene consists of indexed parametric patches. Use one id per patch.
// Normal = dP/du cross dP/dv. Reverse either parameter to flip winding.
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <vector>
namespace saql {
constexpr double tau=6.283185307179586;
struct V {
    double x,y,z;
    V operator+(V b) const {return {x+b.x,y+b.y,z+b.z};}
    V operator-(V b) const {return {x-b.x,y-b.y,z-b.z};}
    V operator*(double k) const {return {x*k,y*k,z*k};}
    V cross(V b) const {return {y*b.z-z*b.y,z*b.x-x*b.z,x*b.y-y*b.x};}
    V unit() const {
        double n=sqrt(x*x+y*y+z*z);
        if(!(n>0)) {fprintf(stderr,"Zero axis or degenerate patch. Check derivatives and poles.\n");exit(2);}
        return *this*(1/n);
    }
};
inline void vec(V p){printf("%.7g,%.7g,%.7g",p.x,p.y,p.z);}
// Collects several primitives into one part (one draw call). Normals are explicit.
struct Mesh {
    std::vector<V> p,n; std::vector<int> i;
    int add(V a,V b){p.push_back(a);n.push_back(b);return (int)p.size()-1;}
    void tri(int a,int b,int c){i.push_back(a);i.push_back(b);i.push_back(c);}
    void face(V a,V b,V c,V d){ // counter-clockwise from outside
        V k=(b-a).cross(d-a).unit();int q=add(a,k);add(b,k);add(c,k);add(d,k);tri(q,q+1,q+2);tri(q,q+2,q+3);}
    void face3(V a,V b,V c){V k=(b-a).cross(c-a).unit();int q=add(a,k);add(b,k);add(c,k);tri(q,q+1,q+2);}
};
struct Scene {
    int count=0;
    void mesh(const char* id,unsigned color,double rough,double metal,const Mesh& m,
              V pivot={0,0,0},V travel={0,0,0},V axis={0,1,0},double angle=0){
        if(m.i.empty()){fprintf(stderr,"Empty mesh %s\n",id);exit(2);}
        if(count++) putchar(',');
        printf("{\"id\":\"%s\",\"color\":%u,\"rough\":%.5g,\"metal\":%.5g,\"pivot\":[",id,color,rough,metal);
        vec(pivot);printf("],\"travel\":[");vec(travel);printf("],\"axis\":[");vec(axis.unit());
        printf("],\"angle\":%.7g,\"vertices\":[",angle);
        for(size_t k=0;k<m.p.size();k++){V a=m.p[k],b=m.n[k].unit();
            printf("%s%.4g,%.4g,%.4g,%.4g,%.4g,%.4g",k?",":"",a.x,a.y,a.z,b.x,b.y,b.z);}
        printf("],\"indices\":[");
        for(size_t k=0;k<m.i.size();k++)printf("%s%d",k?",":"",m.i[k]);
        printf("]}");
    }
    // color is sRGB. Roughness and metalness range from 0 to 1.
    template<class Surface>
    void patch(const char* id,int nu,int nv,unsigned color,double rough,double metal,
               V pivot,V travel,V axis,double angle,Surface P){
        if(nu<1||nv<1||nu>1024||nv>1024) exit(2);
        if(count++) putchar(',');
        printf("{\"id\":\"%s\",\"color\":%u,\"rough\":%.5g,\"metal\":%.5g,\"pivot\":[",id,color,rough,metal);
        vec(pivot);printf("],\"travel\":[");vec(travel);printf("],\"axis\":[");vec(axis.unit());
        printf("],\"angle\":%.7g,\"vertices\":[",angle);
        constexpr double h=1e-5;
        for(int j=0;j<=nv;j++) for(int i=0;i<=nu;i++){
            double u=double(i)/nu,v=double(j)/nv;
            auto du=P(fmin(1.,u+h),v)-P(fmax(0.,u-h),v);
            auto dv=P(u,fmin(1.,v+h))-P(u,fmax(0.,v-h));
            if(i||j) putchar(',');
            vec(P(u,v));putchar(',');vec(du.cross(dv).unit());
        }
        printf("],\"indices\":[");
        for(int j=0;j<nv;j++)for(int i=0;i<nu;i++){
            int a=j*(nu+1)+i,b=a+nu+1;
            if(i||j)putchar(',');
            printf("%d,%d,%d,%d,%d,%d",a,a+1,b,b,a+1,b+1);
        }
        printf("]}");
    }
};
}
#ifndef SAQL_RENDERER
void product(saql::Scene&);
int main(){
    saql::Scene scene;
    printf("{\"version\":1,\"parts\":[");
    product(scene);
    puts("]}");
    return scene.count?0:1;
}
#endif
