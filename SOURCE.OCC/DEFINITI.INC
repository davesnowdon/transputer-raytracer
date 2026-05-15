  -- ****** DEFINITIONS.INC *******

  --  all the defs from the renderer
  VAL buff.size IS 3600 :

  #INCLUDE "common_defs.inc"

  --  constants
  VAL sync          IS BYTE 0 :
  VAL patch.full    IS 0 :
  VAL patch.crushed IS 1 :
  VAL running       IS 0 :
  VAL coordsgone    IS 1 :
  VAL restart       IS 2 :
  INT memory.left:

