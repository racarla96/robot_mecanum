p1=-100+100i;
p2=-100-100i;
p3=-200;
Kc=place(A,B,[p1,p2,p3]);

Aa=[0 1 0 0
    0 0 1 0 
    0 0 -b/J K/J
    0 0 -K/L -R/L];
Ba=[ -1 ; 0 ; 0 ; 0];
Bau=[0 ; 0 ; 0 ; 1/L ];
Ca=[0 1 0 0];
Da=[0]; 

p4=-300;
Kc=place(Aa,Bau,[p1,p2,p3,p4]);

t=0:0.001:.2;
step(Aa-Bau*Kc,Ba,Ca,Da,1,t)