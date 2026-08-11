/* ------------------------------------------------------------
name: "LadderFilter - Adapted from the Juce DSP Module"
Code generated with Faust 2.85.9 (https://faust.grame.fr)
Compilation options: -lang cpp -fpga-mem-th 4 -light -ct 1 -cn LadderFilterDsp -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0 -vec -lv 0 -vs 64 -g
------------------------------------------------------------ */

#ifndef  __LadderFilterDsp_H__
#define  __LadderFilterDsp_H__

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

/* link with : "" */
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <math.h>

#ifndef FAUSTCLASS 
#define FAUSTCLASS LadderFilterDsp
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


class LadderFilterDsp : public dsp {
	
 private:
	
	FAUSTFLOAT fVslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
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
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fVslider2;
	FAUSTFLOAT fVslider3;
	FAUSTFLOAT fVslider4;
	FAUSTFLOAT fVslider5;
	FAUSTFLOAT fVslider6;
	FAUSTFLOAT fVslider7;
	FAUSTFLOAT fVslider8;
	FAUSTFLOAT fVslider9;
	FAUSTFLOAT fVbargraph0;
	FAUSTFLOAT fHslider1;
	float fRec0_perm[4];
	FAUSTFLOAT fVslider10;
	float fRec13_perm[4];
	float fConst2;
	FAUSTFLOAT fVslider11;
	FAUSTFLOAT fVslider12;
	FAUSTFLOAT fVslider13;
	FAUSTFLOAT fVslider14;
	FAUSTFLOAT fVbargraph1;
	float fRec1_perm[4];
	float fRec2_perm[4];
	float fRec3_perm[4];
	float fRec4_perm[4];
	FAUSTFLOAT fHslider2;
	
 public:
	LadderFilterDsp() {
	}
	
	LadderFilterDsp(const LadderFilterDsp&) = default;
	
	virtual ~LadderFilterDsp() = default;
	
	LadderFilterDsp& operator=(const LadderFilterDsp&) = default;
	
	void metadata(Meta* m) { 
		m->declare("basics.lib/name", "Faust Basic Element Library");
		m->declare("basics.lib/version", "1.22.0");
		m->declare("compile_options", "-lang cpp -fpga-mem-th 4 -light -ct 1 -cn LadderFilterDsp -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0 -vec -lv 0 -vs 64 -g");
		m->declare("filename", "LadderFilter.dsp");
		m->declare("maths.lib/author", "GRAME");
		m->declare("maths.lib/copyright", "GRAME");
		m->declare("maths.lib/license", "LGPL with exception");
		m->declare("maths.lib/name", "Faust Math Library");
		m->declare("maths.lib/version", "2.9.0");
		m->declare("name", "LadderFilter - Adapted from the Juce DSP Module");
		m->declare("platform.lib/name", "Generic Platform Library");
		m->declare("platform.lib/version", "1.3.0");
		m->declare("signals.lib/name", "Faust Routing Library");
		m->declare("signals.lib/version", "1.6.0");
	}

	virtual int getNumInputs() {
		return 7;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	
	static void classInit(int sample_rate) {
	}
	
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(1.0f, static_cast<float>(fSampleRate)));
		fConst1 = std::exp(-(2e+02f / fConst0));
		fConst2 = 6.2831855f / fConst0;
	}
	
	virtual void instanceResetUserInterface() {
		fVslider0 = static_cast<FAUSTFLOAT>(1.0f);
		fEntry0 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry1 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry2 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry3 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry4 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry5 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider1 = static_cast<FAUSTFLOAT>(0.5f);
		fHslider0 = static_cast<FAUSTFLOAT>(1.0f);
		fVslider2 = static_cast<FAUSTFLOAT>(1.0f);
		fVslider3 = static_cast<FAUSTFLOAT>(1.0f);
		fVslider4 = static_cast<FAUSTFLOAT>(1.0f);
		fVslider5 = static_cast<FAUSTFLOAT>(1.0f);
		fVslider6 = static_cast<FAUSTFLOAT>(0.5f);
		fVslider7 = static_cast<FAUSTFLOAT>(0.5f);
		fVslider8 = static_cast<FAUSTFLOAT>(0.5f);
		fVslider9 = static_cast<FAUSTFLOAT>(0.5f);
		fHslider1 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider10 = static_cast<FAUSTFLOAT>(1.8e+03f);
		fVslider11 = static_cast<FAUSTFLOAT>(1.8e+03f);
		fVslider12 = static_cast<FAUSTFLOAT>(1.8e+03f);
		fVslider13 = static_cast<FAUSTFLOAT>(1.8e+03f);
		fVslider14 = static_cast<FAUSTFLOAT>(1.8e+03f);
		fHslider2 = static_cast<FAUSTFLOAT>(0.0f);
	}
	
	virtual void instanceClear() {
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l0 = 0; l0 < 4; l0 = l0 + 1) {
			fVec0_perm[l0] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l1 = 0; l1 < 4; l1 = l1 + 1) {
			fRec6_perm[l1] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l2 = 0; l2 < 4; l2 = l2 + 1) {
			fRec7_perm[l2] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l3 = 0; l3 < 4; l3 = l3 + 1) {
			fRec8_perm[l3] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l4 = 0; l4 < 4; l4 = l4 + 1) {
			fRec9_perm[l4] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l5 = 0; l5 < 4; l5 = l5 + 1) {
			fRec10_perm[l5] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l6 = 0; l6 < 4; l6 = l6 + 1) {
			fRec11_perm[l6] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l7 = 0; l7 < 4; l7 = l7 + 1) {
			fRec12_perm[l7] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l8 = 0; l8 < 4; l8 = l8 + 1) {
			fRec0_perm[l8] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l9 = 0; l9 < 4; l9 = l9 + 1) {
			fRec13_perm[l9] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l10 = 0; l10 < 4; l10 = l10 + 1) {
			fRec1_perm[l10] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l11 = 0; l11 < 4; l11 = l11 + 1) {
			fRec2_perm[l11] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l12 = 0; l12 < 4; l12 = l12 + 1) {
			fRec3_perm[l12] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l13 = 0; l13 < 4; l13 = l13 + 1) {
			fRec4_perm[l13] = 0.0f;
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
	
	virtual LadderFilterDsp* clone() {
		return new LadderFilterDsp(*this);
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("LadderFilter - Adapted from the Juce DSP Module");
		ui_interface->addVerticalSlider("filter/drive/0", &fVslider0, FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.0001f));
		ui_interface->addVerticalSlider("filter/drive/1", &fVslider2, FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.0001f));
		ui_interface->addVerticalSlider("filter/drive/2", &fVslider3, FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.0001f));
		ui_interface->addVerticalSlider("filter/drive/3", &fVslider4, FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.0001f));
		ui_interface->addVerticalSlider("filter/drive/4", &fVslider5, FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1e+01f), FAUSTFLOAT(0.0001f));
		ui_interface->addVerticalBargraph("filter/freq", &fVbargraph1, FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fVslider10, "mapping", "log");
		ui_interface->addVerticalSlider("filter/freq/0", &fVslider10, FAUSTFLOAT(1.8e+03f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(2e+04f), FAUSTFLOAT(0.0001f));
		ui_interface->declare(&fVslider11, "mapping", "log");
		ui_interface->addVerticalSlider("filter/freq/1", &fVslider11, FAUSTFLOAT(1.8e+03f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(2e+04f), FAUSTFLOAT(0.0001f));
		ui_interface->declare(&fVslider12, "mapping", "log");
		ui_interface->addVerticalSlider("filter/freq/2", &fVslider12, FAUSTFLOAT(1.8e+03f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(2e+04f), FAUSTFLOAT(0.0001f));
		ui_interface->declare(&fVslider13, "mapping", "log");
		ui_interface->addVerticalSlider("filter/freq/3", &fVslider13, FAUSTFLOAT(1.8e+03f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(2e+04f), FAUSTFLOAT(0.0001f));
		ui_interface->declare(&fVslider14, "mapping", "log");
		ui_interface->addVerticalSlider("filter/freq/4", &fVslider14, FAUSTFLOAT(1.8e+03f), FAUSTFLOAT(2e+01f), FAUSTFLOAT(2e+04f), FAUSTFLOAT(0.0001f));
		ui_interface->addHorizontalSlider("filter/onoff", &fHslider0, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalBargraph("filter/res", &fVbargraph0, FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f));
		ui_interface->addVerticalSlider("filter/res/0", &fVslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.1f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addVerticalSlider("filter/res/1", &fVslider6, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.1f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addVerticalSlider("filter/res/2", &fVslider7, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.1f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addVerticalSlider("filter/res/3", &fVslider8, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.1f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addVerticalSlider("filter/res/4", &fVslider9, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.1f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addHorizontalSlider("filter/slope", &fHslider2, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("filter/type", &fHslider1, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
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
		FAUSTFLOAT* output0_ptr = outputs[0];
		float fSlow0 = static_cast<float>(fVslider0);
		float fSlow1 = static_cast<float>(fEntry0);
		float fVec0_tmp[68];
		float* fVec0 = &fVec0_tmp[4];
		int iSlow2 = fSlow1 == 0.0f;
		float fZec0[64];
		float fZec1[64];
		float fRec6_tmp[68];
		float* fRec6 = &fRec6_tmp[4];
		float fSlow3 = static_cast<float>(fEntry1);
		float fRec7_tmp[68];
		float* fRec7 = &fRec7_tmp[4];
		float fSlow4 = static_cast<float>(fEntry2);
		float fRec8_tmp[68];
		float* fRec8 = &fRec8_tmp[4];
		float fSlow5 = static_cast<float>(fEntry3);
		float fRec9_tmp[68];
		float* fRec9 = &fRec9_tmp[4];
		float fSlow6 = static_cast<float>(fEntry4);
		float fRec10_tmp[68];
		float* fRec10 = &fRec10_tmp[4];
		float fSlow7 = static_cast<float>(fEntry5);
		float fRec11_tmp[68];
		float* fRec11 = &fRec11_tmp[4];
		float fSlow8 = static_cast<float>(fVslider1);
		float fRec12_tmp[68];
		float* fRec12 = &fRec12_tmp[4];
		float fSlow9 = static_cast<float>(fHslider0);
		float fSlow10 = static_cast<float>(fVslider2);
		int iSlow11 = static_cast<int>(fSlow10);
		float fSlow12 = static_cast<float>(fVslider3);
		float fSlow13 = fSlow10 + -1.0f;
		int iSlow14 = fSlow13 >= 6.0f;
		int iSlow15 = fSlow13 >= 3.0f;
		int iSlow16 = fSlow13 >= 2.0f;
		int iSlow17 = fSlow13 >= 1.0f;
		int iSlow18 = fSlow13 >= 5.0f;
		int iSlow19 = fSlow13 >= 4.0f;
		int iSlow20 = fSlow13 >= 9.0f;
		int iSlow21 = fSlow13 >= 8.0f;
		int iSlow22 = fSlow13 >= 7.0f;
		int iSlow23 = fSlow13 >= 1e+01f;
		float fSlow24 = static_cast<float>(fVslider4);
		int iSlow25 = static_cast<int>(fSlow24);
		float fSlow26 = static_cast<float>(fVslider5);
		float fSlow27 = fSlow24 + -1.0f;
		int iSlow28 = fSlow27 >= 6.0f;
		int iSlow29 = fSlow27 >= 3.0f;
		int iSlow30 = fSlow27 >= 2.0f;
		int iSlow31 = fSlow27 >= 1.0f;
		int iSlow32 = fSlow27 >= 5.0f;
		int iSlow33 = fSlow27 >= 4.0f;
		int iSlow34 = fSlow27 >= 9.0f;
		int iSlow35 = fSlow27 >= 8.0f;
		int iSlow36 = fSlow27 >= 7.0f;
		int iSlow37 = fSlow27 >= 1e+01f;
		float fZec2[64];
		float fZec3[64];
		float fZec4[64];
		float fSlow38 = static_cast<float>(fVslider6);
		int iSlow39 = static_cast<int>(fSlow38);
		float fSlow40 = static_cast<float>(fVslider7);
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
		float fSlow52 = static_cast<float>(fVslider8);
		int iSlow53 = static_cast<int>(fSlow52);
		float fSlow54 = static_cast<float>(fVslider9);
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
		float fZec5[64];
		int iSlow66 = static_cast<int>(static_cast<float>(fHslider1));
		float fSlow67 = ((iSlow66) ? 0.0f : 0.5f);
		float fZec6[64];
		float fRec0_tmp[68];
		float* fRec0 = &fRec0_tmp[4];
		float fSlow68 = static_cast<float>(fVslider10);
		float fRec13_tmp[68];
		float* fRec13 = &fRec13_tmp[4];
		float fSlow69 = static_cast<float>(fVslider11);
		int iSlow70 = static_cast<int>(fSlow69);
		float fSlow71 = static_cast<float>(fVslider12);
		float fSlow72 = fSlow69 + -1.0f;
		int iSlow73 = fSlow72 >= 6.0f;
		int iSlow74 = fSlow72 >= 3.0f;
		int iSlow75 = fSlow72 >= 2.0f;
		int iSlow76 = fSlow72 >= 1.0f;
		int iSlow77 = fSlow72 >= 5.0f;
		int iSlow78 = fSlow72 >= 4.0f;
		int iSlow79 = fSlow72 >= 9.0f;
		int iSlow80 = fSlow72 >= 8.0f;
		int iSlow81 = fSlow72 >= 7.0f;
		int iSlow82 = fSlow72 >= 1e+01f;
		float fSlow83 = static_cast<float>(fVslider13);
		int iSlow84 = static_cast<int>(fSlow83);
		float fSlow85 = static_cast<float>(fVslider14);
		float fSlow86 = fSlow83 + -1.0f;
		int iSlow87 = fSlow86 >= 6.0f;
		int iSlow88 = fSlow86 >= 3.0f;
		int iSlow89 = fSlow86 >= 2.0f;
		int iSlow90 = fSlow86 >= 1.0f;
		int iSlow91 = fSlow86 >= 5.0f;
		int iSlow92 = fSlow86 >= 4.0f;
		int iSlow93 = fSlow86 >= 9.0f;
		int iSlow94 = fSlow86 >= 8.0f;
		int iSlow95 = fSlow86 >= 7.0f;
		int iSlow96 = fSlow86 >= 1e+01f;
		float fZec7[64];
		float fZec8[64];
		float fZec9[64];
		float fRec1_tmp[68];
		float* fRec1 = &fRec1_tmp[4];
		float fZec10[64];
		float fRec2_tmp[68];
		float* fRec2 = &fRec2_tmp[4];
		float fZec11[64];
		float fRec3_tmp[68];
		float* fRec3 = &fRec3_tmp[4];
		float fZec12[64];
		float fRec4_tmp[68];
		float* fRec4 = &fRec4_tmp[4];
		int iSlow97 = static_cast<int>(static_cast<float>(fHslider2));
		int iSlow98 = iSlow97 + iSlow66 * (iSlow97 + 1 + 1);
		int iSlow99 = iSlow98 >= 2;
		float fSlow100 = static_cast<float>(((iSlow99) ? 1 : 0));
		int iSlow101 = iSlow98 >= 3;
		float fSlow102 = static_cast<float>(((iSlow99) ? ((iSlow101) ? -4 : -2) : 0));
		int iSlow103 = iSlow98 >= 1;
		float fSlow104 = static_cast<float>(((iSlow99) ? ((iSlow101) ? 6 : 1) : ((iSlow103) ? 0 : 1)));
		float fSlow105 = static_cast<float>(((iSlow99) ? ((iSlow101) ? -4 : 0) : 0));
		float fSlow106 = static_cast<float>(((iSlow99) ? ((iSlow101) ? 1 : 0) : ((iSlow103) ? 1 : 0)));
		float fRec5[64];
		int vindex = 0;
		/* Main loop */
		for (vindex = 0; vindex <= (count - 64); vindex = vindex + 64) {
			FAUSTFLOAT* input0 = &input0_ptr[vindex];
			FAUSTFLOAT* input1 = &input1_ptr[vindex];
			FAUSTFLOAT* input2 = &input2_ptr[vindex];
			FAUSTFLOAT* input3 = &input3_ptr[vindex];
			FAUSTFLOAT* input4 = &input4_ptr[vindex];
			FAUSTFLOAT* input5 = &input5_ptr[vindex];
			FAUSTFLOAT* input6 = &input6_ptr[vindex];
			FAUSTFLOAT* output0 = &output0_ptr[vindex];
			int vsize = 64;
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
			/* Vectorizable loop 1 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec0[i] = static_cast<float>((fSlow1 == fVec0[i - 1]) | iSlow2);
			}
			/* Vectorizable loop 2 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec1[i] = 1.0f - fConst1 * fZec0[i];
			}
			/* Recursive loop 3 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j2 = 0; j2 < 4; j2 = j2 + 1) {
				fRec6_tmp[j2] = fRec6_perm[j2];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec6[i] = fSlow0 * fZec1[i] + fConst1 * fZec0[i] * fRec6[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j3 = 0; j3 < 4; j3 = j3 + 1) {
				fRec6_perm[j3] = fRec6_tmp[vsize + j3];
			}
			/* Recursive loop 4 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j4 = 0; j4 < 4; j4 = j4 + 1) {
				fRec7_tmp[j4] = fRec7_perm[j4];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec7[i] = fSlow3 * fZec1[i] + fConst1 * fZec0[i] * fRec7[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j5 = 0; j5 < 4; j5 = j5 + 1) {
				fRec7_perm[j5] = fRec7_tmp[vsize + j5];
			}
			/* Recursive loop 5 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j6 = 0; j6 < 4; j6 = j6 + 1) {
				fRec8_tmp[j6] = fRec8_perm[j6];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec8[i] = fSlow4 * fZec1[i] + fConst1 * fZec0[i] * fRec8[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j7 = 0; j7 < 4; j7 = j7 + 1) {
				fRec8_perm[j7] = fRec8_tmp[vsize + j7];
			}
			/* Recursive loop 6 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j8 = 0; j8 < 4; j8 = j8 + 1) {
				fRec9_tmp[j8] = fRec9_perm[j8];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec9[i] = fSlow5 * fZec1[i] + fConst1 * fZec0[i] * fRec9[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j9 = 0; j9 < 4; j9 = j9 + 1) {
				fRec9_perm[j9] = fRec9_tmp[vsize + j9];
			}
			/* Recursive loop 7 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j10 = 0; j10 < 4; j10 = j10 + 1) {
				fRec10_tmp[j10] = fRec10_perm[j10];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec10[i] = fSlow6 * fZec1[i] + fConst1 * fZec0[i] * fRec10[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j11 = 0; j11 < 4; j11 = j11 + 1) {
				fRec10_perm[j11] = fRec10_tmp[vsize + j11];
			}
			/* Recursive loop 8 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j12 = 0; j12 < 4; j12 = j12 + 1) {
				fRec11_tmp[j12] = fRec11_perm[j12];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec11[i] = fSlow7 * fZec1[i] + fConst1 * fZec0[i] * fRec11[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j13 = 0; j13 < 4; j13 = j13 + 1) {
				fRec11_perm[j13] = fRec11_tmp[vsize + j13];
			}
			/* Recursive loop 9 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j18 = 0; j18 < 4; j18 = j18 + 1) {
				fRec13_tmp[j18] = fRec13_perm[j18];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec13[i] = fSlow68 * fZec1[i] + fConst1 * fZec0[i] * fRec13[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j19 = 0; j19 < 4; j19 = j19 + 1) {
				fRec13_perm[j19] = fRec13_tmp[vsize + j19];
			}
			/* Vectorizable loop 10 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec2[i] = 9.0f * std::min<float>(1.0f, std::max<float>(0.0f, fRec6[i] + ((iSlow11) ? fSlow12 * ((iSlow14) ? ((iSlow20) ? ((iSlow23) ? fRec11[i] : fRec10[i]) : ((iSlow21) ? fRec9[i] : ((iSlow22) ? fRec8[i] : fRec7[i]))) : ((iSlow15) ? ((iSlow18) ? static_cast<float>(input6[i]) : ((iSlow19) ? static_cast<float>(input5[i]) : static_cast<float>(input4[i]))) : ((iSlow16) ? static_cast<float>(input3[i]) : ((iSlow17) ? static_cast<float>(input2[i]) : static_cast<float>(input1[i]))))) : 0.0f) + ((iSlow25) ? fSlow26 * ((iSlow28) ? ((iSlow34) ? ((iSlow37) ? fRec11[i] : fRec10[i]) : ((iSlow35) ? fRec9[i] : ((iSlow36) ? fRec8[i] : fRec7[i]))) : ((iSlow29) ? ((iSlow32) ? static_cast<float>(input6[i]) : ((iSlow33) ? static_cast<float>(input5[i]) : static_cast<float>(input4[i]))) : ((iSlow30) ? static_cast<float>(input3[i]) : ((iSlow31) ? static_cast<float>(input2[i]) : static_cast<float>(input1[i]))))) : 0.0f))) + 1.0f;
			}
			/* Vectorizable loop 11 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fVbargraph1 = static_cast<FAUSTFLOAT>(std::min<float>(1.0f, std::max<float>(0.0f, fRec13[i] + ((iSlow70) ? fSlow71 * ((iSlow73) ? ((iSlow79) ? ((iSlow82) ? fRec11[i] : fRec10[i]) : ((iSlow80) ? fRec9[i] : ((iSlow81) ? fRec8[i] : fRec7[i]))) : ((iSlow74) ? ((iSlow77) ? static_cast<float>(input6[i]) : ((iSlow78) ? static_cast<float>(input5[i]) : static_cast<float>(input4[i]))) : ((iSlow75) ? static_cast<float>(input3[i]) : ((iSlow76) ? static_cast<float>(input2[i]) : static_cast<float>(input1[i]))))) : 0.0f) + ((iSlow84) ? fSlow85 * ((iSlow87) ? ((iSlow93) ? ((iSlow96) ? fRec11[i] : fRec10[i]) : ((iSlow94) ? fRec9[i] : ((iSlow95) ? fRec8[i] : fRec7[i]))) : ((iSlow88) ? ((iSlow91) ? static_cast<float>(input6[i]) : ((iSlow92) ? static_cast<float>(input5[i]) : static_cast<float>(input4[i]))) : ((iSlow89) ? static_cast<float>(input3[i]) : ((iSlow90) ? static_cast<float>(input2[i]) : static_cast<float>(input1[i]))))) : 0.0f))));
				fZec7[i] = std::exp(-(fConst2 * std::exp(6.9077554f * static_cast<float>(fVbargraph1) + 2.9957323f)));
			}
			/* Recursive loop 12 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j14 = 0; j14 < 4; j14 = j14 + 1) {
				fRec12_tmp[j14] = fRec12_perm[j14];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec12[i] = fSlow8 * fZec1[i] + fConst1 * fZec0[i] * fRec12[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j15 = 0; j15 < 4; j15 = j15 + 1) {
				fRec12_perm[j15] = fRec12_tmp[vsize + j15];
			}
			/* Vectorizable loop 13 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec3[i] = tanhf(static_cast<float>(input0[i]) * fZec2[i]);
			}
			/* Vectorizable loop 14 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec4[i] = 0.6103f * std::pow(fZec2[i], -2.642f) + 0.3903f;
			}
			/* Vectorizable loop 15 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec5[i] = 0.04f * fZec2[i] + 0.96f;
			}
			/* Vectorizable loop 16 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec8[i] = 1.0f - fZec7[i];
			}
			/* Recursive loop 17 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j16 = 0; j16 < 4; j16 = j16 + 1) {
				fRec0_tmp[j16] = fRec0_perm[j16];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j20 = 0; j20 < 4; j20 = j20 + 1) {
				fRec1_tmp[j20] = fRec1_perm[j20];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j22 = 0; j22 < 4; j22 = j22 + 1) {
				fRec2_tmp[j22] = fRec2_perm[j22];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j24 = 0; j24 < 4; j24 = j24 + 1) {
				fRec3_tmp[j24] = fRec3_perm[j24];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j26 = 0; j26 < 4; j26 = j26 + 1) {
				fRec4_tmp[j26] = fRec4_perm[j26];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fVbargraph0 = static_cast<FAUSTFLOAT>(std::min<float>(1.0f, std::max<float>(0.0f, fRec12[i] + ((iSlow39) ? fSlow40 * ((iSlow42) ? ((iSlow48) ? ((iSlow51) ? fRec11[i] : fRec10[i]) : ((iSlow49) ? fRec9[i] : ((iSlow50) ? fRec8[i] : fRec7[i]))) : ((iSlow43) ? ((iSlow46) ? static_cast<float>(input6[i]) : ((iSlow47) ? static_cast<float>(input5[i]) : static_cast<float>(input4[i]))) : ((iSlow44) ? static_cast<float>(input3[i]) : ((iSlow45) ? static_cast<float>(input2[i]) : static_cast<float>(input1[i]))))) : 0.0f) + ((iSlow53) ? fSlow54 * ((iSlow56) ? ((iSlow62) ? ((iSlow65) ? fRec11[i] : fRec10[i]) : ((iSlow63) ? fRec9[i] : ((iSlow64) ? fRec8[i] : fRec7[i]))) : ((iSlow57) ? ((iSlow60) ? static_cast<float>(input6[i]) : ((iSlow61) ? static_cast<float>(input5[i]) : static_cast<float>(input4[i]))) : ((iSlow58) ? static_cast<float>(input3[i]) : ((iSlow59) ? static_cast<float>(input2[i]) : static_cast<float>(input1[i]))))) : 0.0f))));
				fZec6[i] = fZec3[i] * fZec4[i] - 4.0f * (0.99f * static_cast<float>(fVbargraph0) + 0.01f) * ((0.6103f * std::pow(fZec5[i], -2.642f) + 0.3903f) * tanhf(fZec5[i] * fRec4[i - 1]) - fSlow67 * fZec3[i] * fZec4[i]);
				fRec0[i] = fZec6[i];
				fZec9[i] = fZec7[i] * fRec1[i - 1] + fZec8[i] * (0.7692308f * fZec6[i] + 0.23076923f * fRec0[i - 1]);
				fRec1[i] = fZec9[i];
				fZec10[i] = fZec7[i] * fRec2[i - 1] + fZec8[i] * (0.23076923f * fRec1[i - 1] + 0.7692308f * fZec9[i]);
				fRec2[i] = fZec10[i];
				fZec11[i] = fZec7[i] * fRec3[i - 1] + fZec8[i] * (0.23076923f * fRec2[i - 1] + 0.7692308f * fZec10[i]);
				fRec3[i] = fZec11[i];
				fZec12[i] = fRec4[i - 1] * fZec7[i] + fZec8[i] * (0.23076923f * fRec3[i - 1] + 0.7692308f * fZec11[i]);
				fRec4[i] = fZec12[i];
				fRec5[i] = 1.2f * (fZec6[i] * fSlow100 + fZec9[i] * fSlow102 + fZec10[i] * fSlow104 + fZec11[i] * fSlow105 + fZec12[i] * fSlow106);
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j17 = 0; j17 < 4; j17 = j17 + 1) {
				fRec0_perm[j17] = fRec0_tmp[vsize + j17];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j21 = 0; j21 < 4; j21 = j21 + 1) {
				fRec1_perm[j21] = fRec1_tmp[vsize + j21];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j23 = 0; j23 < 4; j23 = j23 + 1) {
				fRec2_perm[j23] = fRec2_tmp[vsize + j23];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j25 = 0; j25 < 4; j25 = j25 + 1) {
				fRec3_perm[j25] = fRec3_tmp[vsize + j25];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j27 = 0; j27 < 4; j27 = j27 + 1) {
				fRec4_perm[j27] = fRec4_tmp[vsize + j27];
			}
			/* Vectorizable loop 18 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				output0[i] = static_cast<FAUSTFLOAT>(fRec5[i]);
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
			FAUSTFLOAT* output0 = &output0_ptr[vindex];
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
			/* Vectorizable loop 1 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec0[i] = static_cast<float>((fSlow1 == fVec0[i - 1]) | iSlow2);
			}
			/* Vectorizable loop 2 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec1[i] = 1.0f - fConst1 * fZec0[i];
			}
			/* Recursive loop 3 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j2 = 0; j2 < 4; j2 = j2 + 1) {
				fRec6_tmp[j2] = fRec6_perm[j2];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec6[i] = fSlow0 * fZec1[i] + fConst1 * fZec0[i] * fRec6[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j3 = 0; j3 < 4; j3 = j3 + 1) {
				fRec6_perm[j3] = fRec6_tmp[vsize + j3];
			}
			/* Recursive loop 4 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j4 = 0; j4 < 4; j4 = j4 + 1) {
				fRec7_tmp[j4] = fRec7_perm[j4];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec7[i] = fSlow3 * fZec1[i] + fConst1 * fZec0[i] * fRec7[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j5 = 0; j5 < 4; j5 = j5 + 1) {
				fRec7_perm[j5] = fRec7_tmp[vsize + j5];
			}
			/* Recursive loop 5 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j6 = 0; j6 < 4; j6 = j6 + 1) {
				fRec8_tmp[j6] = fRec8_perm[j6];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec8[i] = fSlow4 * fZec1[i] + fConst1 * fZec0[i] * fRec8[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j7 = 0; j7 < 4; j7 = j7 + 1) {
				fRec8_perm[j7] = fRec8_tmp[vsize + j7];
			}
			/* Recursive loop 6 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j8 = 0; j8 < 4; j8 = j8 + 1) {
				fRec9_tmp[j8] = fRec9_perm[j8];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec9[i] = fSlow5 * fZec1[i] + fConst1 * fZec0[i] * fRec9[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j9 = 0; j9 < 4; j9 = j9 + 1) {
				fRec9_perm[j9] = fRec9_tmp[vsize + j9];
			}
			/* Recursive loop 7 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j10 = 0; j10 < 4; j10 = j10 + 1) {
				fRec10_tmp[j10] = fRec10_perm[j10];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec10[i] = fSlow6 * fZec1[i] + fConst1 * fZec0[i] * fRec10[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j11 = 0; j11 < 4; j11 = j11 + 1) {
				fRec10_perm[j11] = fRec10_tmp[vsize + j11];
			}
			/* Recursive loop 8 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j12 = 0; j12 < 4; j12 = j12 + 1) {
				fRec11_tmp[j12] = fRec11_perm[j12];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec11[i] = fSlow7 * fZec1[i] + fConst1 * fZec0[i] * fRec11[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j13 = 0; j13 < 4; j13 = j13 + 1) {
				fRec11_perm[j13] = fRec11_tmp[vsize + j13];
			}
			/* Recursive loop 9 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j18 = 0; j18 < 4; j18 = j18 + 1) {
				fRec13_tmp[j18] = fRec13_perm[j18];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec13[i] = fSlow68 * fZec1[i] + fConst1 * fZec0[i] * fRec13[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j19 = 0; j19 < 4; j19 = j19 + 1) {
				fRec13_perm[j19] = fRec13_tmp[vsize + j19];
			}
			/* Vectorizable loop 10 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec2[i] = 9.0f * std::min<float>(1.0f, std::max<float>(0.0f, fRec6[i] + ((iSlow11) ? fSlow12 * ((iSlow14) ? ((iSlow20) ? ((iSlow23) ? fRec11[i] : fRec10[i]) : ((iSlow21) ? fRec9[i] : ((iSlow22) ? fRec8[i] : fRec7[i]))) : ((iSlow15) ? ((iSlow18) ? static_cast<float>(input6[i]) : ((iSlow19) ? static_cast<float>(input5[i]) : static_cast<float>(input4[i]))) : ((iSlow16) ? static_cast<float>(input3[i]) : ((iSlow17) ? static_cast<float>(input2[i]) : static_cast<float>(input1[i]))))) : 0.0f) + ((iSlow25) ? fSlow26 * ((iSlow28) ? ((iSlow34) ? ((iSlow37) ? fRec11[i] : fRec10[i]) : ((iSlow35) ? fRec9[i] : ((iSlow36) ? fRec8[i] : fRec7[i]))) : ((iSlow29) ? ((iSlow32) ? static_cast<float>(input6[i]) : ((iSlow33) ? static_cast<float>(input5[i]) : static_cast<float>(input4[i]))) : ((iSlow30) ? static_cast<float>(input3[i]) : ((iSlow31) ? static_cast<float>(input2[i]) : static_cast<float>(input1[i]))))) : 0.0f))) + 1.0f;
			}
			/* Vectorizable loop 11 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fVbargraph1 = static_cast<FAUSTFLOAT>(std::min<float>(1.0f, std::max<float>(0.0f, fRec13[i] + ((iSlow70) ? fSlow71 * ((iSlow73) ? ((iSlow79) ? ((iSlow82) ? fRec11[i] : fRec10[i]) : ((iSlow80) ? fRec9[i] : ((iSlow81) ? fRec8[i] : fRec7[i]))) : ((iSlow74) ? ((iSlow77) ? static_cast<float>(input6[i]) : ((iSlow78) ? static_cast<float>(input5[i]) : static_cast<float>(input4[i]))) : ((iSlow75) ? static_cast<float>(input3[i]) : ((iSlow76) ? static_cast<float>(input2[i]) : static_cast<float>(input1[i]))))) : 0.0f) + ((iSlow84) ? fSlow85 * ((iSlow87) ? ((iSlow93) ? ((iSlow96) ? fRec11[i] : fRec10[i]) : ((iSlow94) ? fRec9[i] : ((iSlow95) ? fRec8[i] : fRec7[i]))) : ((iSlow88) ? ((iSlow91) ? static_cast<float>(input6[i]) : ((iSlow92) ? static_cast<float>(input5[i]) : static_cast<float>(input4[i]))) : ((iSlow89) ? static_cast<float>(input3[i]) : ((iSlow90) ? static_cast<float>(input2[i]) : static_cast<float>(input1[i]))))) : 0.0f))));
				fZec7[i] = std::exp(-(fConst2 * std::exp(6.9077554f * static_cast<float>(fVbargraph1) + 2.9957323f)));
			}
			/* Recursive loop 12 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j14 = 0; j14 < 4; j14 = j14 + 1) {
				fRec12_tmp[j14] = fRec12_perm[j14];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec12[i] = fSlow8 * fZec1[i] + fConst1 * fZec0[i] * fRec12[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j15 = 0; j15 < 4; j15 = j15 + 1) {
				fRec12_perm[j15] = fRec12_tmp[vsize + j15];
			}
			/* Vectorizable loop 13 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec3[i] = tanhf(static_cast<float>(input0[i]) * fZec2[i]);
			}
			/* Vectorizable loop 14 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec4[i] = 0.6103f * std::pow(fZec2[i], -2.642f) + 0.3903f;
			}
			/* Vectorizable loop 15 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec5[i] = 0.04f * fZec2[i] + 0.96f;
			}
			/* Vectorizable loop 16 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec8[i] = 1.0f - fZec7[i];
			}
			/* Recursive loop 17 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j16 = 0; j16 < 4; j16 = j16 + 1) {
				fRec0_tmp[j16] = fRec0_perm[j16];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j20 = 0; j20 < 4; j20 = j20 + 1) {
				fRec1_tmp[j20] = fRec1_perm[j20];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j22 = 0; j22 < 4; j22 = j22 + 1) {
				fRec2_tmp[j22] = fRec2_perm[j22];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j24 = 0; j24 < 4; j24 = j24 + 1) {
				fRec3_tmp[j24] = fRec3_perm[j24];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j26 = 0; j26 < 4; j26 = j26 + 1) {
				fRec4_tmp[j26] = fRec4_perm[j26];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fVbargraph0 = static_cast<FAUSTFLOAT>(std::min<float>(1.0f, std::max<float>(0.0f, fRec12[i] + ((iSlow39) ? fSlow40 * ((iSlow42) ? ((iSlow48) ? ((iSlow51) ? fRec11[i] : fRec10[i]) : ((iSlow49) ? fRec9[i] : ((iSlow50) ? fRec8[i] : fRec7[i]))) : ((iSlow43) ? ((iSlow46) ? static_cast<float>(input6[i]) : ((iSlow47) ? static_cast<float>(input5[i]) : static_cast<float>(input4[i]))) : ((iSlow44) ? static_cast<float>(input3[i]) : ((iSlow45) ? static_cast<float>(input2[i]) : static_cast<float>(input1[i]))))) : 0.0f) + ((iSlow53) ? fSlow54 * ((iSlow56) ? ((iSlow62) ? ((iSlow65) ? fRec11[i] : fRec10[i]) : ((iSlow63) ? fRec9[i] : ((iSlow64) ? fRec8[i] : fRec7[i]))) : ((iSlow57) ? ((iSlow60) ? static_cast<float>(input6[i]) : ((iSlow61) ? static_cast<float>(input5[i]) : static_cast<float>(input4[i]))) : ((iSlow58) ? static_cast<float>(input3[i]) : ((iSlow59) ? static_cast<float>(input2[i]) : static_cast<float>(input1[i]))))) : 0.0f))));
				fZec6[i] = fZec3[i] * fZec4[i] - 4.0f * (0.99f * static_cast<float>(fVbargraph0) + 0.01f) * ((0.6103f * std::pow(fZec5[i], -2.642f) + 0.3903f) * tanhf(fZec5[i] * fRec4[i - 1]) - fSlow67 * fZec3[i] * fZec4[i]);
				fRec0[i] = fZec6[i];
				fZec9[i] = fZec7[i] * fRec1[i - 1] + fZec8[i] * (0.7692308f * fZec6[i] + 0.23076923f * fRec0[i - 1]);
				fRec1[i] = fZec9[i];
				fZec10[i] = fZec7[i] * fRec2[i - 1] + fZec8[i] * (0.23076923f * fRec1[i - 1] + 0.7692308f * fZec9[i]);
				fRec2[i] = fZec10[i];
				fZec11[i] = fZec7[i] * fRec3[i - 1] + fZec8[i] * (0.23076923f * fRec2[i - 1] + 0.7692308f * fZec10[i]);
				fRec3[i] = fZec11[i];
				fZec12[i] = fRec4[i - 1] * fZec7[i] + fZec8[i] * (0.23076923f * fRec3[i - 1] + 0.7692308f * fZec11[i]);
				fRec4[i] = fZec12[i];
				fRec5[i] = 1.2f * (fZec6[i] * fSlow100 + fZec9[i] * fSlow102 + fZec10[i] * fSlow104 + fZec11[i] * fSlow105 + fZec12[i] * fSlow106);
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j17 = 0; j17 < 4; j17 = j17 + 1) {
				fRec0_perm[j17] = fRec0_tmp[vsize + j17];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j21 = 0; j21 < 4; j21 = j21 + 1) {
				fRec1_perm[j21] = fRec1_tmp[vsize + j21];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j23 = 0; j23 < 4; j23 = j23 + 1) {
				fRec2_perm[j23] = fRec2_tmp[vsize + j23];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j25 = 0; j25 < 4; j25 = j25 + 1) {
				fRec3_perm[j25] = fRec3_tmp[vsize + j25];
			}
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j27 = 0; j27 < 4; j27 = j27 + 1) {
				fRec4_perm[j27] = fRec4_tmp[vsize + j27];
			}
			/* Vectorizable loop 18 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				output0[i] = static_cast<FAUSTFLOAT>(fRec5[i]);
			}
		}
	}

};

#endif
