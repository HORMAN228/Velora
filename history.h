#pragma once
#include <vector>
#include <algorithm>
#include <string>
struct Entry {
 int from,to;
 std::wstring input,output;
 bool operator==(const Entry& e)const{
 return from==e.from&&to==e.to&&input==e.input&&output==e.output;
 }
};
struct Session {
 std::vector<Entry> recent,stars;
 void remember(Entry e){
 recent.erase(std::remove(recent.begin(),recent.end(),e),recent.end());
 recent.insert(recent.begin(),e);
 if(recent.size()>20)recent.pop_back();
 }
 bool toggle(Entry e){
 auto it=std::find(stars.begin(),stars.end(),e);
 if(it!=stars.end()){stars.erase(it);return false;}
 stars.insert(stars.begin(),e);return true;
 }
};
