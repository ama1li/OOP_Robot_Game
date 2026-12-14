#include "random_source.h"
#include <cstdint>

RandomSource::RandomSource()
	: engine_(std::random_device{}()) {
}

RandomSource::RandomSource(unsigned int seed)
	: engine_(seed) {
}

int RandomSource::NextInt(int minimum, int maximum) {
	if (maximum <= minimum) {
		return minimum;
	}
	// Rejection sampling gives the same results for the same engine state.
	const std::uint64_t range = static_cast<std::int64_t>(maximum) - minimum + 1;
	const std::uint64_t limit = (std::uint64_t{ 1 } << 32) / range * range;
	std::uint64_t value;
	do {
		value = engine_();
	} while (value >= limit);
	return static_cast<int>(static_cast<std::int64_t>(minimum) +
		static_cast<std::int64_t>(value % range));
}
