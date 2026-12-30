// Copyright (C) 2020-2026 Parabola Research Limited
// SPDX-License-Identifier: MPL-2.0

#pragma once

#include "Fourier.h"
#include "Grain.h"
#include "Phase.h"

#include <Eigen/Core>

namespace Bungee {

struct Synthesis
{
	struct Temporal;

	Eigen::ArrayX<Phase::Type> delta;

	// Per bin: the last measured phase advance of its partial per synthesis hop, less the bin centre's.
	Eigen::ArrayX<Phase::Type> deviation;
	// Per partial, this grain's value of the same.
	Eigen::ArrayX<Phase::Type> nextDeviation;
	// Bins from 0 that hold a value from the latest continuous grain that was not a jump; none after a reset.
	int deviationBins{};

	Synthesis(int log2TransformLength)
	{
		Fourier::resize<true>(log2TransformLength, 1, delta);
		Fourier::resize<true>(log2TransformLength, 1, deviation);
		Fourier::resize<true>(log2TransformLength, 1, nextDeviation);
		deviation.setZero();
		nextDeviation.setZero();
	}

	// glideStep: the most a carried phase offset moves towards zero per grain at unity, in Phase::Type units.
	void synthesise(int log2SynthesisHop, Grain &grain, Grain &previous, int glideStep);

	void glideToUnity(int log2SynthesisHop, Grain &grain, const Grain &previous, int glideStep);
};

} // namespace Bungee
