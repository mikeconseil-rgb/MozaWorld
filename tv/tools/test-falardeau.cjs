// node tv/tools/test-falardeau.cjs — géométrie Three.js et logique de CIT, sans GPU.
'use strict'
const assert=require('node:assert/strict'),fs=require('node:fs'),path=require('node:path')
const THREE=require('../android/assets/three.min.js')
const lire=f=>fs.readFileSync(path.resolve(__dirname,'../src',f+'.js'),'utf8')
const core=lire('core'),main=lire('main')
function extrait(s,a,b){
  const i=s.indexOf(a),j=s.indexOf(b,i)
  assert(i>=0&&j>i,a)
  return s.slice(i,j)
}
function construire(leger,stock){
  const document={createElement:()=>({style:{},querySelector:()=>({})}),body:{appendChild(){}}}
  const localStorage={getItem:k=>stock[k]??null,setItem:(k,v)=>stock[k]=v}
  const code=[
    lire('carte'),extrait(core,"'use strict'",'const canvas='),
    `const scene=new THREE.Scene(),camera=new THREE.PerspectiveCamera(),halo=null,skyU={},atmo=x=>x
    scene.fog=new THREE.FogExp2(0xffffff,.0042)
    let mode='monde',toastT=0
    const P={x:0,y:0,z:0,yaw:0},window={MZ:{P,get mode(){return mode}}},MZ=window.MZ,toast=()=>{}`,
    extrait(core,'const dummy=', 'const halo='),
    extrait(core,'function points(', '/* Bordures Girih'),
    extrait(main,'function stand(', '/* 2.42.2'),
    extrait(main,'const camP=', 'function camMue('),'window.camGo=camGo;',
    lire('maelle'),lire('zones1'),lire('falardeau-lieux'),
    `CIT.build()
    // Garder l'origine de la grille complète et ne calculer que les sommets proches de la scène.
    for(let j=0;j<GH;j++)for(let i=0;i<GW;i++){
      const x=X0+i*CELL,z=Z0+j*CELL,k=j*GW+i
      if(Math.abs(x)>250||Math.abs(z)>250)continue
      tP[k*3]=x;tP[k*3+2]=z;tn1[k]=N1(x,z);tn2[k]=N2(x,z);tn3[k]=N3(x,z)
      tEf[k]=1;CIT.verts.push(k)
    }
    let t=0
    return {P,CIT,stand,ground,scene,camera,solids,
      niveau(lv){
        CIT.lv=lv;terrain=null;rebuild(CIT)
        terrain={material:new THREE.MeshStandardMaterial({vertexColors:true})}
        CIT.update(lv)
      },
      jeu(on){mode=on?'monde':'menu'},avance(n,dt=.05){for(let i=0;i<n;i++){
        CIT.tick(t+=dt,dt)
        window.camGo(P.x,P.y+3,P.z-5,P.x,P.y+1,P.z,dt,8)
      }}}`
  ].join('\n')
  return Function('THREE','document','localStorage','navigator','location',code)(THREE,document,localStorage,{userAgent:''},{search:leger?'?leger=1':''})
}
if(require.main!==module)module.exports=construire
else for(const leger of [false,true]){
  const stock={}
  const {P,CIT,stand,ground,scene,camera,niveau,jeu,avance}=construire(leger,stock)
  const eau=scene.getObjectByName('CIT-source'),ciel=scene.getObjectByName('CIT-ciel-bain')
  const maelle=scene.getObjectByName('CIT-Maelle-bain'),bois=scene.getObjectByName('CIT-terrasse')
  const camp=scene.getObjectByName('CIT-Maelle-ruines')
  for(const nom of ['Maelle-visage','Maelle-regard']){
    assert.equal(camp.getObjectByName(nom).geometry,maelle.getObjectByName(nom).geometry)
  }
  for(const perso of [maelle,camp])perso.traverse(({name,geometry:g})=>{
    for(const attr of Object.values(g.attributes))assert(attr.array.every(Number.isFinite),name)
    assert(g.index.array.every(i=>i<g.attributes.position.count),name)
  })
  const modele=maelle.getObjectByName('Maelle-visage').geometry
  assert(modele.attributes.uv.array.some(x=>x>1))
  assert(modele.attributes.auRepos.array.some(x=>Math.abs(x)>.002))
  const perso={uniforms:{},vertexShader:THREE.ShaderLib.standard.vertexShader,fragmentShader:THREE.ShaderLib.standard.fragmentShader}
  maelle.material.onBeforeCompile(perso)
  const {detente,inverseTete}=perso.uniforms
  assert(perso.vertexShader.includes('auRepos*detente')&&perso.fragmentShader.includes('vFibre'))
  const portrait=fs.readFileSync(path.join(__dirname,'../img/zones/portraits/CIT-maelle-source.webp'))
  assert.equal(portrait.toString('ascii',8,12),'WEBP')
  const [x,z]=CIT.source,livre=CIT.lieuxLivre,pont=livre.L.find(l=>l.id==='pont')
  const poser=(a,b,y=ground(a,b))=>Object.assign(P,{x:a,z:b,y})
  const direction=()=>camera.getWorldDirection(new THREE.Vector3())
  const sh={uniforms:{},vertexShader:THREE.ShaderLib.standard.vertexShader,fragmentShader:THREE.ShaderLib.standard.fragmentShader}
  for(const lv of [-7,-5,-4,-1,0,1,7]){
    niveau(lv);poser(x,z);avance(2)
    assert.equal(maelle.visible,lv>-5)
    assert.equal(CIT.auBain(),false)
    assert(Number.isFinite(eau.position.y))
    assert(Math.abs(eau.position.y-P.y-(lv<=-5?.12:lv>=-2?.76:.12+.64*7/27))<.001)
    const {x:a,z:b}=bois.position
    assert(Math.abs(stand(a,b,ground(a,b)).g-bois.position.y-.11)<.001)
    for(const l of livre.L.filter(q=>q.m)){
      assert(Number.isFinite(l.py))
      assert(!stand(l.px,l.pz,l.py).blocked,l.id)
    }
  }
  eau.material.onBeforeCompile(sh)
  assert(sh.vertexShader.includes('transformed.y+=w.x')&&sh.fragmentShader.includes('eTout('))
  for(const src of [sh.vertexShader,sh.fragmentShader,ciel.material.fragmentShader]){
    for(const [,a,b] of src.matchAll(/smoothstep\(\s*(-?[\d.]+)\s*,\s*(-?[\d.]+)\s*,/g))assert(+a<+b)
  }
  niveau(-5);poser(x,z);avance(65)
  assert(!CIT.auBain()&&!ciel.visible&&!maelle.visible)
  assert.equal(sh.uniforms.uR.value,0)
  const bloque=()=>stand(pont.x,pont.z,pont.y+1.92).blocked
  assert(!bloque())
  niveau(-4);poser(x,z);jeu(false);avance(300)
  assert(!CIT.auBain()&&!livre.etat.source)
  jeu(true);avance(105)
  assert(CIT.auBain()&&maelle.visible&&!camp.visible&&ciel.visible)
  assert(Math.abs(Math.hypot(maelle.position.x-x,maelle.position.z-z)-1.12)<.03)
  assert(direction().dot(maelle.position.clone().add(new THREE.Vector3(0,.36,0)).sub(camera.position).normalize())>.98)
  assert(!livre.etat.source)
  assert(detente.value<.15)
  const teteBain=maelle.getObjectByName('Maelle-visage')
  const rotation=new THREE.Matrix3().setFromMatrix4(teteBain.matrix)
  rotation.multiply(inverseTete.value).elements.forEach((v,i)=>assert(Math.abs(v-(i%4===0?1:0))<1e-5))
  avance(182)
  assert(detente.value>.90&&detente.value<=1)
  assert(direction().y>.8&&direction().y<.95)
  assert(livre.etat.source)
  poser(x+5,z);avance(70)
  assert(!CIT.auBain()&&!ciel.visible)
  assert(direction().y<0)
  niveau(0);avance(30);assert(bloque())
  for(const l of livre.L.filter(q=>q.m)){
    poser(l.px,l.pz,l.py);avance(36)
    assert(livre.etat[l.id],l.id)
    if(l===pont){avance(95);assert(!bloque())}
  }
  const tete=camp.getObjectByName('Maelle-visage'),visage=maelle.getObjectByName('Maelle-visage').geometry
  poser(x+46,z);avance(3)
  assert(camp.visible&&tete.geometry.index.count<visage.index.count)
  assert(detente.value>.8)
  assert(tete.geometry.attributes.position.array.every(Number.isFinite))
  for(const r of [1,5.4])for(let i=0;i<8;i++){
    poser(x,z);avance(2)
    poser(camp.position.x+r*Math.cos(i*Math.PI/4),camp.position.z+r*Math.sin(i*Math.PI/4))
    avance(3);assert(camp.visible&&!maelle.visible)
    assert.equal(tete.geometry,visage)
    if(r===1)assert(detente.value<.15)
  }
  assert.equal(livre.nb(),7)
  assert.equal(Object.keys(JSON.parse(stock['mz-cit-lieux'])).length,7)
  poser(pont.px,pont.pz,pont.py);avance(55);assert(!bloque())
  console.log('Falardeau OK —',leger?'maille 6,6 m':'maille 4,2 m')
}
