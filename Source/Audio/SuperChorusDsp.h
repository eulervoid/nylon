/* ------------------------------------------------------------
author: "Joshua Peschke"
name: "SuperChorus - The fattest chorus ever (hopefully)"
version: "1.0"
Code generated with Faust 2.85.9 (https://faust.grame.fr)
Compilation options: -lang cpp -fpga-mem-th 4 -light -ct 1 -cn SuperChorusDsp -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0 -vec -lv 0 -vs 32 -g
------------------------------------------------------------ */

#ifndef  __SuperChorusDsp_H__
#define  __SuperChorusDsp_H__

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <math.h>

#ifndef FAUSTCLASS 
#define FAUSTCLASS SuperChorusDsp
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


class SuperChorusDsp : public dsp {
	
 private:
	
	FAUSTFLOAT fVslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	FAUSTFLOAT fEntry0;
	float fVec0_perm[4];
	float fRec3_perm[4];
	FAUSTFLOAT fEntry1;
	float fRec4_perm[4];
	FAUSTFLOAT fEntry2;
	float fRec5_perm[4];
	FAUSTFLOAT fEntry3;
	float fRec6_perm[4];
	FAUSTFLOAT fEntry4;
	float fRec7_perm[4];
	FAUSTFLOAT fEntry5;
	float fRec8_perm[4];
	float fConst2;
	float fConst3;
	float fConst4;
	float fConst5;
	FAUSTFLOAT fVslider1;
	FAUSTFLOAT fVslider2;
	FAUSTFLOAT fVslider3;
	FAUSTFLOAT fVslider4;
	float fYec0_perm[4];
	float fConst6;
	float fRec2_perm[4];
	FAUSTFLOAT fVslider5;
	float fRec9_perm[4];
	FAUSTFLOAT fVslider6;
	float fRec11_perm[4];
	int iVec1_perm[4];
	float fConst7;
	FAUSTFLOAT fVslider7;
	FAUSTFLOAT fVslider8;
	FAUSTFLOAT fVslider9;
	FAUSTFLOAT fVslider10;
	float fRec10_perm[4];
	FAUSTFLOAT fVslider11;
	float fRec12_perm[4];
	float fYec1[4096];
	int fYec1_idx;
	int fYec1_idx_save;
	float fConst8;
	FAUSTFLOAT fVslider12;
	FAUSTFLOAT fVslider13;
	FAUSTFLOAT fVslider14;
	FAUSTFLOAT fVslider15;
	FAUSTFLOAT fVslider16;
	FAUSTFLOAT fVslider17;
	FAUSTFLOAT fVslider18;
	FAUSTFLOAT fVslider19;
	float fRec0_perm[4];
	float fYec2_perm[4];
	float fRec13_perm[4];
	float fConst9;
	float fConst10;
	float fRec15_perm[4];
	float fConst11;
	float fRec14_perm[4];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fHbargraph0;
	float fYec3[4096];
	int fYec3_idx;
	int fYec3_idx_save;
	float fRec1_perm[4];
	FAUSTFLOAT fVslider20;
	float fRec16_perm[4];
	FAUSTFLOAT fVslider21;
	FAUSTFLOAT fVslider22;
	FAUSTFLOAT fVslider23;
	FAUSTFLOAT fVslider24;
	
 public:
	SuperChorusDsp() {
	}
	
	SuperChorusDsp(const SuperChorusDsp&) = default;
	
	virtual ~SuperChorusDsp() = default;
	
	SuperChorusDsp& operator=(const SuperChorusDsp&) = default;
	
	void metadata(Meta* m) { 
		m->declare("analyzers.lib/name", "Faust Analyzer Library");
		m->declare("analyzers.lib/version", "1.3.0");
		m->declare("author", "Joshua Peschke");
		m->declare("basics.lib/name", "Faust Basic Element Library");
		m->declare("basics.lib/version", "1.22.0");
		m->declare("compile_options", "-lang cpp -fpga-mem-th 4 -light -ct 1 -cn SuperChorusDsp -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0 -vec -lv 0 -vs 32 -g");
		m->declare("delays.lib/name", "Faust Delay Library");
		m->declare("delays.lib/version", "1.2.0");
		m->declare("filename", "SuperChorus.dsp");
		m->declare("filters.lib/highpass:author", "Julius O. Smith III");
		m->declare("filters.lib/highpass:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/lowpass0_highpass1", "MIT-style STK-4.3 license");
		m->declare("filters.lib/lowpass0_highpass1:author", "Julius O. Smith III");
		m->declare("filters.lib/name", "Faust Filters Library");
		m->declare("filters.lib/tf1:author", "Julius O. Smith III");
		m->declare("filters.lib/tf1:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf1:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/tf1s:author", "Julius O. Smith III");
		m->declare("filters.lib/tf1s:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf1s:license", "MIT-style STK-4.3 license");
		m->declare("filters.lib/version", "1.7.1");
		m->declare("maths.lib/author", "GRAME");
		m->declare("maths.lib/copyright", "GRAME");
		m->declare("maths.lib/license", "LGPL with exception");
		m->declare("maths.lib/name", "Faust Math Library");
		m->declare("maths.lib/version", "2.9.0");
		m->declare("name", "SuperChorus - The fattest chorus ever (hopefully)");
		m->declare("oscillators.lib/name", "Faust Oscillator Library");
		m->declare("oscillators.lib/version", "1.7.0");
		m->declare("platform.lib/name", "Generic Platform Library");
		m->declare("platform.lib/version", "1.3.0");
		m->declare("routes.lib/name", "Faust Signal Routing Library");
		m->declare("routes.lib/version", "1.3.0");
		m->declare("signals.lib/name", "Faust Routing Library");
		m->declare("signals.lib/version", "1.6.0");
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
		fConst1 = std::exp(-(2e+02f / fConst0));
		fConst2 = std::tan(785.3982f / fConst0);
		fConst3 = 1.0f / fConst2;
		fConst4 = 1.0f / (fConst3 + 1.0f);
		fConst5 = 0.99f / fConst2;
		fConst6 = 1.0f - fConst3;
		fConst7 = 1.0f / fConst0;
		fConst8 = 0.25f * fConst0;
		fConst9 = std::exp(-(1e+03f / fConst0));
		fConst10 = 1.0f - fConst9;
		fConst11 = 0.2f * fConst0;
	}
	
	virtual void instanceResetUserInterface() {
		fVslider0 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry0 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry1 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry2 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry3 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry4 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry5 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider1 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider2 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider3 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider4 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider5 = static_cast<FAUSTFLOAT>(0.025f);
		fVslider6 = static_cast<FAUSTFLOAT>(0.25f);
		fVslider7 = static_cast<FAUSTFLOAT>(0.25f);
		fVslider8 = static_cast<FAUSTFLOAT>(0.25f);
		fVslider9 = static_cast<FAUSTFLOAT>(0.25f);
		fVslider10 = static_cast<FAUSTFLOAT>(0.25f);
		fVslider11 = static_cast<FAUSTFLOAT>(0.5f);
		fVslider12 = static_cast<FAUSTFLOAT>(0.025f);
		fVslider13 = static_cast<FAUSTFLOAT>(0.025f);
		fVslider14 = static_cast<FAUSTFLOAT>(0.025f);
		fVslider15 = static_cast<FAUSTFLOAT>(0.025f);
		fVslider16 = static_cast<FAUSTFLOAT>(0.5f);
		fVslider17 = static_cast<FAUSTFLOAT>(0.5f);
		fVslider18 = static_cast<FAUSTFLOAT>(0.5f);
		fVslider19 = static_cast<FAUSTFLOAT>(0.5f);
		fHslider0 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider20 = static_cast<FAUSTFLOAT>(0.4f);
		fVslider21 = static_cast<FAUSTFLOAT>(0.4f);
		fVslider22 = static_cast<FAUSTFLOAT>(0.4f);
		fVslider23 = static_cast<FAUSTFLOAT>(0.4f);
		fVslider24 = static_cast<FAUSTFLOAT>(0.4f);
	}
	
	virtual void instanceClear() {
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l0 = 0; l0 < 4; l0 = l0 + 1) {
			fVec0_perm[l0] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l1 = 0; l1 < 4; l1 = l1 + 1) {
			fRec3_perm[l1] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l2 = 0; l2 < 4; l2 = l2 + 1) {
			fRec4_perm[l2] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l3 = 0; l3 < 4; l3 = l3 + 1) {
			fRec5_perm[l3] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l4 = 0; l4 < 4; l4 = l4 + 1) {
			fRec6_perm[l4] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l5 = 0; l5 < 4; l5 = l5 + 1) {
			fRec7_perm[l5] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l6 = 0; l6 < 4; l6 = l6 + 1) {
			fRec8_perm[l6] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l7 = 0; l7 < 4; l7 = l7 + 1) {
			fYec0_perm[l7] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l8 = 0; l8 < 4; l8 = l8 + 1) {
			fRec2_perm[l8] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l9 = 0; l9 < 4; l9 = l9 + 1) {
			fRec9_perm[l9] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l10 = 0; l10 < 4; l10 = l10 + 1) {
			fRec11_perm[l10] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l11 = 0; l11 < 4; l11 = l11 + 1) {
			iVec1_perm[l11] = 0;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l12 = 0; l12 < 4; l12 = l12 + 1) {
			fRec10_perm[l12] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l13 = 0; l13 < 4; l13 = l13 + 1) {
			fRec12_perm[l13] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l14 = 0; l14 < 4096; l14 = l14 + 1) {
			fYec1[l14] = 0.0f;
		}
		fYec1_idx = 0;
		fYec1_idx_save = 0;
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l15 = 0; l15 < 4; l15 = l15 + 1) {
			fRec0_perm[l15] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l16 = 0; l16 < 4; l16 = l16 + 1) {
			fYec2_perm[l16] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l17 = 0; l17 < 4; l17 = l17 + 1) {
			fRec13_perm[l17] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l18 = 0; l18 < 4; l18 = l18 + 1) {
			fRec15_perm[l18] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l19 = 0; l19 < 4; l19 = l19 + 1) {
			fRec14_perm[l19] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l20 = 0; l20 < 4096; l20 = l20 + 1) {
			fYec3[l20] = 0.0f;
		}
		fYec3_idx = 0;
		fYec3_idx_save = 0;
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l21 = 0; l21 < 4; l21 = l21 + 1) {
			fRec1_perm[l21] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l22 = 0; l22 < 4; l22 = l22 + 1) {
			fRec16_perm[l22] = 0.0f;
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
	
	virtual SuperChorusDsp* clone() {
		return new SuperChorusDsp(*this);
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("SuperChorus - The fattest chorus ever (hopefully)");
		ui_interface->addVerticalSlider("chorus/delay/0", &fVslider5, FAUSTFLOAT(0.025f), FAUSTFLOAT(0.01f), FAUSTFLOAT(0.04f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("chorus/delay/1", &fVslider12, FAUSTFLOAT(0.025f), FAUSTFLOAT(0.01f), FAUSTFLOAT(0.04f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("chorus/delay/2", &fVslider13, FAUSTFLOAT(0.025f), FAUSTFLOAT(0.01f), FAUSTFLOAT(0.04f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("chorus/delay/3", &fVslider14, FAUSTFLOAT(0.025f), FAUSTFLOAT(0.01f), FAUSTFLOAT(0.04f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("chorus/delay/4", &fVslider15, FAUSTFLOAT(0.025f), FAUSTFLOAT(0.01f), FAUSTFLOAT(0.04f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("chorus/depth/0", &fVslider11, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("chorus/depth/1", &fVslider16, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("chorus/depth/2", &fVslider17, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("chorus/depth/3", &fVslider18, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("chorus/depth/4", &fVslider19, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addHorizontalBargraph("chorus/done", &fHbargraph0, FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f));
		ui_interface->addVerticalSlider("chorus/drywet/0", &fVslider20, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("chorus/drywet/1", &fVslider21, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("chorus/drywet/2", &fVslider22, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("chorus/drywet/3", &fVslider23, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("chorus/drywet/4", &fVslider24, FAUSTFLOAT(0.4f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("chorus/feedback/0", &fVslider0, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.99f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("chorus/feedback/1", &fVslider1, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.99f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("chorus/feedback/2", &fVslider2, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.99f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("chorus/feedback/3", &fVslider3, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.99f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("chorus/feedback/4", &fVslider4, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(0.99f), FAUSTFLOAT(0.0f));
		ui_interface->addHorizontalSlider("chorus/onoff", &fHslider0, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("chorus/rate/0", &fVslider6, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.05f), FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("chorus/rate/1", &fVslider7, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.05f), FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("chorus/rate/2", &fVslider8, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.05f), FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("chorus/rate/3", &fVslider9, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.05f), FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("chorus/rate/4", &fVslider10, FAUSTFLOAT(0.25f), FAUSTFLOAT(0.05f), FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f));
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
		float fSlow0 = static_cast<float>(fVslider0);
		float fSlow1 = static_cast<float>(fEntry0);
		float fVec0_tmp[36];
		float* fVec0 = &fVec0_tmp[4];
		int iSlow2 = fSlow1 == 0.0f;
		float fZec0[32];
		float fZec1[32];
		float fRec3_tmp[36];
		float* fRec3 = &fRec3_tmp[4];
		float fSlow3 = static_cast<float>(fEntry1);
		float fRec4_tmp[36];
		float* fRec4 = &fRec4_tmp[4];
		float fSlow4 = static_cast<float>(fEntry2);
		float fRec5_tmp[36];
		float* fRec5 = &fRec5_tmp[4];
		float fSlow5 = static_cast<float>(fEntry3);
		float fRec6_tmp[36];
		float* fRec6 = &fRec6_tmp[4];
		float fSlow6 = static_cast<float>(fEntry4);
		float fRec7_tmp[36];
		float* fRec7 = &fRec7_tmp[4];
		float fSlow7 = static_cast<float>(fEntry5);
		float fRec8_tmp[36];
		float* fRec8 = &fRec8_tmp[4];
		float fSlow8 = static_cast<float>(fVslider1);
		int iSlow9 = static_cast<int>(fSlow8);
		float fSlow10 = static_cast<float>(fVslider2);
		float fSlow11 = fSlow8 + -1.0f;
		int iSlow12 = fSlow11 >= 6.0f;
		int iSlow13 = fSlow11 >= 3.0f;
		int iSlow14 = fSlow11 >= 2.0f;
		int iSlow15 = fSlow11 >= 1.0f;
		int iSlow16 = fSlow11 >= 5.0f;
		int iSlow17 = fSlow11 >= 4.0f;
		int iSlow18 = fSlow11 >= 9.0f;
		int iSlow19 = fSlow11 >= 8.0f;
		int iSlow20 = fSlow11 >= 7.0f;
		int iSlow21 = fSlow11 >= 1e+01f;
		float fSlow22 = static_cast<float>(fVslider3);
		int iSlow23 = static_cast<int>(fSlow22);
		float fSlow24 = static_cast<float>(fVslider4);
		float fSlow25 = fSlow22 + -1.0f;
		int iSlow26 = fSlow25 >= 6.0f;
		int iSlow27 = fSlow25 >= 3.0f;
		int iSlow28 = fSlow25 >= 2.0f;
		int iSlow29 = fSlow25 >= 1.0f;
		int iSlow30 = fSlow25 >= 5.0f;
		int iSlow31 = fSlow25 >= 4.0f;
		int iSlow32 = fSlow25 >= 9.0f;
		int iSlow33 = fSlow25 >= 8.0f;
		int iSlow34 = fSlow25 >= 7.0f;
		int iSlow35 = fSlow25 >= 1e+01f;
		float fZec2[32];
		float fYec0_tmp[36];
		float* fYec0 = &fYec0_tmp[4];
		float fRec2_tmp[36];
		float* fRec2 = &fRec2_tmp[4];
		float fSlow36 = static_cast<float>(fVslider5);
		float fRec9_tmp[36];
		float* fRec9 = &fRec9_tmp[4];
		float fSlow37 = static_cast<float>(fVslider6);
		float fRec11_tmp[36];
		float* fRec11 = &fRec11_tmp[4];
		int iVec1_tmp[36];
		int* iVec1 = &iVec1_tmp[4];
		float fSlow38 = static_cast<float>(fVslider7);
		int iSlow39 = static_cast<int>(fSlow38);
		float fSlow40 = static_cast<float>(fVslider8);
		float fSlow41 = fSlow38 + -1.0f;
		int iSlow42 = fSlow41 >= 6.0f;
		int iSlow43 = fSlow41 >= 3.0f;
		int iSlow44 = fSlow41 >= 2.0f;
		int iSlow45 = fSlow41 >= 1.0f;
		int iSlow46 = fSlow41 >= 5.0f;
		int iSlow47 = fSlow41 >= 4.0f;
		int iSlow48 = fSlow41 >= 9.0f;
		int iSlow49 = fSlow41 >= 8.0f;
		int iSlow50 = fSlow41 >= 7.0f;
		int iSlow51 = fSlow41 >= 1e+01f;
		float fSlow52 = static_cast<float>(fVslider9);
		int iSlow53 = static_cast<int>(fSlow52);
		float fSlow54 = static_cast<float>(fVslider10);
		float fSlow55 = fSlow52 + -1.0f;
		int iSlow56 = fSlow55 >= 6.0f;
		int iSlow57 = fSlow55 >= 3.0f;
		int iSlow58 = fSlow55 >= 2.0f;
		int iSlow59 = fSlow55 >= 1.0f;
		int iSlow60 = fSlow55 >= 5.0f;
		int iSlow61 = fSlow55 >= 4.0f;
		int iSlow62 = fSlow55 >= 9.0f;
		int iSlow63 = fSlow55 >= 8.0f;
		int iSlow64 = fSlow55 >= 7.0f;
		int iSlow65 = fSlow55 >= 1e+01f;
		float fZec3[32];
		float fRec10_tmp[36];
		float* fRec10 = &fRec10_tmp[4];
		float fSlow66 = static_cast<float>(fVslider11);
		float fRec12_tmp[36];
		float* fRec12 = &fRec12_tmp[4];
		float fSlow67 = static_cast<float>(fVslider12);
		int iSlow68 = static_cast<int>(fSlow67);
		float fSlow69 = static_cast<float>(fVslider13);
		float fSlow70 = fSlow67 + -1.0f;
		int iSlow71 = fSlow70 >= 6.0f;
		int iSlow72 = fSlow70 >= 3.0f;
		int iSlow73 = fSlow70 >= 2.0f;
		int iSlow74 = fSlow70 >= 1.0f;
		int iSlow75 = fSlow70 >= 5.0f;
		int iSlow76 = fSlow70 >= 4.0f;
		int iSlow77 = fSlow70 >= 9.0f;
		int iSlow78 = fSlow70 >= 8.0f;
		int iSlow79 = fSlow70 >= 7.0f;
		int iSlow80 = fSlow70 >= 1e+01f;
		float fSlow81 = static_cast<float>(fVslider14);
		int iSlow82 = static_cast<int>(fSlow81);
		float fSlow83 = static_cast<float>(fVslider15);
		float fSlow84 = fSlow81 + -1.0f;
		int iSlow85 = fSlow84 >= 6.0f;
		int iSlow86 = fSlow84 >= 3.0f;
		int iSlow87 = fSlow84 >= 2.0f;
		int iSlow88 = fSlow84 >= 1.0f;
		int iSlow89 = fSlow84 >= 5.0f;
		int iSlow90 = fSlow84 >= 4.0f;
		int iSlow91 = fSlow84 >= 9.0f;
		int iSlow92 = fSlow84 >= 8.0f;
		int iSlow93 = fSlow84 >= 7.0f;
		int iSlow94 = fSlow84 >= 1e+01f;
		float fZec4[32];
		float fSlow95 = static_cast<float>(fVslider16);
		int iSlow96 = static_cast<int>(fSlow95);
		float fSlow97 = static_cast<float>(fVslider17);
		float fSlow98 = fSlow95 + -1.0f;
		int iSlow99 = fSlow98 >= 6.0f;
		int iSlow100 = fSlow98 >= 3.0f;
		int iSlow101 = fSlow98 >= 2.0f;
		int iSlow102 = fSlow98 >= 1.0f;
		int iSlow103 = fSlow98 >= 5.0f;
		int iSlow104 = fSlow98 >= 4.0f;
		int iSlow105 = fSlow98 >= 9.0f;
		int iSlow106 = fSlow98 >= 8.0f;
		int iSlow107 = fSlow98 >= 7.0f;
		int iSlow108 = fSlow98 >= 1e+01f;
		float fSlow109 = static_cast<float>(fVslider18);
		int iSlow110 = static_cast<int>(fSlow109);
		float fSlow111 = static_cast<float>(fVslider19);
		float fSlow112 = fSlow109 + -1.0f;
		int iSlow113 = fSlow112 >= 6.0f;
		int iSlow114 = fSlow112 >= 3.0f;
		int iSlow115 = fSlow112 >= 2.0f;
		int iSlow116 = fSlow112 >= 1.0f;
		int iSlow117 = fSlow112 >= 5.0f;
		int iSlow118 = fSlow112 >= 4.0f;
		int iSlow119 = fSlow112 >= 9.0f;
		int iSlow120 = fSlow112 >= 8.0f;
		int iSlow121 = fSlow112 >= 7.0f;
		int iSlow122 = fSlow112 >= 1e+01f;
		float fZec5[32];
		float fZec6[32];
		int iZec7[32];
		float fZec8[32];
		float fZec9[32];
		int iZec10[32];
		float fZec11[32];
		float fRec0_tmp[36];
		float* fRec0 = &fRec0_tmp[4];
		float fYec2_tmp[36];
		float* fYec2 = &fYec2_tmp[4];
		float fRec13_tmp[36];
		float* fRec13 = &fRec13_tmp[4];
		float fZec12[32];
		float fRec15_tmp[36];
		float* fRec15 = &fRec15_tmp[4];
		float fRec14_tmp[36];
		float* fRec14 = &fRec14_tmp[4];
		int iSlow123 = static_cast<int>(static_cast<float>(fHslider0));
		float fZec13[32];
		float fZec14[32];
		int iZec15[32];
		float fZec16[32];
		float fZec17[32];
		int iZec18[32];
		float fZec19[32];
		float fRec1_tmp[36];
		float* fRec1 = &fRec1_tmp[4];
		float fSlow124 = static_cast<float>(fVslider20);
		float fRec16_tmp[36];
		float* fRec16 = &fRec16_tmp[4];
		float fSlow125 = static_cast<float>(fVslider21);
		int iSlow126 = static_cast<int>(fSlow125);
		float fSlow127 = static_cast<float>(fVslider22);
		float fSlow128 = fSlow125 + -1.0f;
		int iSlow129 = fSlow128 >= 6.0f;
		int iSlow130 = fSlow128 >= 3.0f;
		int iSlow131 = fSlow128 >= 2.0f;
		int iSlow132 = fSlow128 >= 1.0f;
		int iSlow133 = fSlow128 >= 5.0f;
		int iSlow134 = fSlow128 >= 4.0f;
		int iSlow135 = fSlow128 >= 9.0f;
		int iSlow136 = fSlow128 >= 8.0f;
		int iSlow137 = fSlow128 >= 7.0f;
		int iSlow138 = fSlow128 >= 1e+01f;
		float fSlow139 = static_cast<float>(fVslider23);
		int iSlow140 = static_cast<int>(fSlow139);
		float fSlow141 = static_cast<float>(fVslider24);
		float fSlow142 = fSlow139 + -1.0f;
		int iSlow143 = fSlow142 >= 6.0f;
		int iSlow144 = fSlow142 >= 3.0f;
		int iSlow145 = fSlow142 >= 2.0f;
		int iSlow146 = fSlow142 >= 1.0f;
		int iSlow147 = fSlow142 >= 5.0f;
		int iSlow148 = fSlow142 >= 4.0f;
		int iSlow149 = fSlow142 >= 9.0f;
		int iSlow150 = fSlow142 >= 8.0f;
		int iSlow151 = fSlow142 >= 7.0f;
		int iSlow152 = fSlow142 >= 1e+01f;
		float fZec20[32];
		float fZec21[32];
		int vindex = 0;
		/* Main loop */
		for (vindex = 0; vindex <= (count - 32); vindex = vindex + 32) {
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
			int vsize = 32;
			/* Vectorizable loop 0 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j0 = 0; j0 < 4; j0 = j0 + 1) {
				fVec0_tmp[j0] = fVec0_perm[j0];
			}
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fVec0[i] = fSlow1;
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j1 = 0; j1 < 4; j1 = j1 + 1) {
				fVec0_perm[j1] = fVec0_tmp[vsize + j1];
			}
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec0[i] = static_cast<float>((fSlow1 == fVec0[i - 1]) | iSlow2);
			}
			/* Vectorizable loop 1 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec1[i] = 1.0f - fConst1 * fZec0[i];
			}
			/* Vectorizable loop 2 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j22 = 0; j22 < 4; j22 = j22 + 1) {
				iVec1_tmp[j22] = iVec1_perm[j22];
			}
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iVec1[i] = 1;
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j23 = 0; j23 < 4; j23 = j23 + 1) {
				iVec1_perm[j23] = iVec1_tmp[vsize + j23];
			}
			/* Recursive loop 3 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j4 = 0; j4 < 4; j4 = j4 + 1) {
				fRec4_tmp[j4] = fRec4_perm[j4];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec4[i] = fSlow3 * fZec1[i] + fConst1 * fZec0[i] * fRec4[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j5 = 0; j5 < 4; j5 = j5 + 1) {
				fRec4_perm[j5] = fRec4_tmp[vsize + j5];
			}
			/* Recursive loop 4 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j6 = 0; j6 < 4; j6 = j6 + 1) {
				fRec5_tmp[j6] = fRec5_perm[j6];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec5[i] = fSlow4 * fZec1[i] + fConst1 * fZec0[i] * fRec5[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j7 = 0; j7 < 4; j7 = j7 + 1) {
				fRec5_perm[j7] = fRec5_tmp[vsize + j7];
			}
			/* Recursive loop 5 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j8 = 0; j8 < 4; j8 = j8 + 1) {
				fRec6_tmp[j8] = fRec6_perm[j8];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec6[i] = fSlow5 * fZec1[i] + fConst1 * fZec0[i] * fRec6[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j9 = 0; j9 < 4; j9 = j9 + 1) {
				fRec6_perm[j9] = fRec6_tmp[vsize + j9];
			}
			/* Recursive loop 6 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j10 = 0; j10 < 4; j10 = j10 + 1) {
				fRec7_tmp[j10] = fRec7_perm[j10];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec7[i] = fSlow6 * fZec1[i] + fConst1 * fZec0[i] * fRec7[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j11 = 0; j11 < 4; j11 = j11 + 1) {
				fRec7_perm[j11] = fRec7_tmp[vsize + j11];
			}
			/* Recursive loop 7 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j12 = 0; j12 < 4; j12 = j12 + 1) {
				fRec8_tmp[j12] = fRec8_perm[j12];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec8[i] = fSlow7 * fZec1[i] + fConst1 * fZec0[i] * fRec8[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j13 = 0; j13 < 4; j13 = j13 + 1) {
				fRec8_perm[j13] = fRec8_tmp[vsize + j13];
			}
			/* Recursive loop 8 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j18 = 0; j18 < 4; j18 = j18 + 1) {
				fRec9_tmp[j18] = fRec9_perm[j18];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec9[i] = fSlow36 * fZec1[i] + fConst1 * fZec0[i] * fRec9[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j19 = 0; j19 < 4; j19 = j19 + 1) {
				fRec9_perm[j19] = fRec9_tmp[vsize + j19];
			}
			/* Recursive loop 9 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j20 = 0; j20 < 4; j20 = j20 + 1) {
				fRec11_tmp[j20] = fRec11_perm[j20];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec11[i] = fSlow37 * fZec1[i] + fConst1 * fZec0[i] * fRec11[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j21 = 0; j21 < 4; j21 = j21 + 1) {
				fRec11_perm[j21] = fRec11_tmp[vsize + j21];
			}
			/* Recursive loop 10 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j26 = 0; j26 < 4; j26 = j26 + 1) {
				fRec12_tmp[j26] = fRec12_perm[j26];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec12[i] = fSlow66 * fZec1[i] + fConst1 * fZec0[i] * fRec12[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j27 = 0; j27 < 4; j27 = j27 + 1) {
				fRec12_perm[j27] = fRec12_tmp[vsize + j27];
			}
			/* Vectorizable loop 11 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec12[i] = std::fabs(static_cast<float>(input0[i]) + static_cast<float>(input1[i]));
			}
			/* Recursive loop 12 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j24 = 0; j24 < 4; j24 = j24 + 1) {
				fRec10_tmp[j24] = fRec10_perm[j24];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fZec3[i] = ((1 - iVec1[i - 1]) ? 0.0f : fRec10[i - 1] + fConst7 * std::exp(2.3025851f * std::min<float>(1.0f, std::max<float>(0.0f, fRec11[i] + ((iSlow39) ? fSlow40 * ((iSlow42) ? ((iSlow48) ? ((iSlow51) ? fRec8[i] : fRec7[i]) : ((iSlow49) ? fRec6[i] : ((iSlow50) ? fRec5[i] : fRec4[i]))) : ((iSlow43) ? ((iSlow46) ? static_cast<float>(input7[i]) : ((iSlow47) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow44) ? static_cast<float>(input4[i]) : ((iSlow45) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f) + ((iSlow53) ? fSlow54 * ((iSlow56) ? ((iSlow62) ? ((iSlow65) ? fRec8[i] : fRec7[i]) : ((iSlow63) ? fRec6[i] : ((iSlow64) ? fRec5[i] : fRec4[i]))) : ((iSlow57) ? ((iSlow60) ? static_cast<float>(input7[i]) : ((iSlow61) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow58) ? static_cast<float>(input4[i]) : ((iSlow59) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f))) + -2.9957323f));
				fRec10[i] = fZec3[i] - std::floor(fZec3[i]);
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j25 = 0; j25 < 4; j25 = j25 + 1) {
				fRec10_perm[j25] = fRec10_tmp[vsize + j25];
			}
			/* Vectorizable loop 13 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec4[i] = fConst8 * std::exp(1.3862944f * std::min<float>(1.0f, std::max<float>(0.0f, fRec9[i] + ((iSlow68) ? fSlow69 * ((iSlow71) ? ((iSlow77) ? ((iSlow80) ? fRec8[i] : fRec7[i]) : ((iSlow78) ? fRec6[i] : ((iSlow79) ? fRec5[i] : fRec4[i]))) : ((iSlow72) ? ((iSlow75) ? static_cast<float>(input7[i]) : ((iSlow76) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow73) ? static_cast<float>(input4[i]) : ((iSlow74) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f) + ((iSlow82) ? fSlow83 * ((iSlow85) ? ((iSlow91) ? ((iSlow94) ? fRec8[i] : fRec7[i]) : ((iSlow92) ? fRec6[i] : ((iSlow93) ? fRec5[i] : fRec4[i]))) : ((iSlow86) ? ((iSlow89) ? static_cast<float>(input7[i]) : ((iSlow90) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow87) ? static_cast<float>(input4[i]) : ((iSlow88) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f))) + -4.6051702f);
			}
			/* Vectorizable loop 14 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec5[i] = std::min<float>(1.0f, std::max<float>(0.0f, fRec12[i] + ((iSlow96) ? fSlow97 * ((iSlow99) ? ((iSlow105) ? ((iSlow108) ? fRec8[i] : fRec7[i]) : ((iSlow106) ? fRec6[i] : ((iSlow107) ? fRec5[i] : fRec4[i]))) : ((iSlow100) ? ((iSlow103) ? static_cast<float>(input7[i]) : ((iSlow104) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow101) ? static_cast<float>(input4[i]) : ((iSlow102) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f) + ((iSlow110) ? fSlow111 * ((iSlow113) ? ((iSlow119) ? ((iSlow122) ? fRec8[i] : fRec7[i]) : ((iSlow120) ? fRec6[i] : ((iSlow121) ? fRec5[i] : fRec4[i]))) : ((iSlow114) ? ((iSlow117) ? static_cast<float>(input7[i]) : ((iSlow118) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow115) ? static_cast<float>(input4[i]) : ((iSlow116) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f)));
			}
			/* Recursive loop 15 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j34 = 0; j34 < 4; j34 = j34 + 1) {
				fRec15_tmp[j34] = fRec15_perm[j34];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec15[i] = std::max<float>(fZec12[i], fConst9 * fRec15[i - 1] + fConst10 * fZec12[i]);
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j35 = 0; j35 < 4; j35 = j35 + 1) {
				fRec15_perm[j35] = fRec15_tmp[vsize + j35];
			}
			/* Recursive loop 16 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j2 = 0; j2 < 4; j2 = j2 + 1) {
				fRec3_tmp[j2] = fRec3_perm[j2];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec3[i] = fSlow0 * fZec1[i] + fConst1 * fZec0[i] * fRec3[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j3 = 0; j3 < 4; j3 = j3 + 1) {
				fRec3_perm[j3] = fRec3_tmp[vsize + j3];
			}
			/* Vectorizable loop 17 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec6[i] = fZec4[i] + 1e+03f * std::sin(6.2831855f * (fRec10[i] - std::floor(fRec10[i]))) * fZec5[i];
			}
			/* Vectorizable loop 18 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec9[i] = fZec4[i] + 1e+03f * fZec5[i] * std::sin(6.2831855f * (fRec10[i] + (0.5f - std::floor(fRec10[i] + 0.5f))));
			}
			/* Recursive loop 19 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j36 = 0; j36 < 4; j36 = j36 + 1) {
				fRec14_tmp[j36] = fRec14_perm[j36];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec14[i] = (((fRec15[i] > 0.001f) > 0) ? fConst11 : std::max<float>(0.0f, fRec14[i - 1] + -1.0f));
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j37 = 0; j37 < 4; j37 = j37 + 1) {
				fRec14_perm[j37] = fRec14_tmp[vsize + j37];
			}
			/* Vectorizable loop 20 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec14[i] = fZec4[i] + 1e+03f * fZec5[i] * std::sin(6.2831855f * (fRec10[i] + (0.25f - std::floor(fRec10[i] + 0.25f))));
			}
			/* Vectorizable loop 21 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec17[i] = fZec4[i] + 1e+03f * fZec5[i] * std::sin(6.2831855f * (fRec10[i] + (0.75f - std::floor(fRec10[i] + 0.75f))));
			}
			/* Recursive loop 22 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j40 = 0; j40 < 4; j40 = j40 + 1) {
				fRec16_tmp[j40] = fRec16_perm[j40];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec16[i] = fSlow124 * fZec1[i] + fConst1 * fZec0[i] * fRec16[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j41 = 0; j41 < 4; j41 = j41 + 1) {
				fRec16_perm[j41] = fRec16_tmp[vsize + j41];
			}
			/* Vectorizable loop 23 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec2[i] = std::min<float>(1.0f, std::max<float>(0.0f, fRec3[i] + ((iSlow9) ? fSlow10 * ((iSlow12) ? ((iSlow18) ? ((iSlow21) ? fRec8[i] : fRec7[i]) : ((iSlow19) ? fRec6[i] : ((iSlow20) ? fRec5[i] : fRec4[i]))) : ((iSlow13) ? ((iSlow16) ? static_cast<float>(input7[i]) : ((iSlow17) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow14) ? static_cast<float>(input4[i]) : ((iSlow15) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f) + ((iSlow23) ? fSlow24 * ((iSlow26) ? ((iSlow32) ? ((iSlow35) ? fRec8[i] : fRec7[i]) : ((iSlow33) ? fRec6[i] : ((iSlow34) ? fRec5[i] : fRec4[i]))) : ((iSlow27) ? ((iSlow30) ? static_cast<float>(input7[i]) : ((iSlow31) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow28) ? static_cast<float>(input4[i]) : ((iSlow29) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f)));
			}
			/* Vectorizable loop 24 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec7[i] = static_cast<int>(fZec6[i]);
			}
			/* Vectorizable loop 25 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec8[i] = std::floor(fZec6[i]);
			}
			/* Vectorizable loop 26 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec10[i] = static_cast<int>(fZec9[i]);
			}
			/* Vectorizable loop 27 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec11[i] = std::floor(fZec9[i]);
			}
			/* Vectorizable loop 28 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fHbargraph0 = static_cast<FAUSTFLOAT>(static_cast<float>(((iSlow123) ? fRec14[i] == 0.0f : 1)));
				fZec13[i] = static_cast<float>(input1[i]);
			}
			/* Vectorizable loop 29 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec15[i] = static_cast<int>(fZec14[i]);
			}
			/* Vectorizable loop 30 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec16[i] = std::floor(fZec14[i]);
			}
			/* Vectorizable loop 31 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec18[i] = static_cast<int>(fZec17[i]);
			}
			/* Vectorizable loop 32 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec19[i] = std::floor(fZec17[i]);
			}
			/* Vectorizable loop 33 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec20[i] = std::min<float>(1.0f, std::max<float>(0.0f, fRec16[i] + ((iSlow126) ? fSlow127 * ((iSlow129) ? ((iSlow135) ? ((iSlow138) ? fRec8[i] : fRec7[i]) : ((iSlow136) ? fRec6[i] : ((iSlow137) ? fRec5[i] : fRec4[i]))) : ((iSlow130) ? ((iSlow133) ? static_cast<float>(input7[i]) : ((iSlow134) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow131) ? static_cast<float>(input4[i]) : ((iSlow132) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f) + ((iSlow140) ? fSlow141 * ((iSlow143) ? ((iSlow149) ? ((iSlow152) ? fRec8[i] : fRec7[i]) : ((iSlow150) ? fRec6[i] : ((iSlow151) ? fRec5[i] : fRec4[i]))) : ((iSlow144) ? ((iSlow147) ? static_cast<float>(input7[i]) : ((iSlow148) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow145) ? static_cast<float>(input4[i]) : ((iSlow146) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f)));
			}
			/* Recursive loop 34 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j14 = 0; j14 < 4; j14 = j14 + 1) {
				fYec0_tmp[j14] = fYec0_perm[j14];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j16 = 0; j16 < 4; j16 = j16 + 1) {
				fRec2_tmp[j16] = fRec2_perm[j16];
			}
			fYec1_idx = (fYec1_idx + fYec1_idx_save) & 4095;
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j28 = 0; j28 < 4; j28 = j28 + 1) {
				fRec0_tmp[j28] = fRec0_perm[j28];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j30 = 0; j30 < 4; j30 = j30 + 1) {
				fYec2_tmp[j30] = fYec2_perm[j30];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j32 = 0; j32 < 4; j32 = j32 + 1) {
				fRec13_tmp[j32] = fRec13_perm[j32];
			}
			fYec3_idx = (fYec3_idx + fYec3_idx_save) & 4095;
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j38 = 0; j38 < 4; j38 = j38 + 1) {
				fRec1_tmp[j38] = fRec1_perm[j38];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fYec0[i] = fRec1[i - 1] * fZec2[i];
				fRec2[i] = fConst4 * (fConst5 * (fYec0[i] - fYec0[i - 1]) - fConst6 * fRec2[i - 1]);
				fYec1[(i + fYec1_idx) & 4095] = static_cast<float>(input0[i]) + fRec2[i];
				fRec0[i] = 0.45f * (fYec1[(i + fYec1_idx - std::min<int>(65537, std::max<int>(0, iZec7[i]))) & 4095] * (fZec8[i] + (1.0f - fZec6[i])) + (fZec6[i] - fZec8[i]) * fYec1[(i + fYec1_idx - std::min<int>(65537, std::max<int>(0, iZec7[i] + 1))) & 4095] + fYec1[(i + fYec1_idx - std::min<int>(65537, std::max<int>(0, iZec10[i]))) & 4095] * (fZec11[i] + (1.0f - fZec9[i])) + (fZec9[i] - fZec11[i]) * fYec1[(i + fYec1_idx - std::min<int>(65537, std::max<int>(0, iZec10[i] + 1))) & 4095]);
				fYec2[i] = fZec2[i] * fRec0[i - 1];
				fRec13[i] = fConst4 * (fConst5 * (fYec2[i] - fYec2[i - 1]) - fConst6 * fRec13[i - 1]);
				fYec3[(i + fYec3_idx) & 4095] = fRec13[i] + fZec13[i];
				fRec1[i] = 0.45f * (fYec3[(i + fYec3_idx - std::min<int>(65537, std::max<int>(0, iZec15[i]))) & 4095] * (fZec16[i] + (1.0f - fZec14[i])) + (fZec14[i] - fZec16[i]) * fYec3[(i + fYec3_idx - std::min<int>(65537, std::max<int>(0, iZec15[i] + 1))) & 4095] + fYec3[(i + fYec3_idx - std::min<int>(65537, std::max<int>(0, iZec18[i]))) & 4095] * (fZec19[i] + (1.0f - fZec17[i])) + (fZec17[i] - fZec19[i]) * fYec3[(i + fYec3_idx - std::min<int>(65537, std::max<int>(0, iZec18[i] + 1))) & 4095]);
			}
			/* Post code */
			fYec3_idx_save = vsize;
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j31 = 0; j31 < 4; j31 = j31 + 1) {
				fYec2_perm[j31] = fYec2_tmp[vsize + j31];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j33 = 0; j33 < 4; j33 = j33 + 1) {
				fRec13_perm[j33] = fRec13_tmp[vsize + j33];
			}
			fYec1_idx_save = vsize;
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j15 = 0; j15 < 4; j15 = j15 + 1) {
				fYec0_perm[j15] = fYec0_tmp[vsize + j15];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j17 = 0; j17 < 4; j17 = j17 + 1) {
				fRec2_perm[j17] = fRec2_tmp[vsize + j17];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j29 = 0; j29 < 4; j29 = j29 + 1) {
				fRec0_perm[j29] = fRec0_tmp[vsize + j29];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j39 = 0; j39 < 4; j39 = j39 + 1) {
				fRec1_perm[j39] = fRec1_tmp[vsize + j39];
			}
			/* Vectorizable loop 35 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec21[i] = 1.0f - 0.5f * fZec20[i];
			}
			/* Vectorizable loop 36 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				output0[i] = static_cast<FAUSTFLOAT>(fRec0[i] * fZec20[i] + static_cast<float>(input0[i]) * fZec21[i]);
			}
			/* Vectorizable loop 37 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				output1[i] = static_cast<FAUSTFLOAT>(fRec1[i] * fZec20[i] + fZec13[i] * fZec21[i]);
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
			for (int j0 = 0; j0 < 4; j0 = j0 + 1) {
				fVec0_tmp[j0] = fVec0_perm[j0];
			}
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fVec0[i] = fSlow1;
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j1 = 0; j1 < 4; j1 = j1 + 1) {
				fVec0_perm[j1] = fVec0_tmp[vsize + j1];
			}
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec0[i] = static_cast<float>((fSlow1 == fVec0[i - 1]) | iSlow2);
			}
			/* Vectorizable loop 1 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec1[i] = 1.0f - fConst1 * fZec0[i];
			}
			/* Vectorizable loop 2 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j22 = 0; j22 < 4; j22 = j22 + 1) {
				iVec1_tmp[j22] = iVec1_perm[j22];
			}
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iVec1[i] = 1;
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j23 = 0; j23 < 4; j23 = j23 + 1) {
				iVec1_perm[j23] = iVec1_tmp[vsize + j23];
			}
			/* Recursive loop 3 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j4 = 0; j4 < 4; j4 = j4 + 1) {
				fRec4_tmp[j4] = fRec4_perm[j4];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec4[i] = fSlow3 * fZec1[i] + fConst1 * fZec0[i] * fRec4[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j5 = 0; j5 < 4; j5 = j5 + 1) {
				fRec4_perm[j5] = fRec4_tmp[vsize + j5];
			}
			/* Recursive loop 4 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j6 = 0; j6 < 4; j6 = j6 + 1) {
				fRec5_tmp[j6] = fRec5_perm[j6];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec5[i] = fSlow4 * fZec1[i] + fConst1 * fZec0[i] * fRec5[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j7 = 0; j7 < 4; j7 = j7 + 1) {
				fRec5_perm[j7] = fRec5_tmp[vsize + j7];
			}
			/* Recursive loop 5 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j8 = 0; j8 < 4; j8 = j8 + 1) {
				fRec6_tmp[j8] = fRec6_perm[j8];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec6[i] = fSlow5 * fZec1[i] + fConst1 * fZec0[i] * fRec6[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j9 = 0; j9 < 4; j9 = j9 + 1) {
				fRec6_perm[j9] = fRec6_tmp[vsize + j9];
			}
			/* Recursive loop 6 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j10 = 0; j10 < 4; j10 = j10 + 1) {
				fRec7_tmp[j10] = fRec7_perm[j10];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec7[i] = fSlow6 * fZec1[i] + fConst1 * fZec0[i] * fRec7[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j11 = 0; j11 < 4; j11 = j11 + 1) {
				fRec7_perm[j11] = fRec7_tmp[vsize + j11];
			}
			/* Recursive loop 7 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j12 = 0; j12 < 4; j12 = j12 + 1) {
				fRec8_tmp[j12] = fRec8_perm[j12];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec8[i] = fSlow7 * fZec1[i] + fConst1 * fZec0[i] * fRec8[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j13 = 0; j13 < 4; j13 = j13 + 1) {
				fRec8_perm[j13] = fRec8_tmp[vsize + j13];
			}
			/* Recursive loop 8 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j18 = 0; j18 < 4; j18 = j18 + 1) {
				fRec9_tmp[j18] = fRec9_perm[j18];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec9[i] = fSlow36 * fZec1[i] + fConst1 * fZec0[i] * fRec9[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j19 = 0; j19 < 4; j19 = j19 + 1) {
				fRec9_perm[j19] = fRec9_tmp[vsize + j19];
			}
			/* Recursive loop 9 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j20 = 0; j20 < 4; j20 = j20 + 1) {
				fRec11_tmp[j20] = fRec11_perm[j20];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec11[i] = fSlow37 * fZec1[i] + fConst1 * fZec0[i] * fRec11[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j21 = 0; j21 < 4; j21 = j21 + 1) {
				fRec11_perm[j21] = fRec11_tmp[vsize + j21];
			}
			/* Recursive loop 10 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j26 = 0; j26 < 4; j26 = j26 + 1) {
				fRec12_tmp[j26] = fRec12_perm[j26];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec12[i] = fSlow66 * fZec1[i] + fConst1 * fZec0[i] * fRec12[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j27 = 0; j27 < 4; j27 = j27 + 1) {
				fRec12_perm[j27] = fRec12_tmp[vsize + j27];
			}
			/* Vectorizable loop 11 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec12[i] = std::fabs(static_cast<float>(input0[i]) + static_cast<float>(input1[i]));
			}
			/* Recursive loop 12 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j24 = 0; j24 < 4; j24 = j24 + 1) {
				fRec10_tmp[j24] = fRec10_perm[j24];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fZec3[i] = ((1 - iVec1[i - 1]) ? 0.0f : fRec10[i - 1] + fConst7 * std::exp(2.3025851f * std::min<float>(1.0f, std::max<float>(0.0f, fRec11[i] + ((iSlow39) ? fSlow40 * ((iSlow42) ? ((iSlow48) ? ((iSlow51) ? fRec8[i] : fRec7[i]) : ((iSlow49) ? fRec6[i] : ((iSlow50) ? fRec5[i] : fRec4[i]))) : ((iSlow43) ? ((iSlow46) ? static_cast<float>(input7[i]) : ((iSlow47) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow44) ? static_cast<float>(input4[i]) : ((iSlow45) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f) + ((iSlow53) ? fSlow54 * ((iSlow56) ? ((iSlow62) ? ((iSlow65) ? fRec8[i] : fRec7[i]) : ((iSlow63) ? fRec6[i] : ((iSlow64) ? fRec5[i] : fRec4[i]))) : ((iSlow57) ? ((iSlow60) ? static_cast<float>(input7[i]) : ((iSlow61) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow58) ? static_cast<float>(input4[i]) : ((iSlow59) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f))) + -2.9957323f));
				fRec10[i] = fZec3[i] - std::floor(fZec3[i]);
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j25 = 0; j25 < 4; j25 = j25 + 1) {
				fRec10_perm[j25] = fRec10_tmp[vsize + j25];
			}
			/* Vectorizable loop 13 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec4[i] = fConst8 * std::exp(1.3862944f * std::min<float>(1.0f, std::max<float>(0.0f, fRec9[i] + ((iSlow68) ? fSlow69 * ((iSlow71) ? ((iSlow77) ? ((iSlow80) ? fRec8[i] : fRec7[i]) : ((iSlow78) ? fRec6[i] : ((iSlow79) ? fRec5[i] : fRec4[i]))) : ((iSlow72) ? ((iSlow75) ? static_cast<float>(input7[i]) : ((iSlow76) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow73) ? static_cast<float>(input4[i]) : ((iSlow74) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f) + ((iSlow82) ? fSlow83 * ((iSlow85) ? ((iSlow91) ? ((iSlow94) ? fRec8[i] : fRec7[i]) : ((iSlow92) ? fRec6[i] : ((iSlow93) ? fRec5[i] : fRec4[i]))) : ((iSlow86) ? ((iSlow89) ? static_cast<float>(input7[i]) : ((iSlow90) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow87) ? static_cast<float>(input4[i]) : ((iSlow88) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f))) + -4.6051702f);
			}
			/* Vectorizable loop 14 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec5[i] = std::min<float>(1.0f, std::max<float>(0.0f, fRec12[i] + ((iSlow96) ? fSlow97 * ((iSlow99) ? ((iSlow105) ? ((iSlow108) ? fRec8[i] : fRec7[i]) : ((iSlow106) ? fRec6[i] : ((iSlow107) ? fRec5[i] : fRec4[i]))) : ((iSlow100) ? ((iSlow103) ? static_cast<float>(input7[i]) : ((iSlow104) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow101) ? static_cast<float>(input4[i]) : ((iSlow102) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f) + ((iSlow110) ? fSlow111 * ((iSlow113) ? ((iSlow119) ? ((iSlow122) ? fRec8[i] : fRec7[i]) : ((iSlow120) ? fRec6[i] : ((iSlow121) ? fRec5[i] : fRec4[i]))) : ((iSlow114) ? ((iSlow117) ? static_cast<float>(input7[i]) : ((iSlow118) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow115) ? static_cast<float>(input4[i]) : ((iSlow116) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f)));
			}
			/* Recursive loop 15 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j34 = 0; j34 < 4; j34 = j34 + 1) {
				fRec15_tmp[j34] = fRec15_perm[j34];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec15[i] = std::max<float>(fZec12[i], fConst9 * fRec15[i - 1] + fConst10 * fZec12[i]);
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j35 = 0; j35 < 4; j35 = j35 + 1) {
				fRec15_perm[j35] = fRec15_tmp[vsize + j35];
			}
			/* Recursive loop 16 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j2 = 0; j2 < 4; j2 = j2 + 1) {
				fRec3_tmp[j2] = fRec3_perm[j2];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec3[i] = fSlow0 * fZec1[i] + fConst1 * fZec0[i] * fRec3[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j3 = 0; j3 < 4; j3 = j3 + 1) {
				fRec3_perm[j3] = fRec3_tmp[vsize + j3];
			}
			/* Vectorizable loop 17 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec6[i] = fZec4[i] + 1e+03f * std::sin(6.2831855f * (fRec10[i] - std::floor(fRec10[i]))) * fZec5[i];
			}
			/* Vectorizable loop 18 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec9[i] = fZec4[i] + 1e+03f * fZec5[i] * std::sin(6.2831855f * (fRec10[i] + (0.5f - std::floor(fRec10[i] + 0.5f))));
			}
			/* Recursive loop 19 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j36 = 0; j36 < 4; j36 = j36 + 1) {
				fRec14_tmp[j36] = fRec14_perm[j36];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec14[i] = (((fRec15[i] > 0.001f) > 0) ? fConst11 : std::max<float>(0.0f, fRec14[i - 1] + -1.0f));
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j37 = 0; j37 < 4; j37 = j37 + 1) {
				fRec14_perm[j37] = fRec14_tmp[vsize + j37];
			}
			/* Vectorizable loop 20 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec14[i] = fZec4[i] + 1e+03f * fZec5[i] * std::sin(6.2831855f * (fRec10[i] + (0.25f - std::floor(fRec10[i] + 0.25f))));
			}
			/* Vectorizable loop 21 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec17[i] = fZec4[i] + 1e+03f * fZec5[i] * std::sin(6.2831855f * (fRec10[i] + (0.75f - std::floor(fRec10[i] + 0.75f))));
			}
			/* Recursive loop 22 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j40 = 0; j40 < 4; j40 = j40 + 1) {
				fRec16_tmp[j40] = fRec16_perm[j40];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec16[i] = fSlow124 * fZec1[i] + fConst1 * fZec0[i] * fRec16[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j41 = 0; j41 < 4; j41 = j41 + 1) {
				fRec16_perm[j41] = fRec16_tmp[vsize + j41];
			}
			/* Vectorizable loop 23 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec2[i] = std::min<float>(1.0f, std::max<float>(0.0f, fRec3[i] + ((iSlow9) ? fSlow10 * ((iSlow12) ? ((iSlow18) ? ((iSlow21) ? fRec8[i] : fRec7[i]) : ((iSlow19) ? fRec6[i] : ((iSlow20) ? fRec5[i] : fRec4[i]))) : ((iSlow13) ? ((iSlow16) ? static_cast<float>(input7[i]) : ((iSlow17) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow14) ? static_cast<float>(input4[i]) : ((iSlow15) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f) + ((iSlow23) ? fSlow24 * ((iSlow26) ? ((iSlow32) ? ((iSlow35) ? fRec8[i] : fRec7[i]) : ((iSlow33) ? fRec6[i] : ((iSlow34) ? fRec5[i] : fRec4[i]))) : ((iSlow27) ? ((iSlow30) ? static_cast<float>(input7[i]) : ((iSlow31) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow28) ? static_cast<float>(input4[i]) : ((iSlow29) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f)));
			}
			/* Vectorizable loop 24 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec7[i] = static_cast<int>(fZec6[i]);
			}
			/* Vectorizable loop 25 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec8[i] = std::floor(fZec6[i]);
			}
			/* Vectorizable loop 26 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec10[i] = static_cast<int>(fZec9[i]);
			}
			/* Vectorizable loop 27 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec11[i] = std::floor(fZec9[i]);
			}
			/* Vectorizable loop 28 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fHbargraph0 = static_cast<FAUSTFLOAT>(static_cast<float>(((iSlow123) ? fRec14[i] == 0.0f : 1)));
				fZec13[i] = static_cast<float>(input1[i]);
			}
			/* Vectorizable loop 29 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec15[i] = static_cast<int>(fZec14[i]);
			}
			/* Vectorizable loop 30 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec16[i] = std::floor(fZec14[i]);
			}
			/* Vectorizable loop 31 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec18[i] = static_cast<int>(fZec17[i]);
			}
			/* Vectorizable loop 32 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec19[i] = std::floor(fZec17[i]);
			}
			/* Vectorizable loop 33 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec20[i] = std::min<float>(1.0f, std::max<float>(0.0f, fRec16[i] + ((iSlow126) ? fSlow127 * ((iSlow129) ? ((iSlow135) ? ((iSlow138) ? fRec8[i] : fRec7[i]) : ((iSlow136) ? fRec6[i] : ((iSlow137) ? fRec5[i] : fRec4[i]))) : ((iSlow130) ? ((iSlow133) ? static_cast<float>(input7[i]) : ((iSlow134) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow131) ? static_cast<float>(input4[i]) : ((iSlow132) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f) + ((iSlow140) ? fSlow141 * ((iSlow143) ? ((iSlow149) ? ((iSlow152) ? fRec8[i] : fRec7[i]) : ((iSlow150) ? fRec6[i] : ((iSlow151) ? fRec5[i] : fRec4[i]))) : ((iSlow144) ? ((iSlow147) ? static_cast<float>(input7[i]) : ((iSlow148) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow145) ? static_cast<float>(input4[i]) : ((iSlow146) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f)));
			}
			/* Recursive loop 34 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j14 = 0; j14 < 4; j14 = j14 + 1) {
				fYec0_tmp[j14] = fYec0_perm[j14];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j16 = 0; j16 < 4; j16 = j16 + 1) {
				fRec2_tmp[j16] = fRec2_perm[j16];
			}
			fYec1_idx = (fYec1_idx + fYec1_idx_save) & 4095;
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j28 = 0; j28 < 4; j28 = j28 + 1) {
				fRec0_tmp[j28] = fRec0_perm[j28];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j30 = 0; j30 < 4; j30 = j30 + 1) {
				fYec2_tmp[j30] = fYec2_perm[j30];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j32 = 0; j32 < 4; j32 = j32 + 1) {
				fRec13_tmp[j32] = fRec13_perm[j32];
			}
			fYec3_idx = (fYec3_idx + fYec3_idx_save) & 4095;
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j38 = 0; j38 < 4; j38 = j38 + 1) {
				fRec1_tmp[j38] = fRec1_perm[j38];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fYec0[i] = fRec1[i - 1] * fZec2[i];
				fRec2[i] = fConst4 * (fConst5 * (fYec0[i] - fYec0[i - 1]) - fConst6 * fRec2[i - 1]);
				fYec1[(i + fYec1_idx) & 4095] = static_cast<float>(input0[i]) + fRec2[i];
				fRec0[i] = 0.45f * (fYec1[(i + fYec1_idx - std::min<int>(65537, std::max<int>(0, iZec7[i]))) & 4095] * (fZec8[i] + (1.0f - fZec6[i])) + (fZec6[i] - fZec8[i]) * fYec1[(i + fYec1_idx - std::min<int>(65537, std::max<int>(0, iZec7[i] + 1))) & 4095] + fYec1[(i + fYec1_idx - std::min<int>(65537, std::max<int>(0, iZec10[i]))) & 4095] * (fZec11[i] + (1.0f - fZec9[i])) + (fZec9[i] - fZec11[i]) * fYec1[(i + fYec1_idx - std::min<int>(65537, std::max<int>(0, iZec10[i] + 1))) & 4095]);
				fYec2[i] = fZec2[i] * fRec0[i - 1];
				fRec13[i] = fConst4 * (fConst5 * (fYec2[i] - fYec2[i - 1]) - fConst6 * fRec13[i - 1]);
				fYec3[(i + fYec3_idx) & 4095] = fRec13[i] + fZec13[i];
				fRec1[i] = 0.45f * (fYec3[(i + fYec3_idx - std::min<int>(65537, std::max<int>(0, iZec15[i]))) & 4095] * (fZec16[i] + (1.0f - fZec14[i])) + (fZec14[i] - fZec16[i]) * fYec3[(i + fYec3_idx - std::min<int>(65537, std::max<int>(0, iZec15[i] + 1))) & 4095] + fYec3[(i + fYec3_idx - std::min<int>(65537, std::max<int>(0, iZec18[i]))) & 4095] * (fZec19[i] + (1.0f - fZec17[i])) + (fZec17[i] - fZec19[i]) * fYec3[(i + fYec3_idx - std::min<int>(65537, std::max<int>(0, iZec18[i] + 1))) & 4095]);
			}
			/* Post code */
			fYec3_idx_save = vsize;
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j31 = 0; j31 < 4; j31 = j31 + 1) {
				fYec2_perm[j31] = fYec2_tmp[vsize + j31];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j33 = 0; j33 < 4; j33 = j33 + 1) {
				fRec13_perm[j33] = fRec13_tmp[vsize + j33];
			}
			fYec1_idx_save = vsize;
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j15 = 0; j15 < 4; j15 = j15 + 1) {
				fYec0_perm[j15] = fYec0_tmp[vsize + j15];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j17 = 0; j17 < 4; j17 = j17 + 1) {
				fRec2_perm[j17] = fRec2_tmp[vsize + j17];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j29 = 0; j29 < 4; j29 = j29 + 1) {
				fRec0_perm[j29] = fRec0_tmp[vsize + j29];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j39 = 0; j39 < 4; j39 = j39 + 1) {
				fRec1_perm[j39] = fRec1_tmp[vsize + j39];
			}
			/* Vectorizable loop 35 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec21[i] = 1.0f - 0.5f * fZec20[i];
			}
			/* Vectorizable loop 36 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				output0[i] = static_cast<FAUSTFLOAT>(fRec0[i] * fZec20[i] + static_cast<float>(input0[i]) * fZec21[i]);
			}
			/* Vectorizable loop 37 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				output1[i] = static_cast<FAUSTFLOAT>(fRec1[i] * fZec20[i] + fZec13[i] * fZec21[i]);
			}
		}
	}

};

#endif
