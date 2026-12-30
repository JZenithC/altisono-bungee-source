// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.
//
// Copyright (C) 2020-2026 Parabola Research Limited
// Changes by Altisono, 2026
// SPDX-License-Identifier: MPL-2.0
//
// This file repeats Bungee's preroll arithmetic (src/Timing.cpp, src/Resample.h, src/log2.h) in JavaScript, and Altisono includes it.

// Timing::preroll for the equal-rate SampleRates{R,R} wrapper, autoOut.
function prerollAnchorExpected(inputRateHz, outputRateHz, hopAdjust, hostS, speed, pitchRatio) {
  // log2<true>(input) = bit_width(x) - 1, by doubling (never a bitwise op).
  let y = 0;
  let v = 1;
  while (v * 2 <= inputRateHz) { v = v * 2; y = y + 1; }
  const log2SynthesisHop = y - 6 + hopAdjust;
  // The exact C++ integer shift 1 << log2SynthesisHop.
  let unitShift = 1;
  for (let i = 0; i < log2SynthesisHop; i++) unitShift = unitShift * 2;
  // Resample::Operations::setup; pitch * R / R is NOT the identity on binary64.
  const resampleRatio = (pitchRatio * inputRateHz) / outputRateHz;
  let setupResult;
  if (resampleRatio === 1) setupResult = inputRateHz / outputRateHz;
  else setupResult = inputRateHz / outputRateHz / resampleRatio;
  const unitHop = unitShift * setupResult;
  const inputHop = unitHop * speed;
  return hostS - inputHop;
}
