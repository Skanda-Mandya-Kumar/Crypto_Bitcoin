#include "pow.hpp"
#include "options.hpp"
#include "cuda_check.cuh"
#include <iostream>
#include <chrono>
__constant__ uint8_t header[80];
__constant__ uint32_t mid[8];
__global__ void mine(uint64_t base,uint64_t n,int bits,unsigned long long*result){uint64_t i=uint64_t(blockIdx.x)*blockDim.x+threadIdx.x;if(i>=n)return;uint8_t h[32];btc::hash(header,mid,uint32_t(base+i),h);if(btc::target(h,bits))atomicMin(result,(unsigned long long)(base+i));}
int main(int argc,char**argv){try{Options o(argc,argv);uint32_t m[8];btc::midstate(o.header,m);check(cudaMemcpyToSymbol(header,o.header,80));check(cudaMemcpyToSymbol(mid,m,sizeof m));unsigned long long*result;check(cudaMallocManaged(&result,sizeof(*result)));*result=~0ull;uint64_t tested=0;auto t=std::chrono::steady_clock::now();constexpr uint64_t batch=1<<20;while(tested<o.count){uint64_t n=o.count-tested;if(n>batch)n=batch;mine<<<(n+255)/256,256>>>(tested,n,o.bits,result);check(cudaGetLastError());check(cudaDeviceSynchronize());tested+=n;if(*result!=~0ull)break;}double s=std::chrono::duration<double>(std::chrono::steady_clock::now()-t).count();if(*result!=~0ull){uint8_t h[32];btc::hash(o.header,m,uint32_t(*result),h);if(!btc::target(h,o.bits))throw std::runtime_error("CPU verification failed");std::cout<<"nonce="<<*result<<" hash="<<display(h)<<"\n";}else std::cout<<"not found\n";std::cout<<"tested="<<tested<<" MH/s="<<tested/s/1e6<<"\n";check(cudaFree(result));}catch(const std::exception&e){std::cerr<<e.what()<<"\n";return 1;}}
