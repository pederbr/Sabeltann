/* Software skinning loop of Shockwave 3D (character animation), SSE2.
   Blends the bone matrices first, then transforms position and normal once. */
#include <emmintrin.h>
typedef unsigned U;
typedef struct{U a;char*cur;}In;
typedef struct{U stride;char*base;U p2;unsigned char pos,x,nrm,y;U p4;char*dst;}Out;
void __stdcall skin(In*s,char*v,U n,float**bones,Out*o,int lim){
  for(U i=0;;){
    char*w=s->cur; U k=*(unsigned char*)(v+0x1c),q=1; s->cur=w+8;
    float*m=bones[*(unsigned short*)(w+4)]; __m128 t=_mm_set1_ps(*(float*)w);
    __m128 a=_mm_mul_ps(t,_mm_loadu_ps(m)),b=_mm_mul_ps(t,_mm_loadu_ps(m+4)),c=_mm_mul_ps(t,_mm_loadu_ps(m+8));
    for(;q<k;q++){ w=s->cur; s->cur=w+8; m=bones[*(unsigned short*)(w+4)]; t=_mm_set1_ps(*(float*)w);
      a=_mm_add_ps(a,_mm_mul_ps(t,_mm_loadu_ps(m))); b=_mm_add_ps(b,_mm_mul_ps(t,_mm_loadu_ps(m+4))); c=_mm_add_ps(c,_mm_mul_ps(t,_mm_loadu_ps(m+8))); }
    __m128 l=_mm_unpacklo_ps(a,b),h=_mm_unpackhi_ps(a,b);                     /* rows -> columns */
    __m128 c0=_mm_shuffle_ps(l,c,0x04),c1=_mm_shuffle_ps(l,c,0x5e),c2=_mm_shuffle_ps(h,c,0xa4),c3=_mm_shuffle_ps(h,c,0xfe);
    float*f=(float*)v;
#define T(x) _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0,_mm_set1_ps(f[x])),_mm_mul_ps(c1,_mm_set1_ps(f[x+1]))),_mm_mul_ps(c2,_mm_set1_ps(f[x+2])))
    __m128 p=_mm_add_ps(T(1),c3),r=T(4);
    char*d=o->base+*(unsigned short*)v*o->stride; o->dst=d;
    char*dp=d+o->pos,*dn=d+o->nrm;
    _mm_storel_pi((__m64*)dp,p); _mm_store_ss((float*)(dp+8),_mm_movehl_ps(p,p));
    _mm_storel_pi((__m64*)dn,r); _mm_store_ss((float*)(dn+8),_mm_movehl_ps(r,r));
    if(i<n-1){ v=s->cur; s->cur=v+0x20; if(lim<=*(unsigned short*)v) i=n; }
    if(++i>=n) break;
  }
}
