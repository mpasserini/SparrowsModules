#include "plugin.hpp"


struct Frisbee : Module {
	enum ParamIds {
		START_PARAM,
		STEPS_PARAM,
		ENUMS(CV_PARAMS, 16),
		ENUMS(GATE_PARAMS, 16),
		LOOP_PARAM,
		NUM_PARAMS
	};
	enum InputIds {
		START_INPUT,
		NUM_INPUTS
	};
	enum OutputIds {
		TRIG_OUTPUT,
		ENUMS(STEP_OUTPUTS, 16),
		NUM_OUTPUTS
	};
	enum LightIds {
		LOOP_LIGHT,
		ENUMS(GATE_LIGHTS, 16),
		ENUMS(STEP_LIGHTS, 16 * 2),
		NUM_LIGHTS
	};

	bool running = true;
	bool looping = true;
	bool clockPassthrough = false;

	dsp::BooleanTrigger loopButtonTrigger;
	dsp::BooleanTrigger startButtonTrigger;
	dsp::BooleanTrigger gateTriggers[16];

	dsp::SchmittTrigger startTrigger;

	dsp::PulseGenerator clockPulse;
	dsp::PulseGenerator stepPulses[16];

	/** Phase of internal LFO */
	float phase = 0.f;
	int index = 0;
	bool stepStarted = false;
	bool gates[16] = {};

	Frisbee() {
		config(NUM_PARAMS, NUM_INPUTS, NUM_OUTPUTS, NUM_LIGHTS);

		configButton(START_PARAM, "Start");
		configButton(LOOP_PARAM, "Loop");
		configParam(STEPS_PARAM, 1.f, 16.f, 16.f, "Steps");
		getParamQuantity(STEPS_PARAM)->randomizeEnabled = false;
		paramQuantities[STEPS_PARAM]->snapEnabled = true;
		
		for (int i = 0; i < 16; i++) {
			configParam(CV_PARAMS + i, 0.f, 2.f, 0.3f, string::f("Step %d length", i + 1), " s");
		}
		
		for (int i = 0; i < 16; i++) {
			configButton(GATE_PARAMS + i, string::f("Step %d trigger", i + 1));
		}

		configInput(START_INPUT, "Start");

		for (int i = 0; i < 16; i++) {
			configOutput(STEP_OUTPUTS + i, string::f("Step %d", i + 1));
		}
		configOutput(TRIG_OUTPUT, "Trigger");

	}


	void onRandomize() override {
		for (int i = 0; i < 16; i++) {
			gates[i] = random::get<bool>();
		}
	}

	void rotateStates(int delta) {
		// Rotate CV params
		
		float cvs[16];
		for (int i = 0; i < 16; i++) {
			cvs[i] = params[CV_PARAMS + i].getValue();
		}
		for (int i = 0; i < 16; i++) {
			int index = eucMod(i + delta, 16);
			params[CV_PARAMS + index].setValue(cvs[i]);
		}
		
		// Rotate gates
		bool gates[16];
		for (int i = 0; i < 16; i++) {
			gates[i] = this->gates[i];
		}
		for (int i = 0; i < 16; i++) {
			int index = eucMod(i + delta, 16);
			this->gates[index] = gates[i];
		}
	}

	float stepTimer = 0.f;

	void fireStep(int i) {
		index = i;
		stepStarted = true;
		clockPulse.trigger(1e-3f);
		stepPulses[i].trigger(1e-3f);
	}

	void process(const ProcessArgs& args) override {
		bool startButtonTriggered = startButtonTrigger.process(params[START_PARAM].getValue());
		bool startTriggered = startTrigger.process(inputs[START_INPUT].getVoltage(), 0.1f, 2.f);
		if (startButtonTriggered || startTriggered) {
			running = true;
			fireStep(0);
			stepTimer = 0.f;
		}
		if (loopButtonTrigger.process(params[LOOP_PARAM].getValue()))
			looping ^= true;

		// Get number of steps
		float steps = params[STEPS_PARAM].getValue();
		int numSteps = (int) clamp(std::round(steps), 1.f, 16.f);
		bool initialStepTriggered = running && !stepStarted;
		if (initialStepTriggered) {
			if (index >= numSteps)
				index = 0;
			fireStep(index);
		}

		// Leave a low sample between trigger pulses, even at minimum step length.
		bool clock = false;
		bool clockGate = startButtonTriggered || startTriggered || initialStepTriggered;
		if (running && !startButtonTriggered && !startTriggered && !initialStepTriggered) {
			if (index >= numSteps)
				index = 0;
			stepTimer += args.sampleTime;
			float length = std::max(params[CV_PARAMS + index].getValue(), 1e-3f + 2.f * args.sampleTime);
			if (stepTimer >= length) {
				stepTimer = 0.f;
				clock = true;
			}
			clockGate = clock;
		}

		// Advance step
		if (clock) {
			if (index + 1 >= numSteps) {
				if (looping)
					fireStep(0);
				else {
					// The last step was already triggered when it began.
					clockGate = false;
					running = false;
				}
			}
			else {
				fireStep(index + 1);
			}
		}

		// Unless we're passing the clock gate, generate a pulse
		if (!clockPassthrough) {
			clockGate = clockPulse.process(args.sampleTime);
		}

		// Gate buttons
		for (int i = 0; i < 16; i++) {
			if (gateTriggers[i].process(params[GATE_PARAMS + i].getValue())) {
				gates[i] ^= true;
			}
			lights[GATE_LIGHTS + i].setBrightness(gates[i]);
		}

		// Step outputs
		for (int i = 0; i < 16; i++) {
			outputs[STEP_OUTPUTS + i].setVoltage(stepPulses[i].process(args.sampleTime) ? 10.f : 0.f);
			lights[STEP_LIGHTS + 2 * i + 0].setSmoothBrightness(index == i, args.sampleTime);
			lights[STEP_LIGHTS + 2 * i + 1].setBrightness(i >= numSteps);
		}

		// Outputs
		outputs[TRIG_OUTPUT].setVoltage((clockGate && gates[index]) ? 10.f : 0.f);


		lights[LOOP_LIGHT].setBrightness(looping);
	}

	json_t* dataToJson() override {
		json_t* rootJ = json_object();

		// running
		json_object_set_new(rootJ, "running", json_boolean(running));
		json_object_set_new(rootJ, "looping", json_boolean(looping));
		json_object_set_new(rootJ, "index", json_integer(index));
		json_object_set_new(rootJ, "phase", json_real(phase));

		// gates
		json_t* gatesJ = json_array();
		for (int i = 0; i < 16; i++) {
			json_array_insert_new(gatesJ, i, json_integer((int) gates[i]));
		}
		json_object_set_new(rootJ, "gates", gatesJ);

		// clockPassthrough
		json_object_set_new(rootJ, "clockPassthrough", json_boolean(clockPassthrough));

		return rootJ;
	}

	void dataFromJson(json_t* rootJ) override {
		// running
		json_t* runningJ = json_object_get(rootJ, "running");
		if (runningJ)
			running = json_is_true(runningJ);

		json_t* loopingJ = json_object_get(rootJ, "looping");
		if (loopingJ)
			looping = json_is_true(loopingJ);

		json_t* indexJ = json_object_get(rootJ, "index");
		if (indexJ) {
			json_int_t savedIndex = json_integer_value(indexJ);
			if (savedIndex >= 0 && savedIndex < 16)
				index = (int) savedIndex;
		}

		json_t* phaseJ = json_object_get(rootJ, "phase");
		if (phaseJ && json_is_number(phaseJ)) {
			double savedPhase = json_number_value(phaseJ);
			if (savedPhase >= 0.0 && savedPhase < 1.0)
				phase = (float) savedPhase;
		}

		// gates
		json_t* gatesJ = json_object_get(rootJ, "gates");
		if (gatesJ) {
			for (int i = 0; i < 16; i++) {
				json_t* gateJ = json_array_get(gatesJ, i);
				if (gateJ)
					gates[i] = !!json_integer_value(gateJ);
			}
		}

		// clockPassthrough
		json_t* clockPassthroughJ = json_object_get(rootJ, "clockPassthrough");
		if (clockPassthroughJ)
			clockPassthrough = json_is_true(clockPassthroughJ);
		else
			clockPassthrough = true;
	}
};


struct FrisbeeWidget : ModuleWidget {
	FrisbeeWidget(Frisbee* module) {
		setModule(module);
		setPanel(createPanel(asset::plugin(pluginInstance, "res/Frisbee.svg"), asset::plugin(pluginInstance, "res/Frisbee-dark.svg")));

		//addChild(createWidget<ThemedScrew>(Vec(RACK_GRID_WIDTH, 0)));
		//addChild(createWidget<ThemedScrew>(Vec(box.size.x - 2 * RACK_GRID_WIDTH, 0)));
		//addChild(createWidget<ThemedScrew>(Vec(RACK_GRID_WIDTH, RACK_GRID_HEIGHT - RACK_GRID_WIDTH)));
		//addChild(createWidget<ThemedScrew>(Vec(box.size.x - 2 * RACK_GRID_WIDTH, RACK_GRID_HEIGHT - RACK_GRID_WIDTH)));



		for (int i = 0; i < 16; i++) {
			addChild(createLightCentered<TinyLight<YellowRedLight<>>>(mm2px(Vec(20, 5 + i * 8)), module, Frisbee::STEP_LIGHTS + 2 * i));
			addParam(createParamCentered<Trimpot>(mm2px(Vec(25, 5 + i * 8)), module, Frisbee::CV_PARAMS + i));
			// gate on/off buttons
			addParam(createLightParamCentered<VCVLightButton<MediumSimpleLight<WhiteLight>>>(mm2px(Vec(35, 5 + i * 8)), module, Frisbee::GATE_PARAMS + i, Frisbee::GATE_LIGHTS + i));
			addOutput(createOutputCentered<ThemedPJ301MPort>(mm2px(Vec(45, 5 + i * 8)), module, Frisbee::STEP_OUTPUTS + i));
		}

		addParam(createParamCentered<Trimpot>(mm2px(Vec(5.0, 15 + 4 * 8)), module, Frisbee::STEPS_PARAM));
		addParam(createParamCentered<VCVButton>(mm2px(Vec(5.0, 15 + 5 * 8)), module, Frisbee::START_PARAM));

		addParam(createLightParamCentered<VCVLightButton<MediumSimpleLight<WhiteLight>>>(mm2px(Vec(5.0, 15 + 6 * 8)), module, Frisbee::LOOP_PARAM, Frisbee::LOOP_LIGHT));
		addInput(createInputCentered<ThemedPJ301MPort>(mm2px(Vec(5.0, 15 + 7 * 8)), module, Frisbee::START_INPUT));
		addOutput(createOutputCentered<ThemedPJ301MPort>(mm2px(Vec(5.0, 15 + 10 * 8)), module, Frisbee::TRIG_OUTPUT));

	}

	void appendContextMenu(Menu* menu) override {
		Frisbee* module = dynamic_cast<Frisbee*>(this->module);
		assert(module);

		menu->addChild(new MenuSeparator);

		menu->addChild(createBoolPtrMenuItem("Clock passthrough", "", &module->clockPassthrough));

		menu->addChild(new MenuSeparator);

		menu->addChild(createMenuItem("Rotate left", "",
			[=]() {module->rotateStates(-1);}
		));

		menu->addChild(createMenuItem("Rotate right", "",
			[=]() {module->rotateStates(1);}
		));
	}
};



Model* modelFrisbee = createModel<Frisbee, FrisbeeWidget>("Frisbee");
