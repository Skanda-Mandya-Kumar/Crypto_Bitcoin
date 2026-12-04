#pragma once
#include "sha256.hpp"
namespace btc {
HD inline void midstate(const uint8_t*header,uint32_t*h){init(h);compress(h,header);}
HD inline void hash(const uint8_t*header,const uint32_t*mid,uint32_t nonce,uint8_t*out){
uint32_t h[8];for(int i=0;i<8;i++)h[i]=mid[i];
uint8_t b[64]={};for(int i=0;i<12;i++)b[i]=header[64+i];for(int i=0;i<4;i++)b[12+i]=uint8_t(nonce>>(8*i));b[16]=128;b[62]=2;b[63]=128;compress(h,b);
for(int i=0;i<64;i++)b[i]=0;digest(h,b);b[32]=128;b[62]=1;init(h);compress(h,b);digest(h,out);}
HD inline bool target(const uint8_t*h,int bits){for(int i=0;i<bits;i++)if(h[31-i/8]&(128>>(i%8)))return false;return true;}
}
