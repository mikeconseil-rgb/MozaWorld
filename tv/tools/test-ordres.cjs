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

 console.log('ordres OK',errors)
 assert.deepEqual(errors,[])
 }finally{await b.close()}})()
