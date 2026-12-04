#pragma once
#include <string>
#include <stdexcept>
#include <cstdint>
inline int digit(char c){if(c>='0'&&c<='9')return c-'0';if(c>='a'&&c<='f')return c-'a'+10;if(c>='A'&&c<='F')return c-'A'+10;throw std::invalid_argument("invalid hex");}
inline void decode(const std::string&s,uint8_t*p,int n){if(s.size()!=size_t(n)*2)throw std::invalid_argument("wrong hex length");for(int i=0;i<n;i++)p[i]=16*digit(s[2*i])+digit(s[2*i+1]);}
inline std::string display(const uint8_t*p){std::string s;const char*d="0123456789abcdef";for(int i=31;i>=0;i--){s+=d[p[i]>>4];s+=d[p[i]&15];}return s;}
