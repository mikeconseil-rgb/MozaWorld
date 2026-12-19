// Depuis la racine. Contrôle sans écriture ni dépendances tierces.
const {execFileSync}=require('node:child_process')
for(const script of ['tv/tools/peuples.cjs','tv/tools/lutrin-zones.js','unreal/Pilote12/outils/factions-pilote.js',
 'unreal/Pilote12/outils/controle-parcelles.cjs','unreal/Pilote12/outils/exporter-lutrin.js','tv/tools/chroniques.js',
 'tv/tools/test-factions.cjs','tv/tools/test-coherence.cjs','tv/tools/audit-zones.cjs','tv/tools/test-regles-lutrin.cjs']){
  execFileSync(process.execPath,[script,'--check'],{stdio:'inherit'})
}
