import("stdfaust.lib");
amp = component("Amp.dsp");
process = 1, si.bus(7) : amp;
