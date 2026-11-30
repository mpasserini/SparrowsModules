# Sparrows plugins User Manual

Sparrows plugins is a compact family of 16-step modules for VCV Rack 2.4 or later. They are designed to work together or with modules from other manufacturers: feed a master clock into the sequencers, send their CV or triggers to oscillators and envelopes, and use Run, Reset, and End of Cycle connections to keep the rack synchronized.

## Clockode

![description](images/clockode.png)

Clockode is a 16-step clock generator and clocked trigger sequencer. Use it as a master clock, or feed it an external clock and use it to redistribute or slightly shift the timing of individual steps.

### Controls

- **Tempo:** Sets the internal clock rate. It ranges from 15 to 240 BPM.
- **Tempo input:** CV control for the internal clock frequency.
- **Steps:** Selects 1–16 active positions.
- **Steps input:** CV control for the active step count.
- **Clock:** Press to advance or generate one clock event. With an external clock connected, it can manually inject an edge.
- **Run:** Starts or stops the sequence.
- **Per-step offset:** A horizontal timing trimmer for each step, from −50% to +50% of one clock period. Negative values fire early; positive values fire late.
- **Step buttons:** Enable or disable the trigger on each step.
- **Run output:** Emits a short pulse when Run changes.
- **Trigger output:** The trigger/gate at the currently active step.
- **Step 1–16 outputs:** Emit 10 V, 1 ms triggers independently of the active pattern buttons.

### Typical use

1. Leave the Clock input disconnected for a free-running internal clock.
2. Set Tempo and Steps.
3. Enable the pattern buttons for the steps that should produce a trigger.
4. Connect the Trigger output to a percussion envelope or gate input.
5. Use each Step output as an accent, modulation, or scene trigger at that exact sequence position.

To use an external master clock, connect it to Clock. The internal Tempo control and Tempo input are then bypassed.

### Shifted timing

Set each step offset so a row is slightly early or late relative to the main clock. This is useful for swing-like timing, pickup accents, or staggered modulation. Offsets for step 1 do not affect timing until the sequence reaches step 1; because timing is calculated for the next step, audition the sequence and listen for the intended musical offset.

## Gatto

![description](images/gatto.png)

Gatto converts a clock stream into a 16-step gate pattern. Every step can have a gate duration between 0% and 100% of the measured clock period, making short staccato patterns or overlapping legato-like gates easy to program.

### Controls and inputs

- **Steps:** Selects 1–16 active positions.
- **Steps input:** CV control for the active step count.
- **Clock:** Manual clock advance, or a useful trigger check while working in a patch.
- **Clock input:** External clock source.
- **Run input:** Rising edge toggles Run.
- **Reset input:** Rising edge restarts at step 1.
- **Gate-length trimmers:** Set each step from 0% to 100% of the previous measured clock period.
- **Gate output:** 10 V gate for the active step duration.
- **EOC output:** 10 V, 1 ms pulse when the pattern wraps.

### Typical use

1. Connect a master clock to Clock.
2. Set Steps to the desired bar length.
3. Set each step trimmer: 25% for short gates, 50% for normal pulses, 100% for sustained gates.
4. Connect Gate to an envelope generator or the gate input of a voice.
5. Connect EOC to a downstream reset or pattern trigger if another sequencer should start on the next cycle.

Gatto opens the gate for the set fraction of the previous clock interval. With a regular external clock, the gate length is therefore stable. A value of 0% creates no gate.

## Gatto2

![description](images/gatto2.png)

Gatto2 converts a clock stream into a 16-step gate pattern. It works like Gatto, but each step sets an absolute gate duration from 0 to 2 seconds instead of a percentage of the clock period.

### Controls and inputs

- **Steps:** Selects 1–16 active positions.
- **Steps input:** CV control for the active step count.
- **Clock:** Manual clock advance, or a useful trigger check while working in a patch.
- **Clock input:** External clock source.
- **Run input:** Rising edge toggles Run.
- **Reset input:** Rising edge restarts at step 1.
- **Gate-length trimmers:** Set each step from 0 to 2 seconds.
- **Gate output:** 10 V gate for the active step duration.
- **EOC output:** 10 V, 1 ms pulse when the pattern wraps.

### Typical use

1. Connect a master clock to Clock.
2. Set Steps to the desired cycle length.
3. Set each step trimmer to the required gate duration in seconds.
4. Connect Gate to an envelope generator or the gate input of a voice.
5. Connect EOC to a downstream reset or pattern trigger if another sequencer should start on the next cycle.

Gatto2 opens the gate for the configured duration regardless of the incoming clock period. If the next clock arrives before the gate expires, the new step replaces the remaining gate time. A value of 0 seconds creates no gate.

Use Gatto for gate lengths relative to the clock tempo; use Gatto2 for fixed gate lengths in seconds.

## Civciv

![description](images/civciv.png)

Civciv is a 16-step 1 V/oct CV sequencer for pitch. It combines per-step fine pitch, octave selection, quantization, and optional portamento between steps.

### Controls and inputs

- **Steps:** Selects 1–16 active positions.
- **Steps input:** CV control for the active step count.
- **Fine pitch trimmers:** Set the per-step pitch position within the selected scale or voltage range.
- **Octave switches:** Add 0 V, 1 V, or 2 V to a step.
- **Quantization:** Sets the scale division. A value of 1 is untuned 0 V; values above 1 divide the fine-pitch range into that number of subdivisions. With 12, one V is divided into 12 semitone steps.
- **Slide time:** Sets portamento duration from 0 to 2 seconds.
- **Slide buttons:** Enable portamento for the highlighted step. The motion interpolates from the current step toward the next active step.
- **Clock:** Manual clock advance.
- **Clock input:** External clock source.
- **Run input:** Rising edge toggles Run.
- **Reset input:** Rising edge restarts at step 1.
- **CV output:** Quantized or unquantized 1 V/oct CV.
- **EOC output:** 10 V, 1 ms pulse at the end of a cycle.

### Pitch and quantization

The fine pitch control displays its resulting voltage or scale position. With Quantization set to 12, 1 V spans 12 semitone divisions. Octave switches add whole volts, so the total range can reach 2 V plus a pitch fraction.

Set Quantization to 0 for unquantized voltage. Set it to 1 for a fixed 0 V position per octave. Higher values create microtonal or custom divisions. Consult the parameter tooltip for the exact fraction and voltage of the highlighted step.

### Portamento

Enable Slide on a step to glide toward the next active step. If Slide time is greater than 0, the module uses that fixed duration. If it is set to 0, the module uses the measured period of the clock as the slide duration.

### Typical use

1. Connect a clock to Clock.
2. Set Quantization to 12 for semitone playback.
3. Set octave switches and fine-pitch trimmers to form a melody.
4. Connect CV to a 1 V/oct oscillator input.
5. Enable Slide on selected steps for legato movement.
6. Connect EOC to Reset or a modulation source for cycle-synchronous behavior.

## Triggo


![description](images/triggo.png)

Triggo is a compact, pattern-driven 16-step trigger sequencer. It is especially useful for drum accents, rhythm patterns, retriggers, and gate/trigger division.

### Controls and inputs

- **Steps:** Selects 1–16 active positions.
- **Steps input:** CV control for the active step count.
- **Run:** Starts or stops the sequence; the Run input can toggle it by trigger.
- **Clock:** Manual clock advance.
- **Clock input:** External clock source.
- **Reset input:** Rising edge returns to step 1.
- **Pattern buttons:** Enable a 10 V trigger on an individual step.
- **Accent trigger output:** Emits a trigger only when the active step is enabled.
- **EOC output:** Emits a trigger when the sequence wraps.

### Typical use

1. Connect a master clock, normally at 16th-note or the desired subdivision.
2. Set Steps to 16 for a full pattern or fewer for a shorter cycle.
3. Click on a pattern of active steps.
4. Send Accent Trigger to a drum input, envelope, or clock divider.
5. Use EOC to reset downstream sequencers or trigger a bar-scale event.

In the right-click menu, **Clock passthrough** makes the output follow the incoming clock gate instead of emitting a standard 1 ms trigger pulse.

## Frisbee


![description](images/frisbee.png)

Frisbee is a 16-step trigger sequencer with a variable internal clock. Instead of dividing a master clock, each step defines its own duration in seconds. It is useful for free-time rhythms, polyrhythm-like phrases, sound effects, and sequenced scenes.

### Controls and inputs

- **Steps:** Selects 1–16 active positions.
- **Per-step length:** Sets the time spent on that step from 0 to 2 seconds. The default is 0.3 seconds.
- **Start:** Starts from step 1. A rising trigger at Start input performs the same action.
- **Loop:** Toggles looping on and off.
- **Pattern buttons:** Enable or disable the trigger/gate for a step.
- **Step 1–16 outputs:** Emit a 10 V, 1 ms trigger when that numbered step begins.
- **Trigger output:** Emits a trigger or gate for enabled steps, according to the active pattern and clock-passthrough setting.

### Typical use

1. Set the number of Steps.
2. Set the duration of every active step in seconds.
3. Click Pattern buttons for the steps that should trigger.
4. Enable Loop for continuous playback or disable it for one-shot playback.
5. Trigger Start by button or external trigger.
6. Use the individual Step outputs for exactly timed events, or Trigger for a selectable accent pattern.

Frisbee advances only after the active step’s duration expires. When Loop is disabled, the sequence stops after the final step ends. When Loop is enabled, it returns to step 1. There is no external clock input; the step-duration controls are the clock.
