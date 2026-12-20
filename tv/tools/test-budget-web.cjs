// Depuis le dépôt, avec Playwright. MZ_EDGE permet de tester le navigateur installé.
const {chromium}=require('playwright'),assert=require('node:assert/strict'),path=require('node:path'),{pathToFileURL}=require('node:url');
(async()=>{
const browser=await chromium.launch({executablePath:process.env.MZ_EDGE||undefined,args:['--use-gl=angle','--use-angle=swiftshader','--enable-unsafe-swiftshader','--ignore-gpu-blocklist']})
try{
for(const xbox of [true,false]){
 const p=await browser.newPage({viewport:{width:1280,height:720}})
 const errors=[];p.on('pageerror',e=>{errors.push(e.message);console.error(e.message)})
 await p.route(/^https?:/,r=>r.abort())
 await p.goto(pathToFileURL(path.resolve(__dirname,'../index.html')).href+(xbox?'?xbox=1':''),{waitUntil:'domcontentloaded',timeout:150000})
 await p.waitForFunction(()=>window.MZmem,null,{timeout:60000})
 const stats=await p.evaluate(()=>{
   document.getElementById('seuil').hidden=true;openMenu();const labels=UI.opts.map(x=>x.l)
   for(const id of ['menuRoyaume','menuPartie','menuReglages']){
     UI.opts.find(x=>x.id===id).go()
     if(id==='menuPartie'){UI.opts[2].go();UI.back();if(UI.f!==2)throw Error('confirmation')}
     if(id==='menuReglages'){UI.opts[2].go();if(UI.f!==2)throw Error('focus');UI.opts[2].go()}
     UI.back();if(UI.opts[UI.f].id!==id)throw Error('retour')
   }
   QI=XB_Q?1:2;resize()
   const buffers=()=>[rtS,rtA,rtB,rtC,rtD,rtE,rtS.depthTexture,rtF],old=buffers()
   for(let i=0;i<120;i++)resize()
   if(!buffers().every((r,i)=>r===old[i]))throw Error('allocation superflue')
   const halos=[rtA,rtB,rtC,rtD,rtE].reduce((n,r)=>n+r.width*r.height*(r.texture.type===THREE.UnsignedByteType?4:8),0)
   return {labels,halos,w:rtS.width,h:rtS.height,ratio:ratioRendu(390,844),limit:QUAL().w}
 })
 console.log({xbox,...stats});assert.ok(stats.labels.includes('Le lutrin'));assert.ok(stats.labels.length<=10)
 if(xbox)assert.ok(stats.halos<stats.w*stats.h*.42)
 assert.ok(stats.ratio**2*390*844<=.751*stats.limit**2)
 await p.evaluate(()=>{canvas.addEventListener('webglcontextlost',()=>console.log('lost'));canvas.addEventListener('webglcontextrestored',()=>console.log('restored',gpuPrudent,glPerdu,QI,rtS.width))});p.on('console',m=>{if(m.type()==='log')console.log(m.text())});const perte=await p.evaluate(()=>{const e=renderer.getContext().getExtension('WEBGL_lose_context');if(!e)return false;e.loseContext();setTimeout(()=>e.restoreContext(),600);return true})
 assert.ok(perte)
 await p.waitForFunction(()=>gpuPrudent&&!glPerdu&&QI===0&&rtS.width===800,null,{timeout:90000,polling:250})
 await p.evaluate(()=>{if(document.querySelector('#xbox-aide')?.offsetHeight)throw Error('Aide superposée')})
 await p.screenshot({path:'pause-'+(xbox?'xbox':'pc')+'.png'})
 assert.deepEqual(errors,[])
 await p.close()
}
}finally{await browser.close()}
})().catch(e=>{console.error(e);process.exitCode=1})
