#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned __int128 u128;
int m,N; u128 adj[128];
int popcnt(u128 x){return __builtin_popcountll((unsigned long long)x)+__builtin_popcountll((unsigned long long)(x>>64));}
int bestA; int lsb(u128 x){unsigned long long lo=x; if(lo)return __builtin_ctzll(lo); return 64+__builtin_ctzll((unsigned long long)(x>>64));}
void expand(u128 P,int d){while(P){if(d+popcnt(P)<=bestA)return;int v=lsb(P);expand(P&~adj[v]&~((u128)1<<v),d+1);P&=~((u128)1<<v);}if(d>bestA)bestA=d;}
int alpha(){bestA=0;expand((((u128)1)<<N)-1,0);return bestA;}
int main(int argc,char**argv){
 m=atoi(argv[1]); N=2*m; int na=atoi(argv[2]),nb=atoi(argv[3]),nc=atoi(argv[4]);
 int half=m/2;
 long total=0,c4free=0; int minalpha=999; char bestdesc[256]="";
 // enumerate A,B subsets of [1..half], C subsets of [0..m-1] via recursion iterative masks if sizes small: use combination arrays
 int A[8],B[8],C[8];
 for(int i=0;i<na;i++)A[i]=i+1;
 while(1){
  for(int i=0;i<nb;i++)B[i]=i+1;
  while(1){
   for(int i=0;i<nc;i++)C[i]=i;
   while(1){
    total++;
    for(int i=0;i<N;i++)adj[i]=0;
    for(int i=0;i<m;i++){
      for(int t=0;t<na;t++){int j=(i+A[t])%m;adj[i]|=(u128)1<<j;adj[j]|=(u128)1<<i;}
      for(int t=0;t<nb;t++){int j=m+(i+B[t])%m;adj[m+i]|=(u128)1<<j;adj[j]|=(u128)1<<(m+i);}
      for(int t=0;t<nc;t++){int j=m+(i+C[t])%m;adj[i]|=(u128)1<<j;adj[j]|=(u128)1<<i;}
    }
    for(int i=0;i<N;i++)adj[i]&=~((u128)1<<i);
    int ok=1;
    for(int d=1;d<m&&ok;d++) if(popcnt(adj[0]&adj[d])>=2) ok=0;
    for(int d=1;d<m&&ok;d++) if(popcnt(adj[m]&adj[m+d])>=2) ok=0;
    for(int s=0;s<m&&ok;s++) if(popcnt(adj[0]&adj[m+s])>=2) ok=0;
    if(ok){c4free++; int a=alpha();
      if(a<minalpha){minalpha=a; char *p=bestdesc; p+=sprintf(p,"A=");for(int t=0;t<na;t++)p+=sprintf(p,"%d,",A[t]);p+=sprintf(p," B=");for(int t=0;t<nb;t++)p+=sprintf(p,"%d,",B[t]);p+=sprintf(p," C=");for(int t=0;t<nc;t++)p+=sprintf(p,"%d,",C[t]);}
    }
    int i=nc-1; while(i>=0&&C[i]==m-nc+i)i--; if(i<0)break; C[i]++; for(int j=i+1;j<nc;j++)C[j]=C[j-1]+1;
   }
   int i=nb-1; while(i>=0&&B[i]==half-nb+1+i)i--; if(i<0)break; B[i]++; for(int j=i+1;j<nb;j++)B[j]=B[j-1]+1;
  }
  int i=na-1; while(i>=0&&A[i]==half-na+1+i)i--; if(i<0)break; A[i]++; for(int j=i+1;j<na;j++)A[j]=A[j-1]+1;
 }
 printf("m=%d N=%d na=%d nb=%d nc=%d total=%ld c4free=%ld minalpha=%d best %s\n",m,N,na,nb,nc,total,c4free,minalpha,bestdesc);
 return 0;
}
