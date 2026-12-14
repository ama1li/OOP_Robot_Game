#ifndef RANDOM_SOURCE_H_
#define RANDOM_SOURCE_H_

#include <random>

class RandomSource {
public:
	RandomSource();
	explicit RandomSource(unsigned int seed);
	int NextInt(int minimum, int maximum);

private:
	std::mt19937 engine_;
};

#endif