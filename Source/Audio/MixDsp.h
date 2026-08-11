/* ------------------------------------------------------------
name: "LadderFilter - Adapted from the Juce DSP Module"
Code generated with Faust 2.85.9 (https://faust.grame.fr)
Compilation options: -lang cpp -fpga-mem-th 4 -light -ct 1 -cn MixDsp -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0 -vec -lv 0 -vs 256
------------------------------------------------------------ */

#ifndef  __MixDsp_H__
#define  __MixDsp_H__

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <math.h>

#ifndef FAUSTCLASS 
#define FAUSTCLASS MixDsp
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


class MixDsp : public dsp {
	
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
	FAUSTFLOAT fVslider1;
	FAUSTFLOAT fVslider2;
	FAUSTFLOAT fVslider3;
	FAUSTFLOAT fVslider4;
	
 public:
	MixDsp() {
	}
	
	MixDsp(const MixDsp&) = default;
	
	virtual ~MixDsp() = default;
	
	MixDsp& operator=(const MixDsp&) = default;
	
	void metadata(Meta* m) { 
		m->declare("basics.lib/name", "Faust Basic Element Library");
		m->declare("basics.lib/version", "1.22.0");
		m->declare("compile_options", "-lang cpp -fpga-mem-th 4 -light -ct 1 -cn MixDsp -es 1 -mcd 16 -mdd 1024 -mdy 33 -single -ftz 0 -vec -lv 0 -vs 256");
		m->declare("filename", "Mix.dsp");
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
		return 8;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	
	static void classInit(int sample_rate) {
	}
	
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::exp(-(2e+02f / std::min<float>(1.92e+05f, std::max<float>(1.0f, static_cast<float>(fSampleRate)))));
	}
	
	virtual void instanceResetUserInterface() {
		fVslider0 = static_cast<FAUSTFLOAT>(0.5f);
		fEntry0 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry1 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry2 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry3 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry4 = static_cast<FAUSTFLOAT>(0.0f);
		fEntry5 = static_cast<FAUSTFLOAT>(0.0f);
		fVslider1 = static_cast<FAUSTFLOAT>(0.5f);
		fVslider2 = static_cast<FAUSTFLOAT>(0.5f);
		fVslider3 = static_cast<FAUSTFLOAT>(0.5f);
		fVslider4 = static_cast<FAUSTFLOAT>(0.5f);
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
	
	virtual MixDsp* clone() {
		return new MixDsp(*this);
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("LadderFilter - Adapted from the Juce DSP Module");
		ui_interface->addVerticalSlider("filter/mix/0", &fVslider0, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addVerticalSlider("filter/mix/1", &fVslider1, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addVerticalSlider("filter/mix/2", &fVslider2, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addVerticalSlider("filter/mix/3", &fVslider3, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
		ui_interface->addVerticalSlider("filter/mix/4", &fVslider4, FAUSTFLOAT(0.5f), FAUSTFLOAT(0.0f), FAUSTFLOAT(1.0f), FAUSTFLOAT(0.0001f));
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
		float fSlow0 = static_cast<float>(fVslider0);
		float fSlow1 = static_cast<float>(fEntry0);
		float fVec0_tmp[260];
		float* fVec0 = &fVec0_tmp[4];
		int iSlow2 = fSlow1 == 0.0f;
		float fZec0[256];
		float fZec1[256];
		float fRec0_tmp[260];
		float* fRec0 = &fRec0_tmp[4];
		float fSlow3 = static_cast<float>(fEntry1);
		float fRec1_tmp[260];
		float* fRec1 = &fRec1_tmp[4];
		float fSlow4 = static_cast<float>(fEntry2);
		float fRec2_tmp[260];
		float* fRec2 = &fRec2_tmp[4];
		float fSlow5 = static_cast<float>(fEntry3);
		float fRec3_tmp[260];
		float* fRec3 = &fRec3_tmp[4];
		float fSlow6 = static_cast<float>(fEntry4);
		float fRec4_tmp[260];
		float* fRec4 = &fRec4_tmp[4];
		float fSlow7 = static_cast<float>(fEntry5);
		float fRec5_tmp[260];
		float* fRec5 = &fRec5_tmp[4];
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
		float fZec2[256];
		int vindex = 0;
		/* Main loop */
		for (vindex = 0; vindex <= (count - 256); vindex = vindex + 256) {
			FAUSTFLOAT* input0 = &input0_ptr[vindex];
			FAUSTFLOAT* input1 = &input1_ptr[vindex];
			FAUSTFLOAT* input2 = &input2_ptr[vindex];
			FAUSTFLOAT* input3 = &input3_ptr[vindex];
			FAUSTFLOAT* input4 = &input4_ptr[vindex];
			FAUSTFLOAT* input5 = &input5_ptr[vindex];
			FAUSTFLOAT* input6 = &input6_ptr[vindex];
			FAUSTFLOAT* input7 = &input7_ptr[vindex];
			FAUSTFLOAT* output0 = &output0_ptr[vindex];
			int vsize = 256;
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
				fZec2[i] = std::min<float>(1.0f, std::max<float>(0.0f, fRec0[i] + ((iSlow9) ? fSlow10 * ((iSlow12) ? ((iSlow18) ? ((iSlow21) ? fRec5[i] : fRec4[i]) : ((iSlow19) ? fRec3[i] : ((iSlow20) ? fRec2[i] : fRec1[i]))) : ((iSlow13) ? ((iSlow16) ? static_cast<float>(input7[i]) : ((iSlow17) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow14) ? static_cast<float>(input4[i]) : ((iSlow15) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f) + ((iSlow23) ? fSlow24 * ((iSlow26) ? ((iSlow32) ? ((iSlow35) ? fRec5[i] : fRec4[i]) : ((iSlow33) ? fRec3[i] : ((iSlow34) ? fRec2[i] : fRec1[i]))) : ((iSlow27) ? ((iSlow30) ? static_cast<float>(input7[i]) : ((iSlow31) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow28) ? static_cast<float>(input4[i]) : ((iSlow29) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f)));
			}
			/* Vectorizable loop 10 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				output0[i] = static_cast<FAUSTFLOAT>(static_cast<float>(input0[i]) * std::sin(1.5707964f * (fZec2[i] + 1.0f)) + static_cast<float>(input1[i]) * std::sin(1.5707964f * fZec2[i]));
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
				fZec2[i] = std::min<float>(1.0f, std::max<float>(0.0f, fRec0[i] + ((iSlow9) ? fSlow10 * ((iSlow12) ? ((iSlow18) ? ((iSlow21) ? fRec5[i] : fRec4[i]) : ((iSlow19) ? fRec3[i] : ((iSlow20) ? fRec2[i] : fRec1[i]))) : ((iSlow13) ? ((iSlow16) ? static_cast<float>(input7[i]) : ((iSlow17) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow14) ? static_cast<float>(input4[i]) : ((iSlow15) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f) + ((iSlow23) ? fSlow24 * ((iSlow26) ? ((iSlow32) ? ((iSlow35) ? fRec5[i] : fRec4[i]) : ((iSlow33) ? fRec3[i] : ((iSlow34) ? fRec2[i] : fRec1[i]))) : ((iSlow27) ? ((iSlow30) ? static_cast<float>(input7[i]) : ((iSlow31) ? static_cast<float>(input6[i]) : static_cast<float>(input5[i]))) : ((iSlow28) ? static_cast<float>(input4[i]) : ((iSlow29) ? static_cast<float>(input3[i]) : static_cast<float>(input2[i]))))) : 0.0f)));
			}
			/* Vectorizable loop 10 */
			/* Compute code */
			#pragma clang loop vectorize(enable) interleave(enable)
			for (int i = 0; i < vsize; i = i + 1) {
				output0[i] = static_cast<FAUSTFLOAT>(static_cast<float>(input0[i]) * std::sin(1.5707964f * (fZec2[i] + 1.0f)) + static_cast<float>(input1[i]) * std::sin(1.5707964f * fZec2[i]));
			}
		}
	}

};

#endif
