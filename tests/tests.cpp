#include "engine.hpp"
#include <iostream>
#include <stdexcept>
using namespace vf;
void check(bool p){if(!p)throw std::runtime_error("check failed");}
int main(int argc,char**argv){try{if(argc!=2)return 1;std::string t=argv[1];Camera c;c.pos={0,0,0};if(t=="math"){check(dot({1,2,3},{2,0,1})==5);check(cross({1,0,0},{0,1,0}).z==1);check(std::abs(length(normal({3,4,0}))-1)<1e-5);}
else if(t=="mesh"){check(cube(1).size()==12);check(cube(3).size()==108);bool rejected=false;try{cube(0);}catch(const std::invalid_argument&){rejected=true;}check(rejected);}
else if(t=="scene"){check(city().size()==2176);check(city(2,3).size()==6);auto a=city(3,4),b=city(3,4);for(size_t i=0;i<a.size();++i){check(a[i].center.x==b[i].center.x&&a[i].half.y==b[i].half.y&&a[i].color.r==b[i].color.r);}}
else if(t=="camera"){c.pos={1,2,3};check(c.view({1,2,4}).z==1);c.yaw=1.57079632679f;check(std::abs(c.view({2,2,3}).z-1)<1e-5);}
else if(t=="frustum"){check(visible({0,0,10},1,c,1));check(!visible({100,0,10},1,c,1));check(!visible({0,100,10},1,c,1));check(visible({7.1f,0,10},1,c,1));}
else if(t=="near"){check(!visible({0,0,-3},1,c,1));check(visible({0,0,.1f},1,c,1));}
else if(t=="far"){check(!visible({0,0,250},1,c,1));check(visible({0,0,230.5f},1,c,1));}
else if(t=="lod"){check(!useLow({0,0,5},2,c,360));check(useLow({0,0,150},2,c,360));check(!useLow({0,0,1},2,c,360));}
else if(t=="clipping"){auto p=clipDepth({{-1,0,.1f},{1,0,1},{0,1,1}},.3f,true);check(p.size()==4);for(auto v:p)check(v.z>=.3f);check(clipDepth(p,0,false).empty());}
else if(t=="depth"){Frame a(64,64),b(64,64);Stats s;auto draw=[&](Frame& f,float z,RGB col){triangle(f,{-z*.4f,-z*.4f,z},{z*.4f,-z*.4f,z},{0,z*.4f,z},col,c,s);};draw(a,4,{255,0,0});draw(a,2,{0,255,0});draw(b,2,{0,255,0});draw(b,4,{255,0,0});check(a.hash()==b.hash());check(a.pixels[32*64+32].g==255);}
else if(t=="degenerate"){Frame f(32,32);auto h=f.hash();Stats s;triangle(f,{0,0,2},{0,0,2},{0,0,2},{255,0,0},c,s);check(f.hash()==h);check(s.rasterized==0);}
else if(t=="parity"){Frame f(160,90);auto sc=city(18,12);for(float x:{-5.f,0.f,5.f}){c.pos={x,3,0};auto a=render(f,sc,c,Mode::Baseline);auto h=f.hash();auto b=render(f,sc,c,Mode::Cull);check(f.hash()==h);check(b.submitted<a.submitted);auto l=render(f,sc,c,Mode::LOD);check(l.submitted<=b.submitted);}}
else return 1;return 0;}catch(const std::exception&e){std::cerr<<argv[1]<<": "<<e.what()<<'\n';return 1;}}
