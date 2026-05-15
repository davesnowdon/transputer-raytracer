
--{  hardware

VAL processors IS 64 :
--{  channels

[processors + 1] CHAN OF ANY forwarddata,   backdata :

CHAN OF ANY sun.to.tad, tad.to.sun,
            con.to.tad, tad.to.con :

CHAN OF ANY CB.to.rack, rack.to.CB :

CHAN OF ANY CBinit.to.rack, rack.to.CBinit :

CHAN OF ANY last.to.tad, tad.to.last :

VAL  link0out IS 0 :
VAL  link1out IS 1 :
VAL  link2out IS 2 :
VAL  link3out IS 3 :
VAL  link0in  IS 4 :
VAL  link1in  IS 5 :
VAL  link2in  IS 6 :
VAL  link3in  IS 7 :

VAL true      IS #FFFF :
VAL false     IS #0000 :

VAL CBconprocess  IS 1001 :
VAL CBinitprocess IS 1000 :
--}
--{  monitoring flags
VAL monitoring.off IS 0 :
VAL monitoring.on  IS 1 :
--}
--{  patch flags
VAL patch.full    IS 0 :
VAL patch.crushed IS 1 :
VAL patchtype IS patch.full :
--}
--}


