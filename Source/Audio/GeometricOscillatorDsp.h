/* ------------------------------------------------------------
name: "Geometric Oscillator"
Code generated with Faust 2.85.9 (https://faust.grame.fr)
Compilation options: -lang cpp -fpga-mem-th 4 -light -ct 1 -cn GeometricOscillatorDsp -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0 -vec -lv 0 -vs 32
------------------------------------------------------------ */

#ifndef  __GeometricOscillatorDsp_H__
#define  __GeometricOscillatorDsp_H__

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <math.h>

#ifndef FAUSTCLASS 
#define FAUSTCLASS GeometricOscillatorDsp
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

class GeometricOscillatorDspSIG0 {
	
  private:
	
	int iVec2[2];
	int iRec24[2];
	int fSampleRate;
	
  public:
	
	int getNumInputsGeometricOscillatorDspSIG0() {
		return 0;
	}
	int getNumOutputsGeometricOscillatorDspSIG0() {
		return 1;
	}
	
	void instanceInitGeometricOscillatorDspSIG0(int sample_rate) {
		fSampleRate = sample_rate;
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l27 = 0; l27 < 2; l27 = l27 + 1) {
			iVec2[l27] = 0;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l28 = 0; l28 < 2; l28 = l28 + 1) {
			iRec24[l28] = 0;
		}
	}
	
	void fillGeometricOscillatorDspSIG0(int count, float* table) {
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec2[0] = 1;
			iRec24[0] = (iVec2[1] + iRec24[1]) % 65536;
			table[i1] = std::sin(9.58738e-05f * static_cast<float>(iRec24[0]));
			iVec2[1] = iVec2[0];
			iRec24[1] = iRec24[0];
		}
	}

};

static GeometricOscillatorDspSIG0* newGeometricOscillatorDspSIG0() { return (GeometricOscillatorDspSIG0*)new GeometricOscillatorDspSIG0(); }
static void deleteGeometricOscillatorDspSIG0(GeometricOscillatorDspSIG0* dsp) { delete dsp; }

static float GeometricOscillatorDsp_faustpower2_f(float value) {
	return value * value;
}
static float ftbl0GeometricOscillatorDspSIG0[65536];

class GeometricOscillatorDsp : public dsp {
	
 private:
	
	Soundfile* fSoundfile0;
	Soundfile* fSoundfile1;
	Soundfile* fSoundfile2;
	Soundfile* fSoundfile3;
	FAUSTFLOAT fEntry0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	FAUSTFLOAT fEntry1;
	float fVec0_perm[4];
	float fRec3_perm[4];
	FAUSTFLOAT fVslider0;
	float fRec4_perm[4];
	FAUSTFLOAT fEntry2;
	float fRec5_perm[4];
	FAUSTFLOAT fEntry3;
	float fRec6_perm[4];
	FAUSTFLOAT fEntry4;
	float fRec7_perm[4];
	FAUSTFLOAT fEntry5;
	float fRec8_perm[4];
	FAUSTFLOAT fEntry6;
	float fRec9_perm[4];
	FAUSTFLOAT fHslider0;
	float fConst2;
	FAUSTFLOAT fVslider1;
	FAUSTFLOAT fVslider2;
	FAUSTFLOAT fVslider3;
	FAUSTFLOAT fVslider4;
	float fRec2_perm[4];
	FAUSTFLOAT fVslider5;
	float fRec10_perm[4];
	float fConst3;
	FAUSTFLOAT fVslider6;
	FAUSTFLOAT fVslider7;
	FAUSTFLOAT fVslider8;
	FAUSTFLOAT fVslider9;
	float fYec0_perm[4];
	int iYec1_perm[4];
	float fRec1_perm[4];
	int iVec1_perm[4];
	float fRec11_perm[4];
	float fRec0[131072];
	int fRec0_idx;
	int fRec0_idx_save;
	FAUSTFLOAT fVslider10;
	float fRec12_perm[4];
	float fRec13[131072];
	int fRec13_idx;
	int fRec13_idx_save;
	FAUSTFLOAT fVslider11;
	float fRec14_perm[4];
	float fRec15[131072];
	int fRec15_idx;
	int fRec15_idx_save;
	float fRec16[131072];
	int fRec16_idx;
	int fRec16_idx_save;
	FAUSTFLOAT fHslider1;
	float fRec18_perm[4];
	float fRec17_perm[4];
	float fRec19_perm[4];
	float fRec20_perm[4];
	int iRec22_perm[4];
	FAUSTFLOAT fVslider12;
	float fRec23_perm[4];
	FAUSTFLOAT fHslider2;
	FAUSTFLOAT fVslider13;
	FAUSTFLOAT fVslider14;
	FAUSTFLOAT fVslider15;
	FAUSTFLOAT fVslider16;
	FAUSTFLOAT fVbargraph0;
	FAUSTFLOAT fVslider17;
	FAUSTFLOAT fVslider18;
	FAUSTFLOAT fVslider19;
	FAUSTFLOAT fVslider20;
	FAUSTFLOAT fHslider3;
	float fConst4;
	float fYec2_perm[4];
	float fYec3[4096];
	int fYec3_idx;
	int fYec3_idx_save;
	float fConst5;
	FAUSTFLOAT fVslider21;
	FAUSTFLOAT fVslider22;
	FAUSTFLOAT fVslider23;
	FAUSTFLOAT fVslider24;
	
	void allocate() {
		fSoundfile0 = 0;
		fSoundfile1 = 0;
		fSoundfile2 = 0;
		fSoundfile3 = 0;
	}
	
 public:
	GeometricOscillatorDsp() {
		allocate();
	}
	
	GeometricOscillatorDsp(const GeometricOscillatorDsp&) = default;
	
	virtual ~GeometricOscillatorDsp() = default;
	
	GeometricOscillatorDsp& operator=(const GeometricOscillatorDsp&) = default;
	
	void metadata(Meta* m) { 
		m->declare("basics.lib/name", "Faust Basic Element Library");
		m->declare("basics.lib/version", "1.22.0");
		m->declare("compile_options", "-lang cpp -fpga-mem-th 4 -light -ct 1 -cn GeometricOscillatorDsp -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0 -vec -lv 0 -vs 32");
		m->declare("delays.lib/name", "Faust Delay Library");
		m->declare("delays.lib/version", "1.2.0");
		m->declare("filename", "GeometricOscillator.dsp");
		m->declare("maths.lib/author", "GRAME");
		m->declare("maths.lib/copyright", "GRAME");
		m->declare("maths.lib/license", "LGPL with exception");
		m->declare("maths.lib/name", "Faust Math Library");
		m->declare("maths.lib/version", "2.9.0");
		m->declare("name", "Geometric Oscillator");
		m->declare("noises.lib/name", "Faust Noise Generator Library");
		m->declare("noises.lib/version", "1.5.0");
		m->declare("oscillators.lib/lf_sawpos:author", "Bart Brouns, revised by Stéphane Letz");
		m->declare("oscillators.lib/lf_sawpos:licence", "STK-4.3");
		m->declare("oscillators.lib/name", "Faust Oscillator Library");
		m->declare("oscillators.lib/saw2ptr:author", "Julius O. Smith III");
		m->declare("oscillators.lib/saw2ptr:license", "STK-4.3");
		m->declare("oscillators.lib/sawN:author", "Julius O. Smith III");
		m->declare("oscillators.lib/sawN:license", "STK-4.3");
		m->declare("oscillators.lib/version", "1.7.0");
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
		GeometricOscillatorDspSIG0* sig0 = newGeometricOscillatorDspSIG0();
		sig0->instanceInitGeometricOscillatorDspSIG0(sample_rate);
		sig0->fillGeometricOscillatorDspSIG0(65536, ftbl0GeometricOscillatorDspSIG0);
		deleteGeometricOscillatorDspSIG0(sig0);
	}
	
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(1.0f, static_cast<float>(fSampleRate)));
		fConst1 = std::exp(-(2e+02f / fConst0));
		fConst2 = 1.0f / fConst0;
		fConst3 = std::exp(-(1e+01f / fConst0));
		fConst4 = 0.25f * fConst0;
		fConst5 = 0.5f * fConst0;
	}
	
	virtual void instanceResetUserInterface() {
		fEntry0 = static_cast<FAUSTFLOAT>(4.4e+02f);
		fEntry1 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider0 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry2 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry3 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry4 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry5 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry6 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider0 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider1 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider2 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider3 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider4 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider5 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider6 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider7 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider8 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider9 = static_cast<FAUSTFLOAT>(0.0f);
		if (reinterpret_cast<uintptr_t>(fSoundfile0) == 0) {
			fSoundfile0 = defaultsound;
		}
		fVslider10 = static_cast<FAUSTFLOAT>(0.0f);
		if (reinterpret_cast<uintptr_t>(fSoundfile1) == 0) {
			fSoundfile1 = defaultsound;
		}
		fVslider11 = static_cast<FAUSTFLOAT>(0.0f);
		if (reinterpret_cast<uintptr_t>(fSoundfile2) == 0) {
			fSoundfile2 = defaultsound;
		}
		if (reinterpret_cast<uintptr_t>(fSoundfile3) == 0) {
			fSoundfile3 = defaultsound;
		}
		fHslider1 = static_cast<FAUSTFLOAT>(-12.0f);
		fVslider12 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider2 = static_cast<FAUSTFLOAT>(1.0f);
		fVslider13 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider14 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider15 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider16 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider17 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider18 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider19 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider20 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider3 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider21 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider22 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider23 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider24 = static_cast<FAUSTFLOAT>(0.0f);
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
			fRec9_perm[l7] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l8 = 0; l8 < 4; l8 = l8 + 1) {
			fRec2_perm[l8] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l9 = 0; l9 < 4; l9 = l9 + 1) {
			fRec10_perm[l9] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l10 = 0; l10 < 4; l10 = l10 + 1) {
			fYec0_perm[l10] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l11 = 0; l11 < 4; l11 = l11 + 1) {
			iYec1_perm[l11] = 0;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l12 = 0; l12 < 4; l12 = l12 + 1) {
			fRec1_perm[l12] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l13 = 0; l13 < 4; l13 = l13 + 1) {
			iVec1_perm[l13] = 0;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l14 = 0; l14 < 4; l14 = l14 + 1) {
			fRec11_perm[l14] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l15 = 0; l15 < 131072; l15 = l15 + 1) {
			fRec0[l15] = 0.0f;
		}
		fRec0_idx = 0;
		fRec0_idx_save = 0;
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l16 = 0; l16 < 4; l16 = l16 + 1) {
			fRec12_perm[l16] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l17 = 0; l17 < 131072; l17 = l17 + 1) {
			fRec13[l17] = 0.0f;
		}
		fRec13_idx = 0;
		fRec13_idx_save = 0;
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l18 = 0; l18 < 4; l18 = l18 + 1) {
			fRec14_perm[l18] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l19 = 0; l19 < 131072; l19 = l19 + 1) {
			fRec15[l19] = 0.0f;
		}
		fRec15_idx = 0;
		fRec15_idx_save = 0;
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l20 = 0; l20 < 131072; l20 = l20 + 1) {
			fRec16[l20] = 0.0f;
		}
		fRec16_idx = 0;
		fRec16_idx_save = 0;
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l21 = 0; l21 < 4; l21 = l21 + 1) {
			fRec18_perm[l21] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l22 = 0; l22 < 4; l22 = l22 + 1) {
			fRec17_perm[l22] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l23 = 0; l23 < 4; l23 = l23 + 1) {
			fRec19_perm[l23] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l24 = 0; l24 < 4; l24 = l24 + 1) {
			fRec20_perm[l24] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l25 = 0; l25 < 4; l25 = l25 + 1) {
			iRec22_perm[l25] = 0;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l26 = 0; l26 < 4; l26 = l26 + 1) {
			fRec23_perm[l26] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l29 = 0; l29 < 4; l29 = l29 + 1) {
			fYec2_perm[l29] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l30 = 0; l30 < 4096; l30 = l30 + 1) {
			fYec3[l30] = 0.0f;
		}
		fYec3_idx = 0;
		fYec3_idx_save = 0;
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
	
	virtual GeometricOscillatorDsp* clone() {
		return new GeometricOscillatorDsp(*this);
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("Geometric Oscillator");
		ui_interface->addNumEntry("gate", &fEntry1, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addNumEntry("noteFrequency", &fEntry0, FAUSTFLOAT(4.4e+02f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3e+04f), FAUSTFLOAT(0.0f));
		ui_interface->addNumEntry("noteOffVelocity", &fEntry5, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addNumEntry("noteOnVelocity", &fEntry2, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addNumEntry("notePitchbend", &fEntry4, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addNumEntry("notePressure", &fEntry6, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addNumEntry("noteTimbre", &fEntry3, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("oscillator/fm/0", &fVslider5, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addVerticalSlider("oscillator/fm/1", &fVslider6, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addVerticalSlider("oscillator/fm/2", &fVslider7, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addVerticalSlider("oscillator/fm/3", &fVslider8, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addVerticalSlider("oscillator/fm/4", &fVslider9, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->declare(&fHslider0, "conversion", "time");
		ui_interface->addHorizontalSlider("oscillator/glide", &fHslider0, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+03f), FAUSTFLOAT(0.0001f));
		ui_interface->addSoundfile("oscillator/left/x", "{'x'}", &fSoundfile0);
		ui_interface->addSoundfile("oscillator/left/y", "{'y'}", &fSoundfile2);
		ui_interface->addVerticalBargraph("oscillator/morph", &fVbargraph0, FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f));
		ui_interface->addVerticalSlider("oscillator/morph/0", &fVslider10, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addVerticalSlider("oscillator/morph/1", &fVslider13, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addVerticalSlider("oscillator/morph/2", &fVslider14, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addVerticalSlider("oscillator/morph/3", &fVslider15, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addVerticalSlider("oscillator/morph/4", &fVslider16, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addVerticalSlider("oscillator/noise/0", &fVslider12, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addVerticalSlider("oscillator/noise/1", &fVslider21, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addVerticalSlider("oscillator/noise/2", &fVslider22, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addVerticalSlider("oscillator/noise/3", &fVslider23, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addVerticalSlider("oscillator/noise/4", &fVslider24, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addHorizontalSlider("oscillator/onoff", &fHslider2, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("oscillator/pitch/0", &fVslider0, FAUSTFLOAT(0.0f), FAUSTFLOAT(-24.0f), FAUSTFLOAT(24.0f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("oscillator/pitch/1", &fVslider1, FAUSTFLOAT(0.0f), FAUSTFLOAT(-24.0f), FAUSTFLOAT(24.0f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("oscillator/pitch/2", &fVslider2, FAUSTFLOAT(0.0f), FAUSTFLOAT(-24.0f), FAUSTFLOAT(24.0f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("oscillator/pitch/3", &fVslider3, FAUSTFLOAT(0.0f), FAUSTFLOAT(-24.0f), FAUSTFLOAT(24.0f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("oscillator/pitch/4", &fVslider4, FAUSTFLOAT(0.0f), FAUSTFLOAT(-24.0f), FAUSTFLOAT(24.0f), FAUSTFLOAT(0.0f));
		ui_interface->addSoundfile("oscillator/right/x", "{'x'}", &fSoundfile1);
		ui_interface->addSoundfile("oscillator/right/y", "{'y'}", &fSoundfile3);
		ui_interface->addVerticalSlider("oscillator/sub/0", &fVslider11, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addVerticalSlider("oscillator/sub/1", &fVslider17, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addVerticalSlider("oscillator/sub/2", &fVslider18, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addVerticalSlider("oscillator/sub/3", &fVslider19, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addVerticalSlider("oscillator/sub/4", &fVslider20, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addHorizontalSlider("oscillator/subpitch", &fHslider1, FAUSTFLOAT(-12.0f), FAUSTFLOAT(-24.0f), FAUSTFLOAT(12.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addHorizontalSlider("oscillator/subwave", &fHslider3, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(1.0f));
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
		float fSlow0 = static_cast<float>(fEntry0);
		float fSlow1 = static_cast<float>(fEntry1);
		float fVec0_tmp[36];
		float* fVec0 = &fVec0_tmp[4];
		int iSlow2 = fSlow1 == 0.0f;
		float fZec0[32];
		float fZec1[32];
		float fRec3_tmp[36];
		float* fRec3 = &fRec3_tmp[4];
		float fSlow3 = static_cast<float>(fVslider0);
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
		float fSlow8 = static_cast<float>(fEntry6);
		float fRec9_tmp[36];
		float* fRec9 = &fRec9_tmp[4];
		float fSlow9 = 0.001f * static_cast<float>(fHslider0);
		int iSlow10 = std::fabs(fSlow9) < 1.1920929e-07f;
		float fSlow11 = ((iSlow10) ? 0.0f : std::exp(-(fConst2 / ((iSlow10) ? 1.0f : fSlow9))));
		float fSlow12 = 1.0f - fSlow11;
		float fSlow13 = static_cast<float>(fVslider1);
		int iSlow14 = static_cast<int>(fSlow13);
		float fSlow15 = static_cast<float>(fVslider2);
		float fSlow16 = fSlow13 + -1.0f;
		int iSlow17 = fSlow16 >= 6.0f;
		int iSlow18 = fSlow16 >= 3.0f;
		int iSlow19 = fSlow16 >= 2.0f;
		int iSlow20 = fSlow16 >= 1.0f;
		int iSlow21 = fSlow16 >= 5.0f;
		int iSlow22 = fSlow16 >= 4.0f;
		int iSlow23 = fSlow16 >= 9.0f;
		int iSlow24 = fSlow16 >= 8.0f;
		int iSlow25 = fSlow16 >= 7.0f;
		int iSlow26 = fSlow16 >= 1e+01f;
		float fSlow27 = static_cast<float>(fVslider3);
		int iSlow28 = static_cast<int>(fSlow27);
		float fSlow29 = static_cast<float>(fVslider4);
		float fSlow30 = fSlow27 + -1.0f;
		int iSlow31 = fSlow30 >= 6.0f;
		int iSlow32 = fSlow30 >= 3.0f;
		int iSlow33 = fSlow30 >= 2.0f;
		int iSlow34 = fSlow30 >= 1.0f;
		int iSlow35 = fSlow30 >= 5.0f;
		int iSlow36 = fSlow30 >= 4.0f;
		int iSlow37 = fSlow30 >= 9.0f;
		int iSlow38 = fSlow30 >= 8.0f;
		int iSlow39 = fSlow30 >= 7.0f;
		int iSlow40 = fSlow30 >= 1e+01f;
		float fZec2[32];
		float fRec2_tmp[36];
		float* fRec2 = &fRec2_tmp[4];
		float fSlow41 = static_cast<float>(fVslider5);
		float fRec10_tmp[36];
		float* fRec10 = &fRec10_tmp[4];
		float fSlow42 = static_cast<float>(fVslider6);
		int iSlow43 = static_cast<int>(fSlow42);
		float fSlow44 = static_cast<float>(fVslider7);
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
		float fSlow56 = static_cast<float>(fVslider8);
		int iSlow57 = static_cast<int>(fSlow56);
		float fSlow58 = static_cast<float>(fVslider9);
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
		float fYec0_tmp[36];
		float* fYec0 = &fYec0_tmp[4];
		int iYec1_tmp[36];
		int* iYec1 = &iYec1_tmp[4];
		float fZec3[32];
		float fRec1_tmp[36];
		float* fRec1 = &fRec1_tmp[4];
		int iVec1_tmp[36];
		int* iVec1 = &iVec1_tmp[4];
		int iZec4[32];
		float fZec5[32];
		float fRec11_tmp[36];
		float* fRec11 = &fRec11_tmp[4];
		float fZec6[32];
		float fZec7[32];
		int iZec8[32];
		Soundfile* fSoundfile0ca = fSoundfile0;
		int* fSoundfile0ca_le0 = fSoundfile0ca->fLength;
		int iSlow70 = fSoundfile0ca_le0[0];
		float fSlow71 = static_cast<float>(iSlow70);
		float fZec9[32];
		int iZec10[32];
		float fZec11[32];
		int iSlow72 = iSlow70 + -1;
		int* fSoundfile0ca_of0 = fSoundfile0ca->fOffset;
		float** fSoundfile0ca_bu0 = static_cast<float**>(fSoundfile0ca->fBuffers);
		float* fSoundfile0ca_bu_ch0 = fSoundfile0ca_bu0[0];
		int* fSoundfile0ca_of1 = fSoundfile0ca->fOffset;
		float** fSoundfile0ca_bu1 = static_cast<float**>(fSoundfile0ca->fBuffers);
		float* fSoundfile0ca_bu_ch1 = fSoundfile0ca_bu1[0];
		float fSlow73 = static_cast<float>(fVslider10);
		float fRec12_tmp[36];
		float* fRec12 = &fRec12_tmp[4];
		Soundfile* fSoundfile1ca = fSoundfile1;
		int* fSoundfile1ca_le0 = fSoundfile1ca->fLength;
		int iSlow74 = fSoundfile1ca_le0[0];
		float fSlow75 = static_cast<float>(iSlow74);
		float fZec12[32];
		int iZec13[32];
		float fZec14[32];
		int iSlow76 = iSlow74 + -1;
		int* fSoundfile1ca_of0 = fSoundfile1ca->fOffset;
		float** fSoundfile1ca_bu0 = static_cast<float**>(fSoundfile1ca->fBuffers);
		float* fSoundfile1ca_bu_ch0 = fSoundfile1ca_bu0[0];
		int* fSoundfile1ca_of1 = fSoundfile1ca->fOffset;
		float** fSoundfile1ca_bu1 = static_cast<float**>(fSoundfile1ca->fBuffers);
		float* fSoundfile1ca_bu_ch1 = fSoundfile1ca_bu1[0];
		float fSlow77 = static_cast<float>(fVslider11);
		float fRec14_tmp[36];
		float* fRec14 = &fRec14_tmp[4];
		Soundfile* fSoundfile2ca = fSoundfile2;
		int* fSoundfile2ca_le0 = fSoundfile2ca->fLength;
		int iSlow78 = fSoundfile2ca_le0[0];
		float fSlow79 = static_cast<float>(iSlow78);
		float fZec15[32];
		int iZec16[32];
		float fZec17[32];
		int iSlow80 = iSlow78 + -1;
		int* fSoundfile2ca_of0 = fSoundfile2ca->fOffset;
		float** fSoundfile2ca_bu0 = static_cast<float**>(fSoundfile2ca->fBuffers);
		float* fSoundfile2ca_bu_ch0 = fSoundfile2ca_bu0[0];
		int* fSoundfile2ca_of1 = fSoundfile2ca->fOffset;
		float** fSoundfile2ca_bu1 = static_cast<float**>(fSoundfile2ca->fBuffers);
		float* fSoundfile2ca_bu_ch1 = fSoundfile2ca_bu1[0];
		Soundfile* fSoundfile3ca = fSoundfile3;
		int* fSoundfile3ca_le0 = fSoundfile3ca->fLength;
		int iSlow81 = fSoundfile3ca_le0[0];
		float fSlow82 = static_cast<float>(iSlow81);
		float fZec18[32];
		int iZec19[32];
		float fZec20[32];
		int iSlow83 = iSlow81 + -1;
		int* fSoundfile3ca_of0 = fSoundfile3ca->fOffset;
		float** fSoundfile3ca_bu0 = static_cast<float**>(fSoundfile3ca->fBuffers);
		float* fSoundfile3ca_bu_ch0 = fSoundfile3ca_bu0[0];
		int* fSoundfile3ca_of1 = fSoundfile3ca->fOffset;
		float** fSoundfile3ca_bu1 = static_cast<float**>(fSoundfile3ca->fBuffers);
		float* fSoundfile3ca_bu_ch1 = fSoundfile3ca_bu1[0];
		float fSlow84 = static_cast<float>(fHslider1);
		float fRec18_tmp[36];
		float* fRec18 = &fRec18_tmp[4];
		float fZec21[32];
		float fRec17_tmp[36];
		float* fRec17 = &fRec17_tmp[4];
		float fZec22[32];
		float fZec23[32];
		float fZec24[32];
		float fRec19_tmp[36];
		float* fRec19 = &fRec19_tmp[4];
		float fZec25[32];
		float fZec26[32];
		float fZec27[32];
		int iZec28[32];
		float fRec20_tmp[36];
		float* fRec20 = &fRec20_tmp[4];
		float fRec21[32];
		int iRec22_tmp[36];
		int* iRec22 = &iRec22_tmp[4];
		float fSlow85 = static_cast<float>(fVslider12);
		float fRec23_tmp[36];
		float* fRec23 = &fRec23_tmp[4];
		int iSlow86 = static_cast<int>(static_cast<float>(fHslider2));
		float fSlow87 = static_cast<float>(fVslider13);
		int iSlow88 = static_cast<int>(fSlow87);
		float fSlow89 = static_cast<float>(fVslider14);
		float fSlow90 = fSlow87 + -1.0f;
		int iSlow91 = fSlow90 >= 6.0f;
		int iSlow92 = fSlow90 >= 3.0f;
		int iSlow93 = fSlow90 >= 2.0f;
		int iSlow94 = fSlow90 >= 1.0f;
		int iSlow95 = fSlow90 >= 5.0f;
		int iSlow96 = fSlow90 >= 4.0f;
		int iSlow97 = fSlow90 >= 9.0f;
		int iSlow98 = fSlow90 >= 8.0f;
		int iSlow99 = fSlow90 >= 7.0f;
		int iSlow100 = fSlow90 >= 1e+01f;
		float fSlow101 = static_cast<float>(fVslider15);
		int iSlow102 = static_cast<int>(fSlow101);
		float fSlow103 = static_cast<float>(fVslider16);
		float fSlow104 = fSlow101 + -1.0f;
		int iSlow105 = fSlow104 >= 6.0f;
		int iSlow106 = fSlow104 >= 3.0f;
		int iSlow107 = fSlow104 >= 2.0f;
		int iSlow108 = fSlow104 >= 1.0f;
		int iSlow109 = fSlow104 >= 5.0f;
		int iSlow110 = fSlow104 >= 4.0f;
		int iSlow111 = fSlow104 >= 9.0f;
		int iSlow112 = fSlow104 >= 8.0f;
		int iSlow113 = fSlow104 >= 7.0f;
		int iSlow114 = fSlow104 >= 1e+01f;
		float fZec29[32];
		float fZec30[32];
		float fZec31[32];
		float fSlow115 = static_cast<float>(fVslider17);
		int iSlow116 = static_cast<int>(fSlow115);
		float fSlow117 = static_cast<float>(fVslider18);
		float fSlow118 = fSlow115 + -1.0f;
		int iSlow119 = fSlow118 >= 6.0f;
		int iSlow120 = fSlow118 >= 3.0f;
		int iSlow121 = fSlow118 >= 2.0f;
		int iSlow122 = fSlow118 >= 1.0f;
		int iSlow123 = fSlow118 >= 5.0f;
		int iSlow124 = fSlow118 >= 4.0f;
		int iSlow125 = fSlow118 >= 9.0f;
		int iSlow126 = fSlow118 >= 8.0f;
		int iSlow127 = fSlow118 >= 7.0f;
		int iSlow128 = fSlow118 >= 1e+01f;
		float fSlow129 = static_cast<float>(fVslider19);
		int iSlow130 = static_cast<int>(fSlow129);
		float fSlow131 = static_cast<float>(fVslider20);
		float fSlow132 = fSlow129 + -1.0f;
		int iSlow133 = fSlow132 >= 6.0f;
		int iSlow134 = fSlow132 >= 3.0f;
		int iSlow135 = fSlow132 >= 2.0f;
		int iSlow136 = fSlow132 >= 1.0f;
		int iSlow137 = fSlow132 >= 5.0f;
		int iSlow138 = fSlow132 >= 4.0f;
		int iSlow139 = fSlow132 >= 9.0f;
		int iSlow140 = fSlow132 >= 8.0f;
		int iSlow141 = fSlow132 >= 7.0f;
		int iSlow142 = fSlow132 >= 1e+01f;
		float fZec32[32];
		int iSlow143 = static_cast<int>(static_cast<float>(fHslider3));
		int iSlow144 = iSlow143 >= 2;
		int iSlow145 = iSlow143 >= 1;
		float fYec2_tmp[36];
		float* fYec2 = &fYec2_tmp[4];
		float fZec33[32];
		int iZec34[32];
		float fZec35[32];
		float fSlow146 = static_cast<float>(fVslider21);
		int iSlow147 = static_cast<int>(fSlow146);
		float fSlow148 = static_cast<float>(fVslider22);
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
		float fSlow160 = static_cast<float>(fVslider23);
		int iSlow161 = static_cast<int>(fSlow160);
		float fSlow162 = static_cast<float>(fVslider24);
		float fSlow163 = fSlow160 + -1.0f;
		int iSlow164 = fSlow163 >= 6.0f;
		int iSlow165 = fSlow163 >= 3.0f;
		int iSlow166 = fSlow163 >= 2.0f;
		int iSlow167 = fSlow163 >= 1.0f;
		int iSlow168 = fSlow163 >= 5.0f;
		int iSlow169 = fSlow163 >= 4.0f;
		int iSlow170 = fSlow163 >= 9.0f;
		int iSlow171 = fSlow163 >= 8.0f;
		int iSlow172 = fSlow163 >= 7.0f;
		int iSlow173 = fSlow163 >= 1e+01f;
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
			FAUSTFLOAT* output0 = &output0_ptr[vindex];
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
			/* Recursive loop 4 */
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
			/* Recursive loop 5 */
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
			/* Recursive loop 6 */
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
			/* Recursive loop 7 */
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
			/* Recursive loop 8 */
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
			/* Recursive loop 9 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j14 = 0; j14 < 4; j14 = j14 + 1) {
				fRec9_tmp[j14] = fRec9_perm[j14];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec9[i] = fSlow8 * fZec1[i] + fConst1 * fZec0[i] * fRec9[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j15 = 0; j15 < 4; j15 = j15 + 1) {
				fRec9_perm[j15] = fRec9_tmp[vsize + j15];
			}
			/* Vectorizable loop 10 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec2[i] = 17.31234f * std::log(0.0022727272f * fRec3[i]) + 48.0f * std::min<float>(1.0f, std::max<float>(0.0f, fRec4[i] + ((iSlow14) ? fSlow15 * ((iSlow17) ? ((iSlow23) ? ((iSlow26) ? fRec9[i] : fRec8[i]) : ((iSlow24) ? fRec7[i] : ((iSlow25) ? fRec6[i] : fRec5[i]))) : ((iSlow18) ? ((iSlow21) ? static_cast<float>(input5[i]) : ((iSlow22) ? static_cast<float>(input4[i]) : static_cast<float>(input3[i]))) : ((iSlow19) ? static_cast<float>(input2[i]) : ((iSlow20) ? static_cast<float>(input1[i]) : static_cast<float>(input0[i]))))) : 0.0f) + ((iSlow28) ? fSlow29 * ((iSlow31) ? ((iSlow37) ? ((iSlow40) ? fRec9[i] : fRec8[i]) : ((iSlow38) ? fRec7[i] : ((iSlow39) ? fRec6[i] : fRec5[i]))) : ((iSlow32) ? ((iSlow35) ? static_cast<float>(input5[i]) : ((iSlow36) ? static_cast<float>(input4[i]) : static_cast<float>(input3[i]))) : ((iSlow33) ? static_cast<float>(input2[i]) : ((iSlow34) ? static_cast<float>(input1[i]) : static_cast<float>(input0[i]))))) : 0.0f))) + -24.0f;
			}
			/* Recursive loop 11 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j16 = 0; j16 < 4; j16 = j16 + 1) {
				fRec2_tmp[j16] = fRec2_perm[j16];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec2[i] = 4.4e+02f * fSlow12 * std::pow(2.0f, 0.083333336f * fZec2[i]) + fSlow11 * fRec2[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j17 = 0; j17 < 4; j17 = j17 + 1) {
				fRec2_perm[j17] = fRec2_tmp[vsize + j17];
			}
			/* Recursive loop 12 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j18 = 0; j18 < 4; j18 = j18 + 1) {
				fRec10_tmp[j18] = fRec10_perm[j18];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec10[i] = fSlow41 * fZec1[i] + fConst1 * fZec0[i] * fRec10[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j19 = 0; j19 < 4; j19 = j19 + 1) {
				fRec10_perm[j19] = fRec10_tmp[vsize + j19];
			}
			/* Vectorizable loop 13 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j20 = 0; j20 < 4; j20 = j20 + 1) {
				fYec0_tmp[j20] = fYec0_perm[j20];
			}
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fYec0[i] = fRec2[i] + 2e+03f * static_cast<float>(input6[i]) * (std::exp(0.6931472f * std::min<float>(1.0f, std::max<float>(0.0f, fRec10[i] + ((iSlow43) ? fSlow44 * ((iSlow46) ? ((iSlow52) ? ((iSlow55) ? fRec9[i] : fRec8[i]) : ((iSlow53) ? fRec7[i] : ((iSlow54) ? fRec6[i] : fRec5[i]))) : ((iSlow47) ? ((iSlow50) ? static_cast<float>(input5[i]) : ((iSlow51) ? static_cast<float>(input4[i]) : static_cast<float>(input3[i]))) : ((iSlow48) ? static_cast<float>(input2[i]) : ((iSlow49) ? static_cast<float>(input1[i]) : static_cast<float>(input0[i]))))) : 0.0f) + ((iSlow57) ? fSlow58 * ((iSlow60) ? ((iSlow66) ? ((iSlow69) ? fRec9[i] : fRec8[i]) : ((iSlow67) ? fRec7[i] : ((iSlow68) ? fRec6[i] : fRec5[i]))) : ((iSlow61) ? ((iSlow64) ? static_cast<float>(input5[i]) : ((iSlow65) ? static_cast<float>(input4[i]) : static_cast<float>(input3[i]))) : ((iSlow62) ? static_cast<float>(input2[i]) : ((iSlow63) ? static_cast<float>(input1[i]) : static_cast<float>(input0[i]))))) : 0.0f)))) + -1.0f);
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j21 = 0; j21 < 4; j21 = j21 + 1) {
				fYec0_perm[j21] = fYec0_tmp[vsize + j21];
			}
			/* Vectorizable loop 14 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j26 = 0; j26 < 4; j26 = j26 + 1) {
				iVec1_tmp[j26] = iVec1_perm[j26];
			}
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iVec1[i] = 1;
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j27 = 0; j27 < 4; j27 = j27 + 1) {
				iVec1_perm[j27] = iVec1_tmp[vsize + j27];
			}
			/* Vectorizable loop 15 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j22 = 0; j22 < 4; j22 = j22 + 1) {
				iYec1_tmp[j22] = iYec1_perm[j22];
			}
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iYec1[i] = fYec0[i] != fYec0[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j23 = 0; j23 < 4; j23 = j23 + 1) {
				iYec1_perm[j23] = iYec1_tmp[vsize + j23];
			}
			/* Vectorizable loop 16 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec4[i] = 1 - iVec1[i - 1];
			}
			/* Vectorizable loop 17 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec3[i] = static_cast<float>((iYec1[i] == iYec1[i - 1]) | (iYec1[i] == 0));
			}
			/* Recursive loop 18 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j28 = 0; j28 < 4; j28 = j28 + 1) {
				fRec11_tmp[j28] = fRec11_perm[j28];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fZec5[i] = ((iZec4[i]) ? 0.0f : fRec11[i - 1] + fConst2 * fYec0[i]);
				fRec11[i] = fZec5[i] - std::floor(fZec5[i]);
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j29 = 0; j29 < 4; j29 = j29 + 1) {
				fRec11_perm[j29] = fRec11_tmp[vsize + j29];
			}
			/* Recursive loop 19 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j34 = 0; j34 < 4; j34 = j34 + 1) {
				fRec18_tmp[j34] = fRec18_perm[j34];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec18[i] = 4.4e+02f * fSlow12 * std::pow(2.0f, 0.083333336f * (fSlow84 + fZec2[i])) + fSlow11 * fRec18[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j35 = 0; j35 < 4; j35 = j35 + 1) {
				fRec18_perm[j35] = fRec18_tmp[vsize + j35];
			}
			/* Recursive loop 20 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j24 = 0; j24 < 4; j24 = j24 + 1) {
				fRec1_tmp[j24] = fRec1_perm[j24];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec1[i] = (1.0f - fConst3 * fZec3[i]) * static_cast<float>(iYec1[i]) + fConst3 * fZec3[i] * fRec1[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j25 = 0; j25 < 4; j25 = j25 + 1) {
				fRec1_perm[j25] = fRec1_tmp[vsize + j25];
			}
			/* Vectorizable loop 21 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec9[i] = fSlow71 * fRec11[i];
			}
			/* Vectorizable loop 22 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec12[i] = fSlow75 * fRec11[i];
			}
			/* Vectorizable loop 23 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec22[i] = std::max<float>(fRec18[i], 23.44895f);
			}
			/* Vectorizable loop 24 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec6[i] = std::max<float>(0.1f, fRec1[i]);
			}
			/* Vectorizable loop 25 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec10[i] = static_cast<int>(fZec9[i]);
			}
			/* Recursive loop 26 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j30 = 0; j30 < 4; j30 = j30 + 1) {
				fRec12_tmp[j30] = fRec12_perm[j30];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec12[i] = fSlow73 * fZec1[i] + fConst1 * fZec0[i] * fRec12[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j31 = 0; j31 < 4; j31 = j31 + 1) {
				fRec12_perm[j31] = fRec12_tmp[vsize + j31];
			}
			/* Vectorizable loop 27 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec13[i] = static_cast<int>(fZec12[i]);
			}
			/* Vectorizable loop 28 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec15[i] = fSlow79 * fRec11[i];
			}
			/* Vectorizable loop 29 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec18[i] = fSlow82 * fRec11[i];
			}
			/* Vectorizable loop 30 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec23[i] = std::max<float>(2e+01f, std::fabs(fZec22[i]));
			}
			/* Vectorizable loop 31 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec7[i] = 1.0f - fZec6[i];
			}
			/* Vectorizable loop 32 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec8[i] = static_cast<int>(std::min<float>(65536.0f, std::max<float>(0.0f, fConst0 / fYec0[i]))) + 1;
			}
			/* Vectorizable loop 33 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec11[i] = static_cast<float>(iZec10[i]);
			}
			/* Vectorizable loop 34 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec14[i] = static_cast<float>(iZec13[i]);
			}
			/* Vectorizable loop 35 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec16[i] = static_cast<int>(fZec15[i]);
			}
			/* Vectorizable loop 36 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec19[i] = static_cast<int>(fZec18[i]);
			}
			/* Recursive loop 37 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j38 = 0; j38 < 4; j38 = j38 + 1) {
				fRec19_tmp[j38] = fRec19_perm[j38];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fZec24[i] = ((iZec4[i]) ? 0.0f : fRec19[i - 1] + fConst2 * fZec23[i]);
				fRec19[i] = fZec24[i] - std::floor(fZec24[i]);
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j39 = 0; j39 < 4; j39 = j39 + 1) {
				fRec19_perm[j39] = fRec19_tmp[vsize + j39];
			}
			/* Vectorizable loop 38 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fVbargraph0 = static_cast<FAUSTFLOAT>(std::min<float>(1.0f, std::max<float>(0.0f, fRec12[i] + ((iSlow88) ? fSlow89 * ((iSlow91) ? ((iSlow97) ? ((iSlow100) ? fRec9[i] : fRec8[i]) : ((iSlow98) ? fRec7[i] : ((iSlow99) ? fRec6[i] : fRec5[i]))) : ((iSlow92) ? ((iSlow95) ? static_cast<float>(input5[i]) : ((iSlow96) ? static_cast<float>(input4[i]) : static_cast<float>(input3[i]))) : ((iSlow93) ? static_cast<float>(input2[i]) : ((iSlow94) ? static_cast<float>(input1[i]) : static_cast<float>(input0[i]))))) : 0.0f) + ((iSlow102) ? fSlow103 * ((iSlow105) ? ((iSlow111) ? ((iSlow114) ? fRec9[i] : fRec8[i]) : ((iSlow112) ? fRec7[i] : ((iSlow113) ? fRec6[i] : fRec5[i]))) : ((iSlow106) ? ((iSlow109) ? static_cast<float>(input5[i]) : ((iSlow110) ? static_cast<float>(input4[i]) : static_cast<float>(input3[i]))) : ((iSlow107) ? static_cast<float>(input2[i]) : ((iSlow108) ? static_cast<float>(input1[i]) : static_cast<float>(input0[i]))))) : 0.0f))));
				fZec29[i] = static_cast<float>(fVbargraph0);
			}
			/* Recursive loop 39 */
			/* Pre code */
			fRec0_idx = (fRec0_idx + fRec0_idx_save) & 131071;
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec0[(i + fRec0_idx) & 131071] = fZec7[i] * fRec0[(i + fRec0_idx - iZec8[i]) & 131071] + fZec6[i] * ((fZec11[i] + (1.0f - fZec9[i])) * fSoundfile0ca_bu_ch0[fSoundfile0ca_of0[0] + std::max<int>(0, std::min<int>(iZec10[i], iSlow72))] + (fZec9[i] - fZec11[i]) * fSoundfile0ca_bu_ch1[fSoundfile0ca_of1[0] + std::max<int>(0, std::min<int>((iZec10[i] + 1) % iSlow70, iSlow72))]);
			}
			/* Post code */
			fRec0_idx_save = vsize;
			/* Recursive loop 40 */
			/* Pre code */
			fRec13_idx = (fRec13_idx + fRec13_idx_save) & 131071;
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec13[(i + fRec13_idx) & 131071] = fZec7[i] * fRec13[(i + fRec13_idx - iZec8[i]) & 131071] + fZec6[i] * ((fZec14[i] + (1.0f - fZec12[i])) * fSoundfile1ca_bu_ch0[fSoundfile1ca_of0[0] + std::max<int>(0, std::min<int>(iZec13[i], iSlow76))] + (fZec12[i] - fZec14[i]) * fSoundfile1ca_bu_ch1[fSoundfile1ca_of1[0] + std::max<int>(0, std::min<int>((iZec13[i] + 1) % iSlow74, iSlow76))]);
			}
			/* Post code */
			fRec13_idx_save = vsize;
			/* Recursive loop 41 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j32 = 0; j32 < 4; j32 = j32 + 1) {
				fRec14_tmp[j32] = fRec14_perm[j32];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec14[i] = fSlow77 * fZec1[i] + fConst1 * fZec0[i] * fRec14[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j33 = 0; j33 < 4; j33 = j33 + 1) {
				fRec14_perm[j33] = fRec14_tmp[vsize + j33];
			}
			/* Vectorizable loop 42 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec17[i] = static_cast<float>(iZec16[i]);
			}
			/* Vectorizable loop 43 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec20[i] = static_cast<float>(iZec19[i]);
			}
			/* Vectorizable loop 44 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec25[i] = std::max<float>(1.1920929e-07f, std::fabs(fRec18[i]));
			}
			/* Vectorizable loop 45 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec30[i] = 1.0f - fZec29[i];
			}
			/* Vectorizable loop 46 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j46 = 0; j46 < 4; j46 = j46 + 1) {
				fYec2_tmp[j46] = fYec2_perm[j46];
			}
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fYec2[i] = GeometricOscillatorDsp_faustpower2_f(2.0f * fRec19[i] + -1.0f);
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j47 = 0; j47 < 4; j47 = j47 + 1) {
				fYec2_perm[j47] = fYec2_tmp[vsize + j47];
			}
			/* Vectorizable loop 47 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec33[i] = std::max<float>(0.0f, std::min<float>(2047.0f, fConst5 / fZec22[i]));
			}
			/* Recursive loop 48 */
			/* Pre code */
			fRec15_idx = (fRec15_idx + fRec15_idx_save) & 131071;
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec15[(i + fRec15_idx) & 131071] = fZec7[i] * fRec15[(i + fRec15_idx - iZec8[i]) & 131071] + fZec6[i] * ((fZec17[i] + (1.0f - fZec15[i])) * fSoundfile2ca_bu_ch0[fSoundfile2ca_of0[0] + std::max<int>(0, std::min<int>(iZec16[i], iSlow80))] + (fZec15[i] - fZec17[i]) * fSoundfile2ca_bu_ch1[fSoundfile2ca_of1[0] + std::max<int>(0, std::min<int>((iZec16[i] + 1) % iSlow78, iSlow80))]);
			}
			/* Post code */
			fRec15_idx_save = vsize;
			/* Recursive loop 49 */
			/* Pre code */
			fRec16_idx = (fRec16_idx + fRec16_idx_save) & 131071;
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec16[(i + fRec16_idx) & 131071] = fZec7[i] * fRec16[(i + fRec16_idx - iZec8[i]) & 131071] + fZec6[i] * ((fZec20[i] + (1.0f - fZec18[i])) * fSoundfile3ca_bu_ch0[fSoundfile3ca_of0[0] + std::max<int>(0, std::min<int>(iZec19[i], iSlow83))] + (fZec18[i] - fZec20[i]) * fSoundfile3ca_bu_ch1[fSoundfile3ca_of1[0] + std::max<int>(0, std::min<int>((iZec19[i] + 1) % iSlow81, iSlow83))]);
			}
			/* Post code */
			fRec16_idx_save = vsize;
			/* Recursive loop 50 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j36 = 0; j36 < 4; j36 = j36 + 1) {
				fRec17_tmp[j36] = fRec17_perm[j36];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fZec21[i] = ((iZec4[i]) ? 0.0f : fRec17[i - 1] + fConst2 * fRec18[i]);
				fRec17[i] = fZec21[i] - std::floor(fZec21[i]);
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j37 = 0; j37 < 4; j37 = j37 + 1) {
				fRec17_perm[j37] = fRec17_tmp[vsize + j37];
			}
			/* Recursive loop 51 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j40 = 0; j40 < 4; j40 = j40 + 1) {
				fRec20_tmp[j40] = fRec20_perm[j40];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fZec26[i] = fRec20[i - 1] + fConst2 * fZec25[i];
				fZec27[i] = fZec26[i] + -1.0f;
				iZec28[i] = fZec27[i] < 0.0f;
				fRec20[i] = ((iZec28[i]) ? fZec26[i] : fZec27[i]);
				fRec21[i] = ((iZec28[i]) ? fZec26[i] : fZec26[i] + (1.0f - fConst0 / fZec25[i]) * fZec27[i]);
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j41 = 0; j41 < 4; j41 = j41 + 1) {
				fRec20_perm[j41] = fRec20_tmp[vsize + j41];
			}
			/* Recursive loop 52 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j42 = 0; j42 < 4; j42 = j42 + 1) {
				iRec22_tmp[j42] = iRec22_perm[j42];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				iRec22[i] = 1103515245 * iRec22[i - 1] + 12345;
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j43 = 0; j43 < 4; j43 = j43 + 1) {
				iRec22_perm[j43] = iRec22_tmp[vsize + j43];
			}
			/* Recursive loop 53 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j44 = 0; j44 < 4; j44 = j44 + 1) {
				fRec23_tmp[j44] = fRec23_perm[j44];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec23[i] = fSlow85 * fZec1[i] + fConst1 * fZec0[i] * fRec23[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j45 = 0; j45 < 4; j45 = j45 + 1) {
				fRec23_perm[j45] = fRec23_tmp[vsize + j45];
			}
			/* Vectorizable loop 54 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec31[i] = fRec0[(i + fRec0_idx) & 131071] * fZec30[i] + fRec13[(i + fRec13_idx) & 131071] * fZec29[i];
			}
			/* Vectorizable loop 55 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec32[i] = 0.7853982f * std::min<float>(1.0f, std::max<float>(0.0f, fRec14[i] + ((iSlow116) ? fSlow117 * ((iSlow119) ? ((iSlow125) ? ((iSlow128) ? fRec9[i] : fRec8[i]) : ((iSlow126) ? fRec7[i] : ((iSlow127) ? fRec6[i] : fRec5[i]))) : ((iSlow120) ? ((iSlow123) ? static_cast<float>(input5[i]) : ((iSlow124) ? static_cast<float>(input4[i]) : static_cast<float>(input3[i]))) : ((iSlow121) ? static_cast<float>(input2[i]) : ((iSlow122) ? static_cast<float>(input1[i]) : static_cast<float>(input0[i]))))) : 0.0f) + ((iSlow130) ? fSlow131 * ((iSlow133) ? ((iSlow139) ? ((iSlow142) ? fRec9[i] : fRec8[i]) : ((iSlow140) ? fRec7[i] : ((iSlow141) ? fRec6[i] : fRec5[i]))) : ((iSlow134) ? ((iSlow137) ? static_cast<float>(input5[i]) : ((iSlow138) ? static_cast<float>(input4[i]) : static_cast<float>(input3[i]))) : ((iSlow135) ? static_cast<float>(input2[i]) : ((iSlow136) ? static_cast<float>(input1[i]) : static_cast<float>(input0[i]))))) : 0.0f)));
			}
			/* Vectorizable loop 56 */
			/* Pre code */
			fYec3_idx = (fYec3_idx + fYec3_idx_save) & 4095;
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fYec3[(i + fYec3_idx) & 4095] = static_cast<float>(iVec1[i - 1]) * (fYec2[i] - fYec2[i - 1]) / fZec23[i];
			}
			/* Post code */
			fYec3_idx_save = vsize;
			/* Vectorizable loop 57 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec34[i] = static_cast<int>(fZec33[i]);
			}
			/* Vectorizable loop 58 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec35[i] = std::floor(fZec33[i]);
			}
			/* Vectorizable loop 59 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				output0[i] = static_cast<FAUSTFLOAT>(((iSlow86) ? 0.95f * (fZec31[i] * std::sin(fZec32[i] + 1.5707964f) / std::sqrt(GeometricOscillatorDsp_faustpower2_f(fZec31[i]) + GeometricOscillatorDsp_faustpower2_f(fRec15[(i + fRec15_idx) & 131071] * fZec30[i] + fRec16[(i + fRec16_idx) & 131071] * fZec29[i])) + ((iSlow144) ? 2.0f * fRec21[i] + -1.0f : ((iSlow145) ? fConst4 * (fYec3[(i + fYec3_idx) & 4095] - fYec3[(i + fYec3_idx - iZec34[i]) & 4095] * (fZec35[i] + (1.0f - fZec33[i])) - (fZec33[i] - fZec35[i]) * fYec3[(i + fYec3_idx - (iZec34[i] + 1)) & 4095]) : ftbl0GeometricOscillatorDspSIG0[std::max<int>(0, std::min<int>(static_cast<int>(65536.0f * fRec17[i]), 65535))])) * std::sin(fZec32[i]) + 4.656613e-10f * static_cast<float>(iRec22[i]) * std::min<float>(1.0f, std::max<float>(0.0f, fRec23[i] + ((iSlow147) ? fSlow148 * ((iSlow150) ? ((iSlow156) ? ((iSlow159) ? fRec9[i] : fRec8[i]) : ((iSlow157) ? fRec7[i] : ((iSlow158) ? fRec6[i] : fRec5[i]))) : ((iSlow151) ? ((iSlow154) ? static_cast<float>(input5[i]) : ((iSlow155) ? static_cast<float>(input4[i]) : static_cast<float>(input3[i]))) : ((iSlow152) ? static_cast<float>(input2[i]) : ((iSlow153) ? static_cast<float>(input1[i]) : static_cast<float>(input0[i]))))) : 0.0f) + ((iSlow161) ? fSlow162 * ((iSlow164) ? ((iSlow170) ? ((iSlow173) ? fRec9[i] : fRec8[i]) : ((iSlow171) ? fRec7[i] : ((iSlow172) ? fRec6[i] : fRec5[i]))) : ((iSlow165) ? ((iSlow168) ? static_cast<float>(input5[i]) : ((iSlow169) ? static_cast<float>(input4[i]) : static_cast<float>(input3[i]))) : ((iSlow166) ? static_cast<float>(input2[i]) : ((iSlow167) ? static_cast<float>(input1[i]) : static_cast<float>(input0[i]))))) : 0.0f)))) : 0.0f));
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
			/* Recursive loop 4 */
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
			/* Recursive loop 5 */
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
			/* Recursive loop 6 */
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
			/* Recursive loop 7 */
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
			/* Recursive loop 8 */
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
			/* Recursive loop 9 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j14 = 0; j14 < 4; j14 = j14 + 1) {
				fRec9_tmp[j14] = fRec9_perm[j14];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec9[i] = fSlow8 * fZec1[i] + fConst1 * fZec0[i] * fRec9[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j15 = 0; j15 < 4; j15 = j15 + 1) {
				fRec9_perm[j15] = fRec9_tmp[vsize + j15];
			}
			/* Vectorizable loop 10 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec2[i] = 17.31234f * std::log(0.0022727272f * fRec3[i]) + 48.0f * std::min<float>(1.0f, std::max<float>(0.0f, fRec4[i] + ((iSlow14) ? fSlow15 * ((iSlow17) ? ((iSlow23) ? ((iSlow26) ? fRec9[i] : fRec8[i]) : ((iSlow24) ? fRec7[i] : ((iSlow25) ? fRec6[i] : fRec5[i]))) : ((iSlow18) ? ((iSlow21) ? static_cast<float>(input5[i]) : ((iSlow22) ? static_cast<float>(input4[i]) : static_cast<float>(input3[i]))) : ((iSlow19) ? static_cast<float>(input2[i]) : ((iSlow20) ? static_cast<float>(input1[i]) : static_cast<float>(input0[i]))))) : 0.0f) + ((iSlow28) ? fSlow29 * ((iSlow31) ? ((iSlow37) ? ((iSlow40) ? fRec9[i] : fRec8[i]) : ((iSlow38) ? fRec7[i] : ((iSlow39) ? fRec6[i] : fRec5[i]))) : ((iSlow32) ? ((iSlow35) ? static_cast<float>(input5[i]) : ((iSlow36) ? static_cast<float>(input4[i]) : static_cast<float>(input3[i]))) : ((iSlow33) ? static_cast<float>(input2[i]) : ((iSlow34) ? static_cast<float>(input1[i]) : static_cast<float>(input0[i]))))) : 0.0f))) + -24.0f;
			}
			/* Recursive loop 11 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j16 = 0; j16 < 4; j16 = j16 + 1) {
				fRec2_tmp[j16] = fRec2_perm[j16];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec2[i] = 4.4e+02f * fSlow12 * std::pow(2.0f, 0.083333336f * fZec2[i]) + fSlow11 * fRec2[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j17 = 0; j17 < 4; j17 = j17 + 1) {
				fRec2_perm[j17] = fRec2_tmp[vsize + j17];
			}
			/* Recursive loop 12 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j18 = 0; j18 < 4; j18 = j18 + 1) {
				fRec10_tmp[j18] = fRec10_perm[j18];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec10[i] = fSlow41 * fZec1[i] + fConst1 * fZec0[i] * fRec10[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j19 = 0; j19 < 4; j19 = j19 + 1) {
				fRec10_perm[j19] = fRec10_tmp[vsize + j19];
			}
			/* Vectorizable loop 13 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j20 = 0; j20 < 4; j20 = j20 + 1) {
				fYec0_tmp[j20] = fYec0_perm[j20];
			}
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fYec0[i] = fRec2[i] + 2e+03f * static_cast<float>(input6[i]) * (std::exp(0.6931472f * std::min<float>(1.0f, std::max<float>(0.0f, fRec10[i] + ((iSlow43) ? fSlow44 * ((iSlow46) ? ((iSlow52) ? ((iSlow55) ? fRec9[i] : fRec8[i]) : ((iSlow53) ? fRec7[i] : ((iSlow54) ? fRec6[i] : fRec5[i]))) : ((iSlow47) ? ((iSlow50) ? static_cast<float>(input5[i]) : ((iSlow51) ? static_cast<float>(input4[i]) : static_cast<float>(input3[i]))) : ((iSlow48) ? static_cast<float>(input2[i]) : ((iSlow49) ? static_cast<float>(input1[i]) : static_cast<float>(input0[i]))))) : 0.0f) + ((iSlow57) ? fSlow58 * ((iSlow60) ? ((iSlow66) ? ((iSlow69) ? fRec9[i] : fRec8[i]) : ((iSlow67) ? fRec7[i] : ((iSlow68) ? fRec6[i] : fRec5[i]))) : ((iSlow61) ? ((iSlow64) ? static_cast<float>(input5[i]) : ((iSlow65) ? static_cast<float>(input4[i]) : static_cast<float>(input3[i]))) : ((iSlow62) ? static_cast<float>(input2[i]) : ((iSlow63) ? static_cast<float>(input1[i]) : static_cast<float>(input0[i]))))) : 0.0f)))) + -1.0f);
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j21 = 0; j21 < 4; j21 = j21 + 1) {
				fYec0_perm[j21] = fYec0_tmp[vsize + j21];
			}
			/* Vectorizable loop 14 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j26 = 0; j26 < 4; j26 = j26 + 1) {
				iVec1_tmp[j26] = iVec1_perm[j26];
			}
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iVec1[i] = 1;
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j27 = 0; j27 < 4; j27 = j27 + 1) {
				iVec1_perm[j27] = iVec1_tmp[vsize + j27];
			}
			/* Vectorizable loop 15 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j22 = 0; j22 < 4; j22 = j22 + 1) {
				iYec1_tmp[j22] = iYec1_perm[j22];
			}
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iYec1[i] = fYec0[i] != fYec0[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j23 = 0; j23 < 4; j23 = j23 + 1) {
				iYec1_perm[j23] = iYec1_tmp[vsize + j23];
			}
			/* Vectorizable loop 16 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec4[i] = 1 - iVec1[i - 1];
			}
			/* Vectorizable loop 17 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec3[i] = static_cast<float>((iYec1[i] == iYec1[i - 1]) | (iYec1[i] == 0));
			}
			/* Recursive loop 18 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j28 = 0; j28 < 4; j28 = j28 + 1) {
				fRec11_tmp[j28] = fRec11_perm[j28];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fZec5[i] = ((iZec4[i]) ? 0.0f : fRec11[i - 1] + fConst2 * fYec0[i]);
				fRec11[i] = fZec5[i] - std::floor(fZec5[i]);
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j29 = 0; j29 < 4; j29 = j29 + 1) {
				fRec11_perm[j29] = fRec11_tmp[vsize + j29];
			}
			/* Recursive loop 19 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j34 = 0; j34 < 4; j34 = j34 + 1) {
				fRec18_tmp[j34] = fRec18_perm[j34];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec18[i] = 4.4e+02f * fSlow12 * std::pow(2.0f, 0.083333336f * (fSlow84 + fZec2[i])) + fSlow11 * fRec18[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j35 = 0; j35 < 4; j35 = j35 + 1) {
				fRec18_perm[j35] = fRec18_tmp[vsize + j35];
			}
			/* Recursive loop 20 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j24 = 0; j24 < 4; j24 = j24 + 1) {
				fRec1_tmp[j24] = fRec1_perm[j24];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec1[i] = (1.0f - fConst3 * fZec3[i]) * static_cast<float>(iYec1[i]) + fConst3 * fZec3[i] * fRec1[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j25 = 0; j25 < 4; j25 = j25 + 1) {
				fRec1_perm[j25] = fRec1_tmp[vsize + j25];
			}
			/* Vectorizable loop 21 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec9[i] = fSlow71 * fRec11[i];
			}
			/* Vectorizable loop 22 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec12[i] = fSlow75 * fRec11[i];
			}
			/* Vectorizable loop 23 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec22[i] = std::max<float>(fRec18[i], 23.44895f);
			}
			/* Vectorizable loop 24 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec6[i] = std::max<float>(0.1f, fRec1[i]);
			}
			/* Vectorizable loop 25 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec10[i] = static_cast<int>(fZec9[i]);
			}
			/* Recursive loop 26 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j30 = 0; j30 < 4; j30 = j30 + 1) {
				fRec12_tmp[j30] = fRec12_perm[j30];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec12[i] = fSlow73 * fZec1[i] + fConst1 * fZec0[i] * fRec12[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j31 = 0; j31 < 4; j31 = j31 + 1) {
				fRec12_perm[j31] = fRec12_tmp[vsize + j31];
			}
			/* Vectorizable loop 27 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec13[i] = static_cast<int>(fZec12[i]);
			}
			/* Vectorizable loop 28 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec15[i] = fSlow79 * fRec11[i];
			}
			/* Vectorizable loop 29 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec18[i] = fSlow82 * fRec11[i];
			}
			/* Vectorizable loop 30 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec23[i] = std::max<float>(2e+01f, std::fabs(fZec22[i]));
			}
			/* Vectorizable loop 31 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec7[i] = 1.0f - fZec6[i];
			}
			/* Vectorizable loop 32 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec8[i] = static_cast<int>(std::min<float>(65536.0f, std::max<float>(0.0f, fConst0 / fYec0[i]))) + 1;
			}
			/* Vectorizable loop 33 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec11[i] = static_cast<float>(iZec10[i]);
			}
			/* Vectorizable loop 34 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec14[i] = static_cast<float>(iZec13[i]);
			}
			/* Vectorizable loop 35 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec16[i] = static_cast<int>(fZec15[i]);
			}
			/* Vectorizable loop 36 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec19[i] = static_cast<int>(fZec18[i]);
			}
			/* Recursive loop 37 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j38 = 0; j38 < 4; j38 = j38 + 1) {
				fRec19_tmp[j38] = fRec19_perm[j38];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fZec24[i] = ((iZec4[i]) ? 0.0f : fRec19[i - 1] + fConst2 * fZec23[i]);
				fRec19[i] = fZec24[i] - std::floor(fZec24[i]);
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j39 = 0; j39 < 4; j39 = j39 + 1) {
				fRec19_perm[j39] = fRec19_tmp[vsize + j39];
			}
			/* Vectorizable loop 38 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fVbargraph0 = static_cast<FAUSTFLOAT>(std::min<float>(1.0f, std::max<float>(0.0f, fRec12[i] + ((iSlow88) ? fSlow89 * ((iSlow91) ? ((iSlow97) ? ((iSlow100) ? fRec9[i] : fRec8[i]) : ((iSlow98) ? fRec7[i] : ((iSlow99) ? fRec6[i] : fRec5[i]))) : ((iSlow92) ? ((iSlow95) ? static_cast<float>(input5[i]) : ((iSlow96) ? static_cast<float>(input4[i]) : static_cast<float>(input3[i]))) : ((iSlow93) ? static_cast<float>(input2[i]) : ((iSlow94) ? static_cast<float>(input1[i]) : static_cast<float>(input0[i]))))) : 0.0f) + ((iSlow102) ? fSlow103 * ((iSlow105) ? ((iSlow111) ? ((iSlow114) ? fRec9[i] : fRec8[i]) : ((iSlow112) ? fRec7[i] : ((iSlow113) ? fRec6[i] : fRec5[i]))) : ((iSlow106) ? ((iSlow109) ? static_cast<float>(input5[i]) : ((iSlow110) ? static_cast<float>(input4[i]) : static_cast<float>(input3[i]))) : ((iSlow107) ? static_cast<float>(input2[i]) : ((iSlow108) ? static_cast<float>(input1[i]) : static_cast<float>(input0[i]))))) : 0.0f))));
				fZec29[i] = static_cast<float>(fVbargraph0);
			}
			/* Recursive loop 39 */
			/* Pre code */
			fRec0_idx = (fRec0_idx + fRec0_idx_save) & 131071;
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec0[(i + fRec0_idx) & 131071] = fZec7[i] * fRec0[(i + fRec0_idx - iZec8[i]) & 131071] + fZec6[i] * ((fZec11[i] + (1.0f - fZec9[i])) * fSoundfile0ca_bu_ch0[fSoundfile0ca_of0[0] + std::max<int>(0, std::min<int>(iZec10[i], iSlow72))] + (fZec9[i] - fZec11[i]) * fSoundfile0ca_bu_ch1[fSoundfile0ca_of1[0] + std::max<int>(0, std::min<int>((iZec10[i] + 1) % iSlow70, iSlow72))]);
			}
			/* Post code */
			fRec0_idx_save = vsize;
			/* Recursive loop 40 */
			/* Pre code */
			fRec13_idx = (fRec13_idx + fRec13_idx_save) & 131071;
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec13[(i + fRec13_idx) & 131071] = fZec7[i] * fRec13[(i + fRec13_idx - iZec8[i]) & 131071] + fZec6[i] * ((fZec14[i] + (1.0f - fZec12[i])) * fSoundfile1ca_bu_ch0[fSoundfile1ca_of0[0] + std::max<int>(0, std::min<int>(iZec13[i], iSlow76))] + (fZec12[i] - fZec14[i]) * fSoundfile1ca_bu_ch1[fSoundfile1ca_of1[0] + std::max<int>(0, std::min<int>((iZec13[i] + 1) % iSlow74, iSlow76))]);
			}
			/* Post code */
			fRec13_idx_save = vsize;
			/* Recursive loop 41 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j32 = 0; j32 < 4; j32 = j32 + 1) {
				fRec14_tmp[j32] = fRec14_perm[j32];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec14[i] = fSlow77 * fZec1[i] + fConst1 * fZec0[i] * fRec14[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j33 = 0; j33 < 4; j33 = j33 + 1) {
				fRec14_perm[j33] = fRec14_tmp[vsize + j33];
			}
			/* Vectorizable loop 42 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec17[i] = static_cast<float>(iZec16[i]);
			}
			/* Vectorizable loop 43 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec20[i] = static_cast<float>(iZec19[i]);
			}
			/* Vectorizable loop 44 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec25[i] = std::max<float>(1.1920929e-07f, std::fabs(fRec18[i]));
			}
			/* Vectorizable loop 45 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec30[i] = 1.0f - fZec29[i];
			}
			/* Vectorizable loop 46 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j46 = 0; j46 < 4; j46 = j46 + 1) {
				fYec2_tmp[j46] = fYec2_perm[j46];
			}
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fYec2[i] = GeometricOscillatorDsp_faustpower2_f(2.0f * fRec19[i] + -1.0f);
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j47 = 0; j47 < 4; j47 = j47 + 1) {
				fYec2_perm[j47] = fYec2_tmp[vsize + j47];
			}
			/* Vectorizable loop 47 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec33[i] = std::max<float>(0.0f, std::min<float>(2047.0f, fConst5 / fZec22[i]));
			}
			/* Recursive loop 48 */
			/* Pre code */
			fRec15_idx = (fRec15_idx + fRec15_idx_save) & 131071;
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec15[(i + fRec15_idx) & 131071] = fZec7[i] * fRec15[(i + fRec15_idx - iZec8[i]) & 131071] + fZec6[i] * ((fZec17[i] + (1.0f - fZec15[i])) * fSoundfile2ca_bu_ch0[fSoundfile2ca_of0[0] + std::max<int>(0, std::min<int>(iZec16[i], iSlow80))] + (fZec15[i] - fZec17[i]) * fSoundfile2ca_bu_ch1[fSoundfile2ca_of1[0] + std::max<int>(0, std::min<int>((iZec16[i] + 1) % iSlow78, iSlow80))]);
			}
			/* Post code */
			fRec15_idx_save = vsize;
			/* Recursive loop 49 */
			/* Pre code */
			fRec16_idx = (fRec16_idx + fRec16_idx_save) & 131071;
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec16[(i + fRec16_idx) & 131071] = fZec7[i] * fRec16[(i + fRec16_idx - iZec8[i]) & 131071] + fZec6[i] * ((fZec20[i] + (1.0f - fZec18[i])) * fSoundfile3ca_bu_ch0[fSoundfile3ca_of0[0] + std::max<int>(0, std::min<int>(iZec19[i], iSlow83))] + (fZec18[i] - fZec20[i]) * fSoundfile3ca_bu_ch1[fSoundfile3ca_of1[0] + std::max<int>(0, std::min<int>((iZec19[i] + 1) % iSlow81, iSlow83))]);
			}
			/* Post code */
			fRec16_idx_save = vsize;
			/* Recursive loop 50 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j36 = 0; j36 < 4; j36 = j36 + 1) {
				fRec17_tmp[j36] = fRec17_perm[j36];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fZec21[i] = ((iZec4[i]) ? 0.0f : fRec17[i - 1] + fConst2 * fRec18[i]);
				fRec17[i] = fZec21[i] - std::floor(fZec21[i]);
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j37 = 0; j37 < 4; j37 = j37 + 1) {
				fRec17_perm[j37] = fRec17_tmp[vsize + j37];
			}
			/* Recursive loop 51 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j40 = 0; j40 < 4; j40 = j40 + 1) {
				fRec20_tmp[j40] = fRec20_perm[j40];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fZec26[i] = fRec20[i - 1] + fConst2 * fZec25[i];
				fZec27[i] = fZec26[i] + -1.0f;
				iZec28[i] = fZec27[i] < 0.0f;
				fRec20[i] = ((iZec28[i]) ? fZec26[i] : fZec27[i]);
				fRec21[i] = ((iZec28[i]) ? fZec26[i] : fZec26[i] + (1.0f - fConst0 / fZec25[i]) * fZec27[i]);
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j41 = 0; j41 < 4; j41 = j41 + 1) {
				fRec20_perm[j41] = fRec20_tmp[vsize + j41];
			}
			/* Recursive loop 52 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j42 = 0; j42 < 4; j42 = j42 + 1) {
				iRec22_tmp[j42] = iRec22_perm[j42];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				iRec22[i] = 1103515245 * iRec22[i - 1] + 12345;
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j43 = 0; j43 < 4; j43 = j43 + 1) {
				iRec22_perm[j43] = iRec22_tmp[vsize + j43];
			}
			/* Recursive loop 53 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j44 = 0; j44 < 4; j44 = j44 + 1) {
				fRec23_tmp[j44] = fRec23_perm[j44];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec23[i] = fSlow85 * fZec1[i] + fConst1 * fZec0[i] * fRec23[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j45 = 0; j45 < 4; j45 = j45 + 1) {
				fRec23_perm[j45] = fRec23_tmp[vsize + j45];
			}
			/* Vectorizable loop 54 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec31[i] = fRec0[(i + fRec0_idx) & 131071] * fZec30[i] + fRec13[(i + fRec13_idx) & 131071] * fZec29[i];
			}
			/* Vectorizable loop 55 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec32[i] = 0.7853982f * std::min<float>(1.0f, std::max<float>(0.0f, fRec14[i] + ((iSlow116) ? fSlow117 * ((iSlow119) ? ((iSlow125) ? ((iSlow128) ? fRec9[i] : fRec8[i]) : ((iSlow126) ? fRec7[i] : ((iSlow127) ? fRec6[i] : fRec5[i]))) : ((iSlow120) ? ((iSlow123) ? static_cast<float>(input5[i]) : ((iSlow124) ? static_cast<float>(input4[i]) : static_cast<float>(input3[i]))) : ((iSlow121) ? static_cast<float>(input2[i]) : ((iSlow122) ? static_cast<float>(input1[i]) : static_cast<float>(input0[i]))))) : 0.0f) + ((iSlow130) ? fSlow131 * ((iSlow133) ? ((iSlow139) ? ((iSlow142) ? fRec9[i] : fRec8[i]) : ((iSlow140) ? fRec7[i] : ((iSlow141) ? fRec6[i] : fRec5[i]))) : ((iSlow134) ? ((iSlow137) ? static_cast<float>(input5[i]) : ((iSlow138) ? static_cast<float>(input4[i]) : static_cast<float>(input3[i]))) : ((iSlow135) ? static_cast<float>(input2[i]) : ((iSlow136) ? static_cast<float>(input1[i]) : static_cast<float>(input0[i]))))) : 0.0f)));
			}
			/* Vectorizable loop 56 */
			/* Pre code */
			fYec3_idx = (fYec3_idx + fYec3_idx_save) & 4095;
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fYec3[(i + fYec3_idx) & 4095] = static_cast<float>(iVec1[i - 1]) * (fYec2[i] - fYec2[i - 1]) / fZec23[i];
			}
			/* Post code */
			fYec3_idx_save = vsize;
			/* Vectorizable loop 57 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec34[i] = static_cast<int>(fZec33[i]);
			}
			/* Vectorizable loop 58 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec35[i] = std::floor(fZec33[i]);
			}
			/* Vectorizable loop 59 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				output0[i] = static_cast<FAUSTFLOAT>(((iSlow86) ? 0.95f * (fZec31[i] * std::sin(fZec32[i] + 1.5707964f) / std::sqrt(GeometricOscillatorDsp_faustpower2_f(fZec31[i]) + GeometricOscillatorDsp_faustpower2_f(fRec15[(i + fRec15_idx) & 131071] * fZec30[i] + fRec16[(i + fRec16_idx) & 131071] * fZec29[i])) + ((iSlow144) ? 2.0f * fRec21[i] + -1.0f : ((iSlow145) ? fConst4 * (fYec3[(i + fYec3_idx) & 4095] - fYec3[(i + fYec3_idx - iZec34[i]) & 4095] * (fZec35[i] + (1.0f - fZec33[i])) - (fZec33[i] - fZec35[i]) * fYec3[(i + fYec3_idx - (iZec34[i] + 1)) & 4095]) : ftbl0GeometricOscillatorDspSIG0[std::max<int>(0, std::min<int>(static_cast<int>(65536.0f * fRec17[i]), 65535))])) * std::sin(fZec32[i]) + 4.656613e-10f * static_cast<float>(iRec22[i]) * std::min<float>(1.0f, std::max<float>(0.0f, fRec23[i] + ((iSlow147) ? fSlow148 * ((iSlow150) ? ((iSlow156) ? ((iSlow159) ? fRec9[i] : fRec8[i]) : ((iSlow157) ? fRec7[i] : ((iSlow158) ? fRec6[i] : fRec5[i]))) : ((iSlow151) ? ((iSlow154) ? static_cast<float>(input5[i]) : ((iSlow155) ? static_cast<float>(input4[i]) : static_cast<float>(input3[i]))) : ((iSlow152) ? static_cast<float>(input2[i]) : ((iSlow153) ? static_cast<float>(input1[i]) : static_cast<float>(input0[i]))))) : 0.0f) + ((iSlow161) ? fSlow162 * ((iSlow164) ? ((iSlow170) ? ((iSlow173) ? fRec9[i] : fRec8[i]) : ((iSlow171) ? fRec7[i] : ((iSlow172) ? fRec6[i] : fRec5[i]))) : ((iSlow165) ? ((iSlow168) ? static_cast<float>(input5[i]) : ((iSlow169) ? static_cast<float>(input4[i]) : static_cast<float>(input3[i]))) : ((iSlow166) ? static_cast<float>(input2[i]) : ((iSlow167) ? static_cast<float>(input1[i]) : static_cast<float>(input0[i]))))) : 0.0f)))) : 0.0f));
			}
		}
	}

};

#endif
