#include <bits/stdc++.h>
using namespace std;
static uint64_t cnt[10]={0}, lideranca[10]={0}, empate_part[10]={0}, empates=0, ordinal=0, ultimo=0;
static int lider_atual=-2; static uint64_t run_ini_ord=0,run_ini_primo=0,prev_ord=0,prev_primo=0,intervalos=0;
static FILE* out=nullptr;
static void fecha(){ if(lider_atual>0){ fprintf(out,"%d,%llu,%llu,%llu,%llu\n",lider_atual,(unsigned long long)run_ini_ord,(unsigned long long)prev_ord,(unsigned long long)run_ini_primo,(unsigned long long)prev_primo); intervalos++; } }
static inline void registra(uint64_t n){
 ordinal++; ultimo=n; int d=n%10; if(d!=5)cnt[d]++;
 uint64_t m=max(max(cnt[1],cnt[3]),max(cnt[7],cnt[9])); int lider=-1,q=0;
 if(cnt[1]==m){lider=1;q++;} if(cnt[3]==m){lider=3;q++;} if(cnt[7]==m){lider=7;q++;} if(cnt[9]==m){lider=9;q++;}
 int estado=q==1?lider:0;
 if(estado>0)lideranca[estado]++; else {empates++; if(cnt[1]==m)empate_part[1]++; if(cnt[3]==m)empate_part[3]++; if(cnt[7]==m)empate_part[7]++; if(cnt[9]==m)empate_part[9]++;}
 if(estado!=lider_atual){fecha(); lider_atual=estado; run_ini_ord=ordinal; run_ini_primo=n;}
 prev_ord=ordinal; prev_primo=n;
}
int main(int argc,char**argv){
 uint64_t INICIO=strtoull(argv[1],nullptr,10), FIM=strtoull(argv[2],nullptr,10);
 const char* csv=argv[3]; int NTHREADS=argc>4?atoi(argv[4]):4;
 if(argc>8){cnt[1]=strtoull(argv[5],nullptr,10);cnt[3]=strtoull(argv[6],nullptr,10);cnt[7]=strtoull(argv[7],nullptr,10);cnt[9]=strtoull(argv[8],nullptr,10);ordinal=cnt[1]+cnt[3]+cnt[7]+cnt[9]+2;}
 out=fopen(csv,"w"); fprintf(out,"lider,ordinal_inicio,ordinal_fim,primo_inicio,primo_fim\n");
 uint64_t lim=sqrtl((long double)FIM)+1; vector<bool> comp(lim+1,false); vector<uint32_t> base;
 for(uint64_t i=2;i<=lim;i++)if(!comp[i]){base.push_back(i); if(i*i<=lim)for(uint64_t j=i*i;j<=lim;j+=i)comp[j]=true;}
 const uint64_t SEG_ODDS=1u<<21; const uint64_t SEG_SPAN=2*SEG_ODDS;
 uint64_t first_seg=(INICIO/SEG_SPAN)*SEG_SPAN;
 uint64_t nseg=(FIM-first_seg)/SEG_SPAN+1;
 const int BUF=32;
 struct Slot{ vector<uint8_t> data; uint64_t seg_idx=UINT64_MAX; bool ready=false; };
 vector<Slot> slots(BUF); for(auto&s:slots)s.data.assign(SEG_ODDS,0);
 mutex mu; condition_variable cv_ready,cv_free;
 atomic<uint64_t> next_idx{0};
 auto t0=chrono::steady_clock::now();
 vector<thread> workers;
 for(int t=0;t<NTHREADS;t++) workers.emplace_back([&]{
   while(true){
     uint64_t idx=next_idx.fetch_add(1); if(idx>=nseg)break;
     uint64_t segL=first_seg+idx*SEG_SPAN, segH=min(FIM,segL+SEG_SPAN-1);
     uint64_t first=max<uint64_t>(segL|1ULL,3);
     Slot& slot=slots[idx%BUF];
     { unique_lock<mutex> lk(mu); cv_free.wait(lk,[&]{return !slot.ready;}); }
     if(first<=segH){
       size_t n_odds=(segH-first)/2+1;
       static const vector<uint8_t> tmpl=[]{
         vector<uint8_t> t(15015,0);
         for(int k=0;k<15015;k++){int r=2*k+1; if(r%3==0||r%5==0||r%7==0||r%11==0||r%13==0)t[k]=1;}
         return t;}();
       size_t k0=(size_t)((first%30030)-1)/2;
       size_t done=0;
       while(done<n_odds){ size_t chunk=min(n_odds-done,15015-k0); memcpy(slot.data.data()+done,tmpl.data()+k0,chunk); done+=chunk; k0=0; }
       if(first<=13){ for(uint64_t v:{3ULL,5ULL,7ULL,11ULL,13ULL}) if(v>=first&&v<=segH) slot.data[(v-first)/2]=0; if(first==1)slot.data[0]=1; }
       for(uint32_t p32:base){uint64_t p=p32; if(p<17)continue; uint64_t pp=p*p; if(pp>segH)break;
         uint64_t start=max(pp,(segL+p-1)/p*p); if(!(start&1))start+=p;
         for(uint64_t j=start;j<=segH;j+=2*p)slot.data[(j-first)/2]=1;}
     }
     { lock_guard<mutex> lk(mu); slot.seg_idx=idx; slot.ready=true; }
     cv_ready.notify_all();
   }
 });
 if(INICIO<=2&&2<=FIM)registra(2);
 for(uint64_t idx=0;idx<nseg;idx++){
   Slot& slot=slots[idx%BUF];
   { unique_lock<mutex> lk(mu); cv_ready.wait(lk,[&]{return slot.ready&&slot.seg_idx==idx;}); }
   uint64_t segL=first_seg+idx*SEG_SPAN, segH=min(FIM,segL+SEG_SPAN-1);
   uint64_t first=max<uint64_t>(segL|1ULL,3);
   if(first<=segH){ size_t n_odds=(segH-first)/2+1;
     for(size_t i=0;i<n_odds;i++) if(!slot.data[i]){ uint64_t n=first+2ULL*i; if(n>=INICIO)registra(n); } }
   { lock_guard<mutex> lk(mu); slot.ready=false; slot.seg_idx=UINT64_MAX; }
   cv_free.notify_all();
 }
 for(auto&w:workers)w.join();
 fecha(); fclose(out);
 double s=chrono::duration<double>(chrono::steady_clock::now()-t0).count();
 printf("bloco %llu-%llu ordinal=%llu ultimo=%llu T1=%llu T3=%llu T7=%llu T9=%llu\n",(unsigned long long)INICIO,(unsigned long long)FIM,(unsigned long long)ordinal,(unsigned long long)ultimo,(unsigned long long)cnt[1],(unsigned long long)cnt[3],(unsigned long long)cnt[7],(unsigned long long)cnt[9]);
 printf("lider T1=%llu T3=%llu T7=%llu T9=%llu empates=%llu intervalos=%llu tempo=%.1f threads=%d\n",
 (unsigned long long)lideranca[1],(unsigned long long)lideranca[3],(unsigned long long)lideranca[7],(unsigned long long)lideranca[9],(unsigned long long)empates,(unsigned long long)intervalos,s,NTHREADS);
}
