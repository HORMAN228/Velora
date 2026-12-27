#pragma once
#include <string>
#include <string_view>
inline std::wstring decodeEntities(std::wstring_view s){
 std::wstring out;
 for(size_t i=0;i<s.size();){
  if(s[i]!=L'&'){out+=s[i++];continue;}
  auto end=s.substr(i,18).find(L';');
  if(end==s.npos){out+=s[i++];continue;}
  auto name=s.substr(i+1,end-1);
  unsigned cp=0;
  if(name==L"apos")cp=39;
  else if(name==L"quot")cp=34;
  else if(name==L"amp")cp=38;
  else if(name==L"lt")cp=60;
  else if(name==L"gt")cp=62;
  else if(name==L"nbsp")cp=160;
  else if(name==L"rsquo")cp=0x2019;
  else if(name==L"lsquo")cp=0x2018;
  else if(name==L"ldquo")cp=0x201c;
  else if(name==L"rdquo")cp=0x201d;
  else if(name==L"mdash")cp=0x2014;
  else if(name==L"ndash")cp=0x2013;
  else if(name.size()>1&&name[0]==L'#'){
   bool hex=name[1]==L'x'||name[1]==L'X';
   for(auto c:name.substr(hex?2:1)){
    unsigned n=c>=48&&c<=57?c-48:c>=65&&c<=70?c-55:c>=97&&c<=102?c-87:99;
    unsigned base=hex?16:10;
    if(n>=base||cp*base+n>0x10ffff){cp=0;break;}
    cp=cp*base+n;
   }
  }
  if(!cp||(cp>=0xd800&&cp<=0xdfff)){out+=s[i++];continue;}
  if(cp>65535&&sizeof(wchar_t)==2){cp-=65536;out+=wchar_t(0xd800+(cp>>10));cp=0xdc00+(cp&1023);}
  out+=wchar_t(cp);i+=end+1;
 }
 return out;
}
