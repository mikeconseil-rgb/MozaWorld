const {chromium}=require('playwright'),assert=require('node:assert/strict')
;(async()=>{const b=await chromium.launch({channel:'msedge',headless:true});try{
 const p=await b.newPage({viewport:{width:1280,height:720}})
 p.setDefaultTimeout(8000)
 const errors=[];p.on('pageerror',e=>errors.push(e.message))
 await p.goto(require('url').pathToFileURL(require('path').resolve('tv/lutrin.html')).href)

 assert(await p.locator('#b-conquete').isVisible())
 await p.click('#b-conquete')
 await p.waitForSelector('.cell')

 assert.equal(await p.locator('.cell').count(),21)
 await p.click('#actions button:first-child')
 await p.click('#actions button:last-child')
 await p.click('#actions button:first-child')
 assert.match(await p.innerText('#stats'),/Minerai 0/)
 await p.click('#undo')
 await p.click('[data-i="2"] .rim',{force:true})
 console.log(await p.innerText('#actions'))
 await p.getByText('Poser le losange',{exact:false}).first().click()
 await p.click('#end')
 await p.reload()
 assert.match(await p.innerText('#turn'),/2 \/ 10/)
 await p.setViewportSize({width:390,height:844})

 assert.equal(await p.evaluate(()=>document.body.scrollWidth),390)
 for(let i=0;i<9&&await p.isEnabled('#end');i++)await p.click('#end')
 console.log(await p.innerText('#message'))
 assert(await p.isDisabled('#end'))
 await p.setViewportSize({width:1280,height:720})
 await p.click('#reset')
 let result=await p.evaluate(()=>{
 const click=id=>document.querySelector('[data-i="'+id+'"]').dispatchEvent(new MouseEvent('click',{bubbles:true}))
 const act=n=>document.querySelectorAll('#actions button')[n]?.click()
 for(let j=1;j<=10&&!document.querySelector('#end').disabled;j++){
   click(9)
   if(document.querySelector('#actions').innerText.includes('Lancer')){act(1);act(2)}
   else if(j===2&&document.querySelector('#actions').innerText.includes('Fortifier'))document.querySelector('#actions button:last-child').click()
   for(let n of [15,10,6,4,5,3,8,12]){
    click(n)
    for(let k=0;k<4&&document.querySelector('#actions').innerText.includes('insuffisante');k++)act(0)
    if(document.querySelector('#actions').innerText.includes('Lancer')){act(1);break}
   }
   for(let tile of document.querySelectorAll('.place')){
    click(tile.dataset.i)
    if(document.querySelector('#actions').innerText.includes('Poser')){act(0);break}
   }
   document.querySelector('#end').click()
 }
 return document.querySelector('#log').innerText||document.querySelector('#log').textContent
 })
 console.log(result.slice(0,400))
 assert.match(result.slice(0,100),/Victoire/)
 await p.goto(require('url').pathToFileURL(require('path').resolve('tv/lutrin.html')).href)
 await p.click('#b-go')
 await p.waitForSelector('#voile.cache',{state:'attached'})
 assert((await p.locator('#tour').innerText()).includes('tour 1'))
 assert.deepEqual(errors,[])
}finally{await b.close()}})()
