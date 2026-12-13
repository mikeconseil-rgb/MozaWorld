import re,html,json,sys
D='/home/user/MozaWorld/design/histoire/chronique/'
ordre=[('RES079','Les Ruines de Teoco'),('CIT',''),('DON',''),('RES',''),('ANT',''),('MAR',''),('RES122',''),('DON045',''),('RES345',''),('RES212',''),('ANT120',''),('RES227','')]
def inline(t):
    t=html.escape(t,quote=False)
    t=re.sub(r'\*\*(.+?)\*\*',r'<strong>\1</strong>',t)
    t=re.sub(r'(?<!\*)\*([^*]+)\*(?!\*)',r'<em>\1</em>',t)
    return t
def md(s):
    out=[];L=s.split('\n');i=0
    while i<len(L):
        l=L[i]
        if not l.strip(): i+=1;continue
        m=re.match(r'(#{1,4}) (.*)',l)
        if m:
            n=len(m.group(1)); 
            if n>1: out.append('<h%d>%s</h%d>'%(n,inline(m.group(2)),n))
            i+=1;continue
        if l.startswith('>'):
            b=[]
            while i<len(L) and L[i].startswith('>'): b.append(L[i].lstrip('> '));i+=1
            out.append('<blockquote>%s</blockquote>'%inline(' '.join(b)));continue
        if l.startswith('|'):
            rows=[]
            while i<len(L) and L[i].startswith('|'): rows.append(L[i]);i+=1
            cells=[[c.strip() for c in r.strip().strip('|').split('|')] for r in rows if not re.match(r'^\|[\s\-|:]+\|$',r)]
            h=''.join('<th>%s</th>'%inline(c) for c in cells[0])
            b=''.join('<tr>%s</tr>'%''.join('<td>%s</td>'%inline(c) for c in r) for r in cells[1:])
            out.append('<div class="scroll"><table class="stack"><thead><tr>%s</tr></thead><tbody>%s</tbody></table></div>'%(h,b));continue
        if re.match(r'\s*[-*] ',l):
            it=[]
            while i<len(L) and re.match(r'\s*[-*] ',L[i]): it.append(re.sub(r'^\s*[-*] ','',L[i]));i+=1
            out.append('<ul>%s</ul>'%''.join('<li>%s</li>'%inline(x) for x in it));continue
        p=[]
        while i<len(L) and L[i].strip() and not re.match(r'(#|>|\||\s*[-*] )',L[i]): p.append(L[i]);i+=1
        out.append('<p>%s</p>'%inline(' '.join(p)))
    return '\n'.join(out)
zones=[]
for zid,_ in ordre:
    s=open(D+zid+'.md',encoding='utf-8').read()
    s=re.sub(r'^Dec 12, 2026.*\n','',s,flags=re.M)
    titre=re.match(r'# (.*)',s).group(1).replace(' : histoire de fond','')
    lecon=re.search(r'## La leçon[^\n]*\n+\*\*(.+?)\*\*',s)
    zones.append((zid,titre,lecon.group(1) if lecon else '',md(s)))
nav=''.join('<a href="#%s">%s</a>'%(z[0].lower(),html.escape(z[1])) for z in zones)
cartes=''.join('<a class="carte" href="#%s"><b>%s</b><span>%s</span>%s</a>'%(z[0].lower(),html.escape(z[1]),inline(z[2]),'<i>approuvée</i>' if z[0]=='RES079' else '') for z in zones)
corps=''.join('<section id="%s"><h1>%s</h1>%s<p class="haut"><a href="#top">Retour à la liste</a></p></section>'%(z[0].lower(),html.escape(z[1]),z[3]) for z in zones)
page=open(''+__import__('os').path.dirname(__file__)+'/gabarit.html',encoding='utf-8').read().replace('%NAV%',nav).replace('%CARTES%',cartes).replace('%CORPS%',corps)
open('/home/user/pages/chroniques/index.html','w',encoding='utf-8').write(page)
print(len(page))
