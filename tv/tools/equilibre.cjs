'use strict'

// Génération hors ligne. L'ordre des voisins de la roue est celui du Lutrin.
const roue = ['Feu', 'Pierre', 'Vent', 'Glace', 'Eau', 'Sève']
const pilotes = new Set('CIT DON RES ANT MAR RES122 DON045 RES345 RES212 ANT120 RES079 RES227'.split(' '))
const permis = (a, b) => [2, 3, 4].includes((a - b + 6) % 6)
const six = () => Array(6).fill(0)

// Réseau résiduel entier. Les arcs inverses permettent de revenir sur une
// attribution antérieure. Les groupes de tuiles interchangeables passent en bloc.
function reseau() {
  const g = []
  function noeud() { g.push([]); return g.length - 1 }
  function arc(a, b, capacite, cout) {
    const aller = {a, b, capacite, cout}
    const retour = {a:b, b:a, capacite:0, cout:-cout, inverse:aller}
    aller.inverse = retour
    g[a].push(aller)
    g[b].push(retour)
    return retour
  }
  function remplir(source, fin, reste) {
    while (reste > 0) {
      const dist = Array(g.length).fill(Infinity), via = [], file = [source], enFile = []
      dist[source] = 0
      for (let i = 0; i < file.length; i++) {
        const a = file[i]
        enFile[a] = false
        for (const e of g[a]) {
          if (!e.capacite || dist[e.b] <= dist[a] + e.cout) continue
          dist[e.b] = dist[a] + e.cout
          via[e.b] = e
          if (!enFile[e.b]) { file.push(e.b); enFile[e.b] = true }
        }
      }
      if (!via[fin]) return false
      let q = reste
      for (let i = fin; i !== source; i = via[i].a) q = Math.min(q, via[i].capacite)
      for (let i = fin; i !== source; i = via[i].a) {
        via[i].capacite -= q
        via[i].inverse.capacite += q
      }
      reste -= q
    }
    return true
  }
  return {noeud, arc, remplir}
}

// Pour un signe, la cible est exacte. À nombre de changements égal, minimiser
// les écarts par type via le coût marginal de |6 * effectif - taille du type|.
function affecter(lignes, signe, cible, autre) {
  const {noeud, arc, remplir} = reseau()
  const source = noeud(), fin = noeud(), sorties = roue.map(noeud)
  const groupes = new Map(), types = new Map()
  const resultat = [], libre = cible.slice()
  let total = 0
  for (const [i, l] of lignes.entries()) {
    const initial = l.paire[signe], voisin = autre[i]
    if (!types.has(l.type)) types.set(l.type, {n:0, fixes:six(), places:roue.map(noeud)})
    const type = types.get(l.type)
    type.n++
    if (l.fixe || (signe === 0 && l.fleur)) {
      if (!permis(initial, voisin)) return null
      resultat[i] = initial
      if (--libre[initial] < 0) return null
      type.fixes[initial]++
    } else {
      const cle = JSON.stringify([l.type, initial, voisin])
      if (!groupes.has(cle)) groupes.set(cle, {type, initial, voisin, membres:[], flux:[]})
      groupes.get(cle).membres.push(i)
      total++
    }
  }
  for (const b of groupes.values()) {
    const entree = noeud(), n = b.membres.length
    arc(source, entree, n, 0)
    for (let f = 0; f < 6; f++) if (permis(f, b.voisin))
      b.flux[f] = arc(entree, b.type.places[f], n, f === b.initial ? 0 : 12*lignes.length+1)
  }
  for (let f = 0; f < 6; f++) {
    arc(sorties[f], fin, libre[f], 0)
    for (const {n, fixes, places} of types.values()) {
      const bas = Math.floor(n/6), r = n%6
      // Les coûts sont décalés de 6 pour partir sans arc négatif.
      arc(places[f], sorties[f], Math.max(0, bas-fixes[f]), 0)
      if (r && fixes[f] <= bas) arc(places[f], sorties[f], 1, 12-2*r)
      arc(places[f], sorties[f], n, 12)
    }
  }
  if (!remplir(source, fin, total)) return null
  for (const {membres, flux} of groupes.values()) {
    let i = 0
    flux.forEach((e, f) => {
      for (let j = 0; j < e.capacite; j++) resultat[membres[i++]] = f
    })
  }
  return resultat
}

// Les arrondis supérieurs des deux signes doivent se compléter autant que
// possible. Leur borne de coût est le nombre de faces en excédent au départ.
function objectifs(lignes) {
  const n = lignes.length, bas = Math.floor(n/6), comptes = [six(), six()]
  for (const l of lignes) l.paire.forEach((f, s) => comptes[s][f]++)
  const choix = [], paires = []
  for (let masque = 0; masque < 64; masque++) {
    const v = roue.map((_, i) => bas + ((masque >> i) & 1))
    if (v.reduce((a,b) => a+b) === n) choix.push(v)
  }
  for (const a of choix) for (const b of choix) {
    const tous = a.map((x,i) => x+b[i])
    const ecart = Math.max(...tous)-Math.min(...tous)
    const cibles = [a,b]
    let borne = 0
    for (const s of [0,1]) for (let f = 0; f < 6; f++)
      borne += Math.max(0, comptes[s][f]-cibles[s][f])
    paires.push({cibles, ecart, borne})
  }
  return paires.sort((a,b) => a.ecart-b.ecart || a.borne-b.borne)
}

module.exports = function equilibrer(tuiles) {
  const lignes = tuiles.filter(t => !t.mort).map(t => {
    const paire = [0,1].map(s => roue.indexOf(t.choix[s]))
    if (paire.includes(-1)) throw Error('Faction inconnue pour '+t.id)
    return {t, paire, type:t.info[1], fixe:t.fixe || pilotes.has(t.id), fleur:t.roy >= 0}
  })
  const depart = [0,1].map(s => lignes.map(l => l.paire[s]))
  let meilleur
  for (const {cibles, ecart, borne} of objectifs(lignes)) {
    if (meilleur && (ecart > meilleur.ecart || borne > meilleur.changes)) break
    // Chaque passe conserve la compatibilité avec la face opposée. Essayer
    // les deux ordres, car les positifs des fleurs ne peuvent pas bouger.
    for (const s of [0,1]) {
      const faces = []
      faces[s] = affecter(lignes, s, cibles[s], depart[1-s])
      if (!faces[s]) continue
      faces[1-s] = affecter(lignes, 1-s, cibles[1-s], faces[s])
      if (!faces[1-s]) continue
      let changes = 0, dispersion = 0
      for (const k of [0,1]) {
        const types = new Map()
        faces[k].forEach((f,i) => {
          if (depart[k][i] !== f) changes++
          const type = lignes[i].type
          if (!types.has(type)) types.set(type, six())
          types.get(type)[f]++
        })
        for (const comptes of types.values()) {
          const n = comptes.reduce((a,b) => a+b)
          for (const x of comptes) dispersion += Math.abs(6*x-n)
        }
      }
      if (!meilleur || changes < meilleur.changes ||
          (changes === meilleur.changes && dispersion < meilleur.dispersion))
        meilleur = {faces, changes, dispersion, ecart}
    }
  }
  if (!meilleur) throw Error('Équilibre introuvable avec les pôles verrouillés')
  // Ne modifier les entrées qu’une fois les deux signes validés.
  lignes.forEach(({t, paire},i) => {
    const a = meilleur.faces[0][i], b = meilleur.faces[1][i]
    if (a !== paire[0] || b !== paire[1]) t.choix = [roue[a],roue[b]]
  })
}
