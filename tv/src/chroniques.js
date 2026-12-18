// Fiche commune au Lutrin et à la carte d'exploration.
window.mzAjouterChronique=function(cadre,id,niveau){
  const fiche=window.MZ_CHRONIQUES?.[id];
  if(!fiche)return;
  const bouton=document.createElement('button');
  bouton.type='button';bouton.textContent='Chronique';
  bouton.style.cssText='pointer-events:auto;cursor:pointer;background:#241a18;border:1px solid #9f7b42;color:#f7dca2;border-radius:.4em;padding:.2em .55em;font:inherit';
  bouton.onclick=e=>{
    e.stopPropagation();
    const d=document.createElement('dialog');
    d.setAttribute('aria-label',fiche.nom);
    d.style.cssText='width:min(38rem,85vw);max-height:72vh;overflow:auto;overscroll-behavior:contain;touch-action:pan-y;background:#181615;color:#f1e5cd;border:1px solid #ad8955;padding:1.4rem;font:1.1rem/1.55 Georgia,serif;white-space:pre-line';
    const ajouter=(tag,texte)=>{const el=document.createElement(tag);el.textContent=texte;d.appendChild(el);return el};
    const fermer=ajouter('button','Fermer');
    fermer.style.cssText=bouton.style.cssText+';float:right';fermer.onclick=()=>d.close();
    ajouter('h2',fiche.nom);
    ajouter('strong',fiche.paliers[niveau<=-6?0:niveau<0?1:niveau===0?2:niveau<6?3:4]).style.color='#eac483';
    ajouter('p',fiche.recit);
    d.addEventListener('close',()=>d.remove(),{once:true});
    d.addEventListener('keydown',ev=>ev.stopPropagation());
    document.body.appendChild(d);d.showModal();
  };
  if(cadre.classList.contains('quoi')){bouton.style.marginRight='.5em';cadre.prepend(bouton)}
  else cadre.appendChild(bouton);
};
