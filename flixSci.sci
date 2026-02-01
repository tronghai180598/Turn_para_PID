clear();
s=poly(0,'s');
t=0:0.001:3.0;
g=2; gk=3; Te=0.06; Ti=Te; Tm=0.06; Tv = 0.0025; Tf=1;

Kpv = Te*Tv/(55*Tm^2);
Kdv = 11*Tm*Kpv;
//Wb = syslin('c', ((1 + 12*s*Tm) / ( (1 + s* Tm)^2*55*s^2*Tm^2 ) ) );
//Wb = ((1 + 12*s*Tm) / ( (1 + s* Tm)^2*55*s^2*Tm^2 ) ) ;
//Wb = syslin('c', Kpv*(1 + s *(Tm + Kdv/Kpv)) / ( (1 + s* Tm)^2*Te*Tv*s^2 ) );
//Wb = ( Kpv + s *(Tm * Kpv + Kdv)) / (Te*Tv*s^2 + 2*Tm*Te*Tv*s^3  + Tm*Tm*Te*Tv*s^4 );
Wb = ( Kpv + s *(Tm * Kpv + Kdv)) / (Te*Tv*s*s + 2*Tm*Te*Tv*s*s*s + Tm*Tm*Te*Tv*s*s*s*s);
Wc= Wb/(1+Wb);


Kpf = Tf / (gk * 4 * Tm);
Wf = syslin('c', (1 / (s* Tf) ));
Wb= Wc * Wf * Kpf;
Wc= Wb/(1+Wb);

//plot2d(t',csim('step',t,Wc)');
//plzr(Wc);
