def start(w,h):return f'<svg xmlns="http://www.w3.org/2000/svg" width="{w}" height="{h}" font-family="Open Sans"><rect width="100%" height="100%" fill="#10121c"/>'
def rect(x,y,w,h,c,r=0):return f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="{r}" fill="#{c}"/>'
def txt(x,y,t,s=16,c="f6f3ed",b=500):return f'<text x="{x}" y="{y}" font-size="{s}" fill="#{c}" font-weight="{b}">{t}</text>'
import random
random.seed(7)
logo='<path fill="#aaa0ff" d="M2 7H15L25 29 20 42Z"/><path fill="#74eadf" d="M21 42 33 7H46L28 42Z"/>'
a=start(960,132)+'<g transform="translate(30 42)">'+logo+'</g>'+txt(86,80,'Velora',39,b=700)+rect(230,54,73,29,'282941',14)+txt(244,74,'v1.1.0',14,'c5c1ff',600)
a+='<g transform="translate(83 0) scale(.71 1)"><defs><radialGradient id="sky"><stop stop-color="#6645ac"/><stop offset="1" stop-color="#10121c"/></radialGradient><linearGradient id="moon" x2="0" y2="1"><stop stop-color="#fff4df"/><stop offset="1" stop-color="#ff94ca"/></linearGradient></defs><ellipse cx="530" cy="72" rx="218" ry="70" fill="url(#sky)"/>'
for i in range(72):
 x=random.randint(345,726);y=random.randint(20,110)
 a+=f'<circle cx="{x}" cy="{y}" r="{random.choice([.5,.7,1])}" fill="#c5c7fc"/>'
a+='<circle cx="553" cy="67" r="37" transform="translate(553 0) scale(1.408 1) translate(-553 0)" fill="url(#moon)"/>'
for c,p in [('7462bf','318 119 424 68 478 97 524 74 561 92 610 56 733 120'),('423c8f','319 124 389 94 417 99 474 68 540 107 606 78 642 94 672 75 760 128'),('29295d','312 128 418 91 509 120 589 89 646 102 707 90 770 129'),('10121c','301 99 354 95 401 111 484 104 539 119 648 94 708 108 785 85')]:
 a+=f'<polygon fill="#{c}" points="{p} 770 161 300 161"/>'
a+='<path stroke="#fff" d="M453 45h8m-4 -4v8M627 32h6m-3 -3v6"/>'
a+='</g>'
open('header.svg','w').write(a+'</svg>')
open('icon.svg','w').write(start(48,48)+logo+'</svg>')
a=start(960,620)+a[a.index("<rect"):]
for i,x in enumerate([32,488]):
 a+=rect(x,138,440,354,'363b54',22)+rect(x+1,139,438,352,'1b1f30',21)+rect(x+22,211,396,1,'363b54')
 a+=txt(x+24,182,['Авто  ·  RU / EN','Русский'][i],18,b=600)+txt(x+362,181,'⌄',21,'a99fff')
 a+=txt(x+24,264,['Just beyond the horizon.','Сразу за горизонтом.'][i],24,['f6f3ed','9aeade'][i])
 a+=txt(x+24,461,['24 / 5 000','Перевод'][i],14,'aeafb4')
 a+=rect(x+273,433,145,40,'2a2f46',12)+txt(x+(319 if i else 296),459,['×   Очистить','     Копировать'][i],15)
a+='<path d="M782 448h10v12h-10z M785 445h10v12" stroke="white" fill="none"/>'+rect(454,148,52,52,'10121c',26)+'<defs><linearGradient id="rim" x2="1" y2="1"><stop stop-color="#a99dff"/><stop offset="1" stop-color="#6febdb"/></linearGradient><linearGradient id="cta"><stop stop-color="#8aeada"/><stop offset="1" stop-color="#94cbff"/></linearGradient></defs><circle cx="480" cy="174" r="22" fill="#20263d" stroke="url(#rim)" stroke-width="2"/><path d="M471 170h18l-5 -5M489 178h-18l5 5" fill="none" stroke="#a8f4e5" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round"/>'
a+=txt(32,544,'Готово',17,b=600)+txt(32,574,'Текст отправляется в MyMemory. Не вводи личные данные.',14,'aeafb4')+rect(676,524,252,60,'8aeada',17)+txt(720,561,'Перевести',19,'191719',700)+txt(870,562,'→',25,'191719')
for x,y,width,name in [(626,47,115,'◷  История'),(749,47,129,'☆  Избранное'),(174,433,121,'Вставить'),(709,433,42,'★')]:
 a+=rect(x,y,width,40,'2a2f46',12)+txt(x+(12 if width==42 else 13),y+26,name,15,'ffcd68' if width==42 else 'dedfff')
a+=rect(886,47,42,40,'2a2f46',12)+'<path d="M909 58l7 7 -3 1 -5 5 -1 4 -8 -8 4 -1 5 -5Z M903 71l-5 5" stroke="#aca2ff" stroke-width="1.6" fill="none"/>'
a=a.replace('fill="#8aeada"','fill="url(#cta)"')
open('preview.svg'  ,'w').write(a+'</svg>')
