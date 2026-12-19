const {chromium}=require('playwright'),assert=require('node:assert/strict')
;(async()=>{const b=await chromium.launch({channel:'msedge',headless:true});try{
 const p=await b.newPage({viewport:{width:1280,height:720}})
 p.setDefaultTimeout(8000)
 const errors=[];p.on('pageerror',e=>errors.push(e.message))
 await p.goto(require('url').pathToFileURL(require('path').resolve('tv/lutrin.html')).href)
 await p.locator('[data-r="0"]').click()
 await p.click('[data-d="10"]')
 await p.click('[data-n="1"]')
 await p.click('#b-go')
 await p.waitForSelector('#voile.cache',{state:'attached'})
 // Un seul chantier, réservé au propriétaire, y compris après rechargement.
 const choisir=owner=>p.evaluate(owner=>{
   const {S,T,viser}=LUTRIN,i=T.find(t=>S.own[t.i]===owner&&!t.mort&&S.niv[t.i]<7).i
   viser(i);return {i,v:S.niv[i]}
 },owner)
 const niveau=i=>p.evaluate(i=>LUTRIN.S.niv[i],i)
 const rival=await choisir(1)
 await p.keyboard.press('PageUp')
 assert.equal(await niveau(rival.i),rival.v)
 const tuile=await choisir(0)
 await p.keyboard.press('PageUp')
 assert.equal(await niveau(tuile.i),tuile.v+1)
 await p.reload()
 await p.waitForFunction(()=>window.LUTRIN?.S.own.length>0&&!LUTRIN.S.fini)
 await p.evaluate(i=>LUTRIN.viser(i),tuile.i)
 await p.keyboard.press('PageDown')
 assert.equal(await niveau(tuile.i),tuile.v+1)
 for(let i=1;i<=10;i++){
  const old=await p.evaluate(()=>LUTRIN.S.own.filter(x=>x===0).length)
  await p.click('#b-prendre')
  await p.waitForFunction(k=>LUTRIN.S.tourNum>k&&LUTRIN.S.tour===0,i,{timeout:15000})
  const r=await p.evaluate(()=>{
   const {bilan:b,own,betes}=LUTRIN.S
   return {tour:b.tour,prises:b.combats.filter(c=>c.force>=c.defense).length,pertes:b.pertes.length,groupe:b.groupe,total:b.total,stock:b.apports,armes:b.armes,nb:b.routes.length,live:betes.filter(u=>u.n===0).length,controle:own.filter(x=>x===0).length}
  })
  assert.equal(r.total,r.controle)
  assert.equal(r.tour,i)
  assert.equal(r.total,old+r.prises-r.pertes)
  assert.equal(r.nb,r.live)
  console.log(JSON.stringify(r))
  if(i===8){
    await p.click('#z-bilan')

    await p.keyboard.press('Escape')
  }
 }
 await p.waitForSelector('#b-encore')
 assert.equal(await p.locator('.classement li').count(),2)

 const scores=await p.locator('.classement li').evaluateAll(ls=>ls.map(li=>[li.querySelector('em').innerText,li.querySelector('small').innerText].join(' ')))
 const title=await p.innerText('#voile h1')
 assert(['Victoire','Partie finie','Égalité'].includes(title))
 assert.equal(title==='Égalité',scores[0]===scores[1])
 console.log(title,scores)
 assert.deepEqual(errors,[])
 }finally{await b.close()}})()
