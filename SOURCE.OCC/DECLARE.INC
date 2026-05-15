--{{{  run data for frame 
 
-- 
-- run data is a vector of 
-- 
--  runData [0] ->  ambient R 
--           1      ambient G 
--           2      ambient B 
--           3      rendering mode  -- m.adaptive / m.dumb / m.stochastic 
--           4      patch size 
--           5      scale factor    -- 1 2 or 4 
--           6      screenOrg x 
--           7                y 
--           8                z 
--           9      screen  dxX 
--           10             dyX 
--           11             dzX 
--           12     screen  dxY 
--           13             dyY 
--           14             dzY 
--           15     pinhole  x 
--           16     pinhole  y 
--           17     pinhole  z 
-- 
 
[20] INT grunData : 
 
-- declare tree 
 
[maxNodes][nodeSize] INT cleanTree :    -- for 5 this is 5 kbytes 
 
-- declare world model 
 
[sizeWorld] INT    gworldModel : 

-- declare lights list 
 
[sizeLights] INT glights : 

-- declare sub-pixel grid 
[gridSize][gridSize]  INT gsamples : 
 
[32][32] BYTE gcolours : -- these are the AREA-AVERAGED colours 
                         -- returned to the grafix cards, 
                         -- not the point samples

-- declare texture mapping descriptor storage

[max.tex.maps][texture.size] INT texmaps:

 
