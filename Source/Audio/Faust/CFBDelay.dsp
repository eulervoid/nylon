declare name "CFBDelay - Cross Feedback Dynamic Delay";
declare author "Joshua Peschke";
declare version "1.0";

import("stdfaust.lib");
wcas = library("wcas.lib");

// raw parameters
bpm       = nentry("bpm", 120, 50, 300, 0.01);

// user parameters
onoff     = hslider("delay/onoff", 0, 0, 1, 0);
sync      = hslider("delay/sync", 1, 0, 1, 1);
link      = hslider("delay/link", 0, 0, 1, 1);

wetlevelProto(i) = vslider("delay/drywet/%i", 0.3, 0, 1, 0);
dampingProto(i)	 = vslider("delay/damping/%i", 0, 0, 1, 0);
timelProto(i)	 = vslider("delay/timel/%i[mapping:skew3][conversion:time]", 120, 10, 2000, 0);
timerProto(i)	 = vslider("delay/timer/%i[mapping:skew3][conversion:time]", 180, 10, 2000, 0);
timelsProto(i)	 = vslider("delay/timels/%i[mapping:stepped][conversion:synceddelay]", 1, 1, 8, 1);
timersProto(i)	 = vslider("delay/timers/%i[mapping:stepped][conversion:synceddelay]", 1, 1, 8, 1);
fbackProto(i)	 = vslider("delay/feedback/%i", 0, 0, .99, 0);
spreadProto(i)   = vslider("delay/spread/%i", .5, 0, 1, 0);

done       = hbargraph("done", 0, 1);
doneSignal = hbargraph("delay/done", 0, 1);

// pans a stereosignal, using the sum of both channels as output if panned to one side
// and the original signal otherwise
sideSpread(side) = _, _ <: scaledPannedSum, scaledStereoSignal :> _, _
with {
  //sumVolume = abs(0.5-side)*2;
  sumVolume = sin((0.5 * ma.PI) + (2 * ma.PI * side)) / 2 + 0.5;
  stereoVolume = 1-sumVolume;
  scaledPannedSum = + : *(sumVolume) : sp.panner(side);
  scaledStereoSignal = *(stereoVolume), *(stereoVolume);
};

process(l, r, m1, m2, m3, m4, m5, m6) =
          l, r :
          checkDone :
          ba.bypass2((1-onoff), wcas.drywet(2, wetlevel, 1, sideSpread(spread) :
          wcas.crossed_feedback(2, *(fback), delaylines(tl, tr)))) :
          attach(_, link), attach(_, sync)
with {
  sixteenth =
    15/bpm;

  syncDelayTime(t) =
    ba.if(n==8, 16*sixteenth, ba.if(n==7, 8*sixteenth, n*sixteenth))
    with { n = int(t); };

  tl =
    ba.sec2samp(ba.if(sync, syncDelayTime(timels), timel));

  tr =
    ba.if(link, tl, ba.sec2samp(ba.if(sync, syncDelayTime(timers), timer)));

  silenceLimit =
    0.005;

  recursionDepth =
    log(silenceLimit) / log(fback);

  maxSampsToSilence =
    max(tl, tr) * (1+recursionDepth);

  signalChecker =
    + : an.amp_follower(0.001) : _ > .001;

  delayedDone(delay) =
    signalChecker : (ba.countdown(delay) == 0);

  isDone =
    ba.if(onoff, delayedDone(maxSampsToSilence), 1);

  checkDone =
    _, _ <: attach(_, (isDone : doneSignal)), attach(_, (isDone : done)) : _, _;

  modSignals = wcas.modSignals(m1, m2, m3, m4, m5, m6);

  wetlevel	= wcas.modulatableParameter(modSignals, wetlevelProto, wcas.mapLinear, 0, 1);
  damping	= wcas.modulatableParameter(modSignals, dampingProto, wcas.mapLinear, 0, 1);
  timel	    = wcas.modulatableParameter(modSignals, timelProto, wcas.mapLinear, 10, 2000)/1000;
  timer     = wcas.modulatableParameter(modSignals, timerProto, wcas.mapLinear, 10, 2000)/1000;
  timels	= wcas.modulatableParameter(modSignals, timelsProto, wcas.mapStepped, 1, 9); // stepped
  timers	= wcas.modulatableParameter(modSignals, timersProto, wcas.mapStepped, 1, 9); // stepped
  fback	    = wcas.modulatableParameter(modSignals, fbackProto, wcas.mapLinear, 0, .99);
  spread    = wcas.modulatableParameter(modSignals, spreadProto, wcas.mapLinear, 0, 1);


  delaylines(tl, tr) = (de.fdelay(ma.SR*2, tls) : fi.high_shelf(ba.linear2db(1-damping), 2000)),
                       (de.fdelay(ma.SR*2, trs) : fi.high_shelf(ba.linear2db(1-damping), 2000))
                       with {
                         tls = tl : wcas.psmootht(0.5);
                         trs = tr : wcas.psmootht(0.5);
                       };

   mvel    = onVelocity;
   mmod    = timbre;
   mpch    = pitchbend;
};
