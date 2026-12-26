#!/bin/sh
set -e
# Assemble src/* en une seule page index.html (ouvrable dans le navigateur de la télé).
cd "$(dirname "$0")"
node tools/chroniques.js || exit 1
{ echo '<!doctype html><html lang="fr"><head><meta charset="utf-8">'
  cat src/head.html
  # 2.27.1 : Three.js servi depuis le dépôt (le CDN peut tomber ou être bloqué sur la Xbox), CDN en secours seulement
  echo '<script src="android/assets/three.min.js"></script>'
  echo '<script>window.THREE||document.write('"'"'<script src="https://cdnjs.cloudflare.com/ajax/libs/three.js/r128/three.min.js"><\/script>'"'"')</script>'
  # 2.27.1 : une erreur au démarrage s'affiche sous le titre au lieu de laisser la page muette
  echo '<script>addEventListener("error",function(e){if(/Nouvel essai/.test(e.message||""))return;var v=document.getElementById("seuil-ver");if(v&&!window.MZ)v.textContent="Erreur au démarrage : "+(e.message||e)+" (rechargez la page)"})</script>'
  # 2.48 : le monde généré choisi à la nouvelle partie (tv/mondes/<id>.js) se charge avant le jeu
  echo '<script>try{var mzM=localStorage.getItem("mz-monde");if(mzM&&/^[a-z0-9-]+$/.test(mzM))document.write("<script src=\"mondes/"+mzM+".js\"><\/script>")}catch(e){}</script>'
  echo '<script>'
  # Pôles des zones intégrés à la page pour rester disponibles hors connexion.
  cat lutrin/zones.js lutrin/equilibre.js src/chroniques-donnees.js src/chroniques.js
  cat src/carte.js src/zones-fiches.js src/mondes-banque.js src/mondes.js src/core.js src/maelle.js src/zones1.js src/falardeau-lieux.js src/zones2.js src/zones3.js src/zonesplus.js src/poles-decor.js src/sol.js src/lieux.js src/tables.js src/mutations.js src/styles.js src/ciels.js src/ecrin.js src/manette.js src/xbox.js src/fluidite.js src/heros.js src/bandeau.js src/sauvegardes.js src/poussiere.js src/musique.js src/musique-sym.js src/scenarios.js src/scenarios-zones.js src/main.js src/parcours-lave.js src/arnaud.js src/arrivee.js src/inscriptions-donnees.js src/quetes-donnees.js src/inscriptions.js src/quetes.js src/epure.js src/monde-anime.js src/factions.js src/minicarte.js src/remparts.js src/memoire.js src/voile.js src/carnet.js src/carnet-menu.js src/tactile.js src/portrait.js src/lutrin-pont.js
  echo '</script></body></html>'; } > index.html
wc -c index.html
# Refuser une livraison avec des modes désynchronisés.
(cd .. && node tv/tools/coherence.cjs)
