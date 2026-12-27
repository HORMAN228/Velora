#include "decode.h"
#include <cassert>
int main(){
 assert(decodeEntities(L"WASN&apos;T ME")==L"WASN'T ME");
 assert(decodeEntities(L"&#39;&#x27;&amp;&quot;&lt;&gt;")==L"''&\"<>");
 assert(decodeEntities(L"Привет &#128512;")==L"Привет 😀");
 assert(decodeEntities(L"&no; &#0; &#xD800; &")==L"&no; &#0; &#xD800; &");
 assert(decodeEntities(L"&amp;lt;")==L"&lt;");
}
