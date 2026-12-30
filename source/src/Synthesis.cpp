// Copyright (C) 2020-2026 Parabola Research Limited
// SPDX-License-Identifier: MPL-2.0

#include "Synthesis.h"

#include "Dispatch.h"
#include "Grains.h"
#include "Stretch.h"
#include "log2.h"

namespace Bungee {

static constexpr int flagReverse0 = 1 << 0;
static constexpr int flagReverse1 = 1 << 1;

struct Synthesis::Temporal
{
	template <int index>
	static void special(int log2SynthesisHop, Grain &grain, Grain &previous, Synthesis &synthesis)
	{
		typedef Stretch::Time<!!(index & flagReverse0), !!(index & flagReverse1)> StretchTime;

		const StretchTime stretchTime(log2SynthesisHop, grain.analysis.hop, previous.analysis.hop);

		BUNGEE_ASSERT1(grain.partials.back().end == grain.validBinCount);

		auto &delta = synthesis.delta;
		// One bin's centre frequency advances by this much per synthesis hop.
		constexpr int binAdvance = 0x10000 >> -Stretch::Time<false, false>::log2SynthesisHopRevolution;

		for (int i = 0; i < grain.partials.size(); ++i)
		{
			const auto peak = grain.partials[i].peak;

			const Phase::Type offset = StretchTime::offset(grain.phase[peak], previous.phase[peak]);
			const Phase::Type stretched = stretchTime.delta(grain.phase[peak], previous.phase[peak], peak);
			Phase::Type advance = stretched;
			if (grain.jumped)
				// This grain's audio and the previous one's are from unrelated places: keep the last measured advance. A
				// bin that none was measured for advances at its centre frequency.
				advance = Phase::Type(peak * binAdvance + (peak < synthesis.deviationBins ? synthesis.deviation[peak] : 0));
			else
				synthesis.nextDeviation[i] = Phase::Type(stretched - peak * binAdvance);
			delta[i] = previous.rotation[peak] - offset + advance;
			BUNGEE_ASSERT2(!grain.passthrough || !delta[i]);

			delta[i] -= grain.rotation[peak];
		}
	}
};

// At speed 1 and pitch 1 an exact copy of the source needs every rotation to be zero, but temporal coherence carries
// any offset for ever (left by a position jump, or by another speed or pitch). Move each partial's offset towards zero
// by at most glideStep per grain, the shorter way round: a bounded, temporary frequency shift.
void Synthesis::glideToUnity(int log2SynthesisHop, Grain &grain, const Grain &previous, int glideStep)
{
	if (grain.jumped || grain.request.speed != 1. || grain.request.pitch != 1. || previous.request.speed != 1. || previous.request.pitch != 1.)
		return;
	if (grain.analysis.hop != (1 << log2SynthesisHop))
		return;

	for (int i = 0; i < grain.partials.size(); ++i)
	{
		const auto peak = grain.partials[i].peak;
		const int offset = Phase::Type(grain.rotation[peak] + delta[i]);
		const int target = offset > glideStep ? offset - glideStep : offset < -glideStep ? offset + glideStep :
		                                                                                  0;
		delta[i] = Phase::Type(delta[i] + target - offset);
	}
}

void Synthesis::synthesise(int log2SynthesisHop, Grain &grain, Grain &previous, int glideStep)
{
	Stretch::Frequency(grain.analysis.speed)(grain.validBinCount, grain.rotation, grain.phase);
	BUNGEE_ASSERT2(!grain.passthrough || grain.rotation.topRows(grain.validBinCount).isZero());

	if (grain.continuous)
	{
		int index = 0;
		if (grain.reverse())
			index |= flagReverse0;
		if (previous.reverse())
			index |= flagReverse1;

		static constexpr Dispatch<Temporal, 4> dispatch;
		dispatch[index](log2SynthesisHop, grain, previous, *this);

		if (!grain.jumped)
		{
			int n = 0;
			for (int i = 0; i < grain.partials.size(); ++i)
				do
					deviation[n] = nextDeviation[i];
				while (++n < grain.partials[i].end);
			deviationBins = n;
		}

		glideToUnity(log2SynthesisHop, grain, previous, glideStep);
	}
	else
	{
		// Nothing measured before a reset, a flush or the first grain describes the audio that follows.
		deviationBins = 0;

		for (int i = 0; i < grain.partials.size(); ++i)
			delta[i] = -grain.rotation[grain.partials[i].peak];
	}

	for (int i = 0, n = 0; i < grain.partials.size(); ++i)
		do
		{
			grain.rotation[n] += delta[i];
			BUNGEE_ASSERT1(!grain.passthrough || !grain.rotation[n]);
		} while (++n < grain.partials[i].end);

	BUNGEE_ASSERT2(!grain.passthrough || grain.rotation.topRows(grain.validBinCount).isZero());

	const auto mNyquist = Fourier::binCount(grain.log2TransformLength) - 1;
	grain.rotation[mNyquist] = grain.rotation[mNyquist - 1];
}

} // namespace Bungee
