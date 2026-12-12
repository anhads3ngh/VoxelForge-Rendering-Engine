#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <limits>
#include <string>
#include <vector>
namespace vf {
struct Vec3 { float x{},y{},z{}; Vec3 operator+(Vec3 b)const{return{x+b.x,y+b.y,z+b.z};} Vec3 operator-(Vec3 b)const{return{x-b.x,y-b.y,z-b.z};} Vec3 operator*(float s)const{return{x*s,y*s,z*s};} };
inline float dot(Vec3 a,Vec3 b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline Vec3 cross(Vec3 a,Vec3 b){return{a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float length(Vec3 a){return std::sqrt(dot(a,a));}
inline Vec3 normal(Vec3 a){float l=length(a);return l>0?a*(1/l):Vec3{};}
struct RGB {uint8_t r,g,b;};
struct Triangle {Vec3 a,b,c,n;};
struct Object {Vec3 center,half; RGB color;};
struct Camera {Vec3 pos{0,3,0};float yaw=0,pitch=0,nearZ=.3f,farZ=230.f,fov=70.f; Vec3 view(Vec3 p)const;};
struct Frame {int w,h; std::vector<RGB> pixels; std::vector<float> depth; Frame(int width,int height); void clear();void save(const std::string& path)const;uint64_t hash()const;};
struct Stats {uint64_t objects=0,culled=0,low=0,submitted=0,rasterized=0,fragments=0;};
enum class Mode {Baseline,Cull,LOD};
std::vector<Triangle> cube(int subdivisions);
std::vector<Object> city(int columns=64,int rows=34);
bool visible(Vec3 p,float radius,const Camera& camera,float aspect);
bool useLow(Vec3 p,float radius,const Camera& camera,int height,float threshold=34.f);
std::vector<Vec3> clipDepth(const std::vector<Vec3>& polygon,float plane,bool keepGreater);
void triangle(Frame& f,Vec3 a,Vec3 b,Vec3 c,RGB color,const Camera& cam,Stats& stats);
Stats render(Frame& f,const std::vector<Object>& scene,const Camera& camera,Mode mode);
}
