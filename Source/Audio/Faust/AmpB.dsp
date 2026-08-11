import("stdfaust.lib");
amp = component("Amp.dsp");
process = 6, si.bus(7) : amp;
