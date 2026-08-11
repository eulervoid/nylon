/* ------------------------------------------------------------
author: "Joshua Peschke"
name: "CFBDelay - Cross Feedback Dynamic Delay"
version: "1.0"
Code generated with Faust 2.85.9 (https://faust.grame.fr)
Compilation options: -lang cpp -fpga-mem-th 4 -light -ct 1 -cn CFBDelayDsp -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0 -vec -lv 0 -vs 8 -g
------------------------------------------------------------ */

#ifndef  __CFBDelayDsp_H__
#define  __CFBDelayDsp_H__

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <math.h>

#ifndef FAUSTCLASS 
#define FAUSTCLASS CFBDelayDsp
#endif

#ifdef __APPLE__ 
#define exp10f __exp10f
#define exp10 __exp10
#endif

#if defined(_WIN32)
#define RESTRICT __restrict
#else
#define RESTRICT __restrict__
#endif

static float CFBDelayDsp_faustpower2_f(float value) {
	return value * value;
}

class CFBDelayDsp : public dsp {
	
 private:
	
	int fSampleRate;
	float fConst0;
	float fConst1;
	float fConst2;
	float fRec5_perm[4];
	FAUSTFLOAT fVslider0;
	float fConst3;
	FAUSTFLOAT fEntry0;
	float fVec0_perm[4];
	float fRec6_perm[4];
	FAUSTFLOAT fEntry1;
	float fRec7_perm[4];
	FAUSTFLOAT fEntry2;
	float fRec8_perm[4];
	FAUSTFLOAT fEntry3;
	float fRec9_perm[4];
	FAUSTFLOAT fEntry4;
	float fRec10_perm[4];
	FAUSTFLOAT fEntry5;
	float fRec11_perm[4];
	FAUSTFLOAT fVslider1;
	float fRec12_perm[4];
	FAUSTFLOAT fVslider2;
	float fRec13_perm[4];
	FAUSTFLOAT fVslider3;
	float fRec14_perm[4];
	FAUSTFLOAT fVslider4;
	float fRec15_perm[4];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fVslider5;
	FAUSTFLOAT fVslider6;
	FAUSTFLOAT fVslider7;
	FAUSTFLOAT fVslider8;
	FAUSTFLOAT fVslider9;
	FAUSTFLOAT fVslider10;
	FAUSTFLOAT fVslider11;
	FAUSTFLOAT fVslider12;
	FAUSTFLOAT fEntry6;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fVslider13;
	FAUSTFLOAT fVslider14;
	FAUSTFLOAT fVslider15;
	FAUSTFLOAT fVslider16;
	FAUSTFLOAT fVslider17;
	FAUSTFLOAT fVslider18;
	FAUSTFLOAT fVslider19;
	FAUSTFLOAT fVslider20;
	FAUSTFLOAT fVslider21;
	FAUSTFLOAT fVslider22;
	FAUSTFLOAT fVslider23;
	FAUSTFLOAT fVslider24;
	float fRec4_perm[4];
	FAUSTFLOAT fVslider25;
	float fRec16_perm[4];
	float fRec18_perm[4];
	float fRec17_perm[4];
	float fConst4;
	float fRec19_perm[4];
	float fConst5;
	float fConst6;
	float fConst7;
	float fConst8;
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fHbargraph0;
	FAUSTFLOAT fVslider26;
	FAUSTFLOAT fVslider27;
	FAUSTFLOAT fVslider28;
	FAUSTFLOAT fVslider29;
	FAUSTFLOAT fHbargraph1;
	float fYec0[524288];
	int fYec0_idx;
	int fYec0_idx_save;
	float fConst9;
	float fYec1_perm[4];
	float fRec3_perm[4];
	float fConst10;
	float fConst11;
	float fConst12;
	float fConst13;
	float fRec2_perm[4];
	float fRec21_perm[4];
	float fRec20_perm[4];
	FAUSTFLOAT fVslider30;
	float fRec22_perm[4];
	FAUSTFLOAT fVslider31;
	FAUSTFLOAT fVslider32;
	FAUSTFLOAT fVslider33;
	FAUSTFLOAT fVslider34;
	float fRec0_perm[4];
	float fRec25_perm[4];
	float fYec2[524288];
	int fYec2_idx;
	int fYec2_idx_save;
	float fYec3_perm[4];
	float fRec24_perm[4];
	float fRec23_perm[4];
	float fRec27_perm[4];
	float fRec26_perm[4];
	float fRec1_perm[4];
	FAUSTFLOAT fVslider35;
	float fRec28_perm[4];
	FAUSTFLOAT fVslider36;
	FAUSTFLOAT fVslider37;
	FAUSTFLOAT fVslider38;
	FAUSTFLOAT fVslider39;
	
 public:
	CFBDelayDsp() {
	}
	
	CFBDelayDsp(const CFBDelayDsp&) = default;
	
	virtual ~CFBDelayDsp() = default;
	
	CFBDelayDsp& operator=(const CFBDelayDsp&) = default;
	
	void metadata(Meta* m) { 
		m->declare("analyzers.lib/name", "Faust Analyzer Library");
		m->declare("analyzers.lib/version", "1.3.0");
		m->declare("author", "Joshua Peschke");
		m->declare("basics.lib/bypass2:author", "Julius Smith");
		m->declare("basics.lib/name", "Faust Basic Element Library");
		m->declare("basics.lib/version", "1.22.0");
		m->declare("compile_options", "-lang cpp -fpga-mem-th 4 -light -ct 1 -cn CFBDelayDsp -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0 -vec -lv 0 -vs 8 -g");
		m->declare("delays.lib/name", "Faust Delay Library");
		m->declare("delays.lib/version", "1.2.0");
		m->declare("filename", "CFBDelay.dsp");
		m->declare("filters.lib/filterbank:author", "Julius O. Smith III");
		m->declare("filters.lib/filterbank:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/filterbank:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/fir:author", "Julius O. Smith III");
		m->declare("filters.lib/fir:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/fir:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/highpass:author", "Julius O. Smith III");
		m->declare("filters.lib/highpass:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/highshelf:author", "Julius O. Smith III");
		m->declare("filters.lib/highshelf:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/highshelf:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/iir:author", "Julius O. Smith III");
		m->declare("filters.lib/iir:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/iir:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/lowpass0_highpass1", "MIT-style STK-4.3 license");
		m->declare("filters.lib/lowpass0_highpass1:author", "Julius O. Smith III");
		m->declare("filters.lib/lowpass:author", "Julius O. Smith III");
		m->declare("filters.lib/lowpass:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/lowpass:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/name", "Faust Filters Library");
		m->declare("filters.lib/tf1:author", "Julius O. Smith III");
		m->declare("filters.lib/tf1:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf1:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/tf1s:author", "Julius O. Smith III");
		m->declare("filters.lib/tf1s:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf1s:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/tf2:author", "Julius O. Smith III");
		m->declare("filters.lib/tf2:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf2:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/tf2s:author", "Julius O. Smith III");
		m->declare("filters.lib/tf2s:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf2s:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/version", "1.7.1");
		m->declare("maths.lib/author", "GRAME");
		m->declare("maths.lib/copyright", "GRAME");
		m->declare("maths.lib/license", "LGPL with exception");
		m->declare("maths.lib/name", "Faust Math Library");
		m->declare("maths.lib/version", "2.9.0");
		m->declare("name", "CFBDelay - Cross Feedback Dynamic Delay");
		m->declare("platform.lib/name", "Generic Platform Library");
		m->declare("platform.lib/version", "1.3.0");
		m->declare("routes.lib/name", "Faust Signal Routing Library");
		m->declare("routes.lib/version", "1.3.0");
		m->declare("signals.lib/name", "Faust Routing Library");
		m->declare("signals.lib/version", "1.6.0");
		m->declare("spats.lib/name", "Faust Spatialization Library");
		m->declare("spats.lib/version", "1.3.0");
		m->declare("version", "1.0");
	}

	virtual int getNumInputs() {
		return 8;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	
	static void classInit(int sample_rate) {
	}
	
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(1.0f, static_cast<float>(fSampleRate)));
		fConst1 = std::exp(-(1e+03f / fConst0));
		fConst2 = 1.0f - fConst1;
		fConst3 = std::exp(-(2e+02f / fConst0));
		fConst4 = std::exp(-(2.0f / fConst0));
		fConst5 = std::tan(6283.1855f / fConst0);
		fConst6 = 1.0f / fConst5;
		fConst7 = 1.0f / (fConst6 + 1.0f);
		fConst8 = 1.0f - fConst6;
		fConst9 = 2.0f * fConst0 + 1.0f;
		fConst10 = 1.0f / ((fConst6 + 1.0f) / fConst5 + 1.0f);
		fConst11 = (fConst6 + -1.0f) / fConst5 + 1.0f;
		fConst12 = 1.0f / CFBDelayDsp_faustpower2_f(fConst5);
		fConst13 = 2.0f * (1.0f - fConst12);
	}
	
	virtual void instanceResetUserInterface() {
		fVslider0 = static_cast<FAUSTFLOAT>(1.2e+02f);
		fEntry0 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry1 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry2 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry3 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry4 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry5 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider1 = static_cast<FAUSTFLOAT>(1.0f);
		fVslider2 = static_cast<FAUSTFLOAT>(1.8e+02f);
		fVslider3 = static_cast<FAUSTFLOAT>(1.0f);
		fVslider4 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider0 = static_cast<FAUSTFLOAT>(1.0f);
		fVslider5 = static_cast<FAUSTFLOAT>(1.2e+02f);
		fVslider6 = static_cast<FAUSTFLOAT>(1.2e+02f);
		fVslider7 = static_cast<FAUSTFLOAT>(1.2e+02f);
		fVslider8 = static_cast<FAUSTFLOAT>(1.2e+02f);
		fVslider9 = static_cast<FAUSTFLOAT>(1.0f);
		fVslider10 = static_cast<FAUSTFLOAT>(1.0f);
		fVslider11 = static_cast<FAUSTFLOAT>(1.0f);
		fVslider12 = static_cast<FAUSTFLOAT>(1.0f);
		fEntry6 = static_cast<FAUSTFLOAT>(1.2e+02f);
		fHslider1 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider13 = static_cast<FAUSTFLOAT>(1.8e+02f);
		fVslider14 = static_cast<FAUSTFLOAT>(1.8e+02f);
		fVslider15 = static_cast<FAUSTFLOAT>(1.8e+02f);
		fVslider16 = static_cast<FAUSTFLOAT>(1.8e+02f);
		fVslider17 = static_cast<FAUSTFLOAT>(1.0f);
		fVslider18 = static_cast<FAUSTFLOAT>(1.0f);
		fVslider19 = static_cast<FAUSTFLOAT>(1.0f);
		fVslider20 = static_cast<FAUSTFLOAT>(1.0f);
		fVslider21 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider22 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider23 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider24 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider25 = static_cast<FAUSTFLOAT>(0.5f);
		fHslider2 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider26 = static_cast<FAUSTFLOAT>(0.5f);
		fVslider27 = static_cast<FAUSTFLOAT>(0.5f);
		fVslider28 = static_cast<FAUSTFLOAT>(0.5f);
		fVslider29 = static_cast<FAUSTFLOAT>(0.5f);
		fVslider30 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider31 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider32 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider33 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider34 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider35 = static_cast<FAUSTFLOAT>(0.3f);
		fVslider36 = static_cast<FAUSTFLOAT>(0.3f);
		fVslider37 = static_cast<FAUSTFLOAT>(0.3f);
		fVslider38 = static_cast<FAUSTFLOAT>(0.3f);
		fVslider39 = static_cast<FAUSTFLOAT>(0.3f);
	}
	
	virtual void instanceClear() {
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l0 = 0; l0 < 4; l0 = l0 + 1) {
			fRec5_perm[l0] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l1 = 0; l1 < 4; l1 = l1 + 1) {
			fVec0_perm[l1] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l2 = 0; l2 < 4; l2 = l2 + 1) {
			fRec6_perm[l2] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l3 = 0; l3 < 4; l3 = l3 + 1) {
			fRec7_perm[l3] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l4 = 0; l4 < 4; l4 = l4 + 1) {
			fRec8_perm[l4] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l5 = 0; l5 < 4; l5 = l5 + 1) {
			fRec9_perm[l5] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l6 = 0; l6 < 4; l6 = l6 + 1) {
			fRec10_perm[l6] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l7 = 0; l7 < 4; l7 = l7 + 1) {
			fRec11_perm[l7] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l8 = 0; l8 < 4; l8 = l8 + 1) {
			fRec12_perm[l8] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l9 = 0; l9 < 4; l9 = l9 + 1) {
			fRec13_perm[l9] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l10 = 0; l10 < 4; l10 = l10 + 1) {
			fRec14_perm[l10] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l11 = 0; l11 < 4; l11 = l11 + 1) {
			fRec15_perm[l11] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l12 = 0; l12 < 4; l12 = l12 + 1) {
			fRec4_perm[l12] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l13 = 0; l13 < 4; l13 = l13 + 1) {
			fRec16_perm[l13] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l14 = 0; l14 < 4; l14 = l14 + 1) {
			fRec18_perm[l14] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l15 = 0; l15 < 4; l15 = l15 + 1) {
			fRec17_perm[l15] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l16 = 0; l16 < 4; l16 = l16 + 1) {
			fRec19_perm[l16] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l17 = 0; l17 < 524288; l17 = l17 + 1) {
			fYec0[l17] = 0.0f;
		}
		fYec0_idx = 0;
		fYec0_idx_save = 0;
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l18 = 0; l18 < 4; l18 = l18 + 1) {
			fYec1_perm[l18] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l19 = 0; l19 < 4; l19 = l19 + 1) {
			fRec3_perm[l19] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l20 = 0; l20 < 4; l20 = l20 + 1) {
			fRec2_perm[l20] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l21 = 0; l21 < 4; l21 = l21 + 1) {
			fRec21_perm[l21] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l22 = 0; l22 < 4; l22 = l22 + 1) {
			fRec20_perm[l22] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l23 = 0; l23 < 4; l23 = l23 + 1) {
			fRec22_perm[l23] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l24 = 0; l24 < 4; l24 = l24 + 1) {
			fRec0_perm[l24] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l25 = 0; l25 < 4; l25 = l25 + 1) {
			fRec25_perm[l25] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l26 = 0; l26 < 524288; l26 = l26 + 1) {
			fYec2[l26] = 0.0f;
		}
		fYec2_idx = 0;
		fYec2_idx_save = 0;
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l27 = 0; l27 < 4; l27 = l27 + 1) {
			fYec3_perm[l27] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l28 = 0; l28 < 4; l28 = l28 + 1) {
			fRec24_perm[l28] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l29 = 0; l29 < 4; l29 = l29 + 1) {
			fRec23_perm[l29] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l30 = 0; l30 < 4; l30 = l30 + 1) {
			fRec27_perm[l30] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l31 = 0; l31 < 4; l31 = l31 + 1) {
			fRec26_perm[l31] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l32 = 0; l32 < 4; l32 = l32 + 1) {
			fRec1_perm[l32] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l33 = 0; l33 < 4; l33 = l33 + 1) {
			fRec28_perm[l33] = 0.0f;
		}
	}
	
	virtual void init(int sample_rate) {
		classInit(sample_rate);
		instanceInit(sample_rate);
	}
	
	virtual void instanceInit(int sample_rate) {
		instanceConstants(sample_rate);
		instanceResetUserInterface();
		instanceClear();
	}
	
	virtual CFBDelayDsp* clone() {
		return new CFBDelayDsp(*this);
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("CFBDelay - Cross Feedback Dynamic Delay");
		ui_interface->addNumEntry("bpm", &fEntry6, FAUSTFLOAT(1.2e+02f), FAUSTFLOAT(5e+01f), FAUSTFLOAT(3e+02f), FAUSTFLOAT(0.01f));
		ui_interface->addVerticalSlider("delay/damping/0", &fVslider30, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("delay/damping/1", &fVslider31, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("delay/damping/2", &fVslider32, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("delay/damping/3", &fVslider33, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("delay/damping/4", &fVslider34, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addHorizontalBargraph("delay/done", &fHbargraph0, FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f));
		ui_interface->addVerticalSlider("delay/drywet/0", &fVslider35, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("delay/drywet/1", &fVslider36, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("delay/drywet/2", &fVslider37, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("delay/drywet/3", &fVslider38, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("delay/drywet/4", &fVslider39, FAUSTFLOAT(0.3f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("delay/feedback/0", &fVslider4, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.99f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("delay/feedback/1", &fVslider21, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.99f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("delay/feedback/2", &fVslider22, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.99f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("delay/feedback/3", &fVslider23, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.99f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("delay/feedback/4", &fVslider24, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.99f), FAUSTFLOAT(0.0f));
		ui_interface->addHorizontalSlider("delay/link", &fHslider1, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("delay/onoff", &fHslider2, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("delay/spread/0", &fVslider25, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("delay/spread/1", &fVslider26, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("delay/spread/2", &fVslider27, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("delay/spread/3", &fVslider28, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("delay/spread/4", &fVslider29, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addHorizontalSlider("delay/sync", &fHslider0, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fVslider0, "conversion", "time");
		ui_interface->declare(&fVslider0, "mapping", "skew3");
		ui_interface->addVerticalSlider("delay/timel/0", &fVslider0, FAUSTFLOAT(1.2e+02f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(2e+03f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fVslider5, "conversion", "time");
		ui_interface->declare(&fVslider5, "mapping", "skew3");
		ui_interface->addVerticalSlider("delay/timel/1", &fVslider5, FAUSTFLOAT(1.2e+02f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(2e+03f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fVslider6, "conversion", "time");
		ui_interface->declare(&fVslider6, "mapping", "skew3");
		ui_interface->addVerticalSlider("delay/timel/2", &fVslider6, FAUSTFLOAT(1.2e+02f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(2e+03f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fVslider7, "conversion", "time");
		ui_interface->declare(&fVslider7, "mapping", "skew3");
		ui_interface->addVerticalSlider("delay/timel/3", &fVslider7, FAUSTFLOAT(1.2e+02f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(2e+03f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fVslider8, "conversion", "time");
		ui_interface->declare(&fVslider8, "mapping", "skew3");
		ui_interface->addVerticalSlider("delay/timel/4", &fVslider8, FAUSTFLOAT(1.2e+02f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(2e+03f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fVslider1, "conversion", "synceddelay");
		ui_interface->declare(&fVslider1, "mapping", "stepped");
		ui_interface->addVerticalSlider("delay/timels/0", &fVslider1, FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fVslider9, "conversion", "synceddelay");
		ui_interface->declare(&fVslider9, "mapping", "stepped");
		ui_interface->addVerticalSlider("delay/timels/1", &fVslider9, FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fVslider10, "conversion", "synceddelay");
		ui_interface->declare(&fVslider10, "mapping", "stepped");
		ui_interface->addVerticalSlider("delay/timels/2", &fVslider10, FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fVslider11, "conversion", "synceddelay");
		ui_interface->declare(&fVslider11, "mapping", "stepped");
		ui_interface->addVerticalSlider("delay/timels/3", &fVslider11, FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fVslider12, "conversion", "synceddelay");
		ui_interface->declare(&fVslider12, "mapping", "stepped");
		ui_interface->addVerticalSlider("delay/timels/4", &fVslider12, FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fVslider2, "conversion", "time");
		ui_interface->declare(&fVslider2, "mapping", "skew3");
		ui_interface->addVerticalSlider("delay/timer/0", &fVslider2, FAUSTFLOAT(1.8e+02f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(2e+03f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fVslider13, "conversion", "time");
		ui_interface->declare(&fVslider13, "mapping", "skew3");
		ui_interface->addVerticalSlider("delay/timer/1", &fVslider13, FAUSTFLOAT(1.8e+02f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(2e+03f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fVslider14, "conversion", "time");
		ui_interface->declare(&fVslider14, "mapping", "skew3");
		ui_interface->addVerticalSlider("delay/timer/2", &fVslider14, FAUSTFLOAT(1.8e+02f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(2e+03f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fVslider15, "conversion", "time");
		ui_interface->declare(&fVslider15, "mapping", "skew3");
		ui_interface->addVerticalSlider("delay/timer/3", &fVslider15, FAUSTFLOAT(1.8e+02f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(2e+03f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fVslider16, "conversion", "time");
		ui_interface->declare(&fVslider16, "mapping", "skew3");
		ui_interface->addVerticalSlider("delay/timer/4", &fVslider16, FAUSTFLOAT(1.8e+02f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(2e+03f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fVslider3, "conversion", "synceddelay");
		ui_interface->declare(&fVslider3, "mapping", "stepped");
		ui_interface->addVerticalSlider("delay/timers/0", &fVslider3, FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fVslider17, "conversion", "synceddelay");
		ui_interface->declare(&fVslider17, "mapping", "stepped");
		ui_interface->addVerticalSlider("delay/timers/1", &fVslider17, FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fVslider18, "conversion", "synceddelay");
		ui_interface->declare(&fVslider18, "mapping", "stepped");
		ui_interface->addVerticalSlider("delay/timers/2", &fVslider18, FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fVslider19, "conversion", "synceddelay");
		ui_interface->declare(&fVslider19, "mapping", "stepped");
		ui_interface->addVerticalSlider("delay/timers/3", &fVslider19, FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fVslider20, "conversion", "synceddelay");
		ui_interface->declare(&fVslider20, "mapping", "stepped");
		ui_interface->addVerticalSlider("delay/timers/4", &fVslider20, FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalBargraph("done", &fHbargraph1, FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f));
		ui_interface->addNumEntry("gate", &fEntry0, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addNumEntry("noteOffVelocity", &fEntry4, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addNumEntry("noteOnVelocity", &fEntry1, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addNumEntry("notePitchbend", &fEntry3, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addNumEntry("notePressure", &fEntry5, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addNumEntry("noteTimbre", &fEntry2, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0_ptr = inputs[0];
		FAUSTFLOAT* input1_ptr = inputs[1];
		FAUSTFLOAT* input2_ptr = inputs[2];
		FAUSTFLOAT* input3_ptr = inputs[3];
		FAUSTFLOAT* input4_ptr = inputs[4];
		FAUSTFLOAT* input5_ptr = inputs[5];
		FAUSTFLOAT* input6_ptr = inputs[6];
		FAUSTFLOAT* input7_ptr = inputs[7];
		FAUSTFLOAT* output0_ptr = outputs[0];
		FAUSTFLOAT* output1_ptr = outputs[1];
		float fZec0[8];
		float fZec1[8];
		float fRec5_tmp[12];
		float* fRec5 = &fRec5_tmp[4];
		float fSlow0 = static_cast<float>(fVslider0);
		float fSlow1 = static_cast<float>(fEntry0);
		float fVec0_tmp[12];
		float* fVec0 = &fVec0_tmp[4];
		int iSlow2 = fSlow1 == 0.0f;
		float fZec2[8];
		float fZec3[8];
		float fRec6_tmp[12];
		float* fRec6 = &fRec6_tmp[4];
		float fSlow3 = static_cast<float>(fEntry1);
		float fRec7_tmp[12];
		float* fRec7 = &fRec7_tmp[4];
		float fSlow4 = static_cast<float>(fEntry2);
		float fRec8_tmp[12];
		float* fRec8 = &fRec8_tmp[4];
		float fSlow5 = static_cast<float>(fEntry3);
		float fRec9_tmp[12];
		float* fRec9 = &fRec9_tmp[4];
		float fSlow6 = static_cast<float>(fEntry4);
		float fRec10_tmp[12];
		float* fRec10 = &fRec10_tmp[4];
		float fSlow7 = static_cast<float>(fEntry5);
		float fRec11_tmp[12];
		float* fRec11 = &fRec11_tmp[4];
		float fSlow8 = static_cast<float>(fVslider1);
		float fRec12_tmp[12];
		float* fRec12 = &fRec12_tmp[4];
		float fSlow9 = static_cast<float>(fVslider2);
		float fRec13_tmp[12];
		float* fRec13 = &fRec13_tmp[4];
		float fSlow10 = static_cast<float>(fVslider3);
		float fRec14_tmp[12];
		float* fRec14 = &fRec14_tmp[4];
		float fSlow11 = static_cast<float>(fVslider4);
		float fRec15_tmp[12];
		float* fRec15 = &fRec15_tmp[4];
		float fSlow12 = static_cast<float>(fHslider0);
		int iSlow13 = static_cast<int>(fSlow12);
		float fSlow14 = static_cast<float>(fVslider5);
		int iSlow15 = static_cast<int>(fSlow14);
		float fSlow16 = static_cast<float>(fVslider6);
		float fSlow17 = fSlow14 + -1.0f;
		int iSlow18 = fSlow17 >= 6.0f;
		int iSlow19 = fSlow17 >= 3.0f;
		int iSlow20 = fSlow17 >= 2.0f;
		int iSlow21 = fSlow17 >= 1.0f;
		int iSlow22 = fSlow17 >= 5.0f;
		int iSlow23 = fSlow17 >= 4.0f;
		int iSlow24 = fSlow17 >= 9.0f;
		int iSlow25 = fSlow17 >= 8.0f;
		int iSlow26 = fSlow17 >= 7.0f;
		int iSlow27 = fSlow17 >= 1e+01f;
		float fSlow28 = static_cast<float>(fVslider7);
		int iSlow29 = static_cast<int>(fSlow28);
		float fSlow30 = static_cast<float>(fVslider8);
		float fSlow31 = fSlow28 + -1.0f;
		int iSlow32 = fSlow31 >= 6.0f;
		int iSlow33 = fSlow31 >= 3.0f;
		int iSlow34 = fSlow31 >= 2.0f;
		int iSlow35 = fSlow31 >= 1.0f;
		int iSlow36 = fSlow31 >= 5.0f;
		int iSlow37 = fSlow31 >= 4.0f;
		int iSlow38 = fSlow31 >= 9.0f;
		int iSlow39 = fSlow31 >= 8.0f;
		int iSlow40 = fSlow31 >= 7.0f;
		int iSlow41 = fSlow31 >= 1e+01f;
		float fSlow42 = static_cast<float>(fVslider9);
		int iSlow43 = static_cast<int>(fSlow42);
		float fSlow44 = static_cast<float>(fVslider10);
		float fSlow45 = fSlow42 + -1.0f;
		int iSlow46 = fSlow45 >= 6.0f;
		int iSlow47 = fSlow45 >= 3.0f;
		int iSlow48 = fSlow45 >= 2.0f;
		int iSlow49 = fSlow45 >= 1.0f;
		int iSlow50 = fSlow45 >= 5.0f;
		int iSlow51 = fSlow45 >= 4.0f;
		int iSlow52 = fSlow45 >= 9.0f;
		int iSlow53 = fSlow45 >= 8.0f;
		int iSlow54 = fSlow45 >= 7.0f;
		int iSlow55 = fSlow45 >= 1e+01f;
		float fSlow56 = static_cast<float>(fVslider11);
		int iSlow57 = static_cast<int>(fSlow56);
		float fSlow58 = static_cast<float>(fVslider12);
		float fSlow59 = fSlow56 + -1.0f;
		int iSlow60 = fSlow59 >= 6.0f;
		int iSlow61 = fSlow59 >= 3.0f;
		int iSlow62 = fSlow59 >= 2.0f;
		int iSlow63 = fSlow59 >= 1.0f;
		int iSlow64 = fSlow59 >= 5.0f;
		int iSlow65 = fSlow59 >= 4.0f;
		int iSlow66 = fSlow59 >= 9.0f;
		int iSlow67 = fSlow59 >= 8.0f;
		int iSlow68 = fSlow59 >= 7.0f;
		int iSlow69 = fSlow59 >= 1e+01f;
		int iZec4[8];
		float fSlow70 = static_cast<float>(fEntry6);
		float fSlow71 = 15.0f / fSlow70;
		float fSlow72 = 1.2e+02f / fSlow70;
		float fSlow73 = 2.4e+02f / fSlow70;
		float fZec5[8];
		float fZec6[8];
		float fSlow74 = static_cast<float>(fHslider1);
		int iSlow75 = static_cast<int>(fSlow74);
		float fSlow76 = static_cast<float>(fVslider13);
		int iSlow77 = static_cast<int>(fSlow76);
		float fSlow78 = static_cast<float>(fVslider14);
		float fSlow79 = fSlow76 + -1.0f;
		int iSlow80 = fSlow79 >= 6.0f;
		int iSlow81 = fSlow79 >= 3.0f;
		int iSlow82 = fSlow79 >= 2.0f;
		int iSlow83 = fSlow79 >= 1.0f;
		int iSlow84 = fSlow79 >= 5.0f;
		int iSlow85 = fSlow79 >= 4.0f;
		int iSlow86 = fSlow79 >= 9.0f;
		int iSlow87 = fSlow79 >= 8.0f;
		int iSlow88 = fSlow79 >= 7.0f;
		int iSlow89 = fSlow79 >= 1e+01f;
		float fSlow90 = static_cast<float>(fVslider15);
		int iSlow91 = static_cast<int>(fSlow90);
		float fSlow92 = static_cast<float>(fVslider16);
		float fSlow93 = fSlow90 + -1.0f;
		int iSlow94 = fSlow93 >= 6.0f;
		int iSlow95 = fSlow93 >= 3.0f;
		int iSlow96 = fSlow93 >= 2.0f;
		int iSlow97 = fSlow93 >= 1.0f;
		int iSlow98 = fSlow93 >= 5.0f;
		int iSlow99 = fSlow93 >= 4.0f;
		int iSlow100 = fSlow93 >= 9.0f;
		int iSlow101 = fSlow93 >= 8.0f;
		int iSlow102 = fSlow93 >= 7.0f;
		int iSlow103 = fSlow93 >= 1e+01f;
		float fSlow104 = static_cast<float>(fVslider17);
		int iSlow105 = static_cast<int>(fSlow104);
		float fSlow106 = static_cast<float>(fVslider18);
		float fSlow107 = fSlow104 + -1.0f;
		int iSlow108 = fSlow107 >= 6.0f;
		int iSlow109 = fSlow107 >= 3.0f;
		int iSlow110 = fSlow107 >= 2.0f;
		int iSlow111 = fSlow107 >= 1.0f;
		int iSlow112 = fSlow107 >= 5.0f;
		int iSlow113 = fSlow107 >= 4.0f;
		int iSlow114 = fSlow107 >= 9.0f;
		int iSlow115 = fSlow107 >= 8.0f;
		int iSlow116 = fSlow107 >= 7.0f;
		int iSlow117 = fSlow107 >= 1e+01f;
		float fSlow118 = static_cast<float>(fVslider19);
		int iSlow119 = static_cast<int>(fSlow118);
		float fSlow120 = static_cast<float>(fVslider20);
		float fSlow121 = fSlow118 + -1.0f;
		int iSlow122 = fSlow121 >= 6.0f;
		int iSlow123 = fSlow121 >= 3.0f;
		int iSlow124 = fSlow121 >= 2.0f;
		int iSlow125 = fSlow121 >= 1.0f;
		int iSlow126 = fSlow121 >= 5.0f;
		int iSlow127 = fSlow121 >= 4.0f;
		int iSlow128 = fSlow121 >= 9.0f;
		int iSlow129 = fSlow121 >= 8.0f;
		int iSlow130 = fSlow121 >= 7.0f;
		int iSlow131 = fSlow121 >= 1e+01f;
		int iZec7[8];
		float fZec8[8];
		float fSlow132 = static_cast<float>(fVslider21);
		int iSlow133 = static_cast<int>(fSlow132);
		float fSlow134 = static_cast<float>(fVslider22);
		float fSlow135 = fSlow132 + -1.0f;
		int iSlow136 = fSlow135 >= 6.0f;
		int iSlow137 = fSlow135 >= 3.0f;
		int iSlow138 = fSlow135 >= 2.0f;
		int iSlow139 = fSlow135 >= 1.0f;
		int iSlow140 = fSlow135 >= 5.0f;
		int iSlow141 = fSlow135 >= 4.0f;
		int iSlow142 = fSlow135 >= 9.0f;
		int iSlow143 = fSlow135 >= 8.0f;
		int iSlow144 = fSlow135 >= 7.0f;
		int iSlow145 = fSlow135 >= 1e+01f;
		float fSlow146 = static_cast<float>(fVslider23);
		int iSlow147 = static_cast<int>(fSlow146);
		float fSlow148 = static_cast<float>(fVslider24);
		float fSlow149 = fSlow146 + -1.0f;
		int iSlow150 = fSlow149 >= 6.0f;
		int iSlow151 = fSlow149 >= 3.0f;
		int iSlow152 = fSlow149 >= 2.0f;
		int iSlow153 = fSlow149 >= 1.0f;
		int iSlow154 = fSlow149 >= 5.0f;
		int iSlow155 = fSlow149 >= 4.0f;
		int iSlow156 = fSlow149 >= 9.0f;
		int iSlow157 = fSlow149 >= 8.0f;
		int iSlow158 = fSlow149 >= 7.0f;
		int iSlow159 = fSlow149 >= 1e+01f;
		float fZec9[8];
		float fZec10[8];
		float fRec4_tmp[12];
		float* fRec4 = &fRec4_tmp[4];
		float fSlow160 = static_cast<float>(fVslider25);
		float fRec16_tmp[12];
		float* fRec16 = &fRec16_tmp[4];
		float fRec18_tmp[12];
		float* fRec18 = &fRec18_tmp[4];
		float fRec17_tmp[12];
		float* fRec17 = &fRec17_tmp[4];
		float fZec11[8];
		float fRec19_tmp[12];
		float* fRec19 = &fRec19_tmp[4];
		float fSlow161 = static_cast<float>(fHslider2);
		int iSlow162 = static_cast<int>(1.0f - fSlow161);
		int iSlow163 = static_cast<int>(fSlow161);
		float fZec12[8];
		float fZec13[8];
		float fSlow164 = static_cast<float>(fVslider26);
		int iSlow165 = static_cast<int>(fSlow164);
		float fSlow166 = static_cast<float>(fVslider27);
		float fSlow167 = fSlow164 + -1.0f;
		int iSlow168 = fSlow167 >= 6.0f;
		int iSlow169 = fSlow167 >= 3.0f;
		int iSlow170 = fSlow167 >= 2.0f;
		int iSlow171 = fSlow167 >= 1.0f;
		int iSlow172 = fSlow167 >= 5.0f;
		int iSlow173 = fSlow167 >= 4.0f;
		int iSlow174 = fSlow167 >= 9.0f;
		int iSlow175 = fSlow167 >= 8.0f;
		int iSlow176 = fSlow167 >= 7.0f;
		int iSlow177 = fSlow167 >= 1e+01f;
		float fSlow178 = static_cast<float>(fVslider28);
		int iSlow179 = static_cast<int>(fSlow178);
		float fSlow180 = static_cast<float>(fVslider29);
		float fSlow181 = fSlow178 + -1.0f;
		int iSlow182 = fSlow181 >= 6.0f;
		int iSlow183 = fSlow181 >= 3.0f;
		int iSlow184 = fSlow181 >= 2.0f;
		int iSlow185 = fSlow181 >= 1.0f;
		int iSlow186 = fSlow181 >= 5.0f;
		int iSlow187 = fSlow181 >= 4.0f;
		int iSlow188 = fSlow181 >= 9.0f;
		int iSlow189 = fSlow181 >= 8.0f;
		int iSlow190 = fSlow181 >= 7.0f;
		int iSlow191 = fSlow181 >= 1e+01f;
		float fZec14[8];
		float fZec15[8];
		float fZec16[8];
		float fZec17[8];
		float fZec18[8];
		float fZec19[8];
		int iZec20[8];
		float fZec21[8];
		float fYec1_tmp[12];
		float* fYec1 = &fYec1_tmp[4];
		float fRec3_tmp[12];
		float* fRec3 = &fRec3_tmp[4];
		float fRec2_tmp[12];
		float* fRec2 = &fRec2_tmp[4];
		float fRec21_tmp[12];
		float* fRec21 = &fRec21_tmp[4];
		float fRec20_tmp[12];
		float* fRec20 = &fRec20_tmp[4];
		float fSlow192 = static_cast<float>(fVslider30);
		float fRec22_tmp[12];
		float* fRec22 = &fRec22_tmp[4];
		float fSlow193 = static_cast<float>(fVslider31);
		int iSlow194 = static_cast<int>(fSlow193);
		float fSlow195 = static_cast<float>(fVslider32);
		float fSlow196 = fSlow193 + -1.0f;
		int iSlow197 = fSlow196 >= 6.0f;
		int iSlow198 = fSlow196 >= 3.0f;
		int iSlow199 = fSlow196 >= 2.0f;
		int iSlow200 = fSlow196 >= 1.0f;
		int iSlow201 = fSlow196 >= 5.0f;
		int iSlow202 = fSlow196 >= 4.0f;
		int iSlow203 = fSlow196 >= 9.0f;
		int iSlow204 = fSlow196 >= 8.0f;
		int iSlow205 = fSlow196 >= 7.0f;
		int iSlow206 = fSlow196 >= 1e+01f;
		float fSlow207 = static_cast<float>(fVslider33);
		int iSlow208 = static_cast<int>(fSlow207);
		float fSlow209 = static_cast<float>(fVslider34);
		float fSlow210 = fSlow207 + -1.0f;
		int iSlow211 = fSlow210 >= 6.0f;
		int iSlow212 = fSlow210 >= 3.0f;
		int iSlow213 = fSlow210 >= 2.0f;
		int iSlow214 = fSlow210 >= 1.0f;
		int iSlow215 = fSlow210 >= 5.0f;
		int iSlow216 = fSlow210 >= 4.0f;
		int iSlow217 = fSlow210 >= 9.0f;
		int iSlow218 = fSlow210 >= 8.0f;
		int iSlow219 = fSlow210 >= 7.0f;
		int iSlow220 = fSlow210 >= 1e+01f;
		float fZec22[8];
		float fRec0_tmp[12];
		float* fRec0 = &fRec0_tmp[4];
		float fRec25_tmp[12];
		float* fRec25 = &fRec25_tmp[4];
		int iZec23[8];
		float fZec24[8];
		float fYec3_tmp[12];
		float* fYec3 = &fYec3_tmp[4];
		float fRec24_tmp[12];
		float* fRec24 = &fRec24_tmp[4];
		float fRec23_tmp[12];
		float* fRec23 = &fRec23_tmp[4];
		float fRec27_tmp[12];
		float* fRec27 = &fRec27_tmp[4];
		float fRec26_tmp[12];
		float* fRec26 = &fRec26_tmp[4];
		float fRec1_tmp[12];
		float* fRec1 = &fRec1_tmp[4];
		float fSlow221 = static_cast<float>(fVslider35);
		float fRec28_tmp[12];
		float* fRec28 = &fRec28_tmp[4];
		float fSlow222 = static_cast<float>(fVslider36);
		int iSlow223 = static_cast<int>(fSlow222);
		float fSlow224 = static_cast<float>(fVslider37);
		float fSlow225 = fSlow222 + -1.0f;
		int iSlow226 = fSlow225 >= 6.0f;
		int iSlow227 = fSlow225 >= 3.0f;
		int iSlow228 = fSlow225 >= 2.0f;
		int iSlow229 = fSlow225 >= 1.0f;
		int iSlow230 = fSlow225 >= 5.0f;
		int iSlow231 = fSlow225 >= 4.0f;
		int iSlow232 = fSlow225 >= 9.0f;
		int iSlow233 = fSlow225 >= 8.0f;
		int iSlow234 = fSlow225 >= 7.0f;
		int iSlow235 = fSlow225 >= 1e+01f;
		float fSlow236 = static_cast<float>(fVslider38);
		int iSlow237 = static_cast<int>(fSlow236);
		float fSlow238 = static_cast<float>(fVslider39);
		float fSlow239 = fSlow236 + -1.0f;
		int iSlow240 = fSlow239 >= 6.0f;
		int iSlow241 = fSlow239 >= 3.0f;
		int iSlow242 = fSlow239 >= 2.0f;
		int iSlow243 = fSlow239 >= 1.0f;
		int iSlow244 = fSlow239 >= 5.0f;
		int iSlow245 = fSlow239 >= 4.0f;
		int iSlow246 = fSlow239 >= 9.0f;
		int iSlow247 = fSlow239 >= 8.0f;
		int iSlow248 = fSlow239 >= 7.0f;
		int iSlow249 = fSlow239 >= 1e+01f;
		float fZec25[8];
		float fZec26[8];
		int vindex = 0;
		/* Main loop */
		for (vindex = 0; vindex <= (count - 8); vindex = vindex + 8) {
			FAUSTFLOAT* input0 = &input0_ptr[vindex];
			FAUSTFLOAT* input1 = &input1_ptr[vindex];
			FAUSTFLOAT* input2 = &input2_ptr[vindex];
			FAUSTFLOAT* input3 = &input3_ptr[vindex];
			FAUSTFLOAT* input4 = &input4_ptr[vindex];
			FAUSTFLOAT* input5 = &input5_ptr[vindex];
			FAUSTFLOAT* input6 = &input6_ptr[vindex];
			FAUSTFLOAT* input7 = &input7_ptr[vindex];
			FAUSTFLOAT* output0 = &output0_ptr[vindex];
			FAUSTFLOAT* output1 = &output1_ptr[vindex];
			int vsize = 8;
			/* Vectorizable loop 0 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j2 = 0; j2 < 4; j2 = j2 + 1) {
				fVec0_tmp[j2] = fVec0_perm[j2];
			}
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fVec0[i] = fSlow1;
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j3 = 0; j3 < 4; j3 = j3 + 1) {
				fVec0_perm[j3] = fVec0_tmp[vsize + j3];
			}
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec2[i] = static_cast<float>((fSlow1 == fVec0[i - 1]) | iSlow2);
			}
			/* Vectorizable loop 1 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec3[i] = 1.0f - fConst3 * fZec2[i];
			}
			/* Recursive loop 2 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j6 = 0; j6 < 4; j6 = j6 + 1) {
				fRec7_tmp[j6] = fRec7_perm[j6];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec7[i] = fSlow3 * fZec3[i] + fConst3 * fZec2[i] * fRec7[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j7 = 0; j7 < 4; j7 = j7 + 1) {
				fRec7_perm[j7] = fRec7_tmp[vsize + j7];
			}
			/* Recursive loop 3 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j8 = 0; j8 < 4; j8 = j8 + 1) {
				fRec8_tmp[j8] = fRec8_perm[j8];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec8[i] = fSlow4 * fZec3[i] + fConst3 * fZec2[i] * fRec8[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j9 = 0; j9 < 4; j9 = j9 + 1) {
				fRec8_perm[j9] = fRec8_tmp[vsize + j9];
			}
			/* Recursive loop 4 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j10 = 0; j10 < 4; j10 = j10 + 1) {
				fRec9_tmp[j10] = fRec9_perm[j10];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec9[i] = fSlow5 * fZec3[i] + fConst3 * fZec2[i] * fRec9[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j11 = 0; j11 < 4; j11 = j11 + 1) {
				fRec9_perm[j11] = fRec9_tmp[vsize + j11];
			}
			/* Recursive loop 5 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j12 = 0; j12 < 4; j12 = j12 + 1) {
				fRec10_tmp[j12] = fRec10_perm[j12];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec10[i] = fSlow6 * fZec3[i] + fConst3 * fZec2[i] * fRec10[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j13 = 0; j13 < 4; j13 = j13 + 1) {
				fRec10_perm[j13] = fRec10_tmp[vsize + j13];
			}
			/* Recursive loop 6 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j14 = 0; j14 < 4; j14 = j14 + 1) {
				fRec11_tmp[j14] = fRec11_perm[j14];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec11[i] = fSlow7 * fZec3[i] + fConst3 * fZec2[i] * fRec11[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j15 = 0; j15 < 4; j15 = j15 + 1) {
				fRec11_perm[j15] = fRec11_tmp[vsize + j15];
			}
			/* Recursive loop 7 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j16 = 0; j16 < 4; j16 = j16 + 1) {
				fRec12_tmp[j16] = fRec12_perm[j16];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec12[i] = fSlow8 * fZec3[i] + fConst3 * fZec2[i] * fRec12[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j17 = 0; j17 < 4; j17 = j17 + 1) {
				fRec12_perm[j17] = fRec12_tmp[vsize + j17];
			}
			/* Recursive loop 8 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j4 = 0; j4 < 4; j4 = j4 + 1) {
				fRec6_tmp[j4] = fRec6_perm[j4];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec6[i] = fSlow0 * fZec3[i] + fConst3 * fZec2[i] * fRec6[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j5 = 0; j5 < 4; j5 = j5 + 1) {
				fRec6_perm[j5] = fRec6_tmp[vsize + j5];
			}
			/* Vectorizable loop 9 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec4[i] = static_cast<int>(std::floor(8.0f * std::min<float>(1.0f, std::max<float>(0.0f, fRec12[i] + ((iSlow43) ? fSlow44 * ((iSlow46) ? ((iSlow52) ? ((iSlow55) ? fRec11[i] : fRec10[i]) : ((iSlow53) ? fRec9[i] : ((iSlow54) ? fRec8[i] : fRec7[i]))) : ((iSlow47) ? ((iSlow50) ? static_cast<float>(input7[i]) : ((iSlow51) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow48) ? static_cast<float>(input4[i]) : ((iSlow49) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f) + ((iSlow57) ? fSlow58 * ((iSlow60) ? ((iSlow66) ? ((iSlow69) ? fRec11[i] : fRec10[i]) : ((iSlow67) ? fRec9[i] : ((iSlow68) ? fRec8[i] : fRec7[i]))) : ((iSlow61) ? ((iSlow64) ? static_cast<float>(input7[i]) : ((iSlow65) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow62) ? static_cast<float>(input4[i]) : ((iSlow63) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f))) + 1.0f));
			}
			/* Recursive loop 10 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j20 = 0; j20 < 4; j20 = j20 + 1) {
				fRec14_tmp[j20] = fRec14_perm[j20];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec14[i] = fSlow10 * fZec3[i] + fConst3 * fZec2[i] * fRec14[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j21 = 0; j21 < 4; j21 = j21 + 1) {
				fRec14_perm[j21] = fRec14_tmp[vsize + j21];
			}
			/* Vectorizable loop 11 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec5[i] = ((iSlow13) ? ((iZec4[i] == 8) ? fSlow73 : ((iZec4[i] == 7) ? fSlow72 : fSlow71 * static_cast<float>(iZec4[i]))) : 0.001f * (1.99e+03f * std::min<float>(1.0f, std::max<float>(0.0f, fRec6[i] + ((iSlow15) ? fSlow16 * ((iSlow18) ? ((iSlow24) ? ((iSlow27) ? fRec11[i] : fRec10[i]) : ((iSlow25) ? fRec9[i] : ((iSlow26) ? fRec8[i] : fRec7[i]))) : ((iSlow19) ? ((iSlow22) ? static_cast<float>(input7[i]) : ((iSlow23) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow20) ? static_cast<float>(input4[i]) : ((iSlow21) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f) + ((iSlow29) ? fSlow30 * ((iSlow32) ? ((iSlow38) ? ((iSlow41) ? fRec11[i] : fRec10[i]) : ((iSlow39) ? fRec9[i] : ((iSlow40) ? fRec8[i] : fRec7[i]))) : ((iSlow33) ? ((iSlow36) ? static_cast<float>(input7[i]) : ((iSlow37) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow34) ? static_cast<float>(input4[i]) : ((iSlow35) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f))) + 1e+01f));
			}
			/* Vectorizable loop 12 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec0[i] = std::fabs(static_cast<float>(input0[i]) + static_cast<float>(input1[i]));
			}
			/* Recursive loop 13 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j18 = 0; j18 < 4; j18 = j18 + 1) {
				fRec13_tmp[j18] = fRec13_perm[j18];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec13[i] = fSlow9 * fZec3[i] + fConst3 * fZec2[i] * fRec13[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j19 = 0; j19 < 4; j19 = j19 + 1) {
				fRec13_perm[j19] = fRec13_tmp[vsize + j19];
			}
			/* Recursive loop 14 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j22 = 0; j22 < 4; j22 = j22 + 1) {
				fRec15_tmp[j22] = fRec15_perm[j22];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec15[i] = fSlow11 * fZec3[i] + fConst3 * fZec2[i] * fRec15[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j23 = 0; j23 < 4; j23 = j23 + 1) {
				fRec15_perm[j23] = fRec15_tmp[vsize + j23];
			}
			/* Vectorizable loop 15 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec6[i] = fConst0 * fZec5[i];
			}
			/* Vectorizable loop 16 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec7[i] = static_cast<int>(std::floor(8.0f * std::min<float>(1.0f, std::max<float>(0.0f, fRec14[i] + ((iSlow105) ? fSlow106 * ((iSlow108) ? ((iSlow114) ? ((iSlow117) ? fRec11[i] : fRec10[i]) : ((iSlow115) ? fRec9[i] : ((iSlow116) ? fRec8[i] : fRec7[i]))) : ((iSlow109) ? ((iSlow112) ? static_cast<float>(input7[i]) : ((iSlow113) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow110) ? static_cast<float>(input4[i]) : ((iSlow111) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f) + ((iSlow119) ? fSlow120 * ((iSlow122) ? ((iSlow128) ? ((iSlow131) ? fRec11[i] : fRec10[i]) : ((iSlow129) ? fRec9[i] : ((iSlow130) ? fRec8[i] : fRec7[i]))) : ((iSlow123) ? ((iSlow126) ? static_cast<float>(input7[i]) : ((iSlow127) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow124) ? static_cast<float>(input4[i]) : ((iSlow125) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f))) + 1.0f));
			}
			/* Vectorizable loop 17 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec1[i] = fConst2 * fZec0[i];
			}
			/* Vectorizable loop 18 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec8[i] = ((iSlow75) ? fZec6[i] : fConst0 * ((iSlow13) ? ((iZec7[i] == 8) ? fSlow73 : ((iZec7[i] == 7) ? fSlow72 : fSlow71 * static_cast<float>(iZec7[i]))) : 0.001f * (1.99e+03f * std::min<float>(1.0f, std::max<float>(0.0f, fRec13[i] + ((iSlow77) ? fSlow78 * ((iSlow80) ? ((iSlow86) ? ((iSlow89) ? fRec11[i] : fRec10[i]) : ((iSlow87) ? fRec9[i] : ((iSlow88) ? fRec8[i] : fRec7[i]))) : ((iSlow81) ? ((iSlow84) ? static_cast<float>(input7[i]) : ((iSlow85) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow82) ? static_cast<float>(input4[i]) : ((iSlow83) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f) + ((iSlow91) ? fSlow92 * ((iSlow94) ? ((iSlow100) ? ((iSlow103) ? fRec11[i] : fRec10[i]) : ((iSlow101) ? fRec9[i] : ((iSlow102) ? fRec8[i] : fRec7[i]))) : ((iSlow95) ? ((iSlow98) ? static_cast<float>(input7[i]) : ((iSlow99) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow96) ? static_cast<float>(input4[i]) : ((iSlow97) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f))) + 1e+01f)));
			}
			/* Vectorizable loop 19 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec9[i] = std::min<float>(1.0f, std::max<float>(0.0f, fRec15[i] + ((iSlow133) ? fSlow134 * ((iSlow136) ? ((iSlow142) ? ((iSlow145) ? fRec11[i] : fRec10[i]) : ((iSlow143) ? fRec9[i] : ((iSlow144) ? fRec8[i] : fRec7[i]))) : ((iSlow137) ? ((iSlow140) ? static_cast<float>(input7[i]) : ((iSlow141) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow138) ? static_cast<float>(input4[i]) : ((iSlow139) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f) + ((iSlow147) ? fSlow148 * ((iSlow150) ? ((iSlow156) ? ((iSlow159) ? fRec11[i] : fRec10[i]) : ((iSlow157) ? fRec9[i] : ((iSlow158) ? fRec8[i] : fRec7[i]))) : ((iSlow151) ? ((iSlow154) ? static_cast<float>(input7[i]) : ((iSlow155) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow152) ? static_cast<float>(input4[i]) : ((iSlow153) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f)));
			}
			/* Recursive loop 20 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j0 = 0; j0 < 4; j0 = j0 + 1) {
				fRec5_tmp[j0] = fRec5_perm[j0];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec5[i] = std::max<float>(fZec0[i], fConst1 * fRec5[i - 1] + fZec1[i]);
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j1 = 0; j1 < 4; j1 = j1 + 1) {
				fRec5_perm[j1] = fRec5_tmp[vsize + j1];
			}
			/* Vectorizable loop 21 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec10[i] = std::max<float>(fZec6[i], fZec8[i]) * (1.0f - 5.2983174f / std::log(0.99f * fZec9[i]));
			}
			/* Recursive loop 22 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j28 = 0; j28 < 4; j28 = j28 + 1) {
				fRec18_tmp[j28] = fRec18_perm[j28];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec18[i] = std::max<float>(fZec0[i], fZec1[i] + fConst1 * fRec18[i - 1]);
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j29 = 0; j29 < 4; j29 = j29 + 1) {
				fRec18_perm[j29] = fRec18_tmp[vsize + j29];
			}
			/* Recursive loop 23 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j24 = 0; j24 < 4; j24 = j24 + 1) {
				fRec4_tmp[j24] = fRec4_perm[j24];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec4[i] = (((fRec5[i] > 0.001f) > 0) ? fZec10[i] : std::max<float>(0.0f, fRec4[i - 1] + -1.0f));
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j25 = 0; j25 < 4; j25 = j25 + 1) {
				fRec4_perm[j25] = fRec4_tmp[vsize + j25];
			}
			/* Recursive loop 24 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j26 = 0; j26 < 4; j26 = j26 + 1) {
				fRec16_tmp[j26] = fRec16_perm[j26];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec16[i] = fSlow160 * fZec3[i] + fConst3 * fZec2[i] * fRec16[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j27 = 0; j27 < 4; j27 = j27 + 1) {
				fRec16_perm[j27] = fRec16_tmp[vsize + j27];
			}
			/* Recursive loop 25 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j30 = 0; j30 < 4; j30 = j30 + 1) {
				fRec17_tmp[j30] = fRec17_perm[j30];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec17[i] = (((fRec18[i] > 0.001f) > 0) ? fZec10[i] : std::max<float>(0.0f, fRec17[i - 1] + -1.0f));
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j31 = 0; j31 < 4; j31 = j31 + 1) {
				fRec17_perm[j31] = fRec17_tmp[vsize + j31];
			}
			/* Vectorizable loop 26 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec11[i] = 1.0f - fConst4 * fZec2[i];
			}
			/* Vectorizable loop 27 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fHbargraph0 = static_cast<FAUSTFLOAT>(static_cast<float>(((iSlow163) ? fRec4[i] == 0.0f : 1)));
				fZec12[i] = static_cast<float>(input0[i]);
			}
			/* Vectorizable loop 28 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec14[i] = std::min<float>(1.0f, std::max<float>(0.0f, fRec16[i] + ((iSlow165) ? fSlow166 * ((iSlow168) ? ((iSlow174) ? ((iSlow177) ? fRec11[i] : fRec10[i]) : ((iSlow175) ? fRec9[i] : ((iSlow176) ? fRec8[i] : fRec7[i]))) : ((iSlow169) ? ((iSlow172) ? static_cast<float>(input7[i]) : ((iSlow173) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow170) ? static_cast<float>(input4[i]) : ((iSlow171) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f) + ((iSlow179) ? fSlow180 * ((iSlow182) ? ((iSlow188) ? ((iSlow191) ? fRec11[i] : fRec10[i]) : ((iSlow189) ? fRec9[i] : ((iSlow190) ? fRec8[i] : fRec7[i]))) : ((iSlow183) ? ((iSlow186) ? static_cast<float>(input7[i]) : ((iSlow187) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow184) ? static_cast<float>(input4[i]) : ((iSlow185) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f)));
			}
			/* Vectorizable loop 29 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fHbargraph1 = static_cast<FAUSTFLOAT>(static_cast<float>(((iSlow163) ? fRec17[i] == 0.0f : 1)));
				fZec17[i] = static_cast<float>(input1[i]);
			}
			/* Recursive loop 30 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j32 = 0; j32 < 4; j32 = j32 + 1) {
				fRec19_tmp[j32] = fRec19_perm[j32];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec19[i] = fConst0 * fZec5[i] * fZec11[i] + fConst4 * fZec2[i] * fRec19[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j33 = 0; j33 < 4; j33 = j33 + 1) {
				fRec19_perm[j33] = fRec19_tmp[vsize + j33];
			}
			/* Vectorizable loop 31 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec13[i] = ((iSlow162) ? 0.0f : fZec12[i]);
			}
			/* Vectorizable loop 32 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec15[i] = std::sin(6.2831855f * fZec14[i] + 1.5707964f) + 1.0f;
			}
			/* Vectorizable loop 33 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec18[i] = ((iSlow162) ? 0.0f : fZec17[i]);
			}
			/* Recursive loop 34 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j44 = 0; j44 < 4; j44 = j44 + 1) {
				fRec22_tmp[j44] = fRec22_perm[j44];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec22[i] = fSlow192 * fZec3[i] + fConst3 * fZec2[i] * fRec22[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j45 = 0; j45 < 4; j45 = j45 + 1) {
				fRec22_perm[j45] = fRec22_tmp[vsize + j45];
			}
			/* Recursive loop 35 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j48 = 0; j48 < 4; j48 = j48 + 1) {
				fRec25_tmp[j48] = fRec25_perm[j48];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec25[i] = fZec8[i] * fZec11[i] + fConst4 * fZec2[i] * fRec25[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j49 = 0; j49 < 4; j49 = j49 + 1) {
				fRec25_perm[j49] = fRec25_tmp[vsize + j49];
			}
			/* Recursive loop 36 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j62 = 0; j62 < 4; j62 = j62 + 1) {
				fRec28_tmp[j62] = fRec28_perm[j62];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec28[i] = fSlow221 * fZec3[i] + fConst3 * fZec2[i] * fRec28[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j63 = 0; j63 < 4; j63 = j63 + 1) {
				fRec28_perm[j63] = fRec28_tmp[vsize + j63];
			}
			/* Vectorizable loop 37 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec16[i] = 1.0f - 0.5f * fZec15[i];
			}
			/* Vectorizable loop 38 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec19[i] = fZec13[i] + fZec18[i];
			}
			/* Vectorizable loop 39 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec20[i] = static_cast<int>(fRec19[i]);
			}
			/* Vectorizable loop 40 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec21[i] = std::floor(fRec19[i]);
			}
			/* Vectorizable loop 41 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec22[i] = std::pow(1e+01f, std::log10(std::max<float>(1.1754944e-38f, 1.0f - std::min<float>(1.0f, std::max<float>(0.0f, fRec22[i] + ((iSlow194) ? fSlow195 * ((iSlow197) ? ((iSlow203) ? ((iSlow206) ? fRec11[i] : fRec10[i]) : ((iSlow204) ? fRec9[i] : ((iSlow205) ? fRec8[i] : fRec7[i]))) : ((iSlow198) ? ((iSlow201) ? static_cast<float>(input7[i]) : ((iSlow202) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow199) ? static_cast<float>(input4[i]) : ((iSlow200) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f) + ((iSlow208) ? fSlow209 * ((iSlow211) ? ((iSlow217) ? ((iSlow220) ? fRec11[i] : fRec10[i]) : ((iSlow218) ? fRec9[i] : ((iSlow219) ? fRec8[i] : fRec7[i]))) : ((iSlow212) ? ((iSlow215) ? static_cast<float>(input7[i]) : ((iSlow216) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow213) ? static_cast<float>(input4[i]) : ((iSlow214) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f))))));
			}
			/* Vectorizable loop 42 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec23[i] = static_cast<int>(fRec25[i]);
			}
			/* Vectorizable loop 43 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec24[i] = std::floor(fRec25[i]);
			}
			/* Vectorizable loop 44 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec25[i] = std::min<float>(1.0f, std::max<float>(0.0f, fRec28[i] + ((iSlow223) ? fSlow224 * ((iSlow226) ? ((iSlow232) ? ((iSlow235) ? fRec11[i] : fRec10[i]) : ((iSlow233) ? fRec9[i] : ((iSlow234) ? fRec8[i] : fRec7[i]))) : ((iSlow227) ? ((iSlow230) ? static_cast<float>(input7[i]) : ((iSlow231) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow228) ? static_cast<float>(input4[i]) : ((iSlow229) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f) + ((iSlow237) ? fSlow238 * ((iSlow240) ? ((iSlow246) ? ((iSlow249) ? fRec11[i] : fRec10[i]) : ((iSlow247) ? fRec9[i] : ((iSlow248) ? fRec8[i] : fRec7[i]))) : ((iSlow241) ? ((iSlow244) ? static_cast<float>(input7[i]) : ((iSlow245) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow242) ? static_cast<float>(input4[i]) : ((iSlow243) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f)));
			}
			/* Recursive loop 45 */
			/* Pre code */
			fYec0_idx = (fYec0_idx + fYec0_idx_save) & 524287;
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j34 = 0; j34 < 4; j34 = j34 + 1) {
				fYec1_tmp[j34] = fYec1_perm[j34];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j36 = 0; j36 < 4; j36 = j36 + 1) {
				fRec3_tmp[j36] = fRec3_perm[j36];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j38 = 0; j38 < 4; j38 = j38 + 1) {
				fRec2_tmp[j38] = fRec2_perm[j38];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j40 = 0; j40 < 4; j40 = j40 + 1) {
				fRec21_tmp[j40] = fRec21_perm[j40];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j42 = 0; j42 < 4; j42 = j42 + 1) {
				fRec20_tmp[j42] = fRec20_perm[j42];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j46 = 0; j46 < 4; j46 = j46 + 1) {
				fRec0_tmp[j46] = fRec0_perm[j46];
			}
			fYec2_idx = (fYec2_idx + fYec2_idx_save) & 524287;
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j50 = 0; j50 < 4; j50 = j50 + 1) {
				fYec3_tmp[j50] = fYec3_perm[j50];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j52 = 0; j52 < 4; j52 = j52 + 1) {
				fRec24_tmp[j52] = fRec24_perm[j52];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j54 = 0; j54 < 4; j54 = j54 + 1) {
				fRec23_tmp[j54] = fRec23_perm[j54];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j56 = 0; j56 < 4; j56 = j56 + 1) {
				fRec27_tmp[j56] = fRec27_perm[j56];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j58 = 0; j58 < 4; j58 = j58 + 1) {
				fRec26_tmp[j58] = fRec26_perm[j58];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j60 = 0; j60 < 4; j60 = j60 + 1) {
				fRec1_tmp[j60] = fRec1_perm[j60];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fYec0[(i + fYec0_idx) & 524287] = fZec13[i] * fZec16[i] + 0.99f * fRec1[i - 1] * fZec9[i] + 0.5f * fZec19[i] * fZec15[i] * (1.0f - fZec14[i]);
				fYec1[i] = fYec0[(i + fYec0_idx - static_cast<int>(std::min<float>(fConst9, static_cast<float>(std::max<int>(0, iZec20[i]))))) & 524287] * (fZec21[i] + (1.0f - fRec19[i])) + (fRec19[i] - fZec21[i]) * fYec0[(i + fYec0_idx - static_cast<int>(std::min<float>(fConst9, static_cast<float>(std::max<int>(0, iZec20[i] + 1))))) & 524287];
				fRec3[i] = -(fConst7 * (fConst8 * fRec3[i - 1] - (fYec1[i] + fYec1[i - 1])));
				fRec2[i] = fRec3[i] - fConst10 * (fConst11 * fRec2[i - 2] + fConst13 * fRec2[i - 1]);
				fRec21[i] = -(fConst7 * (fConst8 * fRec21[i - 1] - fConst6 * (fYec1[i] - fYec1[i - 1])));
				fRec20[i] = fRec21[i] - fConst10 * (fConst11 * fRec20[i - 2] + fConst13 * fRec20[i - 1]);
				fRec0[i] = fConst10 * (fRec2[i - 2] + fRec2[i] + 2.0f * fRec2[i - 1] + fConst12 * (fRec20[i - 2] + (fRec20[i] - 2.0f * fRec20[i - 1])) * fZec22[i]);
				fYec2[(i + fYec2_idx) & 524287] = fZec18[i] * fZec16[i] + 0.99f * fZec9[i] * fRec0[i - 1] + 0.5f * fZec19[i] * fZec14[i] * fZec15[i];
				fYec3[i] = fYec2[(i + fYec2_idx - static_cast<int>(std::min<float>(fConst9, static_cast<float>(std::max<int>(0, iZec23[i]))))) & 524287] * (fZec24[i] + (1.0f - fRec25[i])) + (fRec25[i] - fZec24[i]) * fYec2[(i + fYec2_idx - static_cast<int>(std::min<float>(fConst9, static_cast<float>(std::max<int>(0, iZec23[i] + 1))))) & 524287];
				fRec24[i] = -(fConst7 * (fConst8 * fRec24[i - 1] - (fYec3[i] + fYec3[i - 1])));
				fRec23[i] = fRec24[i] - fConst10 * (fConst11 * fRec23[i - 2] + fConst13 * fRec23[i - 1]);
				fRec27[i] = -(fConst7 * (fConst8 * fRec27[i - 1] - fConst6 * (fYec3[i] - fYec3[i - 1])));
				fRec26[i] = fRec27[i] - fConst10 * (fConst11 * fRec26[i - 2] + fConst13 * fRec26[i - 1]);
				fRec1[i] = fConst10 * (fRec23[i - 2] + fRec23[i] + 2.0f * fRec23[i - 1] + fConst12 * fZec22[i] * (fRec26[i - 2] + (fRec26[i] - 2.0f * fRec26[i - 1])));
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j57 = 0; j57 < 4; j57 = j57 + 1) {
				fRec27_perm[j57] = fRec27_tmp[vsize + j57];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j59 = 0; j59 < 4; j59 = j59 + 1) {
				fRec26_perm[j59] = fRec26_tmp[vsize + j59];
			}
			fYec2_idx_save = vsize;
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j51 = 0; j51 < 4; j51 = j51 + 1) {
				fYec3_perm[j51] = fYec3_tmp[vsize + j51];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j53 = 0; j53 < 4; j53 = j53 + 1) {
				fRec24_perm[j53] = fRec24_tmp[vsize + j53];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j55 = 0; j55 < 4; j55 = j55 + 1) {
				fRec23_perm[j55] = fRec23_tmp[vsize + j55];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j41 = 0; j41 < 4; j41 = j41 + 1) {
				fRec21_perm[j41] = fRec21_tmp[vsize + j41];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j43 = 0; j43 < 4; j43 = j43 + 1) {
				fRec20_perm[j43] = fRec20_tmp[vsize + j43];
			}
			fYec0_idx_save = vsize;
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j35 = 0; j35 < 4; j35 = j35 + 1) {
				fYec1_perm[j35] = fYec1_tmp[vsize + j35];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j37 = 0; j37 < 4; j37 = j37 + 1) {
				fRec3_perm[j37] = fRec3_tmp[vsize + j37];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j39 = 0; j39 < 4; j39 = j39 + 1) {
				fRec2_perm[j39] = fRec2_tmp[vsize + j39];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j47 = 0; j47 < 4; j47 = j47 + 1) {
				fRec0_perm[j47] = fRec0_tmp[vsize + j47];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j61 = 0; j61 < 4; j61 = j61 + 1) {
				fRec1_perm[j61] = fRec1_tmp[vsize + j61];
			}
			/* Vectorizable loop 46 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec26[i] = 1.0f - fZec25[i];
			}
			/* Vectorizable loop 47 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				output0[i] = static_cast<FAUSTFLOAT>(((iSlow162) ? fZec12[i] : fRec0[i] * fZec25[i] + fZec13[i] * fZec26[i]));
			}
			/* Vectorizable loop 48 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				output1[i] = static_cast<FAUSTFLOAT>(((iSlow162) ? fZec17[i] : fRec1[i] * fZec25[i] + fZec18[i] * fZec26[i]));
			}
		}
		/* Remaining frames */
		if (vindex < count) {
			FAUSTFLOAT* input0 = &input0_ptr[vindex];
			FAUSTFLOAT* input1 = &input1_ptr[vindex];
			FAUSTFLOAT* input2 = &input2_ptr[vindex];
			FAUSTFLOAT* input3 = &input3_ptr[vindex];
			FAUSTFLOAT* input4 = &input4_ptr[vindex];
			FAUSTFLOAT* input5 = &input5_ptr[vindex];
			FAUSTFLOAT* input6 = &input6_ptr[vindex];
			FAUSTFLOAT* input7 = &input7_ptr[vindex];
			FAUSTFLOAT* output0 = &output0_ptr[vindex];
			FAUSTFLOAT* output1 = &output1_ptr[vindex];
			int vsize = count - vindex;
			/* Vectorizable loop 0 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j2 = 0; j2 < 4; j2 = j2 + 1) {
				fVec0_tmp[j2] = fVec0_perm[j2];
			}
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fVec0[i] = fSlow1;
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j3 = 0; j3 < 4; j3 = j3 + 1) {
				fVec0_perm[j3] = fVec0_tmp[vsize + j3];
			}
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec2[i] = static_cast<float>((fSlow1 == fVec0[i - 1]) | iSlow2);
			}
			/* Vectorizable loop 1 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec3[i] = 1.0f - fConst3 * fZec2[i];
			}
			/* Recursive loop 2 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j6 = 0; j6 < 4; j6 = j6 + 1) {
				fRec7_tmp[j6] = fRec7_perm[j6];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec7[i] = fSlow3 * fZec3[i] + fConst3 * fZec2[i] * fRec7[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j7 = 0; j7 < 4; j7 = j7 + 1) {
				fRec7_perm[j7] = fRec7_tmp[vsize + j7];
			}
			/* Recursive loop 3 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j8 = 0; j8 < 4; j8 = j8 + 1) {
				fRec8_tmp[j8] = fRec8_perm[j8];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec8[i] = fSlow4 * fZec3[i] + fConst3 * fZec2[i] * fRec8[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j9 = 0; j9 < 4; j9 = j9 + 1) {
				fRec8_perm[j9] = fRec8_tmp[vsize + j9];
			}
			/* Recursive loop 4 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j10 = 0; j10 < 4; j10 = j10 + 1) {
				fRec9_tmp[j10] = fRec9_perm[j10];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec9[i] = fSlow5 * fZec3[i] + fConst3 * fZec2[i] * fRec9[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j11 = 0; j11 < 4; j11 = j11 + 1) {
				fRec9_perm[j11] = fRec9_tmp[vsize + j11];
			}
			/* Recursive loop 5 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j12 = 0; j12 < 4; j12 = j12 + 1) {
				fRec10_tmp[j12] = fRec10_perm[j12];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec10[i] = fSlow6 * fZec3[i] + fConst3 * fZec2[i] * fRec10[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j13 = 0; j13 < 4; j13 = j13 + 1) {
				fRec10_perm[j13] = fRec10_tmp[vsize + j13];
			}
			/* Recursive loop 6 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j14 = 0; j14 < 4; j14 = j14 + 1) {
				fRec11_tmp[j14] = fRec11_perm[j14];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec11[i] = fSlow7 * fZec3[i] + fConst3 * fZec2[i] * fRec11[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j15 = 0; j15 < 4; j15 = j15 + 1) {
				fRec11_perm[j15] = fRec11_tmp[vsize + j15];
			}
			/* Recursive loop 7 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j16 = 0; j16 < 4; j16 = j16 + 1) {
				fRec12_tmp[j16] = fRec12_perm[j16];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec12[i] = fSlow8 * fZec3[i] + fConst3 * fZec2[i] * fRec12[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j17 = 0; j17 < 4; j17 = j17 + 1) {
				fRec12_perm[j17] = fRec12_tmp[vsize + j17];
			}
			/* Recursive loop 8 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j4 = 0; j4 < 4; j4 = j4 + 1) {
				fRec6_tmp[j4] = fRec6_perm[j4];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec6[i] = fSlow0 * fZec3[i] + fConst3 * fZec2[i] * fRec6[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j5 = 0; j5 < 4; j5 = j5 + 1) {
				fRec6_perm[j5] = fRec6_tmp[vsize + j5];
			}
			/* Vectorizable loop 9 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec4[i] = static_cast<int>(std::floor(8.0f * std::min<float>(1.0f, std::max<float>(0.0f, fRec12[i] + ((iSlow43) ? fSlow44 * ((iSlow46) ? ((iSlow52) ? ((iSlow55) ? fRec11[i] : fRec10[i]) : ((iSlow53) ? fRec9[i] : ((iSlow54) ? fRec8[i] : fRec7[i]))) : ((iSlow47) ? ((iSlow50) ? static_cast<float>(input7[i]) : ((iSlow51) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow48) ? static_cast<float>(input4[i]) : ((iSlow49) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f) + ((iSlow57) ? fSlow58 * ((iSlow60) ? ((iSlow66) ? ((iSlow69) ? fRec11[i] : fRec10[i]) : ((iSlow67) ? fRec9[i] : ((iSlow68) ? fRec8[i] : fRec7[i]))) : ((iSlow61) ? ((iSlow64) ? static_cast<float>(input7[i]) : ((iSlow65) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow62) ? static_cast<float>(input4[i]) : ((iSlow63) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f))) + 1.0f));
			}
			/* Recursive loop 10 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j20 = 0; j20 < 4; j20 = j20 + 1) {
				fRec14_tmp[j20] = fRec14_perm[j20];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec14[i] = fSlow10 * fZec3[i] + fConst3 * fZec2[i] * fRec14[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j21 = 0; j21 < 4; j21 = j21 + 1) {
				fRec14_perm[j21] = fRec14_tmp[vsize + j21];
			}
			/* Vectorizable loop 11 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec5[i] = ((iSlow13) ? ((iZec4[i] == 8) ? fSlow73 : ((iZec4[i] == 7) ? fSlow72 : fSlow71 * static_cast<float>(iZec4[i]))) : 0.001f * (1.99e+03f * std::min<float>(1.0f, std::max<float>(0.0f, fRec6[i] + ((iSlow15) ? fSlow16 * ((iSlow18) ? ((iSlow24) ? ((iSlow27) ? fRec11[i] : fRec10[i]) : ((iSlow25) ? fRec9[i] : ((iSlow26) ? fRec8[i] : fRec7[i]))) : ((iSlow19) ? ((iSlow22) ? static_cast<float>(input7[i]) : ((iSlow23) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow20) ? static_cast<float>(input4[i]) : ((iSlow21) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f) + ((iSlow29) ? fSlow30 * ((iSlow32) ? ((iSlow38) ? ((iSlow41) ? fRec11[i] : fRec10[i]) : ((iSlow39) ? fRec9[i] : ((iSlow40) ? fRec8[i] : fRec7[i]))) : ((iSlow33) ? ((iSlow36) ? static_cast<float>(input7[i]) : ((iSlow37) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow34) ? static_cast<float>(input4[i]) : ((iSlow35) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f))) + 1e+01f));
			}
			/* Vectorizable loop 12 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec0[i] = std::fabs(static_cast<float>(input0[i]) + static_cast<float>(input1[i]));
			}
			/* Recursive loop 13 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j18 = 0; j18 < 4; j18 = j18 + 1) {
				fRec13_tmp[j18] = fRec13_perm[j18];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec13[i] = fSlow9 * fZec3[i] + fConst3 * fZec2[i] * fRec13[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j19 = 0; j19 < 4; j19 = j19 + 1) {
				fRec13_perm[j19] = fRec13_tmp[vsize + j19];
			}
			/* Recursive loop 14 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j22 = 0; j22 < 4; j22 = j22 + 1) {
				fRec15_tmp[j22] = fRec15_perm[j22];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec15[i] = fSlow11 * fZec3[i] + fConst3 * fZec2[i] * fRec15[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j23 = 0; j23 < 4; j23 = j23 + 1) {
				fRec15_perm[j23] = fRec15_tmp[vsize + j23];
			}
			/* Vectorizable loop 15 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec6[i] = fConst0 * fZec5[i];
			}
			/* Vectorizable loop 16 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec7[i] = static_cast<int>(std::floor(8.0f * std::min<float>(1.0f, std::max<float>(0.0f, fRec14[i] + ((iSlow105) ? fSlow106 * ((iSlow108) ? ((iSlow114) ? ((iSlow117) ? fRec11[i] : fRec10[i]) : ((iSlow115) ? fRec9[i] : ((iSlow116) ? fRec8[i] : fRec7[i]))) : ((iSlow109) ? ((iSlow112) ? static_cast<float>(input7[i]) : ((iSlow113) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow110) ? static_cast<float>(input4[i]) : ((iSlow111) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f) + ((iSlow119) ? fSlow120 * ((iSlow122) ? ((iSlow128) ? ((iSlow131) ? fRec11[i] : fRec10[i]) : ((iSlow129) ? fRec9[i] : ((iSlow130) ? fRec8[i] : fRec7[i]))) : ((iSlow123) ? ((iSlow126) ? static_cast<float>(input7[i]) : ((iSlow127) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow124) ? static_cast<float>(input4[i]) : ((iSlow125) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f))) + 1.0f));
			}
			/* Vectorizable loop 17 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec1[i] = fConst2 * fZec0[i];
			}
			/* Vectorizable loop 18 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec8[i] = ((iSlow75) ? fZec6[i] : fConst0 * ((iSlow13) ? ((iZec7[i] == 8) ? fSlow73 : ((iZec7[i] == 7) ? fSlow72 : fSlow71 * static_cast<float>(iZec7[i]))) : 0.001f * (1.99e+03f * std::min<float>(1.0f, std::max<float>(0.0f, fRec13[i] + ((iSlow77) ? fSlow78 * ((iSlow80) ? ((iSlow86) ? ((iSlow89) ? fRec11[i] : fRec10[i]) : ((iSlow87) ? fRec9[i] : ((iSlow88) ? fRec8[i] : fRec7[i]))) : ((iSlow81) ? ((iSlow84) ? static_cast<float>(input7[i]) : ((iSlow85) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow82) ? static_cast<float>(input4[i]) : ((iSlow83) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f) + ((iSlow91) ? fSlow92 * ((iSlow94) ? ((iSlow100) ? ((iSlow103) ? fRec11[i] : fRec10[i]) : ((iSlow101) ? fRec9[i] : ((iSlow102) ? fRec8[i] : fRec7[i]))) : ((iSlow95) ? ((iSlow98) ? static_cast<float>(input7[i]) : ((iSlow99) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow96) ? static_cast<float>(input4[i]) : ((iSlow97) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f))) + 1e+01f)));
			}
			/* Vectorizable loop 19 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec9[i] = std::min<float>(1.0f, std::max<float>(0.0f, fRec15[i] + ((iSlow133) ? fSlow134 * ((iSlow136) ? ((iSlow142) ? ((iSlow145) ? fRec11[i] : fRec10[i]) : ((iSlow143) ? fRec9[i] : ((iSlow144) ? fRec8[i] : fRec7[i]))) : ((iSlow137) ? ((iSlow140) ? static_cast<float>(input7[i]) : ((iSlow141) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow138) ? static_cast<float>(input4[i]) : ((iSlow139) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f) + ((iSlow147) ? fSlow148 * ((iSlow150) ? ((iSlow156) ? ((iSlow159) ? fRec11[i] : fRec10[i]) : ((iSlow157) ? fRec9[i] : ((iSlow158) ? fRec8[i] : fRec7[i]))) : ((iSlow151) ? ((iSlow154) ? static_cast<float>(input7[i]) : ((iSlow155) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow152) ? static_cast<float>(input4[i]) : ((iSlow153) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f)));
			}
			/* Recursive loop 20 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j0 = 0; j0 < 4; j0 = j0 + 1) {
				fRec5_tmp[j0] = fRec5_perm[j0];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec5[i] = std::max<float>(fZec0[i], fConst1 * fRec5[i - 1] + fZec1[i]);
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j1 = 0; j1 < 4; j1 = j1 + 1) {
				fRec5_perm[j1] = fRec5_tmp[vsize + j1];
			}
			/* Vectorizable loop 21 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec10[i] = std::max<float>(fZec6[i], fZec8[i]) * (1.0f - 5.2983174f / std::log(0.99f * fZec9[i]));
			}
			/* Recursive loop 22 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j28 = 0; j28 < 4; j28 = j28 + 1) {
				fRec18_tmp[j28] = fRec18_perm[j28];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec18[i] = std::max<float>(fZec0[i], fZec1[i] + fConst1 * fRec18[i - 1]);
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j29 = 0; j29 < 4; j29 = j29 + 1) {
				fRec18_perm[j29] = fRec18_tmp[vsize + j29];
			}
			/* Recursive loop 23 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j24 = 0; j24 < 4; j24 = j24 + 1) {
				fRec4_tmp[j24] = fRec4_perm[j24];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec4[i] = (((fRec5[i] > 0.001f) > 0) ? fZec10[i] : std::max<float>(0.0f, fRec4[i - 1] + -1.0f));
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j25 = 0; j25 < 4; j25 = j25 + 1) {
				fRec4_perm[j25] = fRec4_tmp[vsize + j25];
			}
			/* Recursive loop 24 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j26 = 0; j26 < 4; j26 = j26 + 1) {
				fRec16_tmp[j26] = fRec16_perm[j26];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec16[i] = fSlow160 * fZec3[i] + fConst3 * fZec2[i] * fRec16[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j27 = 0; j27 < 4; j27 = j27 + 1) {
				fRec16_perm[j27] = fRec16_tmp[vsize + j27];
			}
			/* Recursive loop 25 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j30 = 0; j30 < 4; j30 = j30 + 1) {
				fRec17_tmp[j30] = fRec17_perm[j30];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec17[i] = (((fRec18[i] > 0.001f) > 0) ? fZec10[i] : std::max<float>(0.0f, fRec17[i - 1] + -1.0f));
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j31 = 0; j31 < 4; j31 = j31 + 1) {
				fRec17_perm[j31] = fRec17_tmp[vsize + j31];
			}
			/* Vectorizable loop 26 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec11[i] = 1.0f - fConst4 * fZec2[i];
			}
			/* Vectorizable loop 27 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fHbargraph0 = static_cast<FAUSTFLOAT>(static_cast<float>(((iSlow163) ? fRec4[i] == 0.0f : 1)));
				fZec12[i] = static_cast<float>(input0[i]);
			}
			/* Vectorizable loop 28 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec14[i] = std::min<float>(1.0f, std::max<float>(0.0f, fRec16[i] + ((iSlow165) ? fSlow166 * ((iSlow168) ? ((iSlow174) ? ((iSlow177) ? fRec11[i] : fRec10[i]) : ((iSlow175) ? fRec9[i] : ((iSlow176) ? fRec8[i] : fRec7[i]))) : ((iSlow169) ? ((iSlow172) ? static_cast<float>(input7[i]) : ((iSlow173) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow170) ? static_cast<float>(input4[i]) : ((iSlow171) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f) + ((iSlow179) ? fSlow180 * ((iSlow182) ? ((iSlow188) ? ((iSlow191) ? fRec11[i] : fRec10[i]) : ((iSlow189) ? fRec9[i] : ((iSlow190) ? fRec8[i] : fRec7[i]))) : ((iSlow183) ? ((iSlow186) ? static_cast<float>(input7[i]) : ((iSlow187) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow184) ? static_cast<float>(input4[i]) : ((iSlow185) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f)));
			}
			/* Vectorizable loop 29 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fHbargraph1 = static_cast<FAUSTFLOAT>(static_cast<float>(((iSlow163) ? fRec17[i] == 0.0f : 1)));
				fZec17[i] = static_cast<float>(input1[i]);
			}
			/* Recursive loop 30 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j32 = 0; j32 < 4; j32 = j32 + 1) {
				fRec19_tmp[j32] = fRec19_perm[j32];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec19[i] = fConst0 * fZec5[i] * fZec11[i] + fConst4 * fZec2[i] * fRec19[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j33 = 0; j33 < 4; j33 = j33 + 1) {
				fRec19_perm[j33] = fRec19_tmp[vsize + j33];
			}
			/* Vectorizable loop 31 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec13[i] = ((iSlow162) ? 0.0f : fZec12[i]);
			}
			/* Vectorizable loop 32 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec15[i] = std::sin(6.2831855f * fZec14[i] + 1.5707964f) + 1.0f;
			}
			/* Vectorizable loop 33 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec18[i] = ((iSlow162) ? 0.0f : fZec17[i]);
			}
			/* Recursive loop 34 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j44 = 0; j44 < 4; j44 = j44 + 1) {
				fRec22_tmp[j44] = fRec22_perm[j44];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec22[i] = fSlow192 * fZec3[i] + fConst3 * fZec2[i] * fRec22[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j45 = 0; j45 < 4; j45 = j45 + 1) {
				fRec22_perm[j45] = fRec22_tmp[vsize + j45];
			}
			/* Recursive loop 35 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j48 = 0; j48 < 4; j48 = j48 + 1) {
				fRec25_tmp[j48] = fRec25_perm[j48];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec25[i] = fZec8[i] * fZec11[i] + fConst4 * fZec2[i] * fRec25[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j49 = 0; j49 < 4; j49 = j49 + 1) {
				fRec25_perm[j49] = fRec25_tmp[vsize + j49];
			}
			/* Recursive loop 36 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j62 = 0; j62 < 4; j62 = j62 + 1) {
				fRec28_tmp[j62] = fRec28_perm[j62];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec28[i] = fSlow221 * fZec3[i] + fConst3 * fZec2[i] * fRec28[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j63 = 0; j63 < 4; j63 = j63 + 1) {
				fRec28_perm[j63] = fRec28_tmp[vsize + j63];
			}
			/* Vectorizable loop 37 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec16[i] = 1.0f - 0.5f * fZec15[i];
			}
			/* Vectorizable loop 38 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec19[i] = fZec13[i] + fZec18[i];
			}
			/* Vectorizable loop 39 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec20[i] = static_cast<int>(fRec19[i]);
			}
			/* Vectorizable loop 40 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec21[i] = std::floor(fRec19[i]);
			}
			/* Vectorizable loop 41 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec22[i] = std::pow(1e+01f, std::log10(std::max<float>(1.1754944e-38f, 1.0f - std::min<float>(1.0f, std::max<float>(0.0f, fRec22[i] + ((iSlow194) ? fSlow195 * ((iSlow197) ? ((iSlow203) ? ((iSlow206) ? fRec11[i] : fRec10[i]) : ((iSlow204) ? fRec9[i] : ((iSlow205) ? fRec8[i] : fRec7[i]))) : ((iSlow198) ? ((iSlow201) ? static_cast<float>(input7[i]) : ((iSlow202) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow199) ? static_cast<float>(input4[i]) : ((iSlow200) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f) + ((iSlow208) ? fSlow209 * ((iSlow211) ? ((iSlow217) ? ((iSlow220) ? fRec11[i] : fRec10[i]) : ((iSlow218) ? fRec9[i] : ((iSlow219) ? fRec8[i] : fRec7[i]))) : ((iSlow212) ? ((iSlow215) ? static_cast<float>(input7[i]) : ((iSlow216) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow213) ? static_cast<float>(input4[i]) : ((iSlow214) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f))))));
			}
			/* Vectorizable loop 42 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec23[i] = static_cast<int>(fRec25[i]);
			}
			/* Vectorizable loop 43 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec24[i] = std::floor(fRec25[i]);
			}
			/* Vectorizable loop 44 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec25[i] = std::min<float>(1.0f, std::max<float>(0.0f, fRec28[i] + ((iSlow223) ? fSlow224 * ((iSlow226) ? ((iSlow232) ? ((iSlow235) ? fRec11[i] : fRec10[i]) : ((iSlow233) ? fRec9[i] : ((iSlow234) ? fRec8[i] : fRec7[i]))) : ((iSlow227) ? ((iSlow230) ? static_cast<float>(input7[i]) : ((iSlow231) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow228) ? static_cast<float>(input4[i]) : ((iSlow229) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f) + ((iSlow237) ? fSlow238 * ((iSlow240) ? ((iSlow246) ? ((iSlow249) ? fRec11[i] : fRec10[i]) : ((iSlow247) ? fRec9[i] : ((iSlow248) ? fRec8[i] : fRec7[i]))) : ((iSlow241) ? ((iSlow244) ? static_cast<float>(input7[i]) : ((iSlow245) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow242) ? static_cast<float>(input4[i]) : ((iSlow243) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f)));
			}
			/* Recursive loop 45 */
			/* Pre code */
			fYec0_idx = (fYec0_idx + fYec0_idx_save) & 524287;
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j34 = 0; j34 < 4; j34 = j34 + 1) {
				fYec1_tmp[j34] = fYec1_perm[j34];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j36 = 0; j36 < 4; j36 = j36 + 1) {
				fRec3_tmp[j36] = fRec3_perm[j36];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j38 = 0; j38 < 4; j38 = j38 + 1) {
				fRec2_tmp[j38] = fRec2_perm[j38];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j40 = 0; j40 < 4; j40 = j40 + 1) {
				fRec21_tmp[j40] = fRec21_perm[j40];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j42 = 0; j42 < 4; j42 = j42 + 1) {
				fRec20_tmp[j42] = fRec20_perm[j42];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j46 = 0; j46 < 4; j46 = j46 + 1) {
				fRec0_tmp[j46] = fRec0_perm[j46];
			}
			fYec2_idx = (fYec2_idx + fYec2_idx_save) & 524287;
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j50 = 0; j50 < 4; j50 = j50 + 1) {
				fYec3_tmp[j50] = fYec3_perm[j50];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j52 = 0; j52 < 4; j52 = j52 + 1) {
				fRec24_tmp[j52] = fRec24_perm[j52];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j54 = 0; j54 < 4; j54 = j54 + 1) {
				fRec23_tmp[j54] = fRec23_perm[j54];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j56 = 0; j56 < 4; j56 = j56 + 1) {
				fRec27_tmp[j56] = fRec27_perm[j56];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j58 = 0; j58 < 4; j58 = j58 + 1) {
				fRec26_tmp[j58] = fRec26_perm[j58];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j60 = 0; j60 < 4; j60 = j60 + 1) {
				fRec1_tmp[j60] = fRec1_perm[j60];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fYec0[(i + fYec0_idx) & 524287] = fZec13[i] * fZec16[i] + 0.99f * fRec1[i - 1] * fZec9[i] + 0.5f * fZec19[i] * fZec15[i] * (1.0f - fZec14[i]);
				fYec1[i] = fYec0[(i + fYec0_idx - static_cast<int>(std::min<float>(fConst9, static_cast<float>(std::max<int>(0, iZec20[i]))))) & 524287] * (fZec21[i] + (1.0f - fRec19[i])) + (fRec19[i] - fZec21[i]) * fYec0[(i + fYec0_idx - static_cast<int>(std::min<float>(fConst9, static_cast<float>(std::max<int>(0, iZec20[i] + 1))))) & 524287];
				fRec3[i] = -(fConst7 * (fConst8 * fRec3[i - 1] - (fYec1[i] + fYec1[i - 1])));
				fRec2[i] = fRec3[i] - fConst10 * (fConst11 * fRec2[i - 2] + fConst13 * fRec2[i - 1]);
				fRec21[i] = -(fConst7 * (fConst8 * fRec21[i - 1] - fConst6 * (fYec1[i] - fYec1[i - 1])));
				fRec20[i] = fRec21[i] - fConst10 * (fConst11 * fRec20[i - 2] + fConst13 * fRec20[i - 1]);
				fRec0[i] = fConst10 * (fRec2[i - 2] + fRec2[i] + 2.0f * fRec2[i - 1] + fConst12 * (fRec20[i - 2] + (fRec20[i] - 2.0f * fRec20[i - 1])) * fZec22[i]);
				fYec2[(i + fYec2_idx) & 524287] = fZec18[i] * fZec16[i] + 0.99f * fZec9[i] * fRec0[i - 1] + 0.5f * fZec19[i] * fZec14[i] * fZec15[i];
				fYec3[i] = fYec2[(i + fYec2_idx - static_cast<int>(std::min<float>(fConst9, static_cast<float>(std::max<int>(0, iZec23[i]))))) & 524287] * (fZec24[i] + (1.0f - fRec25[i])) + (fRec25[i] - fZec24[i]) * fYec2[(i + fYec2_idx - static_cast<int>(std::min<float>(fConst9, static_cast<float>(std::max<int>(0, iZec23[i] + 1))))) & 524287];
				fRec24[i] = -(fConst7 * (fConst8 * fRec24[i - 1] - (fYec3[i] + fYec3[i - 1])));
				fRec23[i] = fRec24[i] - fConst10 * (fConst11 * fRec23[i - 2] + fConst13 * fRec23[i - 1]);
				fRec27[i] = -(fConst7 * (fConst8 * fRec27[i - 1] - fConst6 * (fYec3[i] - fYec3[i - 1])));
				fRec26[i] = fRec27[i] - fConst10 * (fConst11 * fRec26[i - 2] + fConst13 * fRec26[i - 1]);
				fRec1[i] = fConst10 * (fRec23[i - 2] + fRec23[i] + 2.0f * fRec23[i - 1] + fConst12 * fZec22[i] * (fRec26[i - 2] + (fRec26[i] - 2.0f * fRec26[i - 1])));
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j57 = 0; j57 < 4; j57 = j57 + 1) {
				fRec27_perm[j57] = fRec27_tmp[vsize + j57];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j59 = 0; j59 < 4; j59 = j59 + 1) {
				fRec26_perm[j59] = fRec26_tmp[vsize + j59];
			}
			fYec2_idx_save = vsize;
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j51 = 0; j51 < 4; j51 = j51 + 1) {
				fYec3_perm[j51] = fYec3_tmp[vsize + j51];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j53 = 0; j53 < 4; j53 = j53 + 1) {
				fRec24_perm[j53] = fRec24_tmp[vsize + j53];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j55 = 0; j55 < 4; j55 = j55 + 1) {
				fRec23_perm[j55] = fRec23_tmp[vsize + j55];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j41 = 0; j41 < 4; j41 = j41 + 1) {
				fRec21_perm[j41] = fRec21_tmp[vsize + j41];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j43 = 0; j43 < 4; j43 = j43 + 1) {
				fRec20_perm[j43] = fRec20_tmp[vsize + j43];
			}
			fYec0_idx_save = vsize;
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j35 = 0; j35 < 4; j35 = j35 + 1) {
				fYec1_perm[j35] = fYec1_tmp[vsize + j35];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j37 = 0; j37 < 4; j37 = j37 + 1) {
				fRec3_perm[j37] = fRec3_tmp[vsize + j37];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j39 = 0; j39 < 4; j39 = j39 + 1) {
				fRec2_perm[j39] = fRec2_tmp[vsize + j39];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j47 = 0; j47 < 4; j47 = j47 + 1) {
				fRec0_perm[j47] = fRec0_tmp[vsize + j47];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j61 = 0; j61 < 4; j61 = j61 + 1) {
				fRec1_perm[j61] = fRec1_tmp[vsize + j61];
			}
			/* Vectorizable loop 46 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec26[i] = 1.0f - fZec25[i];
			}
			/* Vectorizable loop 47 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				output0[i] = static_cast<FAUSTFLOAT>(((iSlow162) ? fZec12[i] : fRec0[i] * fZec25[i] + fZec13[i] * fZec26[i]));
			}
			/* Vectorizable loop 48 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				output1[i] = static_cast<FAUSTFLOAT>(((iSlow162) ? fZec17[i] : fRec1[i] * fZec25[i] + fZec18[i] * fZec26[i]));
			}
		}
	}

};

#endif
