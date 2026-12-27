# flamel

A simple, scriptable DAQ for CAEN digitizers: it configures the board, records
the waveforms and shows them live, all from the command line.

Flamel is written in C++ for laboratory work with photodetectors and low-noise
electronics: one command starts a run, one file contains all of it.

## Features

- Two readout backends behind the same interface:
  - digitizers of the x7xx series with waveform recording firmware, through
    the CAENDigitizer library (USB, optical link, VME);
  - the open FPGA digitizers of the x27xx series, over the network, through
    the CAEN FELib library. Written for the V2740, it should also work on the
    others, V2751 included.
- External, software and threshold trigger, with majority among channels.
- Threshold and DC offset for each channel.
- Live display of the waveforms (ROOT), prescaled so it does not slow the run.
- Output as WAV or as plain text (optionally gzipped), with the run metadata.
- Runs limited by number of events or by time; Ctrl-C closes the file cleanly.
- Emulation mode, to try the program and the analysis chain with no hardware.

## Build

Requirements: a C++ compiler, [ROOT](https://root.cern), Boost
program_options, libsndfile, PStreams, and the CAEN libraries (CAENVMELib,
CAENComm, CAENDigitizer, CAEN FELib with its Dig2 plug-in for the x27xx series).

    export CAEN_INC=/path/to/caen/include CAEN_LIB=/path/to/caen/lib
    export BOOST_INC=/usr/include BOOST_LIB=/usr/lib/x86_64-linux-gnu
    make

`root-config` must be in the `PATH`. `setup.sh` is an example for our setup.

## Usage

Channels 0 and 1, threshold at 8000 ADC counts on negative pulses, 10000 events
of 2000 samples each:

    ./flamel -C 0 -C 1 -T 8000 -g 2000 -e 10000 -f run.wav

The same on an x27xx board, for ten minutes (DC offset in percent of the range):

    ./flamel -H digitizer.example.org -C 0 -C 1 -T 8000 -D 50 -g 2000 -Q 600 -f run.wav

No hardware, no display:

    ./flamel -E -q -e 100 -f test.wav

Every option can also go in a file, read with `-o` (see `flamel.cfg`):

    channel-id=0
    channel-id=1
    channel-threshold=8000
    gate-width=2000

| Option | Meaning |
|---|---|
| `-l`, `-L`, `-N`, `-V` | link type (`usb2`, `pci`, `usb3`), link number, node, VME base address |
| `-H` | host name; selects the FELib backend |
| `-C`, `-T`, `-D` | channel, threshold (negative: disabled), DC offset; repeat for more channels |
| `-K` | positive pulses |
| `-m` | trigger majority |
| `-S`, `-n` | software trigger, NIM levels on the trigger input |
| `-g`, `-p` | record length in samples, post-trigger in percent |
| `-e`, `-Q` | stop after this many events, or seconds |
| `-f`, `-w`, `-t`, `-z` | output file, WAV, text, gzip (text only) |
| `-r`, `-c` | run number and comment, stored in the file |
| `-q`, `-R` | no display, display one event every R |

`./flamel --help` lists them all.

## Data format

The WAV file is a plain container: one channel, 16 bits, with run number, date,
comment, board, threshold and gate in its tags (`dump_wav_metadata.sh` prints
them). The sampling rate in the WAV header is in MHz.

Events follow one another. Each one is a header of 20 16-bit words and then the
samples (unsigned, `n_samples` for each channel, one channel after the other):

```c
uint16_t marker;         // 0xFFFF
uint16_t header_length;  // in 16-bit words
uint32_t counter;        // trigger counter of the board
uint32_t time_tag;       // trigger time of the board (lower 32 bits)
uint32_t n_samples;      // for each channel
uint32_t cpu_time_ms;    // since the start of the run
uint32_t n_channels;
uint32_t unused[4];
uint16_t samples[];
```

## Reading the data

- **R**: the [wavr](https://github.com/eto-/wavr) package.
- **C++**: `examples/wav_file.h`, a small reader based on libsndfile.
- **Python**: `examples/wav.py`:

```python
from wav import WAV

for header, channels in WAV({'file': 'run.wav'}):
    print(header.counter, channels[0].wav[:10])
```

## Who is who

The classes are named after characters who fit their job:

| Class | Job |
|---|---|
| `alchemy` | interface of the readout backends |
| `flamel` | x7xx digitizers |
| `stgermain` | x27xx open FPGA digitizers |
| `sibilla` | options, evoked from command line or file |
| `giotto` | draws the waveforms |
| `omero` | writes the story of the run to disk |
| `evaristo`, `aristotele` | the event and the run metadata |
| `attila` | logging and errors |

A new family of digitizers needs one more class derived from `alchemy`.

## License

GPL version 3, see `LICENSE`.
