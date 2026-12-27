from pathlib import Path
def rect(x,y,w,h,c,r=0):
 return f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="{r}" fill="{c}"/>'
def text(x,y,t,size=15,c='#211931',weight=500):
 return f'<text x="{x}" y="{y}" font-size="{size}" font-weight="{weight}" fill="{c}">{t}</text>'
start='<svg xmlns="http://www.w3.org/2000/svg" width="960" height="620" font-family="Inter">'
defs='''<defs>
<linearGradient id="vio"><stop stop-color="#372179"/><stop offset=".48" stop-color="#8752fa"/><stop offset="1" stop-color="#c39dff"/></linearGradient>
<linearGradient id="r" x2=".8" y2=".5"><stop stop-color="#fbf9ff"/><stop offset=".29" stop-color="#e6dcff"/><stop offset=".5" stop-color="#a588ff"/><stop offset=".66" stop-color="#7440f2"/><stop offset=".84" stop-color="#bc89ff"/><stop offset="1" stop-color="#f5e4ff"/></linearGradient>
<linearGradient id="glow" x2="0" y2="1"><stop stop-color="#ffffff"/><stop offset="1" stop-color="#eee9ff"/></linearGradient>
<filter id="fog" x="-60%" y="-80%" width="220%" height="260%" color-interpolation-filters="sRGB"><feGaussianBlur stdDeviation="32"/></filter>
<filter id="soft" x="-30%" y="-80%" width="160%" height="260%"><feGaussianBlur stdDeviation="6"/></filter>
</defs>'''
mark='<path d="M0 5Q10 -3 17 7L30 32Q22 46 13 32Z" fill="#321568"/><path d="M12 30C23 40 22 -6 46 4L32 31Q24 48 12 30Z" fill="url(#vio)"/><path fill="#9a64ff" d="M35 33Q41 32 42 26Q43 32 49 33Q43 34 42 40Q41 34 35 33Z"/>' 
Path('icon.svg').write_text('<svg xmlns="http://www.w3.org/2000/svg" width="64" height="64">'+defs+rect(0,0,64,64,'#faf8ff',16)+'<g transform="translate(10 12)">'+mark+'</g></svg>')
a=start+defs+rect(0,0,960,620,'url(#glow)')+'''<g filter="url(#fog)"><ellipse cx="800" cy="52" rx="335" ry="133" fill="#caa6ff"/><ellipse cx="115" cy="599" rx="290" ry="108" fill="#a994ff"/><ellipse cx="594" cy="614" rx="234" ry="64" fill="#ffdff6"/></g>
<g filter="url(#soft)"><path fill="url(#r)" d="M154 184C353 166 336 -118 573 19S868 262 1020 -87L1040 213H151Z"/>
<path fill="url(#r)" d="M-60 712C160 413 272 757 489 524S929 672 1045 346V695Z"/></g>
<path d="M300 140C523 -169 638 206 962 116M-8 552C204 758 509 417 662 589" stroke="white" stroke-opacity=".6" fill="none"/>
<g transform="translate(36 37)">'''+mark+'</g>'+text(90,70,'Velora',37,weight=700)+rect(218,46,65,25,'#eee8ff',13)+text(228,63,'v1.3.0',13,'#6240b4',600)
a+=rect(33,128,894,440,'#493271',34).replace('<rect','<rect opacity=".16" filter="url(#fog)"')+rect(30,113,900,453,'white',32)+rect(480,200,1,274,'#e9e6f2')+rect(56,197,848,1,'#e9e6f2')+rect(56,486,848,1,'#e9e6f2')
a+=text(56,543,'MyMemory · Не вводи личные данные.',13,'#746c86')
light=a
import random
palettes=[
 ('Полночь','10121c 1b1f30 f6f3ff aeb4cd 2a3049 3c4566 b6acff 8de7db 94caff 121729','7462bf 47398a 282b5b ffdcc0 f199c9'),
 ('Сирень','f9f7ff ffffff 211931 716980 f4f2fa ded4ff 603abb 623bc1 241839 ffffff',''),
 ('Закат','20171f 30232d fff6ee d9b9bd 48303b 664353 ffa38b ffc591 ff9074 30151c','c76b72 954658 53303d fff8bb ff9763'),
 ('Лагуна','071d24 102b35 edffff a2c7cc 193e49 2c5864 7bdaca 87edcd 75cbfd 09262b','318d9f 206377 153f50 ecffca 68e6dc')]
def color(code):return '#'+code
def mountains():
 random.seed(12)
 m=start+defs+rect(0,0,960,620,bg)+f'''<defs><linearGradient id="moon" x2="0" y2="1"><stop stop-color="{sun}"/><stop offset="1" stop-color="{sun2}"/></linearGradient></defs>
 <ellipse cx="469" cy="60" rx="84" ry="36" fill="{h1}" opacity=".7" filter="url(#fog)"/>'''
 for i in range(45):
  m+=f'<circle cx="{random.randint(342,602)}" cy="{random.randint(17,87)}" r="{random.choice([0.5,0.8,1])}" fill="{ink}" opacity=".72"/>'
 m+='<circle cx="474" cy="58" r="34" fill="url(#moon)"/>'
 for c,points in [(h1,'339 92 407 43 464 77 508 53 563 95'),(h2,'337 93 385 67 409 77 438 56 502 98 552 60 596 98'),(h3,'320 96 397 77 439 98 518 69 558 91 588 77 620 97'),(bg,'302 76 368 92 439 86 479 96 572 81 640 100')]:
  m+=f'<polygon points="{points} 643 116 296 116" fill="{c}"/>'
 m+=rect(0,105,960,515,bg)
 m+='<g transform="translate(36 37)">'+mark.replace('#321568',accent).replace('url(#vio)',out).replace('#9a64ff',accent)+'</g>'+text(90,70,'Velora',37,ink,700)+rect(218,46,65,25,button,13)+text(228,63,'v1.3.0',13,accent,600)
 for x in (30,488):
  m+=rect(x,113,442,373,edge,23)+rect(x+1,114,440,371,card,22)+rect(x+22,197,398,1,edge)
 return m+text(56,543,'MyMemory · Не вводи личные данные.',13,dim)
cpp=[]
for index,(name,palette,art) in enumerate(palettes):
 bg,card,ink,dim,button,edge,accent,out,end,fg=map(color,palette.split())
 cpp.append('{L"'+name+'",'+','.join('RGB('+','.join(str(b) for b in bytes.fromhex(c))+')' for c in palette.split())+'}')
 if art:
  h1,h2,h3,sun,sun2=map(color,art.split())
  a=mountains()
 else:a=light
 key=['night','surface','sunset','lagoon'][index]
 Path(key+'.svg').write_text(a+'</svg>')
 base=a
 a=''
 for x,w,n,icon in [(626,115,'История','M6 6a8 8 0 1 1 -1 9M6 2v5H1M12 7v5l4 2'),(749,129,'Избранное','M12 2l3 6 7 1 -5 5 1 7 -6 -3 -6 3 1 -7 -5 -5 7 -1Z'),(886,42,'','M14 2l8 8 -4 1 -5 6 -5 -5 5 -6Z M10 15l-7 7')]:
  a+=rect(x,47,w,40,'#faf8ff',20)+text(x+37,72,n,14)+f'<path transform="translate({x+11} 57) scale(.85)" d="{icon}" fill="none" stroke="#48366f" stroke-width="1.7" stroke-linejoin="round"/>'
 for i,x in enumerate([56,512]):
  a+=text(x,163,['Авто  ·  RU / EN','Русский'][i],18,weight=600)+f'<path d="M{x+343} 153l5 5 5 -5" stroke="#6540c8" stroke-width="2" fill="none"/>'
 a+=rect(454,130,52,52,'#eee9ff',26)+'<path d="M471 152h18l-5 -5M489 160h-18l5 5" fill="none" stroke="#5a31bb" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"/>'
 a+=text(56,249,'A little more light, please.',23)+text(512,249,'Чуть больше света, пожалуйста.',23,'#623bc1')
 a+=text(56,458,'28 / 5 000',14,'#716980')+text(512,458,'Перевод',14,'#716980')
 for x,width,t in [(174,121,'Вставить'),(305,145,'Очистить'),(709,42,''),(761,145,'Копировать')]:
  a+=rect(x,433,width,40,'#f4f2fa',16)+text(x+35,458,t,14)
 a+='<path d="M188 447h11v13h-11Z M191 445h5v4h-5Z M319 448l10 10m-10 0 10 -10 M775 449h10v12h-10z M778 446h10v12 M730 445l3 5 6 1 -5 5 1 5 -5 -3 -5 3 1 -5 -5 -5 6 -1Z" fill="none" stroke="#634bb0" stroke-width="1.5" stroke-linejoin="round"/>'
 a+=text(56,520,'Готово',16,weight=600)+rect(676,499,230,54,'#241839',27)+text(712,532,'Перевести',17,'white',600)+'<path d="M853 526h20l-7 -7m7 7 -7 7" stroke="white" stroke-width="2" fill="none"/>'
 for c,v in [('faf8ff',button),('211931',ink),('48366f',accent),('6540c8',accent),('eee9ff',button),('5a31bb',accent),('623bc1',out),('716980',dim),('f4f2fa',button),('634bb0',accent),('241839',end)]:
  a=a.replace('#'+c,v)
 a=a.replace('"white"','"'+fg+'"')
 a+=rect(494,505,157,42,button,20)+text(512,531,'Тема · '+name,14,ink,600)+f'<path d="M628 524l4 4 4 -4" fill="none" stroke="{accent}" stroke-width="2"/>'
 Path(f'preview{index}.svg').write_text(base+a+'</svg>')
Path('palette.inc').write_text(',\n'.join(cpp)+'\n')
