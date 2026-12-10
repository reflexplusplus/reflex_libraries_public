#pragma once

#include "[require].h"




//
//Primary API

REFLEX_NS(DSP)

void RegisterNullSample(File::ResourcePool::Lock & lock);

void UnregisterNullSample(File::ResourcePool::Lock & lock);

void PurgeSamples(File::ResourcePool::Lock & lock);

extern const Reflex::Detail::Module & module;

REFLEX_END
