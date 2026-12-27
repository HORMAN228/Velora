#include "history.h"
#include "decode.h"
#include <cassert>
int main(){
 Session s;Entry a{1,0,L"hello",L"привет"};s.remember(a);s.remember(a);assert(s.recent.size()==1);assert(s.toggle(a));for(int i=0;i<25;i++)s.remember({1,0,std::to_wstring(i),L"x"});assert(s.recent.size()==20&&s.recent.front().input==L"24");assert(s.stars.front()==a);assert(!s.toggle(a)&&s.stars.empty());
 assert(decodeEntities(L"WASN&apos;T ME")==L"WASN'T ME");
 assert(decodeEntities(L"&#39;&#x27;&amp;&quot;&lt;&gt;")==L"''&\"<>");
 assert(decodeEntities(L"Привет &#128512;")==L"Привет 😀");
 assert(decodeEntities(L"&no; &#0; &#xD800; &")==L"&no; &#0; &#xD800; &");
 assert(decodeEntities(L"&amp;lt;")==L"&lt;");
}
