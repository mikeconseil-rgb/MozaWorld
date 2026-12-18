// Les deux modes web lisent un même extrait versionné du pilote.
'use strict';
const fs=require('node:fs'),path=require('node:path');
const base=path.resolve(__dirname,'../../unreal/Pilote12/Donnees');
const lire=f=>JSON.parse(fs.readFileSync(path.join(base,f),'utf8'));
const ajouts=lire('chroniques.json'),catalogue={};
for(const z of lire('zones.json').zones){
  const {recit,paliers}=ajouts[z.id]||z;
  if(!recit?.trim()||paliers?.length!==5||paliers.some(t=>!t.trim())||catalogue[z.id])throw Error('Chronique invalide '+z.id);
  catalogue[z.id]={nom:z.nom,recit,paliers};
}
if(Object.keys(catalogue).length!==12)throw Error('Douze chroniques attendues');
const cible=path.resolve(__dirname,'../src/chroniques-donnees.js');
const contenu='// Généré par tv/tools/chroniques.js\nwindow.MZ_CHRONIQUES='+JSON.stringify(catalogue).replaceAll('<','\\u003c')+';\n';
if(process.argv.includes('--check')){
  if(fs.readFileSync(cible,'utf8').replace(/\r\n/g,'\n')!==contenu)throw Error('Relancer node tv/tools/chroniques.js');
}else fs.writeFileSync(cible,contenu);
console.log('12 chroniques et 60 textes de palier');
