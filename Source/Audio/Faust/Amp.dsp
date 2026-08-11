import("stdfaust.lib");
wcas = library("wcas.lib");

onoff        = hslider("amp/onoff", 1, 0, 1, 0);
distort      = hslider("amp/distort", 0, 0, 1, 0);
gainProto(i) = vslider("amp/gain/%i", 1, 0, 2, 0.0001);
panProto(i)  = vslider("amp/pan/%i", 0.5, 0, 1, 0.0001);
levelGraph   = linear_amp_follower(.001) : vbargraph("amp/level", 0, 1);

linear_amp_follower(step) = abs : env
with {
 env(x) = (max(x,_)) ~ -(step);
};


distortion(gain) = _ //: fi.lowshelf(3, -4, lfreq) : fi.highshelf(3, -3, hfreq)
               //: *(drive) : wcas.tanht(-5,5) : fi.dcblocker : *(.5)
               : *(drive(gain)) : ma.tanh
               //: fi.lowshelf(3, 4, lfreq) : fi.highshelf(3, 3, hfreq)
               with {
                 drive(x) = 1 + 4*(max(x-1, 0));
                 scaled(x, a) = (pow(a, x)-1) / (a-1);
                 lfreq = 350;
                 hfreq = 2500;
               };

panner(x) = _ <: *(a), *(b)
with {
  a = sin(x*ma.PI/2 + ma.PI/2);
  b = sin(x*ma.PI/2);
};

process(envId, in, m1, m2, m3, m4, m5, m6) =

    attach(in*(modGain), onoff) <: attach(_, levelGraph) <: _, distortion(modGain) : select2(distort) : *(.5) : panner(modPan)

with {
  modSignals = wcas.modSignals(m1, m2, m3, m4, m5, m6);
  
  modGainAmpEnv = (m1, m2, m3, m4, m5, m6) : wcas.modulation(6, int(envId), 1);
  modGain       = wcas.modulatableParameterWithMultiply(modSignals, gainProto, modGainAmpEnv, wcas.mapLinear, 0, 2);
  modPan        = wcas.modulatableParameter(modSignals, panProto, wcas.mapLinear, 0, 1);
};
