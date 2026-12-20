#include "plugin.hpp"
#include <algorithm>
#include <cmath>
#include <array>

namespace {

static inline float clampf(float x, float lo, float hi) {
	if (!std::isfinite(x)) return lo;
	return std::max(lo, std::min(hi, x));
}
static inline float xfade(float a, float b, float x) {
	return a + (b - a) * x;
}

struct Biquad {
	float b0=1.f,b1=0.f,b2=0.f,a1=0.f,a2=0.f,z1=0.f,z2=0.f;
	void reset() { z1=z2=0.f; }
	float process(float x) {
		float y = b0*x + z1;
		z1 = b1*x - a1*y + z2;
		z2 = b2*x - a2*y;
		return y;
	}
	void setBandpass(float sr, float freq, float q) {
		freq = clampf(freq, 20.f, sr*0.45f);
		q = clampf(q, 0.2f, 20.f);
		float w0 = 2.f * float(M_PI) * freq / sr;
		float cw = std::cos(w0); float sw = std::sin(w0);
		float alpha = sw/(2.f*q);
		float b0n = alpha, b1n = 0.f, b2n = -alpha;
		float a0 = 1.f + alpha;
		b0=b0n/a0; b1=b1n/a0; b2=b2n/a0; a1=( -2.f*cw)/a0; a2=(1.f-alpha)/a0;
	}
	void setLowpass(float sr, float freq, float q) {
		freq = clampf(freq, 20.f, sr*0.45f); q = clampf(q, 0.2f, 10.f);
		float w0 = 2.f * float(M_PI) * freq / sr; float cw=std::cos(w0); float sw=std::sin(w0);
		float alpha = sw/(2.f*q);
		float b0n=(1-cw)/2, b1n=1-cw, b2n=(1-cw)/2, a0=1+alpha;
		b0=b0n/a0; b1=b1n/a0; b2=b2n/a0; a1=(-2*cw)/a0; a2=(1-alpha)/a0;
	}
	void setHighpass(float sr, float freq, float q) {
		freq = clampf(freq, 20.f, sr*0.45f); q = clampf(q, 0.2f, 10.f);
		float w0 = 2.f * float(M_PI) * freq / sr; float cw=std::cos(w0); float sw=std::sin(w0);
		float alpha = sw/(2.f*q);
		float b0n=(1+cw)/2, b1n=-(1+cw), b2n=(1+cw)/2, a0=1+alpha;
		b0=b0n/a0; b1=b1n/a0; b2=b2n/a0; a1=(-2*cw)/a0; a2=(1-alpha)/a0;
	}
};

static inline float shepardGain(float pos) {
	// pos 0..1 across log band cycle, triangular window
	float d = std::fabs(pos - 0.5f) * 2.f; // 0 center, 1 edge
	return clampf(1.f - d, 0.f, 1.f);
}

} // namespace

struct ShepardFilter : Module {
	enum ParamId {
		MODE_PARAM,
		DJ_FILTER_PARAM,
		DIRECTION_PARAM,
		RATE_PARAM,
		FREQ_BIAS_PARAM,
		RESONANCE_PARAM,
		MIX_PARAM,
		DJ_FILTER_CV_MODE_PARAM,
		DJ_FILTER_CV_AMOUNT_PARAM,
		RATE_CV_MODE_PARAM,
		RATE_CV_AMOUNT_PARAM,
		MIX_CV_MODE_PARAM,
		MIX_CV_AMOUNT_PARAM,
		PARAMS_LEN
	};
	enum InputId {
		DJ_FILTER_CV_INPUT,
		RATE_CV_INPUT,
		MIX_CV_INPUT,
		IN_L_INPUT,
		IN_R_INPUT,
		INPUTS_LEN
	};
	enum OutputId {
		OUT_L_OUTPUT,
		OUT_R_OUTPUT,
		OUTPUTS_LEN
	};
	enum LightId { LIGHTS_LEN };

	static constexpr int BANDS = 6;
	std::array<Biquad, BANDS> bpL;
	std::array<Biquad, BANDS> bpR;
	Biquad lpL, lpR, hpL, hpR;
	float phase = 0.f; // 0..1

	ShepardFilter() {
		config(PARAMS_LEN, INPUTS_LEN, OUTPUTS_LEN, LIGHTS_LEN);
		configSwitch(MODE_PARAM, 0.f, 1.f, 0.f, "Mode", {"DJ Shepard", "Normal Shepard"});
		configParam(DJ_FILTER_PARAM, -100.f, 100.f, 0.f, "DJ/Filter", "%");
		configSwitch(DIRECTION_PARAM, 0.f, 1.f, 0.f, "Direction", {"Up", "Down"});
		configParam(RATE_PARAM, 0.01f, 5.f, 0.2f, "Rate", " Hz");
		configParam(FREQ_BIAS_PARAM, 20.f, 10000.f, 1000.f, "Frequency Bias", " Hz");
		configParam(RESONANCE_PARAM, 0.f, 100.f, 20.f, "Resonance", "%");
		configParam(MIX_PARAM, 0.f, 100.f, 100.f, "Mix", "%");

		configSwitch(DJ_FILTER_CV_MODE_PARAM, 0.f, 2.f, 0.f, "DJ/Filter CV Mode", {"Off", "Attenuator", "Attenuverter"});
		configParam(DJ_FILTER_CV_AMOUNT_PARAM, 0.f, 100.f, 100.f, "DJ/Filter CV Amount", "%");
		configSwitch(RATE_CV_MODE_PARAM, 0.f, 2.f, 0.f, "Rate CV Mode", {"Off", "Attenuator", "Attenuverter"});
		configParam(RATE_CV_AMOUNT_PARAM, 0.f, 100.f, 100.f, "Rate CV Amount", "%");
		configSwitch(MIX_CV_MODE_PARAM, 0.f, 2.f, 0.f, "Mix CV Mode", {"Off", "Attenuator", "Attenuverter"});
		configParam(MIX_CV_AMOUNT_PARAM, 0.f, 100.f, 100.f, "Mix CV Amount", "%");

		configInput(DJ_FILTER_CV_INPUT, "DJ/Filter CV Input");
		configInput(RATE_CV_INPUT, "Rate CV Input");
		configInput(MIX_CV_INPUT, "Mix CV Input");
		configInput(IN_L_INPUT, "Audio In L (Mono)");
		configInput(IN_R_INPUT, "Audio In R");
		configOutput(OUT_L_OUTPUT, "Audio Out L (Mono)");
		configOutput(OUT_R_OUTPUT, "Audio Out R");
	}

	void onReset() override {
		phase = 0.f;
		for (auto& b : bpL) b.reset();
		for (auto& b : bpR) b.reset();
		lpL.reset(); lpR.reset(); hpL.reset(); hpR.reset();
	}

	float applyCv(float base, int inputId, int modeParamId, int amountParamId, float scalePer10V, float lo, float hi) {
		int mode = (int)std::round(params[modeParamId].getValue());
		float amt = params[amountParamId].getValue() / 100.f;
		if (mode != 0 && inputs[inputId].isConnected()) {
			float v = inputs[inputId].getVoltage() / 10.f * amt;
			if (mode == 2) v = -v;
			base += v * scalePer10V;
		}
		return clampf(base, lo, hi);
	}

	void process(const ProcessArgs& args) override {
		float inL = inputs[IN_L_INPUT].getVoltage();
		float inR = inputs[IN_R_INPUT].isConnected() ? inputs[IN_R_INPUT].getVoltage() : inL;
		if (!inputs[IN_L_INPUT].isConnected() && !inputs[IN_R_INPUT].isConnected()) { inL = inR = 0.f; }

		int mode = (int)std::round(params[MODE_PARAM].getValue());
		float dj = applyCv(params[DJ_FILTER_PARAM].getValue(), DJ_FILTER_CV_INPUT, DJ_FILTER_CV_MODE_PARAM, DJ_FILTER_CV_AMOUNT_PARAM, 100.f, -100.f, 100.f);
		int dir = (int)std::round(params[DIRECTION_PARAM].getValue()); // 0 up, 1 down
		float rate = applyCv(params[RATE_PARAM].getValue(), RATE_CV_INPUT, RATE_CV_MODE_PARAM, RATE_CV_AMOUNT_PARAM, 5.f, 0.01f, 5.f);
		float bias = params[FREQ_BIAS_PARAM].getValue();
		float res = clampf(params[RESONANCE_PARAM].getValue(), 0.f, 100.f) / 100.f;
		float mix = applyCv(params[MIX_PARAM].getValue(), MIX_CV_INPUT, MIX_CV_MODE_PARAM, MIX_CV_AMOUNT_PARAM, 100.f, 0.f, 100.f) / 100.f;

		float dirMul = (dir == 0) ? 1.f : -1.f;
		phase += args.sampleTime * rate * dirMul * 0.15f;
		phase -= std::floor(phase); // wrap 0..1

		float q = 0.7f + res * 8.0f;
		float djn = dj / 100.f; // -1..1
		float biasMul = (mode == 1) ? std::pow(2.f, djn * 1.0f) : 1.f;
		// Shepard bandpass bank
		float wetL = 0.f, wetR = 0.f;
		float sumG = 0.f;
		for (int i = 0; i < BANDS; i++) {
			float bandPos = std::fmod(phase + (float)i / (float)BANDS, 1.f);
			if (bandPos < 0.f) bandPos += 1.f;
			float g = shepardGain(bandPos);
			float oct = (bandPos - 0.5f) * 4.f;
			float freq = clampf(bias * biasMul * std::pow(2.f, oct), 40.f, args.sampleRate * 0.45f);
			bpL[i].setBandpass(args.sampleRate, freq, q);
			bpR[i].setBandpass(args.sampleRate, freq, q);
			wetL += bpL[i].process(inL) * g;
			wetR += bpR[i].process(inR) * g;
			sumG += g;
		}
		if (sumG > 0.001f) { wetL /= sumG; wetR /= sumG; }
		wetL *= (1.2f + res * 0.8f);
		wetR *= (1.2f + res * 0.8f);

		float outL = 0.f, outR = 0.f;
		if (mode == 0) {
			// DJ mode: center neutral, left LP, right HP
			float absd = std::fabs(djn);
			float shepardMix = 0.25f + absd * 0.75f;
			float shepL = inL * (1.f - shepardMix) + wetL * shepardMix;
			float shepR = inR * (1.f - shepardMix) + wetR * shepardMix;
			if (djn < -0.01f) {
				float cutoff = clampf(bias * std::pow(2.f, (1.f - absd) * 2.0f), 80.f, 12000.f);
				lpL.setLowpass(args.sampleRate, cutoff, 0.7f + res * 2.5f);
				lpR.setLowpass(args.sampleRate, cutoff, 0.7f + res * 2.5f);
				outL = xfade(shepL, lpL.process(shepL), absd);
				outR = xfade(shepR, lpR.process(shepR), absd);
			} else if (djn > 0.01f) {
				float cutoff = clampf(bias * std::pow(2.f, (absd - 0.5f) * 2.0f), 40.f, 8000.f);
				hpL.setHighpass(args.sampleRate, cutoff, 0.7f + res * 2.5f);
				hpR.setHighpass(args.sampleRate, cutoff, 0.7f + res * 2.5f);
				outL = xfade(shepL, hpL.process(shepL), absd);
				outR = xfade(shepR, hpR.process(shepR), absd);
			} else {
				outL = inL * (1.f - 0.15f) + wetL * 0.15f;
				outR = inR * (1.f - 0.15f) + wetR * 0.15f;
			}
		} else {
			// Normal Shepard: endless sweep, DJ/Filter used as position/bias amount (biasMul)
			outL = wetL;
			outR = wetR;
		}

		outL = xfade(inL, outL, mix);
		outR = xfade(inR, outR, mix);
		outputs[OUT_L_OUTPUT].setVoltage(clampf(outL, -10.f, 10.f));
		outputs[OUT_R_OUTPUT].setVoltage(clampf(outR, -10.f, 10.f));
	}
};

struct ShepardFilterWidget : ModuleWidget {
	ShepardFilterWidget(ShepardFilter* module) {
		setModule(module);
		setPanel(createPanel(asset::plugin(pluginInstance, "res/ShepardFilter.svg")));
		addChild(createWidget<ScrewSilver>(Vec(RACK_GRID_WIDTH, 0)));
		addChild(createWidget<ScrewSilver>(Vec(box.size.x - 2 * RACK_GRID_WIDTH, 0)));
		addChild(createWidget<ScrewSilver>(Vec(RACK_GRID_WIDTH, RACK_GRID_HEIGHT - RACK_GRID_WIDTH)));
		addChild(createWidget<ScrewSilver>(Vec(box.size.x - 2 * RACK_GRID_WIDTH, RACK_GRID_HEIGHT - RACK_GRID_WIDTH)));

		float x = 10.f; float dx = 18.f;
		// Main/Mode
		addParam(createParamCentered<CKSS>(mm2px(Vec(x, 40)), module, ShepardFilter::MODE_PARAM));
		addParam(createParamCentered<RoundBlackKnob>(mm2px(Vec(x + dx, 40)), module, ShepardFilter::DJ_FILTER_PARAM));
		// Motion
		addParam(createParamCentered<CKSS>(mm2px(Vec(x, 60)), module, ShepardFilter::DIRECTION_PARAM));
		addParam(createParamCentered<RoundBlackKnob>(mm2px(Vec(x + dx, 60)), module, ShepardFilter::RATE_PARAM));
		addParam(createParamCentered<RoundBlackKnob>(mm2px(Vec(x + dx*2, 60)), module, ShepardFilter::FREQ_BIAS_PARAM));
		// Tone/Output
		addParam(createParamCentered<RoundBlackKnob>(mm2px(Vec(x, 80)), module, ShepardFilter::RESONANCE_PARAM));
		addParam(createParamCentered<RoundBlackKnob>(mm2px(Vec(x + dx, 80)), module, ShepardFilter::MIX_PARAM));
		// CV
		addInput(createInputCentered<PJ301MPort>(mm2px(Vec(x, 98)), module, ShepardFilter::DJ_FILTER_CV_INPUT));
		addParam(createParamCentered<CKSSThree>(mm2px(Vec(x + dx, 98)), module, ShepardFilter::DJ_FILTER_CV_MODE_PARAM));
		addParam(createParamCentered<Trimpot>(mm2px(Vec(x + dx*2, 98)), module, ShepardFilter::DJ_FILTER_CV_AMOUNT_PARAM));
		addInput(createInputCentered<PJ301MPort>(mm2px(Vec(x, 112)), module, ShepardFilter::RATE_CV_INPUT));
		addParam(createParamCentered<CKSSThree>(mm2px(Vec(x + dx, 112)), module, ShepardFilter::RATE_CV_MODE_PARAM));
		addParam(createParamCentered<Trimpot>(mm2px(Vec(x + dx*2, 112)), module, ShepardFilter::RATE_CV_AMOUNT_PARAM));
		addInput(createInputCentered<PJ301MPort>(mm2px(Vec(x, 126)), module, ShepardFilter::MIX_CV_INPUT));
		addParam(createParamCentered<CKSSThree>(mm2px(Vec(x + dx, 126)), module, ShepardFilter::MIX_CV_MODE_PARAM));
		addParam(createParamCentered<Trimpot>(mm2px(Vec(x + dx*2, 126)), module, ShepardFilter::MIX_CV_AMOUNT_PARAM));
		// Audio I/O
		addInput(createInputCentered<PJ301MPort>(mm2px(Vec(x, 142)), module, ShepardFilter::IN_L_INPUT));
		addInput(createInputCentered<PJ301MPort>(mm2px(Vec(x + dx, 142)), module, ShepardFilter::IN_R_INPUT));
		addOutput(createOutputCentered<PJ301MPort>(mm2px(Vec(x + dx*2, 142)), module, ShepardFilter::OUT_L_OUTPUT));
		addOutput(createOutputCentered<PJ301MPort>(mm2px(Vec(x + dx*3, 142)), module, ShepardFilter::OUT_R_OUTPUT));
	}
};

Model* modelShepardFilter = createModel<ShepardFilter, ShepardFilterWidget>("ShepardFilter");
