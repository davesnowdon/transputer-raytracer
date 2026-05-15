--{{{  abbreviate runData
[20] INT runData IS grunData : 
 
[3] REAL32 ambient RETYPES [ runData FROM 0 FOR 3 ] : 
 
renderingMode IS runData [3] : 
runPatchSize  IS runData [4] : 
scaleFactor   IS runData [5] : 
 
[3] REAL32 screenOrg RETYPES [ runData FROM  6 FOR 3 ] : 
[3] REAL32 screendX  RETYPES [ runData FROM  9 FOR 3 ] : 
[3] REAL32 screendY  RETYPES [ runData FROM 12 FOR 3 ] : 
[3] REAL32 pinhole   RETYPES [ runData FROM 15 FOR 3 ] : 
--}}} 
--{{{  abbreviate tree 
[ treeSize] INT    tree  RETYPES cleanTree : 
 
[ treeSize] REAL32 ftree RETYPES tree : 
 
INT freeNode : 
--}}} 
--{{{  abbreviate world 
[sizeWorld] INT worldModel IS gworldModel : 
[sizeWorld] REAL32 fworld RETYPES worldModel : -- for floating point access 
 
INT world.p :  -- pointer used during construction of model 
--}}} 
--{{{  abbreviate lights 
[sizeLights] INT lights IS glights : 
[sizeLights] REAL32 flights RETYPES lights : 
 
INT light.p :  -- pointer used during construction of model 
 
--}}} 
--{{{  abbreviate sub-pixel grid 
[gridSize ][gridSize] INT samples IS gsamples : 
[gridSize * gridSize] INT rawSamples RETYPES samples : 
 
[32][32] BYTE colours IS gcolours : 
--}}} 
