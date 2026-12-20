"""Reconstruction de la collection de héros à partir des FBX déjà exportés."""
from pathlib import Path
import runpy
import unreal

scripts = Path(__file__).resolve().parent
for script in ("mz_tenues.py", "mz_visee.py"):
    runpy.run_path(str(scripts / script))
unreal.log("COLLECTION_OK")
