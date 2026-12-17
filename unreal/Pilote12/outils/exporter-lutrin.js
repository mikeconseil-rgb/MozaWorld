/* Export déterministe des mondes web du lutrin vers Unreal.
   node unreal/Pilote12/outils/exporter-lutrin.js          (écrit les JSON)
   node unreal/Pilote12/outils/exporter-lutrin.js --check  (contrôle sans écrire)
   La banque web et les fiches de zone font foi. Un monde invalide bloque l'export. */
'use strict';
const fs = require('fs'), path = require('path');
const RAC = path.resolve(__dirname, '../../..');
const DEST = path.join(RAC, 'unreal/Pilote12/Donnees/lutrin');
const CHECK = process.argv.includes('--check');
global.window = {};
require(path.join(RAC, 'tv/lutrin/zones.js'));
const ZI = window.LUTRIN_ZONES;
const BANQUE = new Function(fs.readFileSync(path.join(RAC, 'tv/src/mondes-banque.js'), 'utf8') + ';return MONDES_BANQUE')();
const ROUE = ['Feu', 'Pierre', 'Vent', 'Glace', 'Eau', 'Sève'];
const FAC = new Set([...ROUE, 'Ombre']);
const h = s => { let x = 0; for (const ch of s) x = (x * 31 + ch.charCodeAt(0)) >>> 0; return x; };
function distSeg(p, a, b) {
  const dx = b[0] - a[0], dy = b[1] - a[1], L = dx * dx + dy * dy || 1;
  const t = Math.max(0, Math.min(1, ((p[0] - a[0]) * dx + (p[1] - a[1]) * dy) / L));
  return Math.hypot(p[0] - a[0] - t * dx, p[1] - a[1] - t * dy);
}
const fail = (id, msg) => { throw new Error(id + ' : ' + msg); };
const sorties = new Map();
for (const b of BANQUE) {
  window.MONDE_GEN = null;
  const f = path.join(RAC, 'tv/mondes', b.id + '.js');
  new Function('window', fs.readFileSync(f, 'utf8'))(window);
  const M = window.MONDE_GEN;
  if (!M || M.id !== b.id || !Array.isArray(M.tuiles) || !M.tuiles.length) fail(b.id, 'source absente ou incohérente');
  const T = M.tuiles.map((d, i) => {
    const p = d.p;
    if (!Array.isArray(p) || p.length < 3 || p.some(q => q.length !== 2 || !q.every(Number.isFinite))) fail(b.id, 'polygone invalide : ' + d.id);
    let x = 0, y = 0;
    p.forEach(q => { x += q[0]; y += q[1]; });
    const c = [x / p.length, y / p.length];
    let r = 1e9;
    for (let k = 0; k < p.length; k++) r = Math.min(r, distSeg(c, p[k], p[(k + 1) % p.length]));
    const inf = (ZI[d.id] || ZI[d.id.replace(/\d+$/, '')] || ['Zone', d.m || 'RES', '', '']).slice();
    const plus = FAC.has(inf[3]) && inf[3] !== 'Ombre' ? inf[3] : ROUE[h(d.id) % 6];
    const moins = FAC.has(inf[4]) && inf[4] !== plus ? inf[4] : ROUE[(ROUE.indexOf(plus) + 3) % 6];
    return { i, id: d.id, p, c, r, v: new Set(), roy: d.r === undefined ? -1 : d.r, mort: !!d.m, inf, plus, moins };
  });
  // Depuis le 13 déc., plus de conversion arbitraire de la forme d'une tuile en bâtiment.
  // La fleur doit réellement contenir ses trois types et une seule faction du pôle +.
  const fleurs = new Map();
  for (const t of T) if (t.roy >= 0 && !t.mort) {
    if (!fleurs.has(t.roy)) fleurs.set(t.roy, []);
    fleurs.get(t.roy).push(t);
  }
  const factions = [...fleurs].sort(([a], [b]) => a - b).map(([roy, F]) => {
    if (new Set(F.map(t => t.plus)).size !== 1) fail(b.id, 'fleur ' + roy + ' de factions mélangées');
    for (const ty of ['CIT', 'ANT', 'DON']) if (!F.some(t => t.inf[1] === ty)) fail(b.id, 'fleur ' + roy + ' sans ' + ty);
    return { roy, faction: F[0].plus };
  });
  if (factions.length !== 5 || new Set(factions.map(f => f.faction)).size !== 5) fail(b.id, 'les cinq fleurs doivent avoir cinq factions différentes');
  if (b.facs && (b.facs.length !== factions.length || b.facs.some(f => !factions.some(x => x.faction === f)))) fail(b.id, 'factions incohérentes avec la banque');
  const key = q => Math.round(q[0]) + ',' + Math.round(q[1]), E = new Map();
  T.forEach(t => {
    for (let k = 0; k < t.p.length; k++) {
      const a = key(t.p[k]), c = key(t.p[(k + 1) % t.p.length]);
      if (a === c) continue;
      const e = a < c ? a + '|' + c : c + '|' + a;
      if (!E.has(e)) E.set(e, []);
      E.get(e).push(t.i);
    }
  });
  // Plusieurs côtés peuvent être partagés par les mêmes deux polygones : une seule voisine logique.
  for (const l of E.values()) if (l.length === 2 && l[0] !== l[1]) {
    T[l[0]].v.add(l[1]); T[l[1]].v.add(l[0]);
  }
  const r1 = v => Math.round(v * 10) / 10;
  sorties.set(M.id + '.json', JSON.stringify({
    id: M.id, rosace: M.rosace, fleurs: M.fleurs, factions,
    tuiles: T.map(t => ({ id: t.id, nom: t.inf[0], type: t.inf[1], biome: t.inf[2] || '',
      plus: t.plus, moins: t.moins, roy: t.roy, mort: t.mort, c: t.c.map(r1), r: r1(t.r),
      p: t.p.map(q => q.map(r1)), v: [...t.v].sort((a, b) => a - b) }))
  }));
}
sorties.set('mondes.json', JSON.stringify({ mondes: BANQUE.map(b => b.id) }));
if (!CHECK) fs.mkdirSync(DEST, { recursive: true });
// Ce dossier est réservé aux JSON générés. Les mondes retirés de la banque ne doivent
// plus circuler comme s'ils étaient jouables. Ne retirer que les noms de monde générés.
const obsoletes = fs.existsSync(DEST) ? fs.readdirSync(DEST).filter(n => /^m-[a-z0-9]+-\d+\.json$/.test(n) && !sorties.has(n)) : [];
if (CHECK && obsoletes.length) fail('mondes.json', 'exports obsolètes : ' + obsoletes.join(', '));
for (const [name, contenu] of sorties) {
  const cible = path.join(DEST, name);
  if (CHECK) {
    if (!fs.existsSync(cible) || fs.readFileSync(cible, 'utf8') !== contenu) fail(name, 'export périmé ; relancer exporter-lutrin.js');
  } else fs.writeFileSync(cible, contenu);
}
if (!CHECK) for (const n of obsoletes) fs.unlinkSync(path.join(DEST, n));
console.log('Lutrin : ' + BANQUE.length + ' mondes ' + (CHECK ? 'vérifiés' : 'exportés') + '.');
