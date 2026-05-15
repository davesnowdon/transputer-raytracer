VAL buff.size IS 1024 :

-- flashing lights declarations
INT mem.error :
[4]BYTE V.STORE :

PLACE mem.error AT #1FFFFFFF :
PLACE V.STORE   AT #20000000 :
clear.error IS V.STORE[2]  :
BOOL lights.on :

#INCLUDE "common_defs.inc"
VAL patchsize   IS 32 :

[4][2][2] INT dither :
INT image.pointer, image.index :

