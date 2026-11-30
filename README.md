# Sparrows plugins — VCV Rack Modules

**Sparrows plugins** is a collection of free, open-source modules for [VCV Rack](https://vcvrack.com), built around a family of compact step sequencers.

Requires VCV Rack v2.4.0 or later.

## Modules description

### Clockode
A 16-step **clock source with shiftable step timing**. It generates its own clock (adjustable Tempo) or can be driven by an external clock, and outputs a trigger for each of the 16 steps. Step count is also CV-controllable.

### Gatto
A 16-step **gate sequencer** with variable step length. Each step has a trimmer to set its gate duration (0–100% of the previous clock period), so you can go from tight ticks to overlapping legato gates. Gate output drives envelopes, or anything else that reacts to gates.

### Gatto2
A 16-step **gate sequencer** with variable step length. Unlike Gatto, each step trimmer sets an absolute gate duration from 0 to 2 seconds, independent of the incoming clock period. Gate output drives envelopes, or anything else that reacts to gates.

### Civciv
A 16-step **CV sequencer** for pitches, with per-step octave switches, quantization to semitones or microtonal scales (adjustable quantization setting), and a Slide (portamento) control with adjustable slide time. Outputs a CV signal.

### Triggo
A compact 16-step **trigger sequencer**. Click in a pattern, set the number of steps, and it fires triggers on the active steps — a simple and fast way to program percussion or rhythmic accents.

### Frisbee

A 16-step trigger sequencer with internal variable clock. The 16 step knobs indicate the time each step takes (0 to 2sec). The sequence can be started or looped.

## User manual
For detailed controls, signal connections, see the **[Sparrows plugins User Manual](MANUAL.md)**.

## Building and installing

This plugin uses the standard VCV Rack plugin build system. From the root of this repository, run:

```bash
make clean && make dep && make -j 16 && make dist && make install
```

This will:

1. `make clean` — remove previous build artifacts
2. `make dep` — download and build the plugin dependencies
3. `make -j 16` — compile the plugin (using 16 parallel jobs)
4. `make dist` — package the plugin into a distributable `.vcvplugin` file
5. `make install` — install the plugin into your local VCV Rack plugins folder

For more details, see the [official plugin build instructions](https://vcvrack.com/manual/Building#Building-Rack-plugins).

## Changelog

See [CHANGELOG.md](CHANGELOG.md) for release history and recent changes.

## Screenshot
![description](images/modules.png)

## Donations

If you enjoy these modules, please consider supporting the author with a donation:

<a href="https://paypal.me/mp4ss" target="_donate"><img src="https://www.paypalobjects.com/en_AU/i/btn/btn_donateCC_LG.gif" border="0" alt="Donate with PayPal"/></a>


## Author

Created by [Marco Passerini](https://github.com/mpasserini).

## License

This plugin is licensed under the [GPL-3.0-or-later](LICENSE.md).


