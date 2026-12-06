import json,urllib.parse,os,subprocess,sys
R=json.load(open('regions.json'))
PLAN={ # nom: (sfz, notes, boucle, durée s)
 'violons':('ViolinEnsSusVib',[55,62,69,76,83],1,1.5),'altos':('ViolaEnsSusVib',[50,59,65],1,1.5),'celli':('CelloEnsSusVib',[40,47,53,60,67],1,1.5),
 'pizz':('CelloEnsPizz',[40,47,53,60],0,1.1),'flute':('FluteSusVib',[64,72,81,88],1,1.3),'hautbois':('OboeSusVib',[62,70,77,86],1,1.3),
 'clarinette':('ClarinetSus',[53,62,70,77,86],1,1.3),'basson':('BassoonSus',[41,48,55,63],1,1.3),'cor':('FHornSus',[46,53,60,74],1,1.4),
 'trompette':('TrumpetSus',[60,67,74,81],1,1.3),'harpe':('Harp',[45,52,59,65,72,79,86],0,1.9),'timbale':('Timpani',[42,46,49,52],0,2.0),
 'glock':('Glockenspiel',[72,79,84,91],0,1.5),'cloche':('TubularBells',[60,72],0,3.0)}
B='https://raw.githubusercontent.com/sgossner/VSCO-2-CE/SFZ/';out=[]
for nom,(sfz,notes,boucle,dur) in PLAN.items():
    dp,regs=R[sfz]
    for m in notes:
        c=[d for d in regs if d.get('pitch_keycenter')==str(m)]
        if not c:print('MANQUE',nom,m);continue
        def score(d):
            lo,hi=int(d.get('lovel',0)),int(d.get('hivel',127));return (0 if lo<=70<=hi else 1, d['sample'])
        d=sorted(c,key=score)[0];url=B+urllib.parse.quote(dp+d['sample'].replace('\\','/'));f='wav/%s_%d.wav'%(nom,m)
        out.append((nom,m,boucle,dur,f,url,d.get('lovel'),d.get('hivel')))
os.makedirs('wav',exist_ok=True);json.dump(out,open('plan.json','w'))
open('urls.txt','w').write(''.join('%s\n  out=%s\n'%(o[5],o[4]) for o in out));print(len(out),'échantillons')
