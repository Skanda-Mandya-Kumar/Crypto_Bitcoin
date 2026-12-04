#include "pow.hpp"
#include "options.hpp"
#include <chrono>
#include <iostream>
int main(int argc,char**argv){try{Options o(argc,argv);uint32_t mid[8];btc::midstate(o.header,mid);uint8_t h[32];auto t=std::chrono::steady_clock::now();uint64_t i=0;bool found=false;for(;i<o.count;i++){btc::hash(o.header,mid,uint32_t(i),h);if(btc::target(h,o.bits)){found=true;++i;break;}}double s=std::chrono::duration<double>(std::chrono::steady_clock::now()-t).count();if(found)std::cout<<"nonce="<<i-1<<" hash="<<display(h)<<"\n";else std::cout<<"not found\n";std::cout<<"tested="<<i<<" MH/s="<<i/s/1e6<<"\n";}catch(const std::exception&e){std::cerr<<e.what()<<"\n";return 1;}}
