##############################################################################
#
#  PROJEKT:   GeoSand 1.0.3 fuer FreeGEOS
#  DATEI:     geosand.gp  -  Geode-Parameter fuer den GLUE-Linker
#
##############################################################################

name     geosand.app
longname "GeoSand"

# Kennung GSND mit eigener Hersteller-ID 16506 (Programm und Icon)
tokenchars "GSND"
tokenid    16506

type   appl, process, single
class  GSProcessClass
appobj GSApp

heapspace 3000
stack     4000

library geos
library ui
library ansic
library sound

resource AppResource  ui-object
resource Interface    ui-object
# Spielfeld laeuft im UI-Thread; der Prozess-Thread spielt die Klaenge.
resource Content      ui-object
resource ICONRESOURCE ui-object
resource StringsUI    lmem read-only shared
resource LevelData    lmem read-only shared
resource LevelData2   lmem read-only shared
resource DrawCode     code read-only shared

export GSContentClass
export GSFieldClass
