const path=require('path'),fs=require('fs');const {chromium}=require('playwright');
const racine='/home/user/MozaWorld/tv';const three=fs.readFileSync(racine+'/android/assets/three.min.js');
(async()=>{const nav=await chromium.launch({args:['--no-sandbox','--use-gl=swiftshader','--enable-unsafe-swiftshader','--ignore-gpu-blocklist']});
const p=await nav.newPage();p.on('pageerror',e=>console.error('ERR',e.message));
await p.route('**/three.min.js',r=>r.fulfill({body:three,contentType:'application/javascript'}));
await p.route(/^https?:\/\//,r=>r.abort());
await p.goto('file://'+racine+'/index.html');
await p.waitForFunction(()=>window.MZ&&window.MZ.start,null,{timeout:30000});
await p.evaluate(()=>window.MZ.start());await p.waitForTimeout(1500);

const ids=['CIT','DON','RES','ANT','MAR','RES122','DON045','RES345','RES212','ANT120','RES079','RES227'],LV=[-7,-4,0,4,7],PAS=2.5;
const meta=[];
for(const id of ids){
 const m=await p.evaluate(({id,LV,PAS})=>{const Z=ZWB[id];let R=0;for(const q of Z.poly)R=Math.max(R,Math.hypot(q[0]-Z.c[0],q[1]-Z.c[1]));
  const demi=Math.ceil((R+20)/PAS)*PAS,n=Math.round(2*demi/PAS)+1,x0=Z.c[0]-demi,z0=Z.c[1]-demi;
  const b64=u=>{let s='';const a=new Uint8Array(u.buffer);for(let i=0;i<a.length;i+=8192)s+=String.fromCharCode.apply(null,a.subarray(i,i+8192));return btoa(s)};
  const out={id,n,x0,z0,pas:PAS,centre:Z.c,poly:Z.poly,info:Z.info,d:Z.d||null,type:(Z.mod||Z.id),niv:{}};
  const msk=new Uint8Array(n*n);for(let j=0;j<n;j++)for(let i=0;i<n;i++)msk[j*n+i]=inPoly(Z.poly,x0+i*PAS,z0+j*PAS)?255:0;out.masque=b64(msk);
  const tc=[0,0,0];
  for(const lv of LV){const H=new Float32Array(n*n),C=new Uint8Array(n*n*3);
   for(let j=0;j<n;j++)for(let i=0;i<n;i++){const x=x0+i*PAS,z=z0+j*PAS,k=j*n+i,q=Z.loc(x,z),n1=N1(x,z),n2=N2(x,z),n3=N3(x,z);
    const d=dPoly(Z.poly,x,z),h=Z.h(q[0],q[1],lv,n1,n2,n3,x,z)*sst(0,16,d);H[k]=h;
    tc[0]=tc[1]=tc[2]=0;const g=Z.col(q[0],q[1],lv,h,n1,n2,n3,x,z,tc);
    for(let c=0;c<3;c++)C[k*3+c]=Math.max(0,Math.min(255,Math.round(tc[c]*255)))}
   let at=null;try{const o=structuredClone(AT);Z.atm(lv,o);at=JSON.parse(JSON.stringify(o,(k,v)=>ArrayBuffer.isView(v)?Array.from(v):v))}catch(e){at={err:String(e)}}
   out.niv[lv]={h:b64(H),c:b64(C),atm:at}}
  return out},{id,LV,PAS});
 require('fs').writeFileSync('/tmp/exp/'+id+'.json',JSON.stringify(m));console.log(id,m.n,m.info.nom);
}
await nav.close()})();
