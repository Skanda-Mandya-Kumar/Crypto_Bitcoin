#pragma once
#include "hex.hpp"
struct Options{int bits=20;uint64_t count=1ull<<24;uint8_t header[80]={};Options(int argc,char**argv){if(argc>1)bits=std::stoi(argv[1]);if(argc>2)count=std::stoull(argv[2]);if(argc>3)decode(argv[3],header,80);if(argc>4||bits<0||bits>256||count==0||count>(1ull<<32))throw std::invalid_argument("usage: miner [bits 0..256] [count 1..2^32] [160-char header hex]");}};
