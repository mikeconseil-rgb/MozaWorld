const {chromium}=require('playwright'),assert=require('node:assert/strict')
;(async()=>{const b=await chromium.launch({channel:'msedge',headless:true});try{
 const p=await b.newPage({viewport:{width:1280,height:720}})
 p.setDefaultTimeout(8000)
 const errors=[];p.on('pageerror',e=>errors.push(e.message))
 await p.goto(require('url').pathToFileURL(require('path').resolve('tv/lutrin.html')).href)
 await p.locator('[data-r="0"]').click()
 await p.click('#b-go')
 await p.waitForSelector('#voile.cache',{state:'attached'})
 await p.waitForTimeout(1800)


 assert(await p.locator('.entrelacs').count()>0)
 await p.click('#z-terres')
 assert(await p.locator('#plateau.territoires').count())
 assert(await p.locator('.front-carte.libre').first().isVisible())
 await p.waitForTimeout(1300);
 await p.keyboard.press('t');await p.waitForTimeout(900)
 await p.click('#z-plus')
 await p.waitForTimeout(800)

 await p.click('#z-moins')
 await p.waitForTimeout(800)
 const move=await p.evaluate(()=>{
 const {S,T}=LUTRIN
 const pos=t=>{
   const m=document.querySelector('#plateau').getScreenCTM()
   const {x,y}=new DOMPoint(...t.c).matrixTransform(m)
   return [x,y]
 }
 for(const t of T){
  if(S.own[t.i]!==0||t.info[1]!=='ANT')continue
  const q=T.find(u=>S.own[u.i]===0&&u.info[1]==='DON')
  if(!q)continue
  const points=[pos(t),pos(q)]
  if(points.every(([x,y])=>x>55&&x<980&&y>100&&y<660))return points
 }
})
assert(move)
const linksBefore=await p.evaluate(()=>JSON.stringify(LUTRIN.S.liens))
await p.mouse.move(...move[0])
await p.mouse.down()
await p.waitForTimeout(520)
await p.mouse.move(...move[1],{steps:6})
assert(await p.locator('.trajet-ordre').count())

await p.evaluate(()=>document.querySelector('#vue').dispatchEvent(new PointerEvent('pointercancel',{pointerId:1})))
await p.mouse.up()
assert.equal(await p.evaluate(()=>JSON.stringify(LUTRIN.S.liens)),linksBefore)
assert.equal(await p.locator('.trajet-ordre').count(),0)
await p.click('#b-ordres')

 const state=()=>p.evaluate(()=>JSON.stringify(LUTRIN.S.liens[0]))
 const before=await state()
 const tab=i=>p.locator('.rubriques button').nth(i).click()
 const dest=p.locator('[data-cible]:enabled')
 async function choisir(i){
  await tab(i)
  const ids=await p.locator('[data-zone]').evaluateAll(l=>l.map(b=>b.dataset.zone))
  for(const id of ids){
   await p.click('[data-zone="'+id+'"]')
   if(await dest.count())return +id
   await tab(i)
  }
  throw Error('aucun ordre '+i)
 }
 for(const i of [0,1,2,3]){
   const source=await choisir(i)

   const cible=+(await dest.first().getAttribute('data-cible'))
   if(i===0)assert.match(await dest.first().innerText(),/apport/)
   await dest.first().click()
   const after=JSON.parse(await state())
   assert.equal(after[i===3?cible:source],i===3?source:cible)
   await p.getByText('Annuler la modification').click()
   assert.deepEqual(JSON.parse(await state()),JSON.parse(before))
 }
 await p.setViewportSize({width:390,height:844})
 await p.waitForTimeout(350)
 await choisir(0)

 await dest.first().click()
 const saved=await state()
 await p.keyboard.press('Escape')

 await p.reload()
 await p.waitForSelector('#voile.cache',{state:'attached'})
 assert.equal(await state(),saved)
 await p.keyboard.press('o')
 assert(await p.locator('#ordres').isVisible())
 await p.keyboard.press('Escape')
 await p.setViewportSize({width:1280,height:720})
 await p.waitForTimeout(200)
 await p.evaluate(()=>{
  window.buttons=Array.from({length:16},()=>({pressed:false}))
  Object.defineProperty(navigator,'getGamepads',{value:()=>[{buttons,axes:[0,0,0,0]}]})
 })
 const press=n=>p.evaluate(async n=>{
   const frame=()=>new Promise(r=>requestAnimationFrame(r))
   buttons[n].pressed=true;await frame();await frame()
   buttons[n].pressed=false;await frame();await frame()
 },n)
 await press(4)
 assert(await p.locator('#ordres').isVisible())
 await press(0)
 assert(await p.locator('[data-cible]').count())
 await press(1);await press(1)
 assert(!(await p.locator('#ordres').isVisible()))
 await p.click('#b-prendre')
 await p.waitForFunction(()=>LUTRIN.S.tourNum===2&&LUTRIN.S.tour===0,null,{timeout:20000})
 await p.click('#b-ordres')

 await p.keyboard.press('Escape')
 await p.click('#z-bilan')
 const report=await p.evaluate(()=>LUTRIN.S.bilan)
 assert.equal(report.tour,1)
 assert.equal(report.routes.length,await p.evaluate(()=>LUTRIN.S.betes.filter(b=>!b.n).length))
 assert.equal(report.total,await p.evaluate(()=>LUTRIN.S.own.filter(n=>n===0).length))
 assert.equal(report.naissances,report.routes.length)
 assert.equal(report.apports,await p.evaluate(()=>Object.keys(LUTRIN.S.liens[0]).filter(i=>LUTRIN.T[i].info[1]==='RES'&&LUTRIN.S.niv[i]).length))
 assert.equal(await p.locator('.chiffres b').count(),4)

 await p.reload()
 await p.waitForSelector('#voile.cache',{state:'attached'})
 assert.deepEqual(await p.evaluate(()=>LUTRIN.S.bilan),report)
 // Cas isolé en mémoire uniquement. Vérifier l'apparition et le retrait du front.
 const savedOrders=await state()
 const target=await p.evaluate(()=>{
   const {T,S,majTout}=LUTRIN
   const tile=T.find(q=>!q.mort&&S.own[q.i]===-1&&q.v.some(i=>S.own[i]===0))
   S.own[tile.i]=1;majTout()
   return tile.i
 })
 await p.keyboard.press('t')
 assert(await p.locator('.front-carte.rival').isVisible())
 const old=await p.locator('.front-carte.rival').getAttribute('d')
 await p.evaluate(i=>{LUTRIN.S.own[i]=-1;LUTRIN.majTout()},target)
 assert.notEqual(await p.locator('.front-carte.rival').count()?await p.locator('.front-carte.rival').getAttribute('d'):'',old)
 assert.equal(await state(),savedOrders)
 console.log('ordres OK',errors)
 assert.deepEqual(errors,[])
 }finally{await b.close()}})()
