// Small runner for Leela SE-ResNets (classical 112 input planes, convolution policy, WDL value). One thread, WebAssembly SIMD.
#include <wasm_simd128.h>
void*memset(void*d,int c,unsigned long n){unsigned char*p=d;while(n--)*p++=c;return d;}
void*memcpy(void*d,const void*s,unsigned long n){unsigned char*p=d;const unsigned char*q=s;while(n--)*p++=*q++;return d;}
#define E(n) __attribute__((export_name(n)))
extern unsigned char __heap_base; static unsigned long top;
static float *al(int n){ if(!top) top=((unsigned long)&__heap_base+63)&~63ul; float*p=(float*)top; top+=((unsigned long)n*4+63)&~63ul; unsigned long need=(top+65535)>>16; if(need>__builtin_wasm_memory_size(0)) __builtin_wasm_memory_grow(0,need-__builtin_wasm_memory_size(0)); return p; }
E("alloc") float* alloc(int n){return al(n);}
E("reset") void reset(void){top=0;}
static float ex(float x){ if(x<-80)return 0; if(x>80)x=80; float k=__builtin_floorf(x*1.44269504f+.5f); float r=x-k*.693145752f-k*1.42860677e-6f; float y=1+r*(1+r*(.5f+r*(.16666667f+r*(.04166667f+r*(.00833333f+r*.00138889f))))); union{int i;float f;}u; u.i=((int)k+127)<<23; return y*u.f; }
// 3x3 convolution on an 8x8 board; in: ci*64, out: co*64
static void conv3(const float*in,int ci,float*pad,const float*w,const float*b,int co,float*out){
  for(int c=0;c<ci;c++){ float*p=pad+c*120; for(int i=0;i<120;i++)p[i]=0; for(int y=0;y<8;y++)for(int x=0;x<8;x++)p[(y+1)*12+x+1]=in[c*64+y*8+x]; }
  for(int o=0;o<co;o++){ v128_t a[16]; v128_t bb=wasm_f32x4_splat(b[o]); for(int i=0;i<16;i++)a[i]=bb; const float*wo=w+o*ci*9;
    for(int c=0;c<ci;c++){ const float*q=wo+c*9,*p=pad+c*120; v128_t k[9]; for(int i=0;i<9;i++)k[i]=wasm_v128_load32_splat(q+i);
      for(int y=0;y<8;y++){ const float*r0=p+y*12,*r1=r0+12,*r2=r1+12; for(int h=0;h<2;h++){ int x=h*4; v128_t s=a[y*2+h];
        #define M(r,i,j) s=wasm_f32x4_add(s,wasm_f32x4_mul(k[i],wasm_v128_load(r+x+j)));
        M(r0,0,0)M(r0,1,1)M(r0,2,2)M(r1,3,0)M(r1,4,1)M(r1,5,2)M(r2,6,0)M(r2,7,1)M(r2,8,2) a[y*2+h]=s; } } }
    for(int i=0;i<16;i++)wasm_v128_store(out+o*64+i*4,a[i]); } }
static void relu(float*x,int n){v128_t z=wasm_f32x4_splat(0);for(int i=0;i<n;i+=4)wasm_v128_store(x+i,wasm_f32x4_max(z,wasm_v128_load(x+i)));}
static void fc(const float*x,int n,const float*w,const float*b,int o,float*y){ for(int j=0;j<o;j++){ float s=b[j]; const float*q=w+j*n; v128_t a=wasm_f32x4_splat(0); int i=0; for(;i+4<=n;i+=4)a=wasm_f32x4_add(a,wasm_f32x4_mul(wasm_v128_load(x+i),wasm_v128_load(q+i))); s+=wasm_f32x4_extract_lane(a,0)+wasm_f32x4_extract_lane(a,1)+wasm_f32x4_extract_lane(a,2)+wasm_f32x4_extract_lane(a,3); for(;i<n;i++)s+=x[i]*q[i]; y[j]=s; } }
// T: table of weight pointers in file order; pol: 80*64 floats, val: 3 floats
E("run") void run(int C,int B,int SE,int value,float**T,const float*in,float*t1,float*t2,float*x,float*pad,float*pol,float*val){
  int t=0; conv3(in,112,pad,T[0],T[1],C,x); relu(x,C*64); t=2; float*s1=t1+C*64,*s2=s1+SE,*s3=s2+C;
  for(int b=0;b<B;b++,t+=8){ conv3(x,C,pad,T[t],T[t+1],C,t1); relu(t1,C*64); conv3(t1,C,pad,T[t+2],T[t+3],C,t2);
    for(int c=0;c<C;c++){float s=0;for(int i=0;i<64;i++)s+=t2[c*64+i];s2[c]=s/64;}
    fc(s2,C,T[t+4],T[t+5],SE,s1); for(int i=0;i<SE;i++)if(s1[i]<0)s1[i]=0; fc(s1,SE,T[t+6],T[t+7],2*C,s3);
    for(int c=0;c<C;c++){ float g=1/(1+ex(-s3[c])),be=s3[C+c]; for(int i=0;i<64;i++){float v=t2[c*64+i]*g+be+x[c*64+i];x[c*64+i]=v>0?v:0;} } }
  conv3(x,C,pad,T[t],T[t+1],C,t1); relu(t1,C*64); conv3(t1,C,pad,T[t+2],T[t+3],80,pol); t+=4;
  if(value){ for(int o=0;o<32;o++){ const float*q=T[t]+o*C; for(int i=0;i<64;i++){float s=T[t+1][o]; for(int c=0;c<C;c++)s+=q[c]*x[c*64+i]; t1[o*64+i]=s>0?s:0;} }
    fc(t1,2048,T[t+2],T[t+3],128,t2); for(int i=0;i<128;i++)if(t2[i]<0)t2[i]=0; fc(t2,128,T[t+4],T[t+5],3,val); float m=val[0]>val[1]?val[0]:val[1]; if(val[2]>m)m=val[2]; float s=0; for(int i=0;i<3;i++){val[i]=ex(val[i]-m);s+=val[i];} for(int i=0;i<3;i++)val[i]/=s; } }
