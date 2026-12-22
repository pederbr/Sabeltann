typedef unsigned U;
typedef void (*put_t)(char*,U,U,float);
/* same maths as Wine's cp_fields_resample, using SSE instead of x87 */
__attribute__((cdecl)) void fir_mix(char*dsb,char*bp,const float*fir){
  U n=*(U*)(bp-0x80), req=*(U*)(bp-0x48), os=*(U*)(bp-0x90), i, c;
  int step=*(int*)(bp-0xa0);
  const float*in=*(float**)(bp-0x78);
  double den=*(int*)(dsb+0xb0), pos=(double)*(int*)(bp-0xa8), adv=*(int*)(dsb+0xa8);
  for(i=0;i<n;i++,pos+=adv){
    double tot=pos*step/den; int whole=(int)tot; int ip=whole/step;
    int idx0=(ip+1)*step-whole-1; float rem=(float)(whole+1-tot);
    for(c=0;c<*(U*)(dsb+0x120);c++){
      const float*p=in+ip+c*req; float s=0; int k;
      for(k=idx0;k<=0x1ee1;k+=step,p++) s+=(fir[k]+rem*(fir[k+1]-fir[k]))**p;
      (*(put_t*)(dsb+0x12c))(dsb,i*os,c,s**(float*)(dsb+0xa0));
    }
  }
}
