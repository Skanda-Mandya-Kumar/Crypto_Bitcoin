#include "pow.hpp"
#include "hex.hpp"
#include <iostream>
int main(){uint8_t h[80],out[32];uint32_t m[8];decode("0100000000000000000000000000000000000000000000000000000000000000000000003ba3edfd7a7b12b27ac72c3e67768f617fc81bc3888a51323a9fb8aa4b1e5e4a29ab5f49ffff001d1dac2b7c",h,80);btc::midstate(h,m);btc::hash(h,m,2083236893u,out);if(display(out)!="000000000019d6689c085ae165831e934ff763ae46a2a6c172b3f1b60a8ce26f")return 1;uint8_t z[32]={};if(!btc::target(z,256))return 2;z[31]=128;if(btc::target(z,1)||!btc::target(z,0))return 3;std::cout<<"vectors passed\n";}
