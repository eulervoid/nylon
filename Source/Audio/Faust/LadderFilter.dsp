declare name "LadderFilter - Adapted from the Juce DSP Module";
import("stdfaust.lib");
wcas = library("wcas.lib");


onoff = hslider("filter/onoff", 1, 0, 1, 0);
type  = int(hslider("filter/type", 0, 0, 1, 1));
slope = int(hslider("filter/slope", 0, 0, 1, 1));
ftype = type+slope+(type*(1+slope));

A(i) = ((0, 0, 1, 1) : ba.selectn(4, ftype)),
       ((0, 0,-2,-4) : ba.selectn(4, ftype)),
       ((1, 0, 1, 6) : ba.selectn(4, ftype)),
       ((0, 0, 0,-4) : ba.selectn(4, ftype)),
       ((0, 1, 0, 1) : ba.selectn(4, ftype)) :
       ba.selectn(5, i) : *(outputGain) with { outputGain = 1.2; };

comp = .5, 0 : select2(type);


core(cutoff, res, drive, s0, s1, s2, s3, s4, in) = a, b, c, d, e, (a*A(0) + b*A(1) + c*A(2) + d*A(3) + e*A(4))
with {
  cutoffFreqScaler = (-2.0 * ma.PI) / ma.SR;
  cutoffTransformValue = exp (cutoff * cutoffFreqScaler);

  gain = pow(drive, -2.642)   * 0.6103 + 0.3903;
  drive2 = drive              * 0.04   + 0.96;
  gain2 = pow(drive2, -2.642) * 0.6103 + 0.3903;

  a1 = cutoffTransformValue;
  g =  a1 * (-1) + 1;
  b0 = g * 0.76923076923;
  b1 = g * 0.23076923076;

  dx = in : *(drive) : ma.tanh : *(gain);
  a = dx + res * -4 * (gain2 * ma.tanh(drive2 * s4) - dx * comp);

  b = b1 * s0 + a1 * s1 + b0 * a;
  c = b1 * s1 + a1 * s2 + b0 * b;
  d = b1 * s2 + a1 * s3 + b0 * c;
  e = b1 * s3 + a1 * s4 + b0 * d;
};


process(in, m1, m2, m3, m4, m5, m6) =

  attach(in, onoff) :
  (core(cutoffMod, resMod, driveMod) ~ (par(i, 5, _), !) : (!, !, !, !, !, _))

with {
  cutoffProto(i)    = vslider("filter/freq/%i[mapping:log]", 1800, 20, 20000, 0.0001);
  cutoffBargraph    = vbargraph("filter/freq", 0, 1);
  resonanceProto(i) = vslider("filter/res/%i", .5, .1, 1, 0.0001);
  resonanceBargraph = vbargraph("filter/res", 0, 1);
  driveProto(i)     = vslider("filter/drive/%i", 1, 1, 10, 0.0001);

  modSignals = wcas.modSignals(m1, m2, m3, m4, m5, m6);

  cutoffMod = wcas.modulatableParameterWithBargraph(modSignals, cutoffProto, cutoffBargraph, wcas.mapLogarithmic, 20, 20000);
  resMod    = wcas.modulatableParameterWithBargraph(modSignals, resonanceProto, resonanceBargraph, wcas.mapLinear, .01, 1);
  driveMod  = wcas.modulatableParameter(modSignals, driveProto, wcas.mapLinear, 1, 10);
};
