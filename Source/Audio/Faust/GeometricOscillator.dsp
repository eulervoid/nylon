declare name "Geometric Oscillator";
import("stdfaust.lib");
wcas = library("wcas.lib");

// static parameter
noteNumber = nentry("noteNumber", 64, 0, 127, 1);
noteFrequency = nentry("noteFrequency", 440, 0, 30000, 0) : wcas.psmooth;
applyGlide(noteFrequency) = noteFrequency : si.smooth(ba.tau2pole(glide/1000.));
applyPitch(noteFrequency, pitch) = ba.hz2midikey(noteFrequency) + pitch : ba.midikey2hz;

// parameters
onoff      = hslider("oscillator/onoff", 1, 0, 1, 0);
subwave    = hslider("oscillator/subwave", 0, 0, 3, 1);
subpitch   = hslider("oscillator/subpitch", -12, -24, 12, 0.0001);
glide      = hslider("oscillator/glide[conversion:time]", 0, 0, 1000, 0.0001);

interpLin(l, r, blend) = (1-blend)*l + blend*r;

normalizeBoth(x, y) = 0, ((x+y)/2) / (sqrt(x*x + y*y)) : select2(x+y != 0);

normalizeX(x, y) = (x / sqrt(x*x + y*y));

scan(s, part, freq) = interpLin((0, current) : outs(s), (0, next) : outs(s), decimal)
with {
    length(s) = part,0 : s : _,si.block(outputs(s)-1);
    srate(s) = part,0 : s : !,_,si.block(outputs(s)-2);
    outs(s) = s : si.block(2), si.bus(outputs(s)-2);
    reader(s) = os.phasor(length(s), freq);
    current = int(reader(s));
    next = (current+1) % length(s);
    decimal = reader(s)-current;
};

periodicSmooth(freq, time) = interpolate(t) ~ delay
with {
  period = ma.SR/freq;
  delay = de.delay(1<<16, period);
  interpolate(t) = (*(1-t), *(t) :> _);
  t = max(.1, env);
  trigger = freq != freq';
  env = trigger : si.polySmooth(trigger, ba.tau2pole(.1), 1);
};

leftX(freq) = scan(soundfile("oscillator/left/x[url:{'x'}]", 1), 0, freq) : periodicSmooth(freq, .1);
leftY(freq) = scan(soundfile("oscillator/left/y[url:{'y'}]", 1), 0, freq) : periodicSmooth(freq, .1);
rightX(freq) = scan(soundfile("oscillator/right/x[url:{'x'}]", 1), 0, freq) : periodicSmooth(freq, .1);
rightY(freq) = scan(soundfile("oscillator/right/y[url:{'y'}]", 1), 0, freq) : periodicSmooth(freq, .1);

tablecycler(freq, blend, normfunc) = X, Y : normfunc
with {
  X = interpLin(leftX(freq), rightX(freq), blend);
  Y = interpLin(leftY(freq), rightY(freq), blend);
};

//geometric_osc(pitch, fmSig, fmMod, blend, normfunc) =
//  tablecycler(ba.midikey2hz(applyGlide(noteNumber+pitch))+(fmMod*fmSig*2000), blend, normfunc);

geometric_osc(pitch, fmSig, fmMod, blend, normfunc) =
  tablecycler(freq+(fmMod*fmSig*2000), blend, normfunc)
with {
  freq = applyGlide(applyPitch(noteFrequency, pitch));
};

sub_osc(pitch) = (os.osc(subfreq), os.square(subfreq), os.sawtooth(subfreq) : ba.selectn(3, int(subwave)))
with {
  subfreq = applyGlide(applyPitch(noteFrequency, subpitch+pitch));
};

mix(x) = *(a), *(b) :> _
with {
  xs = x/2;
  a = sin(xs*ma.PI/2 + ma.PI/2);
  b = sin(xs*ma.PI/2);
};

process(m1, m2, m3, m4, m5, m6, fm) =
  0, ((geometric_osc(pitchMod, fm, fmMod, blendMod, normalizeX), sub_osc(pitchMod) 
  :  mix(subamtMod)) + (no.noise*noiseamtMod) 
  :  *(0.95)) : select2(onoff)
  with {

    // modulatable
    pitchProto(i)       = vslider("oscillator/pitch/%i", 0, -24, 24, 0);
    subamtProto(i)      = vslider("oscillator/sub/%i", 0, 0, 1, 0.0001);
    noiseamtProto(i)    = vslider("oscillator/noise/%i", 0, 0, 1, 0.0001);
    fmProto(i)          = vslider("oscillator/fm/%i", 0, 0, 1, 0.0001);
    blendProto(i)       = vslider("oscillator/morph/%i", 0, 0, 1, 0.0001);
    blendBargraph       = vbargraph("oscillator/morph", 0, 1);

    modSignals = wcas.modSignals(m1, m2, m3, m4, m5, m6);

    blendMod =
      wcas.modulatableParameterWithBargraph(
        modSignals, blendProto, blendBargraph, wcas.mapLinear, 0, 1
      );

    pitchMod =
      wcas.modulatableParameter(
        modSignals, pitchProto, wcas.mapLinear, -24, 24
      );

    noiseamtMod =
      wcas.modulatableParameter(
        modSignals, noiseamtProto, wcas.mapLinear, 0, 1
      );

    fmMod =
      wcas.modulatableParameter(
        modSignals, fmProto, wcas.mapLogarithmic, 1, 2
      ) - 1;

    subamtMod =
      wcas.modulatableParameter(
        modSignals, subamtProto, wcas.mapLinear, 0, 1
      );

};
