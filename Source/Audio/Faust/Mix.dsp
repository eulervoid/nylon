declare name "LadderFilter - Adapted from the Juce DSP Module";
import("stdfaust.lib");
wcas = library("wcas.lib");


mix(x) = *(a), *(b)
with {
  a = sin(x*ma.PI/2 + ma.PI/2);
  b = sin(x*ma.PI/2);
};

process(l, r, m1, m2, m3, m4, m5, m6) =

  l, r : mix(mixMod) :> _

with {
  mixProto(i) = vslider("filter/mix/%i", .5, 0, 1, 0.0001);
  modSignals = wcas.modSignals(m1, m2, m3, m4, m5, m6);
  mixMod      = wcas.modulatableParameter(modSignals, mixProto, wcas.mapLinear, 0, 1);
};
