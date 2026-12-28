#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef unsigned __int128 u128;
uint64_t mulmod(uint64_t a,uint64_t b,uint64_t m){return (u128)a*b%m;}
uint64_t powmod(uint64_t a,uint64_t d,uint64_t m){uint64_t r=1;while(d){if(d&1)r=mulmod(r,a,m);a=mulmod(a,a,m);d>>=1;}return r;}
int isprime(uint64_t n){if(n<2)return 0;for(uint64_t p=2;p<=37;p++){if(n%p==0)return n==p;}uint64_t d=n-1;int s=0;while(!(d&1)){d>>=1;s++;}
 uint64_t bases[]={2,3,5,7,11,13,17,19,23,29,31,37};
 for(int i=0;i<12;i++){uint64_t a=bases[i];uint64_t x=powmod(a,d,n);if(x==1||x==n-1)continue;int comp=1;for(int r=1;r<s;r++){x=mulmod(x,x,n);if(x==n-1){comp=0;break;}}if(comp)return 0;}return 1;}
uint64_t ugcd(uint64_t a,uint64_t b){while(b){uint64_t t=a%b;a=b;b=t;}return a;}
uint64_t rngstate=88172645463325252ULL;uint64_t rnd(){rngstate^=rngstate<<13;rngstate^=rngstate>>7;rngstate^=rngstate<<17;return rngstate;}
uint64_t pollard(uint64_t n){if(n%2==0)return 2;if(n%3==0)return 3;uint64_t c=rnd()%(n-1)+1,x=rnd()%n,y=x,d=1;while(d==1){x=(mulmod(x,x,n)+c)%n;y=(mulmod(y,y,n)+c)%n;y=(mulmod(y,y,n)+c)%n;d=ugcd(x>y?x-y:y-x,n);}if(d==n)return pollard(n);return d;}
void factor_rec(uint64_t n,uint64_t*fac,int*nf){if(n==1)return;if(isprime(n)){fac[(*nf)++]=n;return;}uint64_t d=pollard(n);factor_rec(d,fac,nf);factor_rec(n/d,fac,nf);}
int cmpu(const void*a,const void*b){uint64_t x=*(uint64_t*)a,y=*(uint64_t*)b;return x<y?-1:x>y;}
long tau_u(uint64_t n){uint64_t fac[64];int nf=0;factor_rec(n,fac,&nf);qsort(fac,nf,8,cmpu);long t=1;for(int i=0;i<nf;){int j=i;while(j<nf&&fac[j]==fac[i])j++;t*=j-i+1;i=j;}return t;}
long long modinv(long long a,long long p){long long b=p,x0=0,x1=1;while(a>1){long long q=a/b,t=b;b=a%b;a=t;t=x0;x0=x1-q*x0;x1=t;}return x1<0?x1+p:x1;}
int main(int argc,char**argv){uint64_t T=strtoull(argv[1],0,10);uint64_t T0=strtoull(argv[2],0,10);int P=1000;
 int *comp=calloc(P+1,4);int primes[100000],np=0;for(int i=2;i<=P;i++)if(!comp[i]){primes[np++]=i;if((long long)i*i<=P)for(int j=i*i;j<=P;j+=i)comp[j]=1;}
 long long A[]={30030,60060,90090,120120,180180,360360};
 // residue list
 int rp[10000],rr[10000],nr=0;
 for(int i=0;i<np;i++){long long p=primes[i];for(int f=0;f<6;f++){if(A[f]%p==0)continue;rp[nr]=p;rr[nr++]=modinv(A[f]%p,p);}}
 uint64_t B=20000000;unsigned char*bad=malloc(B);long long surv=0,primecand=0;long long dist[64]={0};
 for(uint64_t lo=T0;lo<=T;lo+=B){uint64_t hi=lo+B-1;if(hi>T)hi=T;uint64_t sz=hi-lo+1;memset(bad,0,sz);
  for(int i=0;i<nr;i++){uint64_t p=rp[i],r=rr[i];uint64_t t0=lo+((r+p-lo%p)%p);for(uint64_t t=t0;t<=hi;t+=p)bad[t-lo]=1;}
  for(uint64_t i=0;i<sz;i++)if(!bad[i]){surv++;uint64_t t=lo+i;int ok=1;for(int f=0;f<6;f++)if(!isprime((uint64_t)A[f]*t-1)){ok=0;break;}
   if(!ok)continue;primecand++;uint64_t n=360360ULL*t;int D=0;long taus[32];
   for(int j=1;j<=30;j++){taus[j]=tau_u(n-j);if(taus[j]<=j+2){if(j==D+1)D=j;}else if(j==D+1)break;}
   dist[D]++;if(D>=8)printf("t=%llu n=%llu D=%d taus=",(unsigned long long)t,(unsigned long long)n,D);
   if(D>=8){for(int j=1;j<=D+1&&j<=30;j++)printf("%ld ",taus[j]);printf("\n");}fflush(stdout);
  }
  fprintf(stderr,"lo=%llu surv=%lld primecand=%lld\n",(unsigned long long)lo,surv,primecand);
 }
 for(int d=0;d<32;d++)if(dist[d])printf("DIST D=%d count=%lld\n",d,dist[d]);printf("DONE T=%llu surv=%lld primecand=%lld\n",(unsigned long long)T,surv,primecand);return 0;}
