/* ------------------------------------------------------------
author: "Joshua Peschke"
name: "Modulators"
version: "1.0"
Code generated with Faust 2.85.9 (https://faust.grame.fr)
Compilation options: -lang cpp -fpga-mem-th 4 -light -ct 1 -cn ModulatorsDsp -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0 -vec -lv 0 -vs 8 -g
------------------------------------------------------------ */

#ifndef  __ModulatorsDsp_H__
#define  __ModulatorsDsp_H__

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <math.h>

#ifndef FAUSTCLASS 
#define FAUSTCLASS ModulatorsDsp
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

class ModulatorsDspSIG0 {
	
  private:
	
	int fSampleRate;
	float fConst3;
	float fConst4;
	int iVec3[2];
	int iRec6[2];
	float fRec5[2];
	
  public:
	
	int getNumInputsModulatorsDspSIG0() {
		return 0;
	}
	int getNumOutputsModulatorsDspSIG0() {
		return 1;
	}
	
	void instanceInitModulatorsDspSIG0(int sample_rate) {
		fSampleRate = sample_rate;
		fConst3 = std::exp(-(1e+03f / std::min<float>(1.92e+05f, std::max<float>(1.0f, static_cast<float>(fSampleRate)))));
		fConst4 = 1.0f - fConst3;
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l9 = 0; l9 < 2; l9 = l9 + 1) {
			iVec3[l9] = 0;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l10 = 0; l10 < 2; l10 = l10 + 1) {
			iRec6[l10] = 0;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l11 = 0; l11 < 2; l11 = l11 + 1) {
			fRec5[l11] = 0.0f;
		}
	}
	
	void fillModulatorsDspSIG0(int count, float* table) {
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int i1 = 0; i1 < count; i1 = i1 + 1) {
			iVec3[0] = 1;
			iRec6[0] = (iVec3[1] + iRec6[1]) % 1024;
			fRec5[0] = fConst4 * std::sin(0.0061359233f * static_cast<float>(iRec6[0])) + fConst3 * fRec5[1];
			table[i1] = fRec5[0];
			iVec3[1] = iVec3[0];
			iRec6[1] = iRec6[0];
			fRec5[1] = fRec5[0];
		}
	}

};

static ModulatorsDspSIG0* newModulatorsDspSIG0() { return (ModulatorsDspSIG0*)new ModulatorsDspSIG0(); }
static void deleteModulatorsDspSIG0(ModulatorsDspSIG0* dsp) { delete dsp; }

class ModulatorsDspSIG1 {
	
  private:
	
	int fSampleRate;
	float fConst5;
	float fConst6;
	int iRec8[2];
	float fRec7[2];
	
  public:
	
	int getNumInputsModulatorsDspSIG1() {
		return 0;
	}
	int getNumOutputsModulatorsDspSIG1() {
		return 1;
	}
	
	void instanceInitModulatorsDspSIG1(int sample_rate) {
		fSampleRate = sample_rate;
		fConst5 = std::exp(-(1e+03f / std::min<float>(1.92e+05f, std::max<float>(1.0f, static_cast<float>(fSampleRate)))));
		fConst6 = 2.0f * (1.0f - fConst5);
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l12 = 0; l12 < 2; l12 = l12 + 1) {
			iRec8[l12] = 0;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l13 = 0; l13 < 2; l13 = l13 + 1) {
			fRec7[l13] = 0.0f;
		}
	}
	
	void fillModulatorsDspSIG1(int count, float* table) {
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int i2 = 0; i2 < count; i2 = i2 + 1) {
			iRec8[0] = iRec8[1] + 1;
			fRec7[0] = fConst6 * (static_cast<float>((0.0009765625f * static_cast<float>(iRec8[1])) <= 0.5f) + -0.5f) + fConst5 * fRec7[1];
			table[i2] = fRec7[0];
			iRec8[1] = iRec8[0];
			fRec7[1] = fRec7[0];
		}
	}

};

static ModulatorsDspSIG1* newModulatorsDspSIG1() { return (ModulatorsDspSIG1*)new ModulatorsDspSIG1(); }
static void deleteModulatorsDspSIG1(ModulatorsDspSIG1* dsp) { delete dsp; }

class ModulatorsDspSIG2 {
	
  private:
	
	int fSampleRate;
	float fConst7;
	float fConst8;
	int iRec10[2];
	float fRec9[2];
	
  public:
	
	int getNumInputsModulatorsDspSIG2() {
		return 0;
	}
	int getNumOutputsModulatorsDspSIG2() {
		return 1;
	}
	
	void instanceInitModulatorsDspSIG2(int sample_rate) {
		fSampleRate = sample_rate;
		fConst7 = std::exp(-(1e+03f / std::min<float>(1.92e+05f, std::max<float>(1.0f, static_cast<float>(fSampleRate)))));
		fConst8 = 2.0f * (1.0f - fConst7);
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l14 = 0; l14 < 2; l14 = l14 + 1) {
			iRec10[l14] = 0;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l15 = 0; l15 < 2; l15 = l15 + 1) {
			fRec9[l15] = 0.0f;
		}
	}
	
	void fillModulatorsDspSIG2(int count, float* table) {
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int i3 = 0; i3 < count; i3 = i3 + 1) {
			iRec10[0] = iRec10[1] + 1;
			fRec9[0] = fConst8 * (0.0009765625f * static_cast<float>(iRec10[1]) + -0.5f) + fConst7 * fRec9[1];
			table[i3] = fRec9[0];
			iRec10[1] = iRec10[0];
			fRec9[1] = fRec9[0];
		}
	}

};

static ModulatorsDspSIG2* newModulatorsDspSIG2() { return (ModulatorsDspSIG2*)new ModulatorsDspSIG2(); }
static void deleteModulatorsDspSIG2(ModulatorsDspSIG2* dsp) { delete dsp; }

class ModulatorsDspSIG3 {
	
  private:
	
	int fSampleRate;
	float fConst9;
	float fConst10;
	int iRec12[2];
	float fRec11[2];
	
  public:
	
	int getNumInputsModulatorsDspSIG3() {
		return 0;
	}
	int getNumOutputsModulatorsDspSIG3() {
		return 1;
	}
	
	void instanceInitModulatorsDspSIG3(int sample_rate) {
		fSampleRate = sample_rate;
		fConst9 = std::exp(-(1e+03f / std::min<float>(1.92e+05f, std::max<float>(1.0f, static_cast<float>(fSampleRate)))));
		fConst10 = 2.0f * (1.0f - fConst9);
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l16 = 0; l16 < 2; l16 = l16 + 1) {
			iRec12[l16] = 0;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l17 = 0; l17 < 2; l17 = l17 + 1) {
			fRec11[l17] = 0.0f;
		}
	}
	
	void fillModulatorsDspSIG3(int count, float* table) {
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int i4 = 0; i4 < count; i4 = i4 + 1) {
			iRec12[0] = iRec12[1] + 1;
			fRec11[0] = fConst9 * fRec11[1] - fConst10 * (0.0009765625f * static_cast<float>(iRec12[1]) + -0.5f);
			table[i4] = fRec11[0];
			iRec12[1] = iRec12[0];
			fRec11[1] = fRec11[0];
		}
	}

};

static ModulatorsDspSIG3* newModulatorsDspSIG3() { return (ModulatorsDspSIG3*)new ModulatorsDspSIG3(); }
static void deleteModulatorsDspSIG3(ModulatorsDspSIG3* dsp) { delete dsp; }

static float ftbl0ModulatorsDspSIG0[1024];
static float ftbl1ModulatorsDspSIG1[1024];
static float ftbl2ModulatorsDspSIG2[1024];
static float ftbl3ModulatorsDspSIG3[1024];

class ModulatorsDsp : public dsp {
	
 private:
	
	FAUSTFLOAT fEntry0;
	float fVec0_perm[4];
	FAUSTFLOAT fEntry1;
	float fVec1_perm[4];
	int iVec2_perm[4];
	int iRec1_perm[4];
	FAUSTFLOAT fHslider0;
	int fSampleRate;
	float fConst0;
	float fConst1;
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fHslider2;
	float fConst2;
	FAUSTFLOAT fHslider3;
	FAUSTFLOAT fHslider4;
	float fRec0_perm[4];
	FAUSTFLOAT fEntry2;
	FAUSTFLOAT fHslider5;
	float fYec0_perm[4];
	FAUSTFLOAT fHbargraph0;
	FAUSTFLOAT fHslider6;
	FAUSTFLOAT fHslider7;
	FAUSTFLOAT fHslider8;
	FAUSTFLOAT fHslider9;
	FAUSTFLOAT fHslider10;
	float fRec2_perm[4];
	FAUSTFLOAT fHslider11;
	FAUSTFLOAT fHslider12;
	FAUSTFLOAT fHslider13;
	FAUSTFLOAT fHslider14;
	FAUSTFLOAT fEntry3;
	float fRec3_perm[4];
	FAUSTFLOAT fHslider15;
	float fRec4_perm[4];
	FAUSTFLOAT fHslider16;
	FAUSTFLOAT fHslider17;
	FAUSTFLOAT fHslider18;
	FAUSTFLOAT fHslider19;
	float fConst11;
	FAUSTFLOAT fHslider20;
	FAUSTFLOAT fHslider21;
	FAUSTFLOAT fHslider22;
	FAUSTFLOAT fHslider23;
	FAUSTFLOAT fHslider24;
	float fRec13_perm[4];
	FAUSTFLOAT fHslider25;
	FAUSTFLOAT fHslider26;
	FAUSTFLOAT fHslider27;
	FAUSTFLOAT fHslider28;
	float fRec14_perm[4];
	FAUSTFLOAT fHslider29;
	float fRec15_perm[4];
	FAUSTFLOAT fHslider30;
	FAUSTFLOAT fHslider31;
	FAUSTFLOAT fHslider32;
	FAUSTFLOAT fHslider33;
	FAUSTFLOAT fHslider34;
	FAUSTFLOAT fHslider35;
	FAUSTFLOAT fHslider36;
	FAUSTFLOAT fHslider37;
	FAUSTFLOAT fHslider38;
	float fRec16_perm[4];
	FAUSTFLOAT fHslider39;
	FAUSTFLOAT fHslider40;
	FAUSTFLOAT fHslider41;
	FAUSTFLOAT fHslider42;
	float fRec17_perm[4];
	FAUSTFLOAT fHslider43;
	float fRec18_perm[4];
	FAUSTFLOAT fHslider44;
	FAUSTFLOAT fHslider45;
	FAUSTFLOAT fHslider46;
	FAUSTFLOAT fHslider47;
	FAUSTFLOAT fHslider48;
	FAUSTFLOAT fHslider49;
	FAUSTFLOAT fHslider50;
	FAUSTFLOAT fHslider51;
	FAUSTFLOAT fHslider52;
	float fRec19_perm[4];
	FAUSTFLOAT fHslider53;
	FAUSTFLOAT fHslider54;
	FAUSTFLOAT fHslider55;
	FAUSTFLOAT fHslider56;
	float fRec20_perm[4];
	FAUSTFLOAT fHslider57;
	float fRec21_perm[4];
	FAUSTFLOAT fHslider58;
	FAUSTFLOAT fHslider59;
	FAUSTFLOAT fHslider60;
	FAUSTFLOAT fHslider61;
	FAUSTFLOAT fHslider62;
	FAUSTFLOAT fHslider63;
	FAUSTFLOAT fHslider64;
	FAUSTFLOAT fHslider65;
	FAUSTFLOAT fHslider66;
	float fRec22_perm[4];
	FAUSTFLOAT fHslider67;
	float fYec1_perm[4];
	FAUSTFLOAT fHbargraph1;
	
 public:
	ModulatorsDsp() {
	}
	
	ModulatorsDsp(const ModulatorsDsp&) = default;
	
	virtual ~ModulatorsDsp() = default;
	
	ModulatorsDsp& operator=(const ModulatorsDsp&) = default;
	
	void metadata(Meta* m) { 
		m->declare("author", "Joshua Peschke");
		m->declare("basics.lib/name", "Faust Basic Element Library");
		m->declare("basics.lib/version", "1.22.0");
		m->declare("compile_options", "-lang cpp -fpga-mem-th 4 -light -ct 1 -cn ModulatorsDsp -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0 -vec -lv 0 -vs 8 -g");
		m->declare("description", "Stack of N Modulators, switchable between ADSR and LFO");
		m->declare("filename", "Modulators.dsp");
		m->declare("maths.lib/author", "GRAME");
		m->declare("maths.lib/copyright", "GRAME");
		m->declare("maths.lib/license", "LGPL with exception");
		m->declare("maths.lib/name", "Faust Math Library");
		m->declare("maths.lib/version", "2.9.0");
		m->declare("name", "Modulators");
		m->declare("oscillators.lib/hs_phasor:author", "Mike Olsen, revised by Stéphane Letz");
		m->declare("oscillators.lib/name", "Faust Oscillator Library");
		m->declare("oscillators.lib/version", "1.7.0");
		m->declare("platform.lib/name", "Generic Platform Library");
		m->declare("platform.lib/version", "1.3.0");
		m->declare("signals.lib/name", "Faust Routing Library");
		m->declare("signals.lib/version", "1.6.0");
		m->declare("version", "1.0");
	}

	virtual int getNumInputs() {
		return 0;
	}
	virtual int getNumOutputs() {
		return 6;
	}
	
	static void classInit(int sample_rate) {
		ModulatorsDspSIG0* sig0 = newModulatorsDspSIG0();
		sig0->instanceInitModulatorsDspSIG0(sample_rate);
		sig0->fillModulatorsDspSIG0(1024, ftbl0ModulatorsDspSIG0);
		ModulatorsDspSIG1* sig1 = newModulatorsDspSIG1();
		sig1->instanceInitModulatorsDspSIG1(sample_rate);
		sig1->fillModulatorsDspSIG1(1024, ftbl1ModulatorsDspSIG1);
		ModulatorsDspSIG2* sig2 = newModulatorsDspSIG2();
		sig2->instanceInitModulatorsDspSIG2(sample_rate);
		sig2->fillModulatorsDspSIG2(1024, ftbl2ModulatorsDspSIG2);
		ModulatorsDspSIG3* sig3 = newModulatorsDspSIG3();
		sig3->instanceInitModulatorsDspSIG3(sample_rate);
		sig3->fillModulatorsDspSIG3(1024, ftbl3ModulatorsDspSIG3);
		deleteModulatorsDspSIG0(sig0);
		deleteModulatorsDspSIG1(sig1);
		deleteModulatorsDspSIG2(sig2);
		deleteModulatorsDspSIG3(sig3);
	}
	
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<float>(1.92e+05f, std::max<float>(1.0f, static_cast<float>(fSampleRate)));
		fConst1 = 0.001f * fConst0;
		fConst2 = 1.0f / fConst0;
		fConst11 = 1e+03f / fConst0;
	}
	
	virtual void instanceResetUserInterface() {
		fEntry0 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry1 = static_cast<FAUSTFLOAT>(64.0f);
		fHslider0 = static_cast<FAUSTFLOAT>(5e+01f);
		fHslider1 = static_cast<FAUSTFLOAT>(2e+01f);
		fHslider2 = static_cast<FAUSTFLOAT>(5e+01f);
		fHslider3 = static_cast<FAUSTFLOAT>(0.5f);
		fHslider4 = static_cast<FAUSTFLOAT>(1.0f);
		fEntry2 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider5 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider6 = static_cast<FAUSTFLOAT>(5e+01f);
		fHslider7 = static_cast<FAUSTFLOAT>(2e+01f);
		fHslider8 = static_cast<FAUSTFLOAT>(5e+01f);
		fHslider9 = static_cast<FAUSTFLOAT>(0.5f);
		fHslider10 = static_cast<FAUSTFLOAT>(1.0f);
		fHslider11 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider12 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider13 = static_cast<FAUSTFLOAT>(0.5f);
		fHslider14 = static_cast<FAUSTFLOAT>(1.0f);
		fEntry3 = static_cast<FAUSTFLOAT>(1.2e+02f);
		fHslider15 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider16 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider17 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider18 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider19 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider20 = static_cast<FAUSTFLOAT>(5e+01f);
		fHslider21 = static_cast<FAUSTFLOAT>(2e+01f);
		fHslider22 = static_cast<FAUSTFLOAT>(5e+01f);
		fHslider23 = static_cast<FAUSTFLOAT>(0.5f);
		fHslider24 = static_cast<FAUSTFLOAT>(1.0f);
		fHslider25 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider26 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider27 = static_cast<FAUSTFLOAT>(0.5f);
		fHslider28 = static_cast<FAUSTFLOAT>(1.0f);
		fHslider29 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider30 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider31 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider32 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider33 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider34 = static_cast<FAUSTFLOAT>(5e+01f);
		fHslider35 = static_cast<FAUSTFLOAT>(2e+01f);
		fHslider36 = static_cast<FAUSTFLOAT>(5e+01f);
		fHslider37 = static_cast<FAUSTFLOAT>(0.5f);
		fHslider38 = static_cast<FAUSTFLOAT>(1.0f);
		fHslider39 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider40 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider41 = static_cast<FAUSTFLOAT>(0.5f);
		fHslider42 = static_cast<FAUSTFLOAT>(1.0f);
		fHslider43 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider44 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider45 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider46 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider47 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider48 = static_cast<FAUSTFLOAT>(5e+01f);
		fHslider49 = static_cast<FAUSTFLOAT>(2e+01f);
		fHslider50 = static_cast<FAUSTFLOAT>(5e+01f);
		fHslider51 = static_cast<FAUSTFLOAT>(0.5f);
		fHslider52 = static_cast<FAUSTFLOAT>(1.0f);
		fHslider53 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider54 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider55 = static_cast<FAUSTFLOAT>(0.5f);
		fHslider56 = static_cast<FAUSTFLOAT>(1.0f);
		fHslider57 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider58 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider59 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider60 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider61 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider62 = static_cast<FAUSTFLOAT>(5e+01f);
		fHslider63 = static_cast<FAUSTFLOAT>(2e+01f);
		fHslider64 = static_cast<FAUSTFLOAT>(5e+01f);
		fHslider65 = static_cast<FAUSTFLOAT>(0.5f);
		fHslider66 = static_cast<FAUSTFLOAT>(1.0f);
		fHslider67 = static_cast<FAUSTFLOAT>(0.0f);
	}
	
	virtual void instanceClear() {
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l0 = 0; l0 < 4; l0 = l0 + 1) {
			fVec0_perm[l0] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l1 = 0; l1 < 4; l1 = l1 + 1) {
			fVec1_perm[l1] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l2 = 0; l2 < 4; l2 = l2 + 1) {
			iVec2_perm[l2] = 0;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l3 = 0; l3 < 4; l3 = l3 + 1) {
			iRec1_perm[l3] = 0;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l4 = 0; l4 < 4; l4 = l4 + 1) {
			fRec0_perm[l4] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l5 = 0; l5 < 4; l5 = l5 + 1) {
			fYec0_perm[l5] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l6 = 0; l6 < 4; l6 = l6 + 1) {
			fRec2_perm[l6] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l7 = 0; l7 < 4; l7 = l7 + 1) {
			fRec3_perm[l7] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l8 = 0; l8 < 4; l8 = l8 + 1) {
			fRec4_perm[l8] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l18 = 0; l18 < 4; l18 = l18 + 1) {
			fRec13_perm[l18] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l19 = 0; l19 < 4; l19 = l19 + 1) {
			fRec14_perm[l19] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l20 = 0; l20 < 4; l20 = l20 + 1) {
			fRec15_perm[l20] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l21 = 0; l21 < 4; l21 = l21 + 1) {
			fRec16_perm[l21] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l22 = 0; l22 < 4; l22 = l22 + 1) {
			fRec17_perm[l22] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l23 = 0; l23 < 4; l23 = l23 + 1) {
			fRec18_perm[l23] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l24 = 0; l24 < 4; l24 = l24 + 1) {
			fRec19_perm[l24] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l25 = 0; l25 < 4; l25 = l25 + 1) {
			fRec20_perm[l25] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l26 = 0; l26 < 4; l26 = l26 + 1) {
			fRec21_perm[l26] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l27 = 0; l27 < 4; l27 = l27 + 1) {
			fRec22_perm[l27] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l28 = 0; l28 < 4; l28 = l28 + 1) {
			fYec1_perm[l28] = 0.0f;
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
	
	virtual ModulatorsDsp* clone() {
		return new ModulatorsDsp(*this);
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("Modulators");
		ui_interface->addNumEntry("bpm", &fEntry3, FAUSTFLOAT(1.2e+02f), FAUSTFLOAT(5e+01f), FAUSTFLOAT(3e+02f), FAUSTFLOAT(0.01f));
		ui_interface->addNumEntry("gate", &fEntry0, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fHslider1, "conversion", "time");
		ui_interface->declare(&fHslider1, "mapping", "skew3");
		ui_interface->addHorizontalSlider("modulator1/adsr/attack", &fHslider1, FAUSTFLOAT(2e+01f), FAUSTFLOAT(5.0f), FAUSTFLOAT(8e+03f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fHslider4, "conversion", "percent");
		ui_interface->addHorizontalSlider("modulator1/adsr/attacklevel", &fHslider4, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fHslider2, "conversion", "time");
		ui_interface->declare(&fHslider2, "mapping", "skew3");
		ui_interface->addHorizontalSlider("modulator1/adsr/decay", &fHslider2, FAUSTFLOAT(5e+01f), FAUSTFLOAT(5.0f), FAUSTFLOAT(8e+03f), FAUSTFLOAT(0.0f));
		ui_interface->addHorizontalBargraph("modulator1/adsr/done", &fHbargraph0, FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider0, "conversion", "time");
		ui_interface->declare(&fHslider0, "mapping", "skew3");
		ui_interface->addHorizontalSlider("modulator1/adsr/release", &fHslider0, FAUSTFLOAT(5e+01f), FAUSTFLOAT(5.0f), FAUSTFLOAT(8e+03f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fHslider3, "conversion", "percent");
		ui_interface->addHorizontalSlider("modulator1/adsr/sustain", &fHslider3, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fHslider5, "conversion", "percent");
		ui_interface->addHorizontalSlider("modulator1/adsr/velocity", &fHslider5, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fHslider7, "conversion", "time");
		ui_interface->declare(&fHslider7, "mapping", "skew3");
		ui_interface->addHorizontalSlider("modulator2/adsr/attack", &fHslider7, FAUSTFLOAT(2e+01f), FAUSTFLOAT(5.0f), FAUSTFLOAT(8e+03f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fHslider10, "conversion", "percent");
		ui_interface->addHorizontalSlider("modulator2/adsr/attacklevel", &fHslider10, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fHslider8, "conversion", "time");
		ui_interface->declare(&fHslider8, "mapping", "skew3");
		ui_interface->addHorizontalSlider("modulator2/adsr/decay", &fHslider8, FAUSTFLOAT(5e+01f), FAUSTFLOAT(5.0f), FAUSTFLOAT(8e+03f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fHslider6, "conversion", "time");
		ui_interface->declare(&fHslider6, "mapping", "skew3");
		ui_interface->addHorizontalSlider("modulator2/adsr/release", &fHslider6, FAUSTFLOAT(5e+01f), FAUSTFLOAT(5.0f), FAUSTFLOAT(8e+03f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fHslider9, "conversion", "percent");
		ui_interface->addHorizontalSlider("modulator2/adsr/sustain", &fHslider9, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fHslider17, "conversion", "percent");
		ui_interface->addHorizontalSlider("modulator2/adsr/velocity", &fHslider17, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fHslider15, "conversion", "time");
		ui_interface->addHorizontalSlider("modulator2/lfo/delay", &fHslider15, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+03f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fHslider13, "conversion", "freq");
		ui_interface->declare(&fHslider13, "mapping", "log");
		ui_interface->addHorizontalSlider("modulator2/lfo/freq", &fHslider13, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.1f), FAUSTFLOAT(3e+01f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fHslider14, "conversion", "synceddelay");
		ui_interface->declare(&fHslider14, "mapping", "stepped");
		ui_interface->addHorizontalSlider("modulator2/lfo/freqsynced", &fHslider14, FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider19, "conversion", "percent");
		ui_interface->addHorizontalSlider("modulator2/lfo/phase", &fHslider19, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addHorizontalSlider("modulator2/lfo/retrigger", &fHslider11, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("modulator2/lfo/sync", &fHslider12, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("modulator2/lfo/wave", &fHslider18, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("modulator2/type", &fHslider16, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider21, "conversion", "time");
		ui_interface->declare(&fHslider21, "mapping", "skew3");
		ui_interface->addHorizontalSlider("modulator3/adsr/attack", &fHslider21, FAUSTFLOAT(2e+01f), FAUSTFLOAT(5.0f), FAUSTFLOAT(8e+03f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fHslider24, "conversion", "percent");
		ui_interface->addHorizontalSlider("modulator3/adsr/attacklevel", &fHslider24, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fHslider22, "conversion", "time");
		ui_interface->declare(&fHslider22, "mapping", "skew3");
		ui_interface->addHorizontalSlider("modulator3/adsr/decay", &fHslider22, FAUSTFLOAT(5e+01f), FAUSTFLOAT(5.0f), FAUSTFLOAT(8e+03f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fHslider20, "conversion", "time");
		ui_interface->declare(&fHslider20, "mapping", "skew3");
		ui_interface->addHorizontalSlider("modulator3/adsr/release", &fHslider20, FAUSTFLOAT(5e+01f), FAUSTFLOAT(5.0f), FAUSTFLOAT(8e+03f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fHslider23, "conversion", "percent");
		ui_interface->addHorizontalSlider("modulator3/adsr/sustain", &fHslider23, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fHslider31, "conversion", "percent");
		ui_interface->addHorizontalSlider("modulator3/adsr/velocity", &fHslider31, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fHslider29, "conversion", "time");
		ui_interface->addHorizontalSlider("modulator3/lfo/delay", &fHslider29, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+03f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fHslider27, "conversion", "freq");
		ui_interface->declare(&fHslider27, "mapping", "log");
		ui_interface->addHorizontalSlider("modulator3/lfo/freq", &fHslider27, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.1f), FAUSTFLOAT(3e+01f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fHslider28, "conversion", "synceddelay");
		ui_interface->declare(&fHslider28, "mapping", "stepped");
		ui_interface->addHorizontalSlider("modulator3/lfo/freqsynced", &fHslider28, FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider33, "conversion", "percent");
		ui_interface->addHorizontalSlider("modulator3/lfo/phase", &fHslider33, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addHorizontalSlider("modulator3/lfo/retrigger", &fHslider25, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("modulator3/lfo/sync", &fHslider26, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("modulator3/lfo/wave", &fHslider32, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("modulator3/type", &fHslider30, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider35, "conversion", "time");
		ui_interface->declare(&fHslider35, "mapping", "skew3");
		ui_interface->addHorizontalSlider("modulator4/adsr/attack", &fHslider35, FAUSTFLOAT(2e+01f), FAUSTFLOAT(5.0f), FAUSTFLOAT(8e+03f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fHslider38, "conversion", "percent");
		ui_interface->addHorizontalSlider("modulator4/adsr/attacklevel", &fHslider38, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fHslider36, "conversion", "time");
		ui_interface->declare(&fHslider36, "mapping", "skew3");
		ui_interface->addHorizontalSlider("modulator4/adsr/decay", &fHslider36, FAUSTFLOAT(5e+01f), FAUSTFLOAT(5.0f), FAUSTFLOAT(8e+03f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fHslider34, "conversion", "time");
		ui_interface->declare(&fHslider34, "mapping", "skew3");
		ui_interface->addHorizontalSlider("modulator4/adsr/release", &fHslider34, FAUSTFLOAT(5e+01f), FAUSTFLOAT(5.0f), FAUSTFLOAT(8e+03f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fHslider37, "conversion", "percent");
		ui_interface->addHorizontalSlider("modulator4/adsr/sustain", &fHslider37, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fHslider45, "conversion", "percent");
		ui_interface->addHorizontalSlider("modulator4/adsr/velocity", &fHslider45, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fHslider43, "conversion", "time");
		ui_interface->addHorizontalSlider("modulator4/lfo/delay", &fHslider43, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+03f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fHslider41, "conversion", "freq");
		ui_interface->declare(&fHslider41, "mapping", "log");
		ui_interface->addHorizontalSlider("modulator4/lfo/freq", &fHslider41, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.1f), FAUSTFLOAT(3e+01f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fHslider42, "conversion", "synceddelay");
		ui_interface->declare(&fHslider42, "mapping", "stepped");
		ui_interface->addHorizontalSlider("modulator4/lfo/freqsynced", &fHslider42, FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider47, "conversion", "percent");
		ui_interface->addHorizontalSlider("modulator4/lfo/phase", &fHslider47, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addHorizontalSlider("modulator4/lfo/retrigger", &fHslider39, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("modulator4/lfo/sync", &fHslider40, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("modulator4/lfo/wave", &fHslider46, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("modulator4/type", &fHslider44, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider49, "conversion", "time");
		ui_interface->declare(&fHslider49, "mapping", "skew3");
		ui_interface->addHorizontalSlider("modulator5/adsr/attack", &fHslider49, FAUSTFLOAT(2e+01f), FAUSTFLOAT(5.0f), FAUSTFLOAT(8e+03f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fHslider52, "conversion", "percent");
		ui_interface->addHorizontalSlider("modulator5/adsr/attacklevel", &fHslider52, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fHslider50, "conversion", "time");
		ui_interface->declare(&fHslider50, "mapping", "skew3");
		ui_interface->addHorizontalSlider("modulator5/adsr/decay", &fHslider50, FAUSTFLOAT(5e+01f), FAUSTFLOAT(5.0f), FAUSTFLOAT(8e+03f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fHslider48, "conversion", "time");
		ui_interface->declare(&fHslider48, "mapping", "skew3");
		ui_interface->addHorizontalSlider("modulator5/adsr/release", &fHslider48, FAUSTFLOAT(5e+01f), FAUSTFLOAT(5.0f), FAUSTFLOAT(8e+03f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fHslider51, "conversion", "percent");
		ui_interface->addHorizontalSlider("modulator5/adsr/sustain", &fHslider51, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fHslider59, "conversion", "percent");
		ui_interface->addHorizontalSlider("modulator5/adsr/velocity", &fHslider59, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fHslider57, "conversion", "time");
		ui_interface->addHorizontalSlider("modulator5/lfo/delay", &fHslider57, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1e+03f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fHslider55, "conversion", "freq");
		ui_interface->declare(&fHslider55, "mapping", "log");
		ui_interface->addHorizontalSlider("modulator5/lfo/freq", &fHslider55, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.1f), FAUSTFLOAT(3e+01f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fHslider56, "conversion", "synceddelay");
		ui_interface->declare(&fHslider56, "mapping", "stepped");
		ui_interface->addHorizontalSlider("modulator5/lfo/freqsynced", &fHslider56, FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(8.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider61, "conversion", "percent");
		ui_interface->addHorizontalSlider("modulator5/lfo/phase", &fHslider61, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addHorizontalSlider("modulator5/lfo/retrigger", &fHslider53, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("modulator5/lfo/sync", &fHslider54, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("modulator5/lfo/wave", &fHslider60, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(3.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("modulator5/type", &fHslider58, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider63, "conversion", "time");
		ui_interface->declare(&fHslider63, "mapping", "skew3");
		ui_interface->addHorizontalSlider("modulator6/adsr/attack", &fHslider63, FAUSTFLOAT(2e+01f), FAUSTFLOAT(5.0f), FAUSTFLOAT(8e+03f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fHslider66, "conversion", "percent");
		ui_interface->addHorizontalSlider("modulator6/adsr/attacklevel", &fHslider66, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fHslider64, "conversion", "time");
		ui_interface->declare(&fHslider64, "mapping", "skew3");
		ui_interface->addHorizontalSlider("modulator6/adsr/decay", &fHslider64, FAUSTFLOAT(5e+01f), FAUSTFLOAT(5.0f), FAUSTFLOAT(8e+03f), FAUSTFLOAT(0.0f));
		ui_interface->addHorizontalBargraph("modulator6/adsr/done", &fHbargraph1, FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f));
		ui_interface->declare(&fHslider62, "conversion", "time");
		ui_interface->declare(&fHslider62, "mapping", "skew3");
		ui_interface->addHorizontalSlider("modulator6/adsr/release", &fHslider62, FAUSTFLOAT(5e+01f), FAUSTFLOAT(5.0f), FAUSTFLOAT(8e+03f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fHslider65, "conversion", "percent");
		ui_interface->addHorizontalSlider("modulator6/adsr/sustain", &fHslider65, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->declare(&fHslider67, "conversion", "percent");
		ui_interface->addHorizontalSlider("modulator6/adsr/velocity", &fHslider67, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addNumEntry("noteNumber", &fEntry1, FAUSTFLOAT(64.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(127.0f), FAUSTFLOAT(1.0f));
		ui_interface->addNumEntry("noteOnVelocity", &fEntry2, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* output0_ptr = outputs[0];
		FAUSTFLOAT* output1_ptr = outputs[1];
		FAUSTFLOAT* output2_ptr = outputs[2];
		FAUSTFLOAT* output3_ptr = outputs[3];
		FAUSTFLOAT* output4_ptr = outputs[4];
		FAUSTFLOAT* output5_ptr = outputs[5];
		float fSlow0 = static_cast<float>(fEntry0);
		float fVec0_tmp[12];
		float* fVec0 = &fVec0_tmp[4];
		int iSlow1 = fSlow0 > 0.0f;
		float fSlow2 = static_cast<float>(fEntry1);
		float fVec1_tmp[12];
		float* fVec1 = &fVec1_tmp[4];
		int iZec0[8];
		int iVec2_tmp[12];
		int* iVec2 = &iVec2_tmp[4];
		int iRec1_tmp[12];
		int* iRec1 = &iRec1_tmp[4];
		int iZec1[8];
		float fSlow3 = static_cast<float>(fHslider0);
		float fSlow4 = static_cast<float>(fHslider1);
		int iSlow5 = static_cast<int>(fConst1 * fSlow4);
		int iZec2[8];
		float fSlow6 = static_cast<float>(fHslider2);
		float fZec3[8];
		int iZec4[8];
		float fZec5[8];
		float fSlow7 = static_cast<float>(fHslider3);
		float fZec6[8];
		float fSlow8 = static_cast<float>(fHslider4);
		float fRec0_tmp[12];
		float* fRec0 = &fRec0_tmp[4];
		int iSlow9 = static_cast<int>(1.0f - fSlow0);
		float fSlow10 = static_cast<float>(fEntry2);
		float fSlow11 = static_cast<float>(fHslider5);
		float fSlow12 = fSlow10 * fSlow11 + (1.0f - fSlow11);
		float fYec0_tmp[12];
		float* fYec0 = &fYec0_tmp[4];
		float fSlow13 = static_cast<float>(fHslider6);
		float fSlow14 = static_cast<float>(fHslider7);
		int iSlow15 = static_cast<int>(fConst1 * fSlow14);
		int iZec7[8];
		float fSlow16 = static_cast<float>(fHslider8);
		float fZec8[8];
		int iZec9[8];
		float fZec10[8];
		float fSlow17 = static_cast<float>(fHslider9);
		float fSlow18 = static_cast<float>(fHslider10);
		float fRec2_tmp[12];
		float* fRec2 = &fRec2_tmp[4];
		int iZec11[8];
		int iSlow19 = static_cast<int>(static_cast<float>(fHslider11));
		float fZec12[8];
		float fZec13[8];
		int iZec14[8];
		int iSlow20 = static_cast<int>(static_cast<float>(fHslider14));
		float fSlow21 = static_cast<float>(fEntry3);
		float fSlow22 = 1.2e+02f / fSlow21;
		float fSlow23 = 2.4e+02f / fSlow21;
		float fSlow24 = fConst2 * ((static_cast<int>(static_cast<float>(fHslider12))) ? 1.0f / ((iSlow20 == 8) ? fSlow23 : ((iSlow20 == 7) ? fSlow22 : 15.0f * (static_cast<float>(std::max<int>(1, iSlow20)) / fSlow21))) : static_cast<float>(fHslider13));
		float fZec15[8];
		float fRec3_tmp[12];
		float* fRec3 = &fRec3_tmp[4];
		int iZec16[8];
		float fSlow25 = static_cast<float>(fHslider15);
		float fSlow26 = fConst1 * fSlow25;
		float fRec4_tmp[12];
		float* fRec4 = &fRec4_tmp[4];
		int iSlow27 = static_cast<int>(static_cast<float>(fHslider16));
		float fSlow28 = static_cast<float>(fHslider17);
		float fSlow29 = fSlow10 * fSlow28 + (1.0f - fSlow28);
		int iSlow30 = static_cast<int>(static_cast<float>(fHslider18));
		int iSlow31 = iSlow30 >= 2;
		int iSlow32 = iSlow30 >= 1;
		float fSlow33 = static_cast<float>(fHslider19);
		int iZec17[8];
		int iSlow34 = iSlow30 >= 3;
		float fSlow35 = fConst11 / fSlow25;
		float fSlow36 = static_cast<float>(fHslider20);
		float fSlow37 = static_cast<float>(fHslider21);
		int iSlow38 = static_cast<int>(fConst1 * fSlow37);
		int iZec18[8];
		float fSlow39 = static_cast<float>(fHslider22);
		float fZec19[8];
		int iZec20[8];
		float fZec21[8];
		float fSlow40 = static_cast<float>(fHslider23);
		float fSlow41 = static_cast<float>(fHslider24);
		float fRec13_tmp[12];
		float* fRec13 = &fRec13_tmp[4];
		int iSlow42 = static_cast<int>(static_cast<float>(fHslider25));
		int iSlow43 = static_cast<int>(static_cast<float>(fHslider28));
		float fSlow44 = fConst2 * ((static_cast<int>(static_cast<float>(fHslider26))) ? 1.0f / ((iSlow43 == 8) ? fSlow23 : ((iSlow43 == 7) ? fSlow22 : 15.0f * (static_cast<float>(std::max<int>(1, iSlow43)) / fSlow21))) : static_cast<float>(fHslider27));
		float fZec22[8];
		float fRec14_tmp[12];
		float* fRec14 = &fRec14_tmp[4];
		float fSlow45 = static_cast<float>(fHslider29);
		float fSlow46 = fConst1 * fSlow45;
		float fRec15_tmp[12];
		float* fRec15 = &fRec15_tmp[4];
		int iSlow47 = static_cast<int>(static_cast<float>(fHslider30));
		float fSlow48 = static_cast<float>(fHslider31);
		float fSlow49 = fSlow10 * fSlow48 + (1.0f - fSlow48);
		int iSlow50 = static_cast<int>(static_cast<float>(fHslider32));
		int iSlow51 = iSlow50 >= 2;
		int iSlow52 = iSlow50 >= 1;
		float fSlow53 = static_cast<float>(fHslider33);
		int iZec23[8];
		int iSlow54 = iSlow50 >= 3;
		float fSlow55 = fConst11 / fSlow45;
		float fSlow56 = static_cast<float>(fHslider34);
		float fSlow57 = static_cast<float>(fHslider35);
		int iSlow58 = static_cast<int>(fConst1 * fSlow57);
		int iZec24[8];
		float fSlow59 = static_cast<float>(fHslider36);
		float fZec25[8];
		int iZec26[8];
		float fZec27[8];
		float fSlow60 = static_cast<float>(fHslider37);
		float fSlow61 = static_cast<float>(fHslider38);
		float fRec16_tmp[12];
		float* fRec16 = &fRec16_tmp[4];
		int iSlow62 = static_cast<int>(static_cast<float>(fHslider39));
		int iSlow63 = static_cast<int>(static_cast<float>(fHslider42));
		float fSlow64 = fConst2 * ((static_cast<int>(static_cast<float>(fHslider40))) ? 1.0f / ((iSlow63 == 8) ? fSlow23 : ((iSlow63 == 7) ? fSlow22 : 15.0f * (static_cast<float>(std::max<int>(1, iSlow63)) / fSlow21))) : static_cast<float>(fHslider41));
		float fZec28[8];
		float fRec17_tmp[12];
		float* fRec17 = &fRec17_tmp[4];
		float fSlow65 = static_cast<float>(fHslider43);
		float fSlow66 = fConst1 * fSlow65;
		float fRec18_tmp[12];
		float* fRec18 = &fRec18_tmp[4];
		int iSlow67 = static_cast<int>(static_cast<float>(fHslider44));
		float fSlow68 = static_cast<float>(fHslider45);
		float fSlow69 = fSlow10 * fSlow68 + (1.0f - fSlow68);
		int iSlow70 = static_cast<int>(static_cast<float>(fHslider46));
		int iSlow71 = iSlow70 >= 2;
		int iSlow72 = iSlow70 >= 1;
		float fSlow73 = static_cast<float>(fHslider47);
		int iZec29[8];
		int iSlow74 = iSlow70 >= 3;
		float fSlow75 = fConst11 / fSlow65;
		float fSlow76 = static_cast<float>(fHslider48);
		float fSlow77 = static_cast<float>(fHslider49);
		int iSlow78 = static_cast<int>(fConst1 * fSlow77);
		int iZec30[8];
		float fSlow79 = static_cast<float>(fHslider50);
		float fZec31[8];
		int iZec32[8];
		float fZec33[8];
		float fSlow80 = static_cast<float>(fHslider51);
		float fSlow81 = static_cast<float>(fHslider52);
		float fRec19_tmp[12];
		float* fRec19 = &fRec19_tmp[4];
		int iSlow82 = static_cast<int>(static_cast<float>(fHslider53));
		int iSlow83 = static_cast<int>(static_cast<float>(fHslider56));
		float fSlow84 = fConst2 * ((static_cast<int>(static_cast<float>(fHslider54))) ? 1.0f / ((iSlow83 == 8) ? fSlow23 : ((iSlow83 == 7) ? fSlow22 : 15.0f * (static_cast<float>(std::max<int>(1, iSlow83)) / fSlow21))) : static_cast<float>(fHslider55));
		float fZec34[8];
		float fRec20_tmp[12];
		float* fRec20 = &fRec20_tmp[4];
		float fSlow85 = static_cast<float>(fHslider57);
		float fSlow86 = fConst1 * fSlow85;
		float fRec21_tmp[12];
		float* fRec21 = &fRec21_tmp[4];
		int iSlow87 = static_cast<int>(static_cast<float>(fHslider58));
		float fSlow88 = static_cast<float>(fHslider59);
		float fSlow89 = fSlow10 * fSlow88 + (1.0f - fSlow88);
		int iSlow90 = static_cast<int>(static_cast<float>(fHslider60));
		int iSlow91 = iSlow90 >= 2;
		int iSlow92 = iSlow90 >= 1;
		float fSlow93 = static_cast<float>(fHslider61);
		int iZec35[8];
		int iSlow94 = iSlow90 >= 3;
		float fSlow95 = fConst11 / fSlow85;
		float fSlow96 = static_cast<float>(fHslider62);
		float fSlow97 = static_cast<float>(fHslider63);
		int iSlow98 = static_cast<int>(fConst1 * fSlow97);
		int iZec36[8];
		float fSlow99 = static_cast<float>(fHslider64);
		float fZec37[8];
		int iZec38[8];
		float fZec39[8];
		float fSlow100 = static_cast<float>(fHslider65);
		float fSlow101 = static_cast<float>(fHslider66);
		float fRec22_tmp[12];
		float* fRec22 = &fRec22_tmp[4];
		float fSlow102 = static_cast<float>(fHslider67);
		float fSlow103 = fSlow10 * fSlow102 + (1.0f - fSlow102);
		float fYec1_tmp[12];
		float* fYec1 = &fYec1_tmp[4];
		int vindex = 0;
		/* Main loop */
		for (vindex = 0; vindex <= (count - 8); vindex = vindex + 8) {
			FAUSTFLOAT* output0 = &output0_ptr[vindex];
			FAUSTFLOAT* output1 = &output1_ptr[vindex];
			FAUSTFLOAT* output2 = &output2_ptr[vindex];
			FAUSTFLOAT* output3 = &output3_ptr[vindex];
			FAUSTFLOAT* output4 = &output4_ptr[vindex];
			FAUSTFLOAT* output5 = &output5_ptr[vindex];
			int vsize = 8;
			/* Vectorizable loop 0 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j0 = 0; j0 < 4; j0 = j0 + 1) {
				fVec0_tmp[j0] = fVec0_perm[j0];
			}
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fVec0[i] = fSlow0;
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j1 = 0; j1 < 4; j1 = j1 + 1) {
				fVec0_perm[j1] = fVec0_tmp[vsize + j1];
			}
			/* Vectorizable loop 1 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j2 = 0; j2 < 4; j2 = j2 + 1) {
				fVec1_tmp[j2] = fVec1_perm[j2];
			}
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fVec1[i] = fSlow2;
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j3 = 0; j3 < 4; j3 = j3 + 1) {
				fVec1_perm[j3] = fVec1_tmp[vsize + j3];
			}
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec0[i] = fSlow2 == fVec1[i - 1];
			}
			/* Vectorizable loop 2 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j4 = 0; j4 < 4; j4 = j4 + 1) {
				iVec2_tmp[j4] = iVec2_perm[j4];
			}
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iVec2[i] = 1;
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j5 = 0; j5 < 4; j5 = j5 + 1) {
				iVec2_perm[j5] = iVec2_tmp[vsize + j5];
			}
			/* Recursive loop 3 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j6 = 0; j6 < 4; j6 = j6 + 1) {
				iRec1_tmp[j6] = iRec1_perm[j6];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				iRec1[i] = iSlow1 * iZec0[i] * (iRec1[i - 1] + 1);
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j7 = 0; j7 < 4; j7 = j7 + 1) {
				iRec1_perm[j7] = iRec1_tmp[vsize + j7];
			}
			/* Vectorizable loop 4 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec1[i] = iSlow1 * iZec0[i];
			}
			/* Vectorizable loop 5 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec2[i] = iRec1[i] < iSlow5;
			}
			/* Vectorizable loop 6 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec36[i] = iRec1[i] < iSlow98;
			}
			/* Vectorizable loop 7 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec3[i] = 0.00014471781f * ((iZec1[i]) ? ((iZec2[i]) ? fSlow4 : fSlow6) : fSlow3);
			}
			/* Vectorizable loop 8 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec7[i] = iRec1[i] < iSlow15;
			}
			/* Vectorizable loop 9 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec18[i] = iRec1[i] < iSlow38;
			}
			/* Vectorizable loop 10 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec24[i] = iRec1[i] < iSlow58;
			}
			/* Vectorizable loop 11 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec30[i] = iRec1[i] < iSlow78;
			}
			/* Vectorizable loop 12 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec37[i] = 0.00014471781f * ((iZec1[i]) ? ((iZec36[i]) ? fSlow97 : fSlow99) : fSlow96);
			}
			/* Vectorizable loop 13 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec4[i] = std::fabs(fZec3[i]) < 1.1920929e-07f;
			}
			/* Vectorizable loop 14 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec8[i] = 0.00014471781f * ((iZec1[i]) ? ((iZec7[i]) ? fSlow14 : fSlow16) : fSlow13);
			}
			/* Vectorizable loop 15 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec12[i] = fSlow0 - fVec0[i - 1];
			}
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec13[i] = fZec12[i] * static_cast<float>(fZec12[i] > 0.0f);
			}
			/* Vectorizable loop 16 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec19[i] = 0.00014471781f * ((iZec1[i]) ? ((iZec18[i]) ? fSlow37 : fSlow39) : fSlow36);
			}
			/* Vectorizable loop 17 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec25[i] = 0.00014471781f * ((iZec1[i]) ? ((iZec24[i]) ? fSlow57 : fSlow59) : fSlow56);
			}
			/* Vectorizable loop 18 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec31[i] = 0.00014471781f * ((iZec1[i]) ? ((iZec30[i]) ? fSlow77 : fSlow79) : fSlow76);
			}
			/* Vectorizable loop 19 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec38[i] = std::fabs(fZec37[i]) < 1.1920929e-07f;
			}
			/* Vectorizable loop 20 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec5[i] = ((iZec4[i]) ? 0.0f : std::exp(-(fConst2 / ((iZec4[i]) ? 1.0f : fZec3[i]))));
			}
			/* Vectorizable loop 21 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec6[i] = static_cast<float>(iZec1[i]);
			}
			/* Vectorizable loop 22 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec9[i] = std::fabs(fZec8[i]) < 1.1920929e-07f;
			}
			/* Vectorizable loop 23 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec11[i] = 1 - iVec2[i - 1];
			}
			/* Vectorizable loop 24 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec14[i] = static_cast<int>(fZec13[i]);
			}
			/* Vectorizable loop 25 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec20[i] = std::fabs(fZec19[i]) < 1.1920929e-07f;
			}
			/* Vectorizable loop 26 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec26[i] = std::fabs(fZec25[i]) < 1.1920929e-07f;
			}
			/* Vectorizable loop 27 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec32[i] = std::fabs(fZec31[i]) < 1.1920929e-07f;
			}
			/* Vectorizable loop 28 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec39[i] = ((iZec38[i]) ? 0.0f : std::exp(-(fConst2 / ((iZec38[i]) ? 1.0f : fZec37[i]))));
			}
			/* Recursive loop 29 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j8 = 0; j8 < 4; j8 = j8 + 1) {
				fRec0_tmp[j8] = fRec0_perm[j8];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec0[i] = (1.0f - fZec5[i]) * ((iZec1[i]) ? ((iZec2[i]) ? fSlow8 : fSlow7 * fZec6[i]) : 0.0f) + fZec5[i] * fRec0[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j9 = 0; j9 < 4; j9 = j9 + 1) {
				fRec0_perm[j9] = fRec0_tmp[vsize + j9];
			}
			/* Vectorizable loop 30 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec10[i] = ((iZec9[i]) ? 0.0f : std::exp(-(fConst2 / ((iZec9[i]) ? 1.0f : fZec8[i]))));
			}
			/* Recursive loop 31 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j14 = 0; j14 < 4; j14 = j14 + 1) {
				fRec3_tmp[j14] = fRec3_perm[j14];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fZec15[i] = ((iZec11[i] | (iSlow19 & iZec14[i])) ? 0.0f : fRec3[i - 1] + fSlow24);
				fRec3[i] = fZec15[i] - std::floor(fZec15[i]);
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j15 = 0; j15 < 4; j15 = j15 + 1) {
				fRec3_perm[j15] = fRec3_tmp[vsize + j15];
			}
			/* Vectorizable loop 32 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec16[i] = fZec13[i] > 0.0f;
			}
			/* Vectorizable loop 33 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec21[i] = ((iZec20[i]) ? 0.0f : std::exp(-(fConst2 / ((iZec20[i]) ? 1.0f : fZec19[i]))));
			}
			/* Recursive loop 34 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j20 = 0; j20 < 4; j20 = j20 + 1) {
				fRec14_tmp[j20] = fRec14_perm[j20];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fZec22[i] = ((iZec11[i] | (iSlow42 & iZec14[i])) ? 0.0f : fRec14[i - 1] + fSlow44);
				fRec14[i] = fZec22[i] - std::floor(fZec22[i]);
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j21 = 0; j21 < 4; j21 = j21 + 1) {
				fRec14_perm[j21] = fRec14_tmp[vsize + j21];
			}
			/* Vectorizable loop 35 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec27[i] = ((iZec26[i]) ? 0.0f : std::exp(-(fConst2 / ((iZec26[i]) ? 1.0f : fZec25[i]))));
			}
			/* Recursive loop 36 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j26 = 0; j26 < 4; j26 = j26 + 1) {
				fRec17_tmp[j26] = fRec17_perm[j26];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fZec28[i] = ((iZec11[i] | (iSlow62 & iZec14[i])) ? 0.0f : fRec17[i - 1] + fSlow64);
				fRec17[i] = fZec28[i] - std::floor(fZec28[i]);
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j27 = 0; j27 < 4; j27 = j27 + 1) {
				fRec17_perm[j27] = fRec17_tmp[vsize + j27];
			}
			/* Vectorizable loop 37 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec33[i] = ((iZec32[i]) ? 0.0f : std::exp(-(fConst2 / ((iZec32[i]) ? 1.0f : fZec31[i]))));
			}
			/* Recursive loop 38 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j32 = 0; j32 < 4; j32 = j32 + 1) {
				fRec20_tmp[j32] = fRec20_perm[j32];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fZec34[i] = ((iZec11[i] | (iSlow82 & iZec14[i])) ? 0.0f : fRec20[i - 1] + fSlow84);
				fRec20[i] = fZec34[i] - std::floor(fZec34[i]);
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j33 = 0; j33 < 4; j33 = j33 + 1) {
				fRec20_perm[j33] = fRec20_tmp[vsize + j33];
			}
			/* Recursive loop 39 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j36 = 0; j36 < 4; j36 = j36 + 1) {
				fRec22_tmp[j36] = fRec22_perm[j36];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec22[i] = (1.0f - fZec39[i]) * ((iZec1[i]) ? ((iZec36[i]) ? fSlow101 : fSlow100 * fZec6[i]) : 0.0f) + fZec39[i] * fRec22[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j37 = 0; j37 < 4; j37 = j37 + 1) {
				fRec22_perm[j37] = fRec22_tmp[vsize + j37];
			}
			/* Vectorizable loop 40 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j10 = 0; j10 < 4; j10 = j10 + 1) {
				fYec0_tmp[j10] = fYec0_perm[j10];
			}
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fYec0[i] = fSlow12 * fRec0[i];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j11 = 0; j11 < 4; j11 = j11 + 1) {
				fYec0_perm[j11] = fYec0_tmp[vsize + j11];
			}
			/* Recursive loop 41 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j12 = 0; j12 < 4; j12 = j12 + 1) {
				fRec2_tmp[j12] = fRec2_perm[j12];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec2[i] = (1.0f - fZec10[i]) * ((iZec1[i]) ? ((iZec7[i]) ? fSlow18 : fSlow17 * fZec6[i]) : 0.0f) + fZec10[i] * fRec2[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j13 = 0; j13 < 4; j13 = j13 + 1) {
				fRec2_perm[j13] = fRec2_tmp[vsize + j13];
			}
			/* Recursive loop 42 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j16 = 0; j16 < 4; j16 = j16 + 1) {
				fRec4_tmp[j16] = fRec4_perm[j16];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec4[i] = ((iZec16[i]) ? 0.0f : std::min<float>(fSlow26, fRec4[i - 1] + 1.0f));
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j17 = 0; j17 < 4; j17 = j17 + 1) {
				fRec4_perm[j17] = fRec4_tmp[vsize + j17];
			}
			/* Vectorizable loop 43 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec17[i] = std::max<int>(0, std::min<int>(static_cast<int>(1024.0f * (fSlow33 + fRec3[i])) % 1024, 1023));
			}
			/* Recursive loop 44 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j18 = 0; j18 < 4; j18 = j18 + 1) {
				fRec13_tmp[j18] = fRec13_perm[j18];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec13[i] = (1.0f - fZec21[i]) * ((iZec1[i]) ? ((iZec18[i]) ? fSlow41 : fSlow40 * fZec6[i]) : 0.0f) + fZec21[i] * fRec13[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j19 = 0; j19 < 4; j19 = j19 + 1) {
				fRec13_perm[j19] = fRec13_tmp[vsize + j19];
			}
			/* Recursive loop 45 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j22 = 0; j22 < 4; j22 = j22 + 1) {
				fRec15_tmp[j22] = fRec15_perm[j22];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec15[i] = ((iZec16[i]) ? 0.0f : std::min<float>(fSlow46, fRec15[i - 1] + 1.0f));
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j23 = 0; j23 < 4; j23 = j23 + 1) {
				fRec15_perm[j23] = fRec15_tmp[vsize + j23];
			}
			/* Vectorizable loop 46 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec23[i] = std::max<int>(0, std::min<int>(static_cast<int>(1024.0f * (fSlow53 + fRec14[i])) % 1024, 1023));
			}
			/* Recursive loop 47 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j24 = 0; j24 < 4; j24 = j24 + 1) {
				fRec16_tmp[j24] = fRec16_perm[j24];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec16[i] = (1.0f - fZec27[i]) * ((iZec1[i]) ? ((iZec24[i]) ? fSlow61 : fSlow60 * fZec6[i]) : 0.0f) + fZec27[i] * fRec16[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j25 = 0; j25 < 4; j25 = j25 + 1) {
				fRec16_perm[j25] = fRec16_tmp[vsize + j25];
			}
			/* Recursive loop 48 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j28 = 0; j28 < 4; j28 = j28 + 1) {
				fRec18_tmp[j28] = fRec18_perm[j28];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec18[i] = ((iZec16[i]) ? 0.0f : std::min<float>(fSlow66, fRec18[i - 1] + 1.0f));
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j29 = 0; j29 < 4; j29 = j29 + 1) {
				fRec18_perm[j29] = fRec18_tmp[vsize + j29];
			}
			/* Vectorizable loop 49 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec29[i] = std::max<int>(0, std::min<int>(static_cast<int>(1024.0f * (fSlow73 + fRec17[i])) % 1024, 1023));
			}
			/* Recursive loop 50 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j30 = 0; j30 < 4; j30 = j30 + 1) {
				fRec19_tmp[j30] = fRec19_perm[j30];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec19[i] = (1.0f - fZec33[i]) * ((iZec1[i]) ? ((iZec30[i]) ? fSlow81 : fSlow80 * fZec6[i]) : 0.0f) + fZec33[i] * fRec19[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j31 = 0; j31 < 4; j31 = j31 + 1) {
				fRec19_perm[j31] = fRec19_tmp[vsize + j31];
			}
			/* Recursive loop 51 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j34 = 0; j34 < 4; j34 = j34 + 1) {
				fRec21_tmp[j34] = fRec21_perm[j34];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec21[i] = ((iZec16[i]) ? 0.0f : std::min<float>(fSlow86, fRec21[i - 1] + 1.0f));
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j35 = 0; j35 < 4; j35 = j35 + 1) {
				fRec21_perm[j35] = fRec21_tmp[vsize + j35];
			}
			/* Vectorizable loop 52 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec35[i] = std::max<int>(0, std::min<int>(static_cast<int>(1024.0f * (fSlow93 + fRec20[i])) % 1024, 1023));
			}
			/* Vectorizable loop 53 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j38 = 0; j38 < 4; j38 = j38 + 1) {
				fYec1_tmp[j38] = fYec1_perm[j38];
			}
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fYec1[i] = fSlow103 * fRec22[i];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j39 = 0; j39 < 4; j39 = j39 + 1) {
				fYec1_perm[j39] = fYec1_tmp[vsize + j39];
			}
			/* Vectorizable loop 54 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fHbargraph0 = static_cast<FAUSTFLOAT>(static_cast<float>((iSlow9 & (fYec0[i] <= fYec0[i - 1])) & (fYec0[i] < 0.001f)));
				output0[i] = static_cast<FAUSTFLOAT>(fYec0[i]);
			}
			/* Vectorizable loop 55 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				output1[i] = static_cast<FAUSTFLOAT>(((iSlow27) ? ((iSlow31) ? ((iSlow34) ? ftbl3ModulatorsDspSIG3[iZec17[i]] : ftbl2ModulatorsDspSIG2[iZec17[i]]) : ((iSlow32) ? ftbl1ModulatorsDspSIG1[iZec17[i]] : ftbl0ModulatorsDspSIG0[iZec17[i]])) * ((fRec4[i] < 0.0f) ? 0.0f : ((fRec4[i] < fSlow26) ? fSlow35 * fRec4[i] : 1.0f)) : fSlow29 * fRec2[i]));
			}
			/* Vectorizable loop 56 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				output2[i] = static_cast<FAUSTFLOAT>(((iSlow47) ? ((iSlow51) ? ((iSlow54) ? ftbl3ModulatorsDspSIG3[iZec23[i]] : ftbl2ModulatorsDspSIG2[iZec23[i]]) : ((iSlow52) ? ftbl1ModulatorsDspSIG1[iZec23[i]] : ftbl0ModulatorsDspSIG0[iZec23[i]])) * ((fRec15[i] < 0.0f) ? 0.0f : ((fRec15[i] < fSlow46) ? fSlow55 * fRec15[i] : 1.0f)) : fSlow49 * fRec13[i]));
			}
			/* Vectorizable loop 57 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				output3[i] = static_cast<FAUSTFLOAT>(((iSlow67) ? ((iSlow71) ? ((iSlow74) ? ftbl3ModulatorsDspSIG3[iZec29[i]] : ftbl2ModulatorsDspSIG2[iZec29[i]]) : ((iSlow72) ? ftbl1ModulatorsDspSIG1[iZec29[i]] : ftbl0ModulatorsDspSIG0[iZec29[i]])) * ((fRec18[i] < 0.0f) ? 0.0f : ((fRec18[i] < fSlow66) ? fSlow75 * fRec18[i] : 1.0f)) : fSlow69 * fRec16[i]));
			}
			/* Vectorizable loop 58 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				output4[i] = static_cast<FAUSTFLOAT>(((iSlow87) ? ((iSlow91) ? ((iSlow94) ? ftbl3ModulatorsDspSIG3[iZec35[i]] : ftbl2ModulatorsDspSIG2[iZec35[i]]) : ((iSlow92) ? ftbl1ModulatorsDspSIG1[iZec35[i]] : ftbl0ModulatorsDspSIG0[iZec35[i]])) * ((fRec21[i] < 0.0f) ? 0.0f : ((fRec21[i] < fSlow86) ? fSlow95 * fRec21[i] : 1.0f)) : fSlow89 * fRec19[i]));
			}
			/* Vectorizable loop 59 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fHbargraph1 = static_cast<FAUSTFLOAT>(static_cast<float>((iSlow9 & (fYec1[i] <= fYec1[i - 1])) & (fYec1[i] < 0.001f)));
				output5[i] = static_cast<FAUSTFLOAT>(fYec1[i]);
			}
		}
		/* Remaining frames */
		if (vindex < count) {
			FAUSTFLOAT* output0 = &output0_ptr[vindex];
			FAUSTFLOAT* output1 = &output1_ptr[vindex];
			FAUSTFLOAT* output2 = &output2_ptr[vindex];
			FAUSTFLOAT* output3 = &output3_ptr[vindex];
			FAUSTFLOAT* output4 = &output4_ptr[vindex];
			FAUSTFLOAT* output5 = &output5_ptr[vindex];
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
				fVec0[i] = fSlow0;
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j1 = 0; j1 < 4; j1 = j1 + 1) {
				fVec0_perm[j1] = fVec0_tmp[vsize + j1];
			}
			/* Vectorizable loop 1 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j2 = 0; j2 < 4; j2 = j2 + 1) {
				fVec1_tmp[j2] = fVec1_perm[j2];
			}
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fVec1[i] = fSlow2;
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j3 = 0; j3 < 4; j3 = j3 + 1) {
				fVec1_perm[j3] = fVec1_tmp[vsize + j3];
			}
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec0[i] = fSlow2 == fVec1[i - 1];
			}
			/* Vectorizable loop 2 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j4 = 0; j4 < 4; j4 = j4 + 1) {
				iVec2_tmp[j4] = iVec2_perm[j4];
			}
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iVec2[i] = 1;
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j5 = 0; j5 < 4; j5 = j5 + 1) {
				iVec2_perm[j5] = iVec2_tmp[vsize + j5];
			}
			/* Recursive loop 3 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j6 = 0; j6 < 4; j6 = j6 + 1) {
				iRec1_tmp[j6] = iRec1_perm[j6];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				iRec1[i] = iSlow1 * iZec0[i] * (iRec1[i - 1] + 1);
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j7 = 0; j7 < 4; j7 = j7 + 1) {
				iRec1_perm[j7] = iRec1_tmp[vsize + j7];
			}
			/* Vectorizable loop 4 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec1[i] = iSlow1 * iZec0[i];
			}
			/* Vectorizable loop 5 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec2[i] = iRec1[i] < iSlow5;
			}
			/* Vectorizable loop 6 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec36[i] = iRec1[i] < iSlow98;
			}
			/* Vectorizable loop 7 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec3[i] = 0.00014471781f * ((iZec1[i]) ? ((iZec2[i]) ? fSlow4 : fSlow6) : fSlow3);
			}
			/* Vectorizable loop 8 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec7[i] = iRec1[i] < iSlow15;
			}
			/* Vectorizable loop 9 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec18[i] = iRec1[i] < iSlow38;
			}
			/* Vectorizable loop 10 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec24[i] = iRec1[i] < iSlow58;
			}
			/* Vectorizable loop 11 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec30[i] = iRec1[i] < iSlow78;
			}
			/* Vectorizable loop 12 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec37[i] = 0.00014471781f * ((iZec1[i]) ? ((iZec36[i]) ? fSlow97 : fSlow99) : fSlow96);
			}
			/* Vectorizable loop 13 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec4[i] = std::fabs(fZec3[i]) < 1.1920929e-07f;
			}
			/* Vectorizable loop 14 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec8[i] = 0.00014471781f * ((iZec1[i]) ? ((iZec7[i]) ? fSlow14 : fSlow16) : fSlow13);
			}
			/* Vectorizable loop 15 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec12[i] = fSlow0 - fVec0[i - 1];
			}
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec13[i] = fZec12[i] * static_cast<float>(fZec12[i] > 0.0f);
			}
			/* Vectorizable loop 16 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec19[i] = 0.00014471781f * ((iZec1[i]) ? ((iZec18[i]) ? fSlow37 : fSlow39) : fSlow36);
			}
			/* Vectorizable loop 17 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec25[i] = 0.00014471781f * ((iZec1[i]) ? ((iZec24[i]) ? fSlow57 : fSlow59) : fSlow56);
			}
			/* Vectorizable loop 18 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec31[i] = 0.00014471781f * ((iZec1[i]) ? ((iZec30[i]) ? fSlow77 : fSlow79) : fSlow76);
			}
			/* Vectorizable loop 19 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec38[i] = std::fabs(fZec37[i]) < 1.1920929e-07f;
			}
			/* Vectorizable loop 20 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec5[i] = ((iZec4[i]) ? 0.0f : std::exp(-(fConst2 / ((iZec4[i]) ? 1.0f : fZec3[i]))));
			}
			/* Vectorizable loop 21 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec6[i] = static_cast<float>(iZec1[i]);
			}
			/* Vectorizable loop 22 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec9[i] = std::fabs(fZec8[i]) < 1.1920929e-07f;
			}
			/* Vectorizable loop 23 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec11[i] = 1 - iVec2[i - 1];
			}
			/* Vectorizable loop 24 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec14[i] = static_cast<int>(fZec13[i]);
			}
			/* Vectorizable loop 25 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec20[i] = std::fabs(fZec19[i]) < 1.1920929e-07f;
			}
			/* Vectorizable loop 26 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec26[i] = std::fabs(fZec25[i]) < 1.1920929e-07f;
			}
			/* Vectorizable loop 27 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec32[i] = std::fabs(fZec31[i]) < 1.1920929e-07f;
			}
			/* Vectorizable loop 28 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec39[i] = ((iZec38[i]) ? 0.0f : std::exp(-(fConst2 / ((iZec38[i]) ? 1.0f : fZec37[i]))));
			}
			/* Recursive loop 29 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j8 = 0; j8 < 4; j8 = j8 + 1) {
				fRec0_tmp[j8] = fRec0_perm[j8];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec0[i] = (1.0f - fZec5[i]) * ((iZec1[i]) ? ((iZec2[i]) ? fSlow8 : fSlow7 * fZec6[i]) : 0.0f) + fZec5[i] * fRec0[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j9 = 0; j9 < 4; j9 = j9 + 1) {
				fRec0_perm[j9] = fRec0_tmp[vsize + j9];
			}
			/* Vectorizable loop 30 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec10[i] = ((iZec9[i]) ? 0.0f : std::exp(-(fConst2 / ((iZec9[i]) ? 1.0f : fZec8[i]))));
			}
			/* Recursive loop 31 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j14 = 0; j14 < 4; j14 = j14 + 1) {
				fRec3_tmp[j14] = fRec3_perm[j14];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fZec15[i] = ((iZec11[i] | (iSlow19 & iZec14[i])) ? 0.0f : fRec3[i - 1] + fSlow24);
				fRec3[i] = fZec15[i] - std::floor(fZec15[i]);
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j15 = 0; j15 < 4; j15 = j15 + 1) {
				fRec3_perm[j15] = fRec3_tmp[vsize + j15];
			}
			/* Vectorizable loop 32 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec16[i] = fZec13[i] > 0.0f;
			}
			/* Vectorizable loop 33 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec21[i] = ((iZec20[i]) ? 0.0f : std::exp(-(fConst2 / ((iZec20[i]) ? 1.0f : fZec19[i]))));
			}
			/* Recursive loop 34 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j20 = 0; j20 < 4; j20 = j20 + 1) {
				fRec14_tmp[j20] = fRec14_perm[j20];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fZec22[i] = ((iZec11[i] | (iSlow42 & iZec14[i])) ? 0.0f : fRec14[i - 1] + fSlow44);
				fRec14[i] = fZec22[i] - std::floor(fZec22[i]);
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j21 = 0; j21 < 4; j21 = j21 + 1) {
				fRec14_perm[j21] = fRec14_tmp[vsize + j21];
			}
			/* Vectorizable loop 35 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec27[i] = ((iZec26[i]) ? 0.0f : std::exp(-(fConst2 / ((iZec26[i]) ? 1.0f : fZec25[i]))));
			}
			/* Recursive loop 36 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j26 = 0; j26 < 4; j26 = j26 + 1) {
				fRec17_tmp[j26] = fRec17_perm[j26];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fZec28[i] = ((iZec11[i] | (iSlow62 & iZec14[i])) ? 0.0f : fRec17[i - 1] + fSlow64);
				fRec17[i] = fZec28[i] - std::floor(fZec28[i]);
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j27 = 0; j27 < 4; j27 = j27 + 1) {
				fRec17_perm[j27] = fRec17_tmp[vsize + j27];
			}
			/* Vectorizable loop 37 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec33[i] = ((iZec32[i]) ? 0.0f : std::exp(-(fConst2 / ((iZec32[i]) ? 1.0f : fZec31[i]))));
			}
			/* Recursive loop 38 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j32 = 0; j32 < 4; j32 = j32 + 1) {
				fRec20_tmp[j32] = fRec20_perm[j32];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fZec34[i] = ((iZec11[i] | (iSlow82 & iZec14[i])) ? 0.0f : fRec20[i - 1] + fSlow84);
				fRec20[i] = fZec34[i] - std::floor(fZec34[i]);
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j33 = 0; j33 < 4; j33 = j33 + 1) {
				fRec20_perm[j33] = fRec20_tmp[vsize + j33];
			}
			/* Recursive loop 39 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j36 = 0; j36 < 4; j36 = j36 + 1) {
				fRec22_tmp[j36] = fRec22_perm[j36];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec22[i] = (1.0f - fZec39[i]) * ((iZec1[i]) ? ((iZec36[i]) ? fSlow101 : fSlow100 * fZec6[i]) : 0.0f) + fZec39[i] * fRec22[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j37 = 0; j37 < 4; j37 = j37 + 1) {
				fRec22_perm[j37] = fRec22_tmp[vsize + j37];
			}
			/* Vectorizable loop 40 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j10 = 0; j10 < 4; j10 = j10 + 1) {
				fYec0_tmp[j10] = fYec0_perm[j10];
			}
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fYec0[i] = fSlow12 * fRec0[i];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j11 = 0; j11 < 4; j11 = j11 + 1) {
				fYec0_perm[j11] = fYec0_tmp[vsize + j11];
			}
			/* Recursive loop 41 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j12 = 0; j12 < 4; j12 = j12 + 1) {
				fRec2_tmp[j12] = fRec2_perm[j12];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec2[i] = (1.0f - fZec10[i]) * ((iZec1[i]) ? ((iZec7[i]) ? fSlow18 : fSlow17 * fZec6[i]) : 0.0f) + fZec10[i] * fRec2[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j13 = 0; j13 < 4; j13 = j13 + 1) {
				fRec2_perm[j13] = fRec2_tmp[vsize + j13];
			}
			/* Recursive loop 42 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j16 = 0; j16 < 4; j16 = j16 + 1) {
				fRec4_tmp[j16] = fRec4_perm[j16];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec4[i] = ((iZec16[i]) ? 0.0f : std::min<float>(fSlow26, fRec4[i - 1] + 1.0f));
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j17 = 0; j17 < 4; j17 = j17 + 1) {
				fRec4_perm[j17] = fRec4_tmp[vsize + j17];
			}
			/* Vectorizable loop 43 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec17[i] = std::max<int>(0, std::min<int>(static_cast<int>(1024.0f * (fSlow33 + fRec3[i])) % 1024, 1023));
			}
			/* Recursive loop 44 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j18 = 0; j18 < 4; j18 = j18 + 1) {
				fRec13_tmp[j18] = fRec13_perm[j18];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec13[i] = (1.0f - fZec21[i]) * ((iZec1[i]) ? ((iZec18[i]) ? fSlow41 : fSlow40 * fZec6[i]) : 0.0f) + fZec21[i] * fRec13[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j19 = 0; j19 < 4; j19 = j19 + 1) {
				fRec13_perm[j19] = fRec13_tmp[vsize + j19];
			}
			/* Recursive loop 45 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j22 = 0; j22 < 4; j22 = j22 + 1) {
				fRec15_tmp[j22] = fRec15_perm[j22];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec15[i] = ((iZec16[i]) ? 0.0f : std::min<float>(fSlow46, fRec15[i - 1] + 1.0f));
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j23 = 0; j23 < 4; j23 = j23 + 1) {
				fRec15_perm[j23] = fRec15_tmp[vsize + j23];
			}
			/* Vectorizable loop 46 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec23[i] = std::max<int>(0, std::min<int>(static_cast<int>(1024.0f * (fSlow53 + fRec14[i])) % 1024, 1023));
			}
			/* Recursive loop 47 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j24 = 0; j24 < 4; j24 = j24 + 1) {
				fRec16_tmp[j24] = fRec16_perm[j24];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec16[i] = (1.0f - fZec27[i]) * ((iZec1[i]) ? ((iZec24[i]) ? fSlow61 : fSlow60 * fZec6[i]) : 0.0f) + fZec27[i] * fRec16[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j25 = 0; j25 < 4; j25 = j25 + 1) {
				fRec16_perm[j25] = fRec16_tmp[vsize + j25];
			}
			/* Recursive loop 48 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j28 = 0; j28 < 4; j28 = j28 + 1) {
				fRec18_tmp[j28] = fRec18_perm[j28];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec18[i] = ((iZec16[i]) ? 0.0f : std::min<float>(fSlow66, fRec18[i - 1] + 1.0f));
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j29 = 0; j29 < 4; j29 = j29 + 1) {
				fRec18_perm[j29] = fRec18_tmp[vsize + j29];
			}
			/* Vectorizable loop 49 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec29[i] = std::max<int>(0, std::min<int>(static_cast<int>(1024.0f * (fSlow73 + fRec17[i])) % 1024, 1023));
			}
			/* Recursive loop 50 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j30 = 0; j30 < 4; j30 = j30 + 1) {
				fRec19_tmp[j30] = fRec19_perm[j30];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec19[i] = (1.0f - fZec33[i]) * ((iZec1[i]) ? ((iZec30[i]) ? fSlow81 : fSlow80 * fZec6[i]) : 0.0f) + fZec33[i] * fRec19[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j31 = 0; j31 < 4; j31 = j31 + 1) {
				fRec19_perm[j31] = fRec19_tmp[vsize + j31];
			}
			/* Recursive loop 51 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j34 = 0; j34 < 4; j34 = j34 + 1) {
				fRec21_tmp[j34] = fRec21_perm[j34];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec21[i] = ((iZec16[i]) ? 0.0f : std::min<float>(fSlow86, fRec21[i - 1] + 1.0f));
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j35 = 0; j35 < 4; j35 = j35 + 1) {
				fRec21_perm[j35] = fRec21_tmp[vsize + j35];
			}
			/* Vectorizable loop 52 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				iZec35[i] = std::max<int>(0, std::min<int>(static_cast<int>(1024.0f * (fSlow93 + fRec20[i])) % 1024, 1023));
			}
			/* Vectorizable loop 53 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j38 = 0; j38 < 4; j38 = j38 + 1) {
				fYec1_tmp[j38] = fYec1_perm[j38];
			}
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fYec1[i] = fSlow103 * fRec22[i];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j39 = 0; j39 < 4; j39 = j39 + 1) {
				fYec1_perm[j39] = fYec1_tmp[vsize + j39];
			}
			/* Vectorizable loop 54 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fHbargraph0 = static_cast<FAUSTFLOAT>(static_cast<float>((iSlow9 & (fYec0[i] <= fYec0[i - 1])) & (fYec0[i] < 0.001f)));
				output0[i] = static_cast<FAUSTFLOAT>(fYec0[i]);
			}
			/* Vectorizable loop 55 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				output1[i] = static_cast<FAUSTFLOAT>(((iSlow27) ? ((iSlow31) ? ((iSlow34) ? ftbl3ModulatorsDspSIG3[iZec17[i]] : ftbl2ModulatorsDspSIG2[iZec17[i]]) : ((iSlow32) ? ftbl1ModulatorsDspSIG1[iZec17[i]] : ftbl0ModulatorsDspSIG0[iZec17[i]])) * ((fRec4[i] < 0.0f) ? 0.0f : ((fRec4[i] < fSlow26) ? fSlow35 * fRec4[i] : 1.0f)) : fSlow29 * fRec2[i]));
			}
			/* Vectorizable loop 56 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				output2[i] = static_cast<FAUSTFLOAT>(((iSlow47) ? ((iSlow51) ? ((iSlow54) ? ftbl3ModulatorsDspSIG3[iZec23[i]] : ftbl2ModulatorsDspSIG2[iZec23[i]]) : ((iSlow52) ? ftbl1ModulatorsDspSIG1[iZec23[i]] : ftbl0ModulatorsDspSIG0[iZec23[i]])) * ((fRec15[i] < 0.0f) ? 0.0f : ((fRec15[i] < fSlow46) ? fSlow55 * fRec15[i] : 1.0f)) : fSlow49 * fRec13[i]));
			}
			/* Vectorizable loop 57 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				output3[i] = static_cast<FAUSTFLOAT>(((iSlow67) ? ((iSlow71) ? ((iSlow74) ? ftbl3ModulatorsDspSIG3[iZec29[i]] : ftbl2ModulatorsDspSIG2[iZec29[i]]) : ((iSlow72) ? ftbl1ModulatorsDspSIG1[iZec29[i]] : ftbl0ModulatorsDspSIG0[iZec29[i]])) * ((fRec18[i] < 0.0f) ? 0.0f : ((fRec18[i] < fSlow66) ? fSlow75 * fRec18[i] : 1.0f)) : fSlow69 * fRec16[i]));
			}
			/* Vectorizable loop 58 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				output4[i] = static_cast<FAUSTFLOAT>(((iSlow87) ? ((iSlow91) ? ((iSlow94) ? ftbl3ModulatorsDspSIG3[iZec35[i]] : ftbl2ModulatorsDspSIG2[iZec35[i]]) : ((iSlow92) ? ftbl1ModulatorsDspSIG1[iZec35[i]] : ftbl0ModulatorsDspSIG0[iZec35[i]])) * ((fRec21[i] < 0.0f) ? 0.0f : ((fRec21[i] < fSlow86) ? fSlow95 * fRec21[i] : 1.0f)) : fSlow89 * fRec19[i]));
			}
			/* Vectorizable loop 59 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fHbargraph1 = static_cast<FAUSTFLOAT>(static_cast<float>((iSlow9 & (fYec1[i] <= fYec1[i - 1])) & (fYec1[i] < 0.001f)));
				output5[i] = static_cast<FAUSTFLOAT>(fYec1[i]);
			}
		}
	}

};

#endif
