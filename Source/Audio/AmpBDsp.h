/* ------------------------------------------------------------
name: "AmpB"
Code generated with Faust 2.85.9 (https://faust.grame.fr)
Compilation options: -lang cpp -fpga-mem-th 4 -light -ct 1 -cn AmpBDsp -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0 -vec -lv 0 -vs 64
------------------------------------------------------------ */

#ifndef  __AmpBDsp_H__
#define  __AmpBDsp_H__

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

/* link with : "" */
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <math.h>

#ifndef FAUSTCLASS 
#define FAUSTCLASS AmpBDsp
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


class AmpBDsp : public dsp {
	
 private:
	
	FAUSTFLOAT fVslider0;
	int fSampleRate;
	float fConst0;
	FAUSTFLOAT fEntry0;
	float fVec0_perm[4];
	float fRec0_perm[4];
	FAUSTFLOAT fEntry1;
	float fRec1_perm[4];
	FAUSTFLOAT fEntry2;
	float fRec2_perm[4];
	FAUSTFLOAT fEntry3;
	float fRec3_perm[4];
	FAUSTFLOAT fEntry4;
	float fRec4_perm[4];
	FAUSTFLOAT fEntry5;
	float fRec5_perm[4];
	FAUSTFLOAT fHslider0;
	FAUSTFLOAT fVslider1;
	FAUSTFLOAT fVslider2;
	FAUSTFLOAT fVslider3;
	FAUSTFLOAT fVslider4;
	float fRec6_perm[4];
	FAUSTFLOAT fVslider5;
	float fRec7_perm[4];
	FAUSTFLOAT fHslider1;
	FAUSTFLOAT fVbargraph0;
	FAUSTFLOAT fVslider6;
	FAUSTFLOAT fVslider7;
	FAUSTFLOAT fVslider8;
	FAUSTFLOAT fVslider9;
	
 public:
	AmpBDsp() {
	}
	
	AmpBDsp(const AmpBDsp&) = default;
	
	virtual ~AmpBDsp() = default;
	
	AmpBDsp& operator=(const AmpBDsp&) = default;
	
	void metadata(Meta* m) { 
		m->declare("basics.lib/name", "Faust Basic Element Library");
		m->declare("basics.lib/version", "1.22.0");
		m->declare("compile_options", "-lang cpp -fpga-mem-th 4 -light -ct 1 -cn AmpBDsp -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0 -vec -lv 0 -vs 64");
		m->declare("filename", "AmpB.dsp");
		m->declare("maths.lib/author", "GRAME");
		m->declare("maths.lib/copyright", "GRAME");
		m->declare("maths.lib/license", "LGPL with exception");
		m->declare("maths.lib/name", "Faust Math Library");
		m->declare("maths.lib/version", "2.9.0");
		m->declare("name", "AmpB");
		m->declare("platform.lib/name", "Generic Platform Library");
		m->declare("platform.lib/version", "1.3.0");
		m->declare("signals.lib/name", "Faust Routing Library");
		m->declare("signals.lib/version", "1.6.0");
	}

	virtual int getNumInputs() {
		return 7;
	}
	virtual int getNumOutputs() {
		return 2;
	}
	
	static void classInit(int sample_rate) {
	}
	
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::exp(-(2e+02f / std::min<float>(1.92e+05f, std::max<float>(1.0f, static_cast<float>(fSampleRate)))));
	}
	
	virtual void instanceResetUserInterface() {
		fVslider0 = static_cast<FAUSTFLOAT>(1.0f);
		fEntry0 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry1 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry2 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry3 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry4 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry5 = static_cast<FAUSTFLOAT>(0.0f);
		fHslider0 = static_cast<FAUSTFLOAT>(1.0f);
		fVslider1 = static_cast<FAUSTFLOAT>(1.0f);
		fVslider2 = static_cast<FAUSTFLOAT>(1.0f);
		fVslider3 = static_cast<FAUSTFLOAT>(1.0f);
		fVslider4 = static_cast<FAUSTFLOAT>(1.0f);
		fVslider5 = static_cast<FAUSTFLOAT>(0.5f);
		fHslider1 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider6 = static_cast<FAUSTFLOAT>(0.5f);
		fVslider7 = static_cast<FAUSTFLOAT>(0.5f);
		fVslider8 = static_cast<FAUSTFLOAT>(0.5f);
		fVslider9 = static_cast<FAUSTFLOAT>(0.5f);
	}
	
	virtual void instanceClear() {
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l0 = 0; l0 < 4; l0 = l0 + 1) {
			fVec0_perm[l0] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l1 = 0; l1 < 4; l1 = l1 + 1) {
			fRec0_perm[l1] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l2 = 0; l2 < 4; l2 = l2 + 1) {
			fRec1_perm[l2] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l3 = 0; l3 < 4; l3 = l3 + 1) {
			fRec2_perm[l3] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l4 = 0; l4 < 4; l4 = l4 + 1) {
			fRec3_perm[l4] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l5 = 0; l5 < 4; l5 = l5 + 1) {
			fRec4_perm[l5] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l6 = 0; l6 < 4; l6 = l6 + 1) {
			fRec5_perm[l6] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l7 = 0; l7 < 4; l7 = l7 + 1) {
			fRec6_perm[l7] = 0.0f;
		}
		#pragma clang loop vectorize(enable) interleave(enable)
		for (int l8 = 0; l8 < 4; l8 = l8 + 1) {
			fRec7_perm[l8] = 0.0f;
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
	
	virtual AmpBDsp* clone() {
		return new AmpBDsp(*this);
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("AmpB");
		ui_interface->addHorizontalSlider("amp/distort", &fHslider1, FAUSTFLOAT(0.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("amp/gain/0", &fVslider0, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addVerticalSlider("amp/gain/1", &fVslider1, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addVerticalSlider("amp/gain/2", &fVslider2, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addVerticalSlider("amp/gain/3", &fVslider3, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addVerticalSlider("amp/gain/4", &fVslider4, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(2.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addVerticalBargraph("amp/level", &fVbargraph0, FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f));
		ui_interface->addHorizontalSlider("amp/onoff", &fHslider0, FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0f));
		ui_interface->addVerticalSlider("amp/pan/0", &fVslider5, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addVerticalSlider("amp/pan/1", &fVslider6, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addVerticalSlider("amp/pan/2", &fVslider7, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addVerticalSlider("amp/pan/3", &fVslider8, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addVerticalSlider("amp/pan/4", &fVslider9, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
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
		FAUSTFLOAT* output1_ptr = outputs[1];
		float fSlow0 = static_cast<float>(fVslider0);
		float fSlow1 = static_cast<float>(fEntry0);
		float fVec0_tmp[68];
		float* fVec0 = &fVec0_tmp[4];
		int iSlow2 = fSlow1 == 0.0f;
		float fZec0[64];
		float fZec1[64];
		float fRec0_tmp[68];
		float* fRec0 = &fRec0_tmp[4];
		float fSlow3 = static_cast<float>(fEntry1);
		float fRec1_tmp[68];
		float* fRec1 = &fRec1_tmp[4];
		float fSlow4 = static_cast<float>(fEntry2);
		float fRec2_tmp[68];
		float* fRec2 = &fRec2_tmp[4];
		float fSlow5 = static_cast<float>(fEntry3);
		float fRec3_tmp[68];
		float* fRec3 = &fRec3_tmp[4];
		float fSlow6 = static_cast<float>(fEntry4);
		float fRec4_tmp[68];
		float* fRec4 = &fRec4_tmp[4];
		float fSlow7 = static_cast<float>(fEntry5);
		float fRec5_tmp[68];
		float* fRec5 = &fRec5_tmp[4];
		float fSlow8 = static_cast<float>(fHslider0);
		float fSlow9 = static_cast<float>(fVslider1);
		int iSlow10 = static_cast<int>(fSlow9);
		float fSlow11 = static_cast<float>(fVslider2);
		float fSlow12 = fSlow9 + -1.0f;
		int iSlow13 = fSlow12 >= 6.0f;
		int iSlow14 = fSlow12 >= 3.0f;
		int iSlow15 = fSlow12 >= 2.0f;
		int iSlow16 = fSlow12 >= 1.0f;
		int iSlow17 = fSlow12 >= 5.0f;
		int iSlow18 = fSlow12 >= 4.0f;
		int iSlow19 = fSlow12 >= 9.0f;
		int iSlow20 = fSlow12 >= 8.0f;
		int iSlow21 = fSlow12 >= 7.0f;
		int iSlow22 = fSlow12 >= 1e+01f;
		float fSlow23 = static_cast<float>(fVslider3);
		int iSlow24 = static_cast<int>(fSlow23);
		float fSlow25 = static_cast<float>(fVslider4);
		float fSlow26 = fSlow23 + -1.0f;
		int iSlow27 = fSlow26 >= 6.0f;
		int iSlow28 = fSlow26 >= 3.0f;
		int iSlow29 = fSlow26 >= 2.0f;
		int iSlow30 = fSlow26 >= 1.0f;
		int iSlow31 = fSlow26 >= 5.0f;
		int iSlow32 = fSlow26 >= 4.0f;
		int iSlow33 = fSlow26 >= 9.0f;
		int iSlow34 = fSlow26 >= 8.0f;
		int iSlow35 = fSlow26 >= 7.0f;
		int iSlow36 = fSlow26 >= 1e+01f;
		float fZec2[64];
		float fZec3[64];
		float fRec6_tmp[68];
		float* fRec6 = &fRec6_tmp[4];
		float fSlow37 = static_cast<float>(fVslider5);
		float fRec7_tmp[68];
		float* fRec7 = &fRec7_tmp[4];
		int iSlow38 = static_cast<int>(static_cast<float>(fHslider1));
		float fZec4[64];
		float fZec5[64];
		float fSlow39 = static_cast<float>(fVslider6);
		int iSlow40 = static_cast<int>(fSlow39);
		float fSlow41 = static_cast<float>(fVslider7);
		float fSlow42 = fSlow39 + -1.0f;
		int iSlow43 = fSlow42 >= 6.0f;
		int iSlow44 = fSlow42 >= 3.0f;
		int iSlow45 = fSlow42 >= 2.0f;
		int iSlow46 = fSlow42 >= 1.0f;
		int iSlow47 = fSlow42 >= 5.0f;
		int iSlow48 = fSlow42 >= 4.0f;
		int iSlow49 = fSlow42 >= 9.0f;
		int iSlow50 = fSlow42 >= 8.0f;
		int iSlow51 = fSlow42 >= 7.0f;
		int iSlow52 = fSlow42 >= 1e+01f;
		float fSlow53 = static_cast<float>(fVslider8);
		int iSlow54 = static_cast<int>(fSlow53);
		float fSlow55 = static_cast<float>(fVslider9);
		float fSlow56 = fSlow53 + -1.0f;
		int iSlow57 = fSlow56 >= 6.0f;
		int iSlow58 = fSlow56 >= 3.0f;
		int iSlow59 = fSlow56 >= 2.0f;
		int iSlow60 = fSlow56 >= 1.0f;
		int iSlow61 = fSlow56 >= 5.0f;
		int iSlow62 = fSlow56 >= 4.0f;
		int iSlow63 = fSlow56 >= 9.0f;
		int iSlow64 = fSlow56 >= 8.0f;
		int iSlow65 = fSlow56 >= 7.0f;
		int iSlow66 = fSlow56 >= 1e+01f;
		float fZec6[64];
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
			FAUSTFLOAT* output1 = &output1_ptr[vindex];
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
				fZec1[i] = 1.0f - fConst0 * fZec0[i];
			}
			/* Recursive loop 3 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j2 = 0; j2 < 4; j2 = j2 + 1) {
				fRec0_tmp[j2] = fRec0_perm[j2];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec0[i] = fSlow0 * fZec1[i] + fConst0 * fZec0[i] * fRec0[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j3 = 0; j3 < 4; j3 = j3 + 1) {
				fRec0_perm[j3] = fRec0_tmp[vsize + j3];
			}
			/* Recursive loop 4 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j4 = 0; j4 < 4; j4 = j4 + 1) {
				fRec1_tmp[j4] = fRec1_perm[j4];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec1[i] = fSlow3 * fZec1[i] + fConst0 * fZec0[i] * fRec1[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j5 = 0; j5 < 4; j5 = j5 + 1) {
				fRec1_perm[j5] = fRec1_tmp[vsize + j5];
			}
			/* Recursive loop 5 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j6 = 0; j6 < 4; j6 = j6 + 1) {
				fRec2_tmp[j6] = fRec2_perm[j6];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec2[i] = fSlow4 * fZec1[i] + fConst0 * fZec0[i] * fRec2[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j7 = 0; j7 < 4; j7 = j7 + 1) {
				fRec2_perm[j7] = fRec2_tmp[vsize + j7];
			}
			/* Recursive loop 6 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j8 = 0; j8 < 4; j8 = j8 + 1) {
				fRec3_tmp[j8] = fRec3_perm[j8];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec3[i] = fSlow5 * fZec1[i] + fConst0 * fZec0[i] * fRec3[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j9 = 0; j9 < 4; j9 = j9 + 1) {
				fRec3_perm[j9] = fRec3_tmp[vsize + j9];
			}
			/* Recursive loop 7 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j10 = 0; j10 < 4; j10 = j10 + 1) {
				fRec4_tmp[j10] = fRec4_perm[j10];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec4[i] = fSlow6 * fZec1[i] + fConst0 * fZec0[i] * fRec4[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j11 = 0; j11 < 4; j11 = j11 + 1) {
				fRec4_perm[j11] = fRec4_tmp[vsize + j11];
			}
			/* Recursive loop 8 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j12 = 0; j12 < 4; j12 = j12 + 1) {
				fRec5_tmp[j12] = fRec5_perm[j12];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec5[i] = fSlow7 * fZec1[i] + fConst0 * fZec0[i] * fRec5[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j13 = 0; j13 < 4; j13 = j13 + 1) {
				fRec5_perm[j13] = fRec5_tmp[vsize + j13];
			}
			/* Vectorizable loop 9 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec2[i] = std::min<float>(1.0f, std::max<float>(0.0f, static_cast<float>(input6[i]) * (fRec0[i] + ((iSlow10) ? fSlow11 * ((iSlow13) ? ((iSlow19) ? ((iSlow22) ? fRec5[i] : fRec4[i]) : ((iSlow20) ? fRec3[i] : ((iSlow21) ? fRec2[i] : fRec1[i]))) : ((iSlow14) ? ((iSlow17) ? static_cast<float>(input6[i]) : ((iSlow18) ? static_cast<float>(input5[i]) : static_cast<float>(input4[i]))) : ((iSlow15) ? static_cast<float>(input3[i]) : ((iSlow16) ? static_cast<float>(input2[i]) : static_cast<float>(input1[i]))))) : 0.0f) + ((iSlow24) ? fSlow25 * ((iSlow27) ? ((iSlow33) ? ((iSlow36) ? fRec5[i] : fRec4[i]) : ((iSlow34) ? fRec3[i] : ((iSlow35) ? fRec2[i] : fRec1[i]))) : ((iSlow28) ? ((iSlow31) ? static_cast<float>(input6[i]) : ((iSlow32) ? static_cast<float>(input5[i]) : static_cast<float>(input4[i]))) : ((iSlow29) ? static_cast<float>(input3[i]) : ((iSlow30) ? static_cast<float>(input2[i]) : static_cast<float>(input1[i]))))) : 0.0f))));
			}
			/* Vectorizable loop 10 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec3[i] = 2.0f * static_cast<float>(input0[i]) * fZec2[i];
			}
			/* Recursive loop 11 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j14 = 0; j14 < 4; j14 = j14 + 1) {
				fRec6_tmp[j14] = fRec6_perm[j14];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec6[i] = std::max<float>(std::fabs(fZec3[i]), fRec6[i - 1] + -0.001f);
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j15 = 0; j15 < 4; j15 = j15 + 1) {
				fRec6_perm[j15] = fRec6_tmp[vsize + j15];
			}
			/* Recursive loop 12 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j16 = 0; j16 < 4; j16 = j16 + 1) {
				fRec7_tmp[j16] = fRec7_perm[j16];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec7[i] = fSlow37 * fZec1[i] + fConst0 * fZec0[i] * fRec7[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j17 = 0; j17 < 4; j17 = j17 + 1) {
				fRec7_perm[j17] = fRec7_tmp[vsize + j17];
			}
			/* Vectorizable loop 13 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fVbargraph0 = static_cast<FAUSTFLOAT>(fRec6[i]);
				fZec4[i] = fZec3[i];
			}
			/* Vectorizable loop 14 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec5[i] = ((iSlow38) ? tanhf(fZec4[i] * (4.0f * std::max<float>(2.0f * fZec2[i] + -1.0f, 0.0f) + 1.0f)) : fZec4[i]);
			}
			/* Vectorizable loop 15 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec6[i] = std::min<float>(1.0f, std::max<float>(0.0f, fRec7[i] + ((iSlow40) ? fSlow41 * ((iSlow43) ? ((iSlow49) ? ((iSlow52) ? fRec5[i] : fRec4[i]) : ((iSlow50) ? fRec3[i] : ((iSlow51) ? fRec2[i] : fRec1[i]))) : ((iSlow44) ? ((iSlow47) ? static_cast<float>(input6[i]) : ((iSlow48) ? static_cast<float>(input5[i]) : static_cast<float>(input4[i]))) : ((iSlow45) ? static_cast<float>(input3[i]) : ((iSlow46) ? static_cast<float>(input2[i]) : static_cast<float>(input1[i]))))) : 0.0f) + ((iSlow54) ? fSlow55 * ((iSlow57) ? ((iSlow63) ? ((iSlow66) ? fRec5[i] : fRec4[i]) : ((iSlow64) ? fRec3[i] : ((iSlow65) ? fRec2[i] : fRec1[i]))) : ((iSlow58) ? ((iSlow61) ? static_cast<float>(input6[i]) : ((iSlow62) ? static_cast<float>(input5[i]) : static_cast<float>(input4[i]))) : ((iSlow59) ? static_cast<float>(input3[i]) : ((iSlow60) ? static_cast<float>(input2[i]) : static_cast<float>(input1[i]))))) : 0.0f)));
			}
			/* Vectorizable loop 16 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				output0[i] = static_cast<FAUSTFLOAT>(0.5f * fZec5[i] * std::sin(1.5707964f * (fZec6[i] + 1.0f)));
			}
			/* Vectorizable loop 17 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				output1[i] = static_cast<FAUSTFLOAT>(0.5f * fZec5[i] * std::sin(1.5707964f * fZec6[i]));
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
				fZec1[i] = 1.0f - fConst0 * fZec0[i];
			}
			/* Recursive loop 3 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j2 = 0; j2 < 4; j2 = j2 + 1) {
				fRec0_tmp[j2] = fRec0_perm[j2];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec0[i] = fSlow0 * fZec1[i] + fConst0 * fZec0[i] * fRec0[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j3 = 0; j3 < 4; j3 = j3 + 1) {
				fRec0_perm[j3] = fRec0_tmp[vsize + j3];
			}
			/* Recursive loop 4 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j4 = 0; j4 < 4; j4 = j4 + 1) {
				fRec1_tmp[j4] = fRec1_perm[j4];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec1[i] = fSlow3 * fZec1[i] + fConst0 * fZec0[i] * fRec1[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j5 = 0; j5 < 4; j5 = j5 + 1) {
				fRec1_perm[j5] = fRec1_tmp[vsize + j5];
			}
			/* Recursive loop 5 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j6 = 0; j6 < 4; j6 = j6 + 1) {
				fRec2_tmp[j6] = fRec2_perm[j6];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec2[i] = fSlow4 * fZec1[i] + fConst0 * fZec0[i] * fRec2[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j7 = 0; j7 < 4; j7 = j7 + 1) {
				fRec2_perm[j7] = fRec2_tmp[vsize + j7];
			}
			/* Recursive loop 6 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j8 = 0; j8 < 4; j8 = j8 + 1) {
				fRec3_tmp[j8] = fRec3_perm[j8];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec3[i] = fSlow5 * fZec1[i] + fConst0 * fZec0[i] * fRec3[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j9 = 0; j9 < 4; j9 = j9 + 1) {
				fRec3_perm[j9] = fRec3_tmp[vsize + j9];
			}
			/* Recursive loop 7 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j10 = 0; j10 < 4; j10 = j10 + 1) {
				fRec4_tmp[j10] = fRec4_perm[j10];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec4[i] = fSlow6 * fZec1[i] + fConst0 * fZec0[i] * fRec4[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j11 = 0; j11 < 4; j11 = j11 + 1) {
				fRec4_perm[j11] = fRec4_tmp[vsize + j11];
			}
			/* Recursive loop 8 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j12 = 0; j12 < 4; j12 = j12 + 1) {
				fRec5_tmp[j12] = fRec5_perm[j12];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec5[i] = fSlow7 * fZec1[i] + fConst0 * fZec0[i] * fRec5[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j13 = 0; j13 < 4; j13 = j13 + 1) {
				fRec5_perm[j13] = fRec5_tmp[vsize + j13];
			}
			/* Vectorizable loop 9 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec2[i] = std::min<float>(1.0f, std::max<float>(0.0f, static_cast<float>(input6[i]) * (fRec0[i] + ((iSlow10) ? fSlow11 * ((iSlow13) ? ((iSlow19) ? ((iSlow22) ? fRec5[i] : fRec4[i]) : ((iSlow20) ? fRec3[i] : ((iSlow21) ? fRec2[i] : fRec1[i]))) : ((iSlow14) ? ((iSlow17) ? static_cast<float>(input6[i]) : ((iSlow18) ? static_cast<float>(input5[i]) : static_cast<float>(input4[i]))) : ((iSlow15) ? static_cast<float>(input3[i]) : ((iSlow16) ? static_cast<float>(input2[i]) : static_cast<float>(input1[i]))))) : 0.0f) + ((iSlow24) ? fSlow25 * ((iSlow27) ? ((iSlow33) ? ((iSlow36) ? fRec5[i] : fRec4[i]) : ((iSlow34) ? fRec3[i] : ((iSlow35) ? fRec2[i] : fRec1[i]))) : ((iSlow28) ? ((iSlow31) ? static_cast<float>(input6[i]) : ((iSlow32) ? static_cast<float>(input5[i]) : static_cast<float>(input4[i]))) : ((iSlow29) ? static_cast<float>(input3[i]) : ((iSlow30) ? static_cast<float>(input2[i]) : static_cast<float>(input1[i]))))) : 0.0f))));
			}
			/* Vectorizable loop 10 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec3[i] = 2.0f * static_cast<float>(input0[i]) * fZec2[i];
			}
			/* Recursive loop 11 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j14 = 0; j14 < 4; j14 = j14 + 1) {
				fRec6_tmp[j14] = fRec6_perm[j14];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec6[i] = std::max<float>(std::fabs(fZec3[i]), fRec6[i - 1] + -0.001f);
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j15 = 0; j15 < 4; j15 = j15 + 1) {
				fRec6_perm[j15] = fRec6_tmp[vsize + j15];
			}
			/* Recursive loop 12 */
			/* Pre code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j16 = 0; j16 < 4; j16 = j16 + 1) {
				fRec7_tmp[j16] = fRec7_perm[j16];
			}
			/* Compute code */
			for (int i = 0; i < vsize; i = i + 1) {
				fRec7[i] = fSlow37 * fZec1[i] + fConst0 * fZec0[i] * fRec7[i - 1];
			}
			/* Post code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int j17 = 0; j17 < 4; j17 = j17 + 1) {
				fRec7_perm[j17] = fRec7_tmp[vsize + j17];
			}
			/* Vectorizable loop 13 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fVbargraph0 = static_cast<FAUSTFLOAT>(fRec6[i]);
				fZec4[i] = fZec3[i];
			}
			/* Vectorizable loop 14 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec5[i] = ((iSlow38) ? tanhf(fZec4[i] * (4.0f * std::max<float>(2.0f * fZec2[i] + -1.0f, 0.0f) + 1.0f)) : fZec4[i]);
			}
			/* Vectorizable loop 15 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				fZec6[i] = std::min<float>(1.0f, std::max<float>(0.0f, fRec7[i] + ((iSlow40) ? fSlow41 * ((iSlow43) ? ((iSlow49) ? ((iSlow52) ? fRec5[i] : fRec4[i]) : ((iSlow50) ? fRec3[i] : ((iSlow51) ? fRec2[i] : fRec1[i]))) : ((iSlow44) ? ((iSlow47) ? static_cast<float>(input6[i]) : ((iSlow48) ? static_cast<float>(input5[i]) : static_cast<float>(input4[i]))) : ((iSlow45) ? static_cast<float>(input3[i]) : ((iSlow46) ? static_cast<float>(input2[i]) : static_cast<float>(input1[i]))))) : 0.0f) + ((iSlow54) ? fSlow55 * ((iSlow57) ? ((iSlow63) ? ((iSlow66) ? fRec5[i] : fRec4[i]) : ((iSlow64) ? fRec3[i] : ((iSlow65) ? fRec2[i] : fRec1[i]))) : ((iSlow58) ? ((iSlow61) ? static_cast<float>(input6[i]) : ((iSlow62) ? static_cast<float>(input5[i]) : static_cast<float>(input4[i]))) : ((iSlow59) ? static_cast<float>(input3[i]) : ((iSlow60) ? static_cast<float>(input2[i]) : static_cast<float>(input1[i]))))) : 0.0f)));
			}
			/* Vectorizable loop 16 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				output0[i] = static_cast<FAUSTFLOAT>(0.5f * fZec5[i] * std::sin(1.5707964f * (fZec6[i] + 1.0f)));
			}
			/* Vectorizable loop 17 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				output1[i] = static_cast<FAUSTFLOAT>(0.5f * fZec5[i] * std::sin(1.5707964f * fZec6[i]));
			}
		}
	}

};

#endif
