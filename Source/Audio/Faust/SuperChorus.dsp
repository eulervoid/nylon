/* A fat chorus effect. */

declare name "SuperChorus - The fattest chorus ever (hopefully)";
declare author "Joshua Peschke";
declare version "1.0";

import("stdfaust.lib");
wcas = library("wcas.lib");

onoff = hslider("chorus/onoff", 0, 0, 1, 0);
levelProto(i)	= vslider("chorus/drywet/%i", 0.4, 0, 1, 0);
freqProto(i)	= vslider("chorus/rate/%i", 0.25, 0.05, 0.5, 0);
delayProto(i)	= vslider("chorus/delay/%i", 0.025, 0.01, 0.04, 0);
fbackProto(i)	= vslider("chorus/feedback/%i", 0, 0, .99, 0);
depthProto(i)	= vslider("chorus/depth/%i", 0.5, 0, 1, 0);

doneSignal = hbargraph("chorus/done", 0, 1);


multi_lfo(N, freq, offset, scale) =

  par(i, N, (offset)+(lfo(i)*scale))

with {
  phase = os.phasor(1, freq);
  interval = 1/float(N);
  tablesize = 1<<16;
  lfophase(i) = (phase+(interval*i) : ma.decimal);
  lfo(i) = sin(lfophase(i)*2*ma.PI);
};


chorus(N, delay, freq, depth) =

  multi_lfo(N, freq, offset, scale), si.bus(N) :
  ro.interleave(N, 2) :
  par(i, N, de.fdelay(1<<16)*(2/N)*.9)

with {
  offset = (ma.SR*delay)/float(N);
  scale = depth*1000;
  lfos = multi_lfo(N, freq) : par(i, N, *(depth) : +(range(i)));
  t = ma.SR*delay/2*(1+depth*os.osc(freq));
};


process(l, r, m1, m2, m3, m4, m5, m6) =

  l, r : checkDone(ma.SR*0.2) : wcas.drywet(2, modLevel, .5, wcas.crossed_feedback(2, *(modFback) : fi.highpass(1, 250), parachorus(4)))

  with {

    modSignals = wcas.modSignals(m1, m2, m3, m4, m5, m6);

    parachorus(N) = _, _ <: chorus(N, modDelay, modFreq, modDepth) :> _, _;
    modLevel = wcas.modulatableParameter(modSignals, levelProto, wcas.mapLinear, 0, 1);
    modFreq  = wcas.modulatableParameter(modSignals, freqProto, wcas.mapLogarithmic, .05, .5);
    modDelay = wcas.modulatableParameter(modSignals, delayProto, wcas.mapLogarithmic, .01, .04);
    modFback = wcas.modulatableParameter(modSignals, fbackProto, wcas.mapLinear, 0, 0.99);
    modDepth = wcas.modulatableParameter(modSignals, depthProto, wcas.mapLinear, 0, 1);

    signalChecker = + : an.amp_follower(0.001) : _ > .001;
    delayedDone(delay) = signalChecker : (ba.countdown(delay) == 0);
    isDone(sampsToSilence) = ba.if(onoff, delayedDone(sampsToSilence), 1);
    checkDone(sampsToSilence) = _, _ <: _, attach(_, (isDone(sampsToSilence) : doneSignal)) : _, _;
    
  };
