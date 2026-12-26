// Micrometres, exported in SI units. Length along x, out-of-plane along z.
SetFactory("OpenCASCADE");
L = 40; W = 5; s = 2; p = 0.5; a = 0.1;
nx = 12; ny = 2; // nx divisible by four
For i In {0:3}
  Box(1+i) = {i*L/4,-W/2,0,L/4,W,s};
  Box(5+i) = {i*L/4,-W/2,s,L/4,W,p};
  Box(9+i) = {i*L/4,-W/2,s+p,L/4,W,a};
EndFor
Coherence;
eps = 1e-5; Mesh.ScalingFactor = 1e-6;
left() = Surface In BoundingBox{-eps,-W,-eps,eps,W,s+p+a+eps};
right() = Surface In BoundingBox{L-eps,-W,-eps,L+eps,W,s+p+a+eps};
top() = Surface In BoundingBox{-eps,-W,s+p-eps,L+eps,W,s+p+eps};
bottom() = Surface In BoundingBox{-eps,-W,s-eps,L+eps,W,s+eps};
Physical Volume("Si",1) = {1:4};
Physical Volume("AlN",2) = {5:8};
Physical Volume("Au",3) = {9:12};
Physical Surface("clamp",4) = {left(),right()};
Physical Surface("plus",5) = {top()};
Physical Surface("ground",6) = {bottom()};
Transfinite Curve "*" = 2;
For i In {0:4}
  cy() = Curve In BoundingBox{i*L/4-eps,-W,-eps,i*L/4+eps,W,s+p+a+eps};
  Transfinite Curve {cy()} = ny+1;
EndFor
For j In {0:1}
  y = (j-0.5)*W;
  cx() = Curve In BoundingBox{-eps,y-eps,-eps,L+eps,y+eps,s+p+a+eps};
  Transfinite Curve {cx()} = nx/4+1;
  For i In {0:4}
    cz() = Curve In BoundingBox{i*L/4-eps,y-eps,-eps,i*L/4+eps,y+eps,s+p+a+eps};
    Transfinite Curve {cz()} = 2;
  EndFor
EndFor
Transfinite Surface "*";
Recombine Surface "*";
Transfinite Volume "*";
Mesh.MshFileVersion = 2.2;
Mesh.Binary = 0;
