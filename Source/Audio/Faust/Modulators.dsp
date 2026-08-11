declare name "Modulators";
declare description "Stack of N Modulators, switchable between ADSR and LFO";
declare author "Joshua Peschke";
declare version "1.0";

import("stdfaust.lib");
wcas = library("wcas.lib");

// processor parameters
bpm         = nentry("bpm", 120, 50, 300, 0.01);
gate        = nentry("gate", 0, 0, 1, 0);
onVelocity 	= nentry("noteOnVelocity", 0, 0, 1, 0);

// Exponential Envelope

adsre(attT60, attLvl, decT60, susLvl, relT60, gate) = envelope
with {
  ugate = (gate>0) * (noteEqual);
  samps = ugate : +~(*(ugate)); // ramp time in samples
  attSamps = int((attT60/1000) * ma.SR);
  target = select2(ugate, 0.0,
           select2(samps<attSamps, (susLvl)*float(ugate), attLvl));
  t60 = select2(ugate, relT60, select2(samps<attSamps, decT60, attT60))/1000;
  pole = ba.tau2pole(t60/6.91);
  envelope = target : si.smooth(pole);
	noteNumber = nentry("noteNumber", 64, 0, 127, 1);
	noteEqual = (noteNumber == noteNumber@1);
	// done = (envelope == target);
};


// Envelope

adsr(i, gate, velocity) = adsre(a, al, d, s, r, gate) <: *(1-velAmt), *(velocity*velAmt) : +
with {
  n   = i+1;
  a   = hslider("modulator%n/adsr/attack[mapping:skew3][conversion:time]", 20, 5, 8000, 0);
  al  = hslider("modulator%n/adsr/attacklevel[conversion:percent]", 1, 0, 1, 0);
  d   = hslider("modulator%n/adsr/decay[mapping:skew3][conversion:time]", 50, 5, 8000, 0);
  s   = hslider("modulator%n/adsr/sustain[conversion:percent]", .5, 0, 1, 0);
  r   = hslider("modulator%n/adsr/release[mapping:skew3][conversion:time]", 50, 5, 8000, 0);
	velAmt = hslider("modulator%n/adsr/velocity[conversion:percent]", 0, 0, 1, 0);
};


// LFOs

tablesize = 1024;

sawwaveform(tablesize) = ((float(ba.time)/float(tablesize))-.5)*2;
revsawwaveform(tablesize) = -1 * ((float(ba.time)/float(tablesize))-.5)*2;
squarewaveform(tablesize) = (((float(ba.time)/float(tablesize)) <= .5)-.5)*2;

lfo(i, gate) = rdtable(tablesize, os.sinwaveform(tablesize):si.smooth(ba.tau2pole(.001)), phasor),
               rdtable(tablesize, squarewaveform(tablesize):si.smooth(ba.tau2pole(.001)), phasor),
               rdtable(tablesize, sawwaveform(tablesize):si.smooth(ba.tau2pole(.001)), phasor),
							 rdtable(tablesize, revsawwaveform(tablesize):si.smooth(ba.tau2pole(.001)), phasor) :
               ba.selectn(4, wave) : *(envelope)
with {
	bpm        = nentry("bpm", 120, 50, 300, 0.01);
  n = i+1;
  freqFree   = hslider("modulator%n/lfo/freq[mapping:log][conversion:freq]", .5, .1, 30, 0);
	freqSynced = hslider("modulator%n/lfo/freqsynced[mapping:stepped][conversion:synceddelay]", 1, 1, 8, 1);
	sixteenth  = 15/bpm;
  syncTime(n)= ba.if(n==8, 16*sixteenth, ba.if(n==7, 8*sixteenth, max(1,n)*sixteenth));
	freq       = freqFree, (1/syncTime(int(freqSynced))) : select2(sync);
  delay      = hslider("modulator%n/lfo/delay[conversion:time]", 0, 0, 1000, 0)/1000;
  phase      = hslider("modulator%n/lfo/phase[conversion:percent]", 0, 0, 1, 0);
  retrigger  = hslider("modulator%n/lfo/retrigger", 0, 0, 1, 1);
  sync       = hslider("modulator%n/lfo/sync", 0, 0, 1, 1);
  wave       = int(hslider("modulator%n/lfo/wave", 0, 0, 3, 1));
  clock      = retrigger & ba.impulsify(gate);
  envelope   = ba.countup((ma.SR*delay), ba.impulsify(gate)) : ba.bpf.start(0, 0) : ba.bpf.end(ma.SR*delay, 1);
	phaseDelta = (phase*tablesize);
	phasor     = int(phaseDelta+os.hs_phasor(tablesize, freq, clock))%tablesize;
};


// Exports


modulator(i, gate, velocity) = adsr(i, gate, velocity), lfo(i, gate) : select2(type)
with {
  n = i+1;
  type = hslider("modulator%n/type", 0, 0, 1, 1);
};


adsrWithDone(i, gate, velocity) = attach(envelope, done)
with {
	envelope  = adsr(i, gate, velocity);
	limit 	  = 0.001;
  j         = i+1;
  falling   = (envelope <= envelope@1);
  gateOff   = (1-gate);
	done 		  = gateOff & falling & (envelope < limit) : hbargraph("modulator%j/adsr/done", 0, 1);
};


// note to continue: make done work, then make rendering dependent of done in topology
process = adsrWithDone(0, gate, onVelocity), par(i, 4, modulator(i+1, gate, onVelocity)), adsrWithDone(5, gate, onVelocity);
