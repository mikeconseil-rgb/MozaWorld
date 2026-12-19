// Depuis la racine du dépôt, avec Playwright et Edge.
const {chromium}=require('playwright'),assert=require('node:assert/strict')
;(async()=>{
 const browser=await chromium.launch({channel:'msedge',headless:true})
 try{
  const p=await browser.newPage({viewport:{width:1280,height:720}})
  p.setDefaultTimeout(10000)
  const errors=[]
  p.on('pageerror',e=>errors.push(e.message))
  await p.goto(require('url').pathToFileURL(require('path').resolve('tv/lutrin.html')).href)
  await p.locator('[data-r="0"]').click()
  await p.click('[data-n="1"]')
  await p.click('#b-go')
  const pret=()=>p.waitForFunction(()=>window.LUTRIN?.T.length&&document.querySelector('#voile.cache'))
  await pret()
  // Frontière artificielle dans une vraie rosace. Une créature attend son dernier pas ailleurs.
  const {i,id,source,ennemi,cle}=await p.evaluate(()=>{
   const {T,S,viser,majTout,faireAction,actionsDe}=LUTRIN
   const t=T.find(t=>t.mort&&t.v.some(v=>!T[v].mort&&S.own[v]===-1))
   const i=t.i,source=t.v.find(v=>!T[v].mort&&S.own[v]===-1)
   const cle='mz-purifiees-'+S.monde
   if(T.some(q=>q.reveil&&!JSON.parse(localStorage.getItem(cle)).includes(q.id)))throw Error('Réveil initial absent')
   viser(i);faireAction('purifier')
   if(!t.mort||S.tourNum!==1||actionsDe(i).length)throw Error('Action à distance')
   const ennemi=T.find(q=>q.i!==source&&S.own[q.i]===-1&&q.v.some(v=>S.own[v]===0)).i
   const pos=T[ennemi].v.find(v=>S.own[v]===0)
   S.betes.push({id:123,n:0,pos,ch:[ennemi],vers:ennemi,force:10,arme:true,type:'ours'})
   S.own[source]=0;S.niv[i]=-7
   for(const blocage of [{mode:'sources'},{fini:true},{tour:1}]){
    const k=Object.keys(blocage)[0],avant=S[k]
    Object.assign(S,blocage);faireAction('purifier');S[k]=avant
    if(!t.mort||S.tourNum!==1)throw Error('Blocage ignoré '+k)
   }
   viser(source);majTout()
   return {i,id:t.id,source,ennemi,cle}
  })
  await p.click('[data-a="ombre-'+i+'"]')
  await p.click('[data-a="purifier"]')
  await p.waitForFunction(()=>LUTRIN.S.tourNum===2)
  const verifier=async()=>assert.deepEqual(await p.evaluate(({i,ennemi,id,cle})=>{
   const {T,S}=LUTRIN,t=T[i]
   return [S.own[i],S.niv[i],t.mort,t.verre.classList.contains('libre'),!!t.icone?.isConnected,
    !!t.fissure?.isConnected,S.tourNum,S.own[ennemi],S.betes[0]?.ch[0],S.bilan.purification,
    JSON.parse(localStorage.getItem(cle)).includes(id)]
  },{i,ennemi,id,cle}),[-1,0,false,true,true,false,2,-1,ennemi,i,true])
  await verifier()
  await p.evaluate(()=>LUTRIN.faireAction('purifier'))
  await p.reload()
  await pret()
  await verifier()
  await p.setViewportSize({width:720,height:1280})
  await p.waitForFunction(()=>LUTRIN.S.portrait)
  await verifier()
  await p.evaluate(()=>LUTRIN.finTour())
  assert.equal(await p.evaluate(i=>LUTRIN.S.own[i],ennemi),0)
  await p.waitForFunction(()=>LUTRIN.S.tourNum===3)
  await p.evaluate(()=>{
   const {S,JEU,commencer}=LUTRIN
   JEU.monde=S.monde;S.rosace='jeu';commencer()
  })
  await pret()
  assert(await p.evaluate(({id,i,cle})=>LUTRIN.T[i].mort&&!JSON.parse(localStorage.getItem(cle)).includes(id),{id,i,cle}))
  assert.deepEqual(errors,[])
  console.log('OK purification, sélection, reprise, rotation, attaque différée')
 }finally{await browser.close()}
})().catch(e=>{console.error(e);process.exitCode=1})
