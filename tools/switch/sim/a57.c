// Approximate Cortex-A57 (Nintendo Switch, one core) timing model as a QEMU 7.2 user-mode plugin.
// A57_FRAME names the function called once a frame, A57_FROM the first frame timed; A57_OUT gets the cycles of
// every function, A57_FRAMES the milliseconds of every frame.
// Also LD_PRELOADed into qemu so the guest's clock_gettime returns simulated time.
typedef unsigned long long u64; typedef unsigned int u32; typedef unsigned char u8; typedef unsigned long size_t;
#define NULL ((void*)0)
#define EXPORT __attribute__((visibility("default")))
struct timespec { long tv_sec, tv_nsec; };
extern int snprintf(char*,size_t,const char*,...); extern void *calloc(size_t,size_t); extern void free(void*);
extern int strcmp(const char*,const char*); extern int strncmp(const char*,const char*,size_t); extern char *strchr(const char*,int);
extern char *strstr(const char*,const char*); extern double atof(const char*); extern int atoi(const char*); extern char *getenv(const char*);
extern void *dlsym(void*,const char*); extern void *memcpy(void*,const void*,size_t);
typedef struct FILE FILE; extern FILE *fopen(const char*,const char*); extern int fprintf(FILE*,const char*,...); extern int fclose(FILE*);
extern long syscall(long,...);
struct tb; struct insn;
extern void qemu_plugin_register_vcpu_tb_trans_cb(u64,void(*)(u64,struct tb*));
extern void qemu_plugin_register_vcpu_tb_exec_cb(struct tb*,void(*)(u32,void*),int,void*);
extern void qemu_plugin_register_vcpu_mem_cb(struct insn*,void(*)(u32,u32,u64,void*),int,int,void*);
extern void qemu_plugin_register_atexit_cb(u64,void(*)(u64,void*),void*);
extern size_t qemu_plugin_tb_n_insns(const struct tb*); extern struct insn *qemu_plugin_tb_get_insn(const struct tb*,size_t);
extern u64 qemu_plugin_insn_vaddr(const struct insn*); extern size_t qemu_plugin_insn_size(const struct insn*);
extern char *qemu_plugin_insn_disas(const struct insn*); extern const char *qemu_plugin_insn_symbol(const struct insn*);
extern _Bool qemu_plugin_mem_is_store(u32);
EXPORT int qemu_plugin_version = 1;

extern void qemu_plugin_reset(u64 id, void (*cb)(u64)); static int is_plugin;
// parameters (cycles at 1020 MHz), overridable by env
static double P_L2=18, P_MEM=140, P_BR=15, P_TLB=5, P_WALK=30, P_STORE=0.3, P_STREAM=0.35, P_LOADLAT=4, P_MHZ=1020;
static int g_from=0, g_to=1<<30; static const char *frame_name="cyc_run_frame"; static float *frame_ms; static int frames_n; static double frame_at;

typedef struct Fn { char name[96]; double cyc, dc, ic, br, tlb; u64 insns; struct Fn *next, *lib; } Fn;
static Fn *fn_hash[65536]; static Fn unknown;
static Fn *fn_get(const char *s){ if(!s||!*s) return &unknown; u32 h=5381; for(const char*p=s;*p;p++) h=h*33+(u8)*p; h&=65535;
  for(Fn*f=fn_hash[h];f;f=f->next) if(!strncmp(f->name,s,95)) return f;
  Fn*f=calloc(1,sizeof*f); snprintf(f->name,96,"%s",s); f->next=fn_hash[h]; fn_hash[h]=f; return f; }

enum { E_NONE, E_COND, E_JUMP, E_CALL, E_RET, E_IND, E_INDCALL };
typedef struct { u32 pc,end; int n; float cost; int kind; Fn*fn; int isframe; } TB;
// caches: tag arrays with LRU stamps
typedef struct { u32 *tag; u32 *use; int sets,ways,shift; u32 t; } Cache;
static void cinit(Cache*c,int size,int ways,int line){ c->ways=ways; c->shift=__builtin_ctz(line); c->sets=size/ways/line; c->tag=calloc(c->sets*ways,4); c->use=calloc(c->sets*ways,4); }
static inline int chit(Cache*c,u32 a){ u32 l=(a>>c->shift)+1; int s=((l-1)%c->sets)*c->ways, v=0; u32*t=c->tag+s,*u=c->use+s; c->t++;
  for(int i=0;i<c->ways;i++){ if(t[i]==l){u[i]=c->t;return 1;} if(u[i]<u[v]) v=i; } t[v]=l; u[v]=c->t; return 0; }
static Fn *lib_of(Fn*f){ if(!f) return &unknown; if(!f->lib){ char n[96]; snprintf(n,96,"%.86s>library",f->name); f->lib=fn_get(n); } return f->lib; }
typedef struct { Fn *known,*now; Cache l1i,l1d,itlb,dtlb,mtlb; u8 ghb[4096]; u32 hist; u32 btb_pc[512],btb_t[512]; u32 ras[8]; int rp; TB*last; u32 streams[8]; int sp;
  double cyc, dc,ic,br,tlb; u64 insns, l1dm,l1im,l2m,mem,brn,brm; u32 lastl; } Cpu;
static Cpu *cpus[64]; static Cache l2; static u32 frame; static u32 frame_entry; static volatile double g_now; static int active=0;
static Cpu*cpu(u32 i){ i&=63; if(!cpus[i]){Cpu*c=calloc(1,sizeof*c); cinit(&c->l1i,49152,3,64);cinit(&c->l1d,32768,2,64);cinit(&c->itlb,48*4096,48,4096);cinit(&c->dtlb,32*4096,32,4096);cinit(&c->mtlb,1024*4096,4,4096);cpus[i]=c;} return cpus[i]; }
static inline double tlb(Cpu*c,Cache*u,u32 a){ if(chit(u,a)) return 0; return chit(&c->mtlb,a)?P_TLB:P_WALK; }
static double miss(Cpu*c,u32 a){ double p=P_L2; if(!chit(&l2,a)){ p+=P_MEM; if(active)c->l2m++; } 
  u32 l=a>>6; for(int i=0;i<8;i++) if(l-c->streams[i]==1||l-c->streams[i]==2){ c->streams[i]=l; return p*P_STREAM; } c->streams[c->sp++&7]=l; return p; }

static void mem_cb(u32 vc,u32 info,u64 va,void*ud){ if(!active) return; Cpu*c=cpu(vc); Fn*f=c->now?c->now:&unknown; u32 a=(u32)va; c->mem++;
  double t=(a>>12)==(c->lastl)?0:tlb(c,&c->dtlb,a); c->lastl=a>>12; double d=0;
  if(!chit(&c->l1d,a)){ c->l1dm++; d=miss(c,a); if(qemu_plugin_mem_is_store(info)) d*=P_STORE; }
  if(t+d>0){ c->tlb+=t; c->dc+=d; c->cyc+=t+d; f->tlb+=t; f->dc+=d; f->cyc+=t+d; } }
static void tb_cb(u32 vc,void*ud){ TB*b=ud; Cpu*c=cpu(vc); 
  if(b->isframe && (!frame_entry||b->pc==frame_entry) && c->last && c->last->fn!=b->fn){ frame_entry=b->pc; frame++; if(active){ if(frame_at>0&&frames_n<100000){ if(!frame_ms) frame_ms=calloc(100000,sizeof(float)); frame_ms[frames_n++]=(float)((c->cyc-frame_at)/(P_MHZ*1e3)); } frame_at=c->cyc; } }
  if(!active){ c->cyc+=b->cost; c->last=b; if(!vc) g_now=c->cyc; return; }
  double ic=0,t=0,br=0;
  t=tlb(c,&c->itlb,b->pc);
  for(u32 l=b->pc&~63u;l<b->end;l+=64) if(!chit(&c->l1i,l)){ c->l1im++; ic+=miss(c,l); }
  TB*p=c->last; if(p&&p->kind){ int bad=0; c->brn++; u32 bi=(p->end>>1)&511; int taken=b->pc!=p->end;
    if(p->kind==E_COND){ u32 h=((p->end>>1)^(c->hist<<4))&4095; int pr=c->ghb[h]>=2; bad=pr!=taken; if(taken){if(c->ghb[h]<3)c->ghb[h]++;}else if(c->ghb[h])c->ghb[h]--; c->hist=(c->hist<<1|taken)&255; }
    else if(p->kind==E_RET){ c->rp=(c->rp-1)&7; bad=c->ras[c->rp]!=b->pc; }
    else if(p->kind==E_IND||p->kind==E_INDCALL){ bad=c->btb_pc[bi]!=p->end||c->btb_t[bi]!=b->pc; c->btb_pc[bi]=p->end; c->btb_t[bi]=b->pc; }
    if((p->kind==E_CALL||p->kind==E_INDCALL)&&taken){ c->ras[c->rp]=p->end; c->rp=(c->rp+1)&7; }
    if(bad){ c->brm++; br=P_BR; } }
  double tot=b->cost+ic+t+br; c->cyc+=tot; c->ic+=ic; c->tlb+=t; c->br+=br; c->insns+=b->n;
  Fn*f=b->fn; if(f==&unknown) f=lib_of(c->known); else c->known=f; c->now=f; f->cyc+=tot; f->ic+=ic; f->tlb+=t; f->br+=br; f->insns+=b->n; c->last=b; if(!vc) g_now=c->cyc; }

// --- static schedule of a block from the disassembly
static int alnum(char c){ return (c>='a'&&c<='z')||(c>='0'&&c<='9'); }
static int is(const char*op,const char*p){ while(*p) if(*op++!=*p++) return 0; return 1; }
static int isreg(const char*p){ // 0-31 core, 32-63 vector, -1
  if(p[0]=='s'&&p[1]=='p')return 31; if((p[0]=='x'||p[0]=='w')&&p[1]=='z')return -1;
  if(p[1]<'0'||p[1]>'9')return -1; int n=atoi(p+1); if(n>31)return -1;
  if(p[0]=='x'||p[0]=='w')return n; if(p[0]=='v'||p[0]=='q'||p[0]=='d'||p[0]=='s'||p[0]=='h'||p[0]=='b')return 32+n; return -1; }
/* Until the timed frames only that function's entry is watched, at QEMU's full
 * speed; then every block is translated again with the timing in it. */
static u64 plugin_id; static double real_start;
static void start_timing(u64 id);
static void count_cb(u32 vc,void*ud){ if(active) return; frame++; if((int)frame>=g_from-5){ active=1; real_start=-1; qemu_plugin_reset(plugin_id,start_timing); } }
static void trans_idle(u64 id,struct tb*tb){ struct insn*i0=qemu_plugin_tb_get_insn(tb,0); u32 pc=(u32)qemu_plugin_insn_vaddr(i0); const char*s=qemu_plugin_insn_symbol(i0);
  if(!s||strcmp(s,frame_name)) return; if(!frame_entry) frame_entry=pc; if(pc==frame_entry) qemu_plugin_register_vcpu_tb_exec_cb(tb,count_cb,0,NULL); }
static void trans(u64 id,struct tb*tb){ TB*b=calloc(1,sizeof*b); int n=(int)qemu_plugin_tb_n_insns(tb); double rdy[64]={0}; double cyc=0,flags=0,last=0; int slot=0;
  double lsu[2]={0},alu[2]={0},mc=0,fp[2]={0},bru=0; // load, store; two integer; multi-cycle; two vector; branch
  struct insn*i0=qemu_plugin_tb_get_insn(tb,0); b->pc=(u32)qemu_plugin_insn_vaddr(i0); b->n=n; b->fn=fn_get(qemu_plugin_insn_symbol(i0)); b->isframe=!strcmp(b->fn->name,frame_name);
  for(int i=0;i<n;i++){ struct insn*in=qemu_plugin_tb_get_insn(tb,i); b->end=(u32)qemu_plugin_insn_vaddr(in)+(u32)qemu_plugin_insn_size(in);
    char*d=qemu_plugin_insn_disas(in); if(!d) d=calloc(1,8); char*op=d; while(*op==' ')op++; char*args=op; while(*args&&*args!=' '&&*args!='\t')args++;
    int load=is(op,"ld"), store=is(op,"st")&&!is(op,"stz"), pair=is(op,"ldp")||is(op,"stp");
    int branch=op[0]=='b'&&(op[1]==' '||op[1]=='\t'||op[1]=='.'||op[1]=='l'||op[1]=='r')||is(op,"cbz")||is(op,"cbnz")||is(op,"tbz")||is(op,"tbnz")||is(op,"ret");
    if(is(op,"brk"))branch=0;
    int cmp=is(op,"cmp")||is(op,"cmn")||is(op,"tst")||is(op,"ccm")||is(op,"fcmp")||is(op,"fccmp");
    int reads=is(op,"b.")||is(op,"cs")||is(op,"cc")||is(op,"cin")||is(op,"adc")||is(op,"sbc")||is(op,"fcsel");
    int regs[16],nr=0,dst[8],nd=0,mem=0,brace=0,seen=0; int v=0;
    for(char*p=args;*p;p++){ if(*p=='[')mem=1; if(*p=='{')brace=1; if(*p=='}'){brace=0;seen=1;continue;}
      if(*p=='#'){ p++; while(alnum(*p)||*p=='-'||*p=='.')p++; p--; continue; }
      if(alnum(*p)&&(p==args||!alnum(p[-1])&&p[-1]!='.')){ int r=isreg(p); if(r>=32)v=1;
        if(r>=0){ if(!store&&!cmp&&!branch&&!mem&&(brace||seen==0||(pair&&seen==1))&&nd<8) dst[nd++]=r; else if(nr<16) regs[nr++]=r; } if(!brace)seen++; while(alnum(*p))p++; p--; } }
    if(!load&&!store&&(is(op,"mla")||is(op,"mls")||is(op,"fmla")||is(op,"fmls")||is(op,"bsl")||is(op,"bit")||is(op,"bif")||is(op,"ins")||is(op,"movk")||is(op,"bfi")||is(op,"bfxil")||is(op,"umlal")||is(op,"smlal")||is(op,"tbx")))
      for(int k=0;k<nd&&nr<16;k++) regs[nr++]=dst[k];
    int m=!v&&(is(op,"mul")||is(op,"madd")||is(op,"msub")||is(op,"smull")||is(op,"umull")||is(op,"smadd")||is(op,"umadd")||is(op,"smulh")||is(op,"umulh")||is(op,"mneg")), div=is(op,"udiv")||is(op,"sdiv");
    double lat=1; if(load)lat=P_LOADLAT+(v?1:0); else if(m)lat=op[0]=='u'&&op[4]=='h'?6:3; else if(div)lat=12;
    else if(v)lat=is(op,"fdiv")||is(op,"fsqrt")?17:is(op,"fm")||is(op,"fnm")?5:is(op,"fadd")||is(op,"fsub")||is(op,"scvt")||is(op,"ucvt")||is(op,"fcvt")?5:is(op,"mul")||is(op,"mla")||is(op,"umull")||is(op,"umlal")||is(op,"smull")?5:is(op,"umov")||is(op,"fmov")||is(op,"dup")?5:3;
    double at=cyc; for(int k=0;k<nr;k++) if(rdy[regs[k]]>at) at=rdy[regs[k]]; if(reads&&flags>at) at=flags;
    int regsn=nd; if(store&&strchr(args,'{')) { regsn=1; for(char*p=args;*p&&*p!='}';p++) regsn+=*p==','; }
    #define UNIT(u,t) do{ if((u)>at)at=(u); (u)=at+(t); }while(0)
    #define EITHER(u,t) do{ double*q=(u)[0]<=(u)[1]?&(u)[0]:&(u)[1]; UNIT(*q,t); }while(0)
    if(load) UNIT(lsu[0],v&&regsn>1?(double)regsn:1); else if(store) UNIT(lsu[1],v&&regsn>1?(double)regsn:1);
    else if(m||div) UNIT(mc,div?12:1); else if(v) EITHER(fp,lat>=17?14:1); else if(branch) UNIT(bru,1); else EITHER(alu,1);
    for(int k=0;k<nd;k++) rdy[dst[k]]=at+lat+(load&&k>1?k/2:0);
    if(cmp||is(op,"adds")||is(op,"subs")||is(op,"ands")||is(op,"negs")) flags=at+(v?3:1);
    if(at>last)last=at;
    if(++slot==3){slot=0;cyc+=1;}                       // three-wide dispatch
    if(at-cyc>40) cyc=at-40;                             // out-of-order window of about 120
    if(i==n-1){ if(is(op,"ret")) b->kind=E_RET; else if(is(op,"blr")) b->kind=E_INDCALL; else if(is(op,"bl")) b->kind=E_CALL; else if(is(op,"br")) b->kind=E_IND;
      else if(is(op,"b.")||is(op,"cb")||is(op,"tbz")||is(op,"tbnz")) b->kind=E_COND; else if(op[0]=='b'&&(op[1]==' '||op[1]=='\t')) b->kind=E_JUMP; }
    free(d); }
  double span=last+1, disp=n/3.0; // overlap across blocks: half of the dependency tail beyond dispatch stalls the next block
  b->cost=(float)(span>disp?disp+(span-disp)*0.5:disp);
  qemu_plugin_register_vcpu_tb_exec_cb(tb,tb_cb,0,b);
  for(int i=0;i<n;i++) qemu_plugin_register_vcpu_mem_cb(qemu_plugin_tb_get_insn(tb,i),mem_cb,0,3,b); }
static void fini(u64 id,void*u){ const char*o2=getenv("A57_FRAMES"); FILE*g=o2?fopen(o2,"w"):NULL; if(g){ for(int i=0;i<frames_n;i++) fprintf(g,"%.3f\n",frame_ms[i]); fclose(g); }
  const char*o=getenv("A57_OUT"); FILE*f=fopen(o?o:"/dev/stderr","w"); if(!f)return; double all=0;
  for(int i=0;i<64;i++) if(cpus[i]&&cpus[i]->insns){ Cpu*c=cpus[i]; fprintf(f,"#cpu%d active_frames=%d insns=%llu mem=%llu l1d_miss=%llu l1i_miss=%llu l2_miss=%llu branches=%llu mispred=%llu dc=%.0f ic=%.0f br=%.0f tlb=%.0f\n",i,(int)frame-(g_from>5?g_from-5:0)+1,c->insns,c->mem,c->l1dm,c->l1im,c->l2m,c->brn,c->brm,c->dc,c->ic,c->br,c->tlb); }
  fprintf(f,"function,cycles,insns,dcache,icache,branch,tlb\n"); for(int h=0;h<65536;h++)for(Fn*x=fn_hash[h];x;x=x->next) if(x->cyc>0) fprintf(f,"%s,%.0f,%llu,%.0f,%.0f,%.0f,%.0f\n",x->name,x->cyc,x->insns,x->dc,x->ic,x->br,x->tlb);
  fprintf(f,"[unknown],%.0f,%llu,%.0f,%.0f,%.0f,%.0f\n",unknown.cyc,unknown.insns,unknown.dc,unknown.ic,unknown.br,unknown.tlb); fclose(f); }
static void envd(const char*n,double*p){ const char*s=getenv(n); if(s)*p=atof(s); }
EXPORT int qemu_plugin_install(u64 id,const void*info,int argc,char**argv){ envd("A57_L2",&P_L2);envd("A57_MEM",&P_MEM);envd("A57_BR",&P_BR);envd("A57_STORE",&P_STORE);envd("A57_STREAM",&P_STREAM);envd("A57_LOADLAT",&P_LOADLAT);envd("A57_WALK",&P_WALK);envd("A57_MHZ",&P_MHZ);
  if(getenv("A57_FRAME")) frame_name=getenv("A57_FRAME"); double x=0; envd("A57_FROM",&x); g_from=(int)x; x=1<<30; envd("A57_TO",&x); g_to=(int)x; active=g_from==0; cinit(&l2,2097152,16,64); is_plugin=1; plugin_id=id;
  if(active) start_timing(id); else qemu_plugin_register_vcpu_tb_trans_cb(id,trans_idle); return 0; }
static void start_timing(u64 id){ qemu_plugin_register_vcpu_tb_trans_cb(id,trans); qemu_plugin_register_atexit_cb(id,fini,NULL); }
EXPORT int clock_gettime(int clk,struct timespec*ts){ long r=syscall(113,clk,ts); /* aarch64 clock_gettime */
  if(is_plugin&&(clk==1||clk==4||clk==7||clk==2||clk==3)&&active){ /* the console's clock, from the moment the timing starts */
    if(real_start<=0) real_start=ts->tv_sec+ts->tv_nsec*1e-9-g_now/(P_MHZ*1e6);
    double s=real_start+g_now/(P_MHZ*1e6); ts->tv_sec=(long)s; ts->tv_nsec=(long)((s-(long)s)*1e9); } return (int)r; }
