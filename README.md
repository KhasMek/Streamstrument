# Streamstrument

Turn web radio into ambient drones!

## Vibe Coding Notice

Claude was used throughout this project to assist in, and expedite development. If you have moral obligations to AI being used as a development tool, you may want to skip this project.

## Overview

A software instrement (AUi, VSTi) that enables the user to load any audio stream directly into their DAW

## Features

- **Curated streams:** Streamstrument comes with a curated list of web radio stations that broadcast field recordings and other ambient/ambient adjacent sounds to use as a base.
- **Multiple stream format support:** Streamstrument currently supports MP3, OGG, and AAC streams. This should cover the vast majority of web radio streams.
- **Standalone support:** Import the VST or AU directly into your DAW of choice, or use the standalone app as a web radio client for when you just need some background music, field recordings, or drone action in your life.
- **Cross platform support:** Streamstrument is currently supported by Windows, MacOS, and Linux. Limited Windows and Linux testing has been performed at this point, so please file any issues you may encounter.
- **Limited FX:** You can adjust the pitch and speed of the streams independently as well as independent control of high and low pass filters with resnonance. It should be noted if you incrase the speed too much, you will likely run out of buffer. Its just how time works, I can't change that.
- **Loop stream:** Loop stream allows you to capture the last N second of the stream and seamlessly transition it into a looped recording. Options are available to continue buffering the stream in the background (for a seamless transition back to the stream), or to disconnect the stream to save on bandwidth and other resources.
- **MIDI control:** MIDI controls are available to trigger the loop recording, select a specific stream from the list, and program changes allow to go to the previous or next stream in the list. All other controls can be modulated via MIDI learn in your DAW of choice.
- **User streams:** User can add, or otherwise manage a list of custom streams in the Streamstrument selection list. This is currently maxxed out at 127 (because of the PC command). 

## Use

## Build

## Contribute
