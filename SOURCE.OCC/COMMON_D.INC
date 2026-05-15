-- Common definitions for GfxInterface and renderer code
-- Created by Dave Snowdon 1/12/89
-- Change history:
--   new primitives added by Dave Snowdon 2/12/89
--   texture map primitive added 6/12/89 by G Churchouse
--   cone primitive added 25/1/90 by Dave Snowdon
--   quadric primitive added 30/1/90 by Dave Snowdon
--   heavy modification of box primitive 11/2/90
--     (more efficient, yet resticted to a cuboid)

-- commands protocol

VAL c.render  IS 1 :  -- render; x0; y0
VAL c.object  IS 2 :  -- object; size; [ size ]
VAL c.light   IS 3 :  -- light;  size; [ size ]
VAL c.patch   IS 4 :  -- patch;  x; y; patchSize; [ patchSize][patchSize]
VAL c.runData IS 5 :  -- ambient light, rendering mode, screen pos etc.
VAL c.message IS 6 :  -- message; size; [ words ]
VAL c.stop    IS 9 :

--****************************************************

VAL c.texture IS 10 :  -- mapping ; size ;[ size ]
 
VAL c.image.data IS 11 :  -- image.data; size ; [size]
VAL c.image.info IS 12 :  -- image.info; size ; [size]
VAL c.image.clear IS 13:  -- image.clear
 
--****************************************************

-- patch flags
VAL patch.full IS 0 :
VAL patch.crush IS 1 :

-- rendering modes
VAL m.adaptive   IS 0 :
VAL m.stochastic IS 1 :
VAL m.dumb       IS 2 :
VAL m.test       IS 3 :

-- tree structure
-- tree maintenance fields

VAL nil       IS -1 :

VAL n.reflect IS 0 :        -- point to children
VAL n.refract IS 1 :
VAL n.next    IS 2 :        -- maintain linked list of leaf nodes
VAL n.type    IS 3 :        -- reflected, refracted or primary ray

-- Valid ray types for n.type slot

VAL rt.root IS 0 :   -- only first ray is of this type
VAL rt.spec IS 1 :   -- reflected ray
VAL rt.frac IS 2 :   -- transmitted ray

-- surface intersection fields

VAL n.objptr  IS 4 :        -- pointer into world model for intersect

VAL n.sectx   IS 5 :        -- point of intersection
VAL n.secty   IS 6 :
VAL n.sectz   IS 7 :

VAL n.normx   IS 8 :        -- surface normal at point of intersection
VAL n.normy   IS 9 :
VAL n.normz   IS 10 :

VAL n.t       IS 11 :       -- distance parameter 't' of intersection

-- ray start / direction fields
VAL n.startx  IS 12 :       -- ray origin
VAL n.starty  IS 13 :
VAL n.startz  IS 14 :

VAL n.dx      IS 15 :       -- ray direction
VAL n.dy      IS 16 :
VAL n.dz      IS 17 :

-- shade fields
VAL n.red   IS 18 :
VAL n.green IS 19 :
VAL n.blue  IS 20 :

VAL nodeSize IS n.blue + 1 :

-- size of tree
VAL maxDepth IS 6 :
VAL maxNodes IS 4 + (2 << maxDepth) :  -- traverse tree 5 deep max,
                                       -- PLUS 4 for good measure
VAL treeSize  IS nodeSize * maxNodes : -- shadow generation

-- new world model

-- object types
VAL o.sphere     IS 0  :
VAL o.xyplane    IS 1  :
VAL o.xzplane    IS 2  :
VAL o.yzplane    IS 3  :
VAL o.plane      IS 4  :
VAL o.multiplane IS 5  :
VAL o.cone       IS 6  : -- **** to be implemented by Dave Snowdon ****
VAL o.cylinder   IS 7  : -- **** to be implemented by Dave Snowdon ****
VAL o.ellipsoid  IS 8  :
VAL o.quadric    IS 9  : -- general quadric, hell to compute

-- **** Dave's new primitives ****
VAL o.ring       IS 10 :
VAL o.triangle   IS 11 :
VAL o.box        IS 12 : -- parallelpiped

-- fields common to all object classes
VAL x.axis     IS  0 :
VAL y.axis     IS  1 :
VAL z.axis     IS  2 :

-- the attribute word contains gross attributes of the object as
-- bits. The relevant words in the object descriptor expand upon these

VAL a.spec     IS #01 :  -- use lambert / use phong and reflect
VAL a.frac     IS #02 :  -- refract on surface
VAL a.bound0   IS #04 :  -- bounded in 1 dimension
VAL a.bound1   IS #08 :  -- bounded in 2 dimension
VAL a.bump     IS #20 :  -- bump map ?

--********************************************
VAL a.tex         IS #10 : -- texture map
VAL a.tex.alias.1 IS #40 : -- antialias images
VAL a.tex.alias.2 IS #80 :
--********************************************

VAL o.type     IS  0 : -- type field of all objects
VAL o.attr     IS  1 : -- attribute field of all object

VAL o.kdR      IS  2 :  -- coeffs of diffuse reflection R G B
VAL o.kdG      IS  3 :
VAL o.kdB      IS  4 :

VAL o.ks       IS  5 :  -- coeff of specular reflection ( for reflections)

VAL o.kg       IS  6 :  -- coeff of gloss for phong shading
VAL o.xmitR    IS  7 :  -- coeffs of transmission R G B
VAL o.xmitG    IS  8 :
VAL o.xmitB    IS  9 :

VAL o.power    IS 10 :  -- power for phong shading
VAL o.refix    IS 11 :  -- refractive index (relative)
VAL o.map      IS 12 :  -- **** texture map to use

VAL o.specific IS 13 :

-- sphere record
VAL first      IS o.specific :

VAL s.rad      IS  first + 0 :
VAL s.x        IS  first + 1 :
VAL s.y        IS  first + 2 :
VAL s.z        IS  first + 3 :

VAL s.size     IS  first + 4 :

--{{{  plane record
VAL first      IS o.specific :

VAL p.axis     IS first + 0 : -- is axis x y or z ?
VAL p.x        IS first + 1 : -- offset from x  -- or y or z
VAL p.y        IS first + 2 : -- offset from x  -- or y or z
VAL p.z        IS first + 3 : -- offset from x  -- or y or z
VAL p.sizex    IS first + 4 : -- offset from y  -- bounding
VAL p.sizey    IS first + 5 : -- offset from y  -- bounding
VAL p.sizez    IS first + 6 : -- offset from z  -- bounding value

VAL p.size     IS first + 7 :

-- multiplane record
VAL first         IS o.specific :

VAL mp.px         IS first + 0 :
VAL mp.py         IS first + 1 :
VAL mp.pz         IS first + 2 :
VAL mp.equa       IS first + 3 : -- a,b,c,d values of
VAL mp.equb       IS first + 4 : -- plane equation
VAL mp.equc       IS first + 5 : -- ax + by + cz = d
VAL mp.equd       IS first + 6 :
VAL mp.normx      IS first + 7 : -- normal of plane
VAL mp.normy      IS first + 8 :
VAL mp.normz      IS first + 9 :
VAL mp.sizex      IS first + 10 : -- offset from y  -- bounding
VAL mp.sizey      IS first + 11 : -- offset from y  -- bounding
VAL mp.sizez      IS first + 12 : -- offset from z  -- bounding value

VAL mp.size       IS first + 13 :


-- **** bounding sphere parameters
-- **** (common to all of Dave's new primitives)
-- **** put bounding sphere paramters here so we can use
-- **** same sphere intersection routine to check for
-- **** all intersections with bounding spheres

VAL bs.rad        IS o.specific + 0  : -- radius
VAL bs.x          IS o.specific + 1  : -- coords of centre of bpunding sphere
VAL bs.y          IS o.specific + 2  :
VAL bs.z          IS o.specific + 3  :

-- **** Ring record
VAL first         IS o.specific + 4 :
VAL rg.px         IS first + 0  : -- coords of centre of ring
VAL rg.py         IS first + 1  :
VAL rg.pz         IS first + 2  :
VAL rg.equa       IS first + 3  : -- a,b,c & d values of
VAL rg.equb       IS first + 4  : -- plane equation
VAL rg.equc       IS first + 5  : -- ax + by + cz = d
VAL rg.equd       IS first + 6  :
VAL rg.normx      IS first + 7  : -- normal of plane
VAL rg.normy      IS first + 8  : -- containing ring
VAL rg.normz      IS first + 9  :
VAL rg.ir         IS first + 10 : -- inner radius of ring
VAL rg.or         IS first + 11 : -- outer radius of ring
VAL rg.size       IS first + 12 : -- size of ring record

-- **** Triangle record
VAL first         IS o.specific + 4 :
VAL tr.x          IS first + 0  : -- coords of 1st vertex
VAL tr.y          IS first + 1  :
VAL tr.z          IS first + 2  :
VAL tr.vect1x     IS first + 3  : -- vector defining 2nd vertex
VAL tr.vect1y     IS first + 4  : -- relative to 1st vertex
VAL tr.vect1z     IS first + 5  :
VAL tr.vect2x     IS first + 6  : -- vector defining 3rd vertex
VAL tr.vect2y     IS first + 7  : -- relative to 1st vertex
VAL tr.vect2z     IS first + 8  :
VAL tr.equa       IS first + 9  : -- a,b,c & d values of
VAL tr.equb       IS first + 10 : -- plane equation
VAL tr.equc       IS first + 11 : -- ax + by + cz = d
VAL tr.equd       IS first + 12 :
VAL tr.normx      IS first + 13 : -- normal of plane
VAL tr.normy      IS first + 14 : -- containing ring
VAL tr.normz      IS first + 15 :
VAL tr.size       IS first + 16 :

-- **** Box record
-- **** new box much more compact (reduced from 45 fields to 10) 11/2/90
VAL first         IS o.specific + 4 :
VAL bx.x          IS first + 0  :
VAL bx.y          IS first + 1  :
VAL bx.z          IS first + 2  :
VAL bx.hwidth     IS first + 3  : -- half width
VAL bx.hheight    IS first + 4  : -- half height
VAL bx.hdepth     IS first + 5  : -- half depth
VAL bx.rot.sin.x  IS first + 6  : -- sin of angle of rotation about x
VAL bx.rot.sin.y  IS first + 7  : -- sin of angle of rotation about y
VAL bx.rot.sin.z  IS first + 8  : -- sin of angle of rotation about z
VAL bx.rot.cos.x  IS first + 9  : -- cos of angle of rotation about x
VAL bx.rot.cos.y  IS first + 10 : -- cos of angle of rotation about y
VAL bx.rot.cos.z  IS first + 11 : -- cos of angle of rotation about z
VAL bx.size       IS first + 12 :

-- **** cylinder primitive
VAL first         IS o.specific + 4 :
VAL cy.x          IS first + 0  :
VAL cy.y          IS first + 1  :
VAL cy.z          IS first + 2  :
VAL cy.vectx      IS first + 3  :
VAL cy.vecty      IS first + 4  :
VAL cy.vectz      IS first + 5  :
VAL cy.rad        IS first + 6  :
VAL cy.size       IS first + 7  :

-- **** cone primitive
VAL first         IS o.specific + 4 :
VAL co.x          IS first + 0  :
VAL co.y          IS first + 1  :
VAL co.z          IS first + 2  :
VAL co.grad       IS first + 3  : -- gradient of line defining side of cone
VAL co.height     IS first + 4  : -- height of cone
VAL co.rot.sin.x  IS first + 5  : -- sin of angle of rotation about x
VAL co.rot.sin.z  IS first + 6  : -- sin of angle of rotation about z
VAL co.rot.cos.x  IS first + 7  : -- cos of angle of rotation about x
VAL co.rot.cos.z  IS first + 8  : -- cos of angle of rotation about z
VAL co.size       IS first + 9  :

-- **** quadric primitive
VAL first         IS o.specific + 4 :
VAL qu.x          IS first + 0  : -- position of quadric in world
VAL qu.y          IS first + 1  :
VAL qu.z          IS first + 2  :
VAL qu.a          IS first + 3  : -- coefficients of quadric equation
VAL qu.b          IS first + 4  :
VAL qu.c          IS first + 5  :
VAL qu.d          IS first + 6  :
VAL qu.e          IS first + 7  :
VAL qu.f          IS first + 8  :
VAL qu.g          IS first + 9  :
VAL qu.h          IS first + 10 :
VAL qu.i          IS first + 11 :
VAL qu.j          IS first + 12 :
VAL qu.size       IS first + 13 :

--  size of world
VAL sizeWorld IS 5000 :  -- a sphere = 17 words + nextPtr,
                         -- giving 100 spheres
-- lights list
VAL l.ir   IS 0 :   -- light intensity fields  R G B
VAL l.ig   IS 1 :
VAL l.ib   IS 2 :

VAL l.dx   IS 3 :   -- light direction cosines x y z
VAL l.dy   IS 4 :   -- this is a quick'n'tacky shading sheme
VAL l.dz   IS 5 :

VAL l.size IS 6 :


-- size of lights list
-- each light is |nextPtr|r|g|b|dx|dy|dz

VAL sizeLight  IS  7 :

VAL maxLights  IS 10 :   -- any more than 2 is hell to shade !!

VAL sizeLights IS sizeLight * maxLights :

-- maximum recursion level
VAL maxDescend   IS 2 :    -- this is a space limitation on the sub-pixel
                           -- grid rather than a compute saver
VAL descendPower IS 4 :    -- 2 ^^ maxDescend

-- sub pixel grid
VAL patchSize IS 16 :
VAL gridSize  IS ((patchSize + 1) * descendPower) + 1 :

--  mint
VAL mint  IS MOSTNEG INT :

-- colours in word
-- colours are nr | 10 blue bits | 10 green bits | 10 red bits |

VAL threshold   IS 10 << 2 : -- this is 10 on a scale of 256, but we
VAL colourBits  IS 10 :      -- generate 10 bits

VAL rMask       IS (1 << colourBits) - 1 :
VAL gMask       IS rMask    << colourBits :
VAL bMask       IS gMask    << colourBits :

VAL rMaxDiff    IS threshold :               -- threshold values for
VAL gMaxDiff    IS rMaxDiff << colourBits :  -- instancing super sample
VAL bMaxDiff    IS gMaxDiff << colourBits :

VAL notRendered IS mint :  -- top bit set = not rendered

--*******************************************************
--**  texture map list  

VAL tex.index      IS 0:
VAL tex.method     IS 1:  -- mapping technique to use
VAL tex.image      IS 2:  -- image number to map
VAL tex.cx         IS 3:  -- mapping centre
VAL tex.cy         IS 4:
VAL tex.cz         IS 5:
VAL tex.rx         IS 6:  -- angle of rotation about x axis
VAL tex.ry         IS 7:
VAL tex.rz         IS 8:
VAL tex.size       IS 9:  -- intermediate surface dimension
VAL tex.special    IS 10: -- scaling factor

VAL texture.size IS 11:

VAL max.tex.maps IS 20: -- maximum number of different mappings
                        -- arbitrary

--*******************************************************

VAL max.image.size IS 524288 :  
                       -- available memory for images

VAL image.loaded   IS 1(BYTE):
VAL image.clear    IS 2(BYTE):
                       -- Commands from C program

-- ** image format fields

VAL i.start  IS 0:     -- start address of image 
VAL i.height IS 1:     -- image height
VAL i.width  IS 2:     --       width
VAL i.depth  IS 3:     --       depth
VAL i.length IS 4:     --       size ( bytes )
VAL i.map.length IS 5: -- colour map size ( bytes )
VAL i.colours IS 6:    -- pointer to start of colour map

[10][((256*3)+i.colours)]INT image.info:
                       -- image format & colour map store
[max.image.size]BYTE image:
                       -- pixel store

--******************************************************

