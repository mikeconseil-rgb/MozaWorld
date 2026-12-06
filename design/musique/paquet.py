# Fabrique tv/son/orchestre.bin (PCM 16 bits mono 22050 Hz, échantillons bout à bout) et l'index JS.
import json,subprocess,numpy as np,sys
SR=22050;P=json.load(open('plan.json'));blocs=[];index={};pos=0
G={'violons':1,'altos':1,'celli':1,'pizz':1,'flute':1,'hautbois':1,'clarinette':1,'basson':1,'cor':1,'trompette':1,'harpe':1,'timbale':1,'glock':1,'cloche':1}
for nom,m,boucle,dur,f,url,lo,hi in P:
    raw=subprocess.run(['ffmpeg','-loglevel','error','-i',f,'-ac','1','-ar',str(SR),'-f','f32le','-'],capture_output=True).stdout
    x=np.frombuffer(raw,dtype=np.float32).astype(np.float64);pk=np.abs(x).max()
    # début : premier point à −32 dB de la crête, moins 6 ms
    i0=max(0,int(np.argmax(np.abs(x)>pk*10**(-32/20)))-int(.006*SR));x=x[i0:]
    n=int(dur*SR)
    if boucle:
        if len(x)<n+SR//4:n=len(x)-SR//4
        X=int(.18*SR);le=n;ls=int(max(.45*SR,n-1.0*SR))  # boucle d'une seconde au plus, après l'attaque
        y=x[:le].copy();t=np.linspace(0,1,X);y[le-X:le]=x[le-X:le]*np.cos(t*np.pi/2)+x[ls-X:ls]*np.sin(t*np.pi/2)
        ref=np.sqrt((y[ls:le]**2).mean());y=y/ref*.18   # même niveau tenu pour toutes les notes d'un instrument
        info={'m':m,'o':pos,'n':len(y),'ls':ls,'le':le}
    else:
        y=x[:n].copy();k=int(.1*SR);y[-k:]*=np.linspace(1,0,k);y=y/np.abs(y).max()*.8;info={'m':m,'o':pos,'n':len(y)}
    cr=np.abs(y).max()
    if cr>.98:y*=.98/cr;info['g']=round(cr/.98,3)
    blocs.append((y*32767).astype('<i2'));pos+=len(y);index.setdefault(nom,{'b':boucle,'n':[]})['n'].append(info)
    print(nom,m,'%.2fs'%(len(y)/SR),'crête %.2f'%min(cr,.98),lo,hi)
data=np.concatenate(blocs);data.tofile(sys.argv[1]);json.dump(index,open(sys.argv[2],'w'),separators=(',',':'))
print('total %.1f s, %.2f Mo'%(pos/SR,data.nbytes/1e6))
