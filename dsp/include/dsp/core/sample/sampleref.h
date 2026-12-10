#pragma once

#include "../sample.h"




//
//declarations

namespace DSP
{

	struct SampleRef;

}




//
//SampleRef

struct DSP::SampleRef
{
	SampleRef(const Sample & sample, const Pair <Int> & trim, bool loop)
		: sample(sample)
		, trim(trim)
		, loop(loop)
	{
	}

	SampleRef()
		: SampleRef(Sample::null, { 0, 1 }, false)
	{
	}

	SampleRef(const Sample & sample)
		: SampleRef(sample, {0, Int(sample.length)}, false)
	{
	}

	SampleRef(ConstReference <Sample> && temp)
		: sample(std::move(temp))
		, trim({ 0, Int(sample->length) })
		, loop(false)
	{
	}

	ConstReference <Sample> sample;
	Pair <Int> trim;
	bool loop;
};
