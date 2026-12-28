#pragma once

#include "../defines.h"




//
//Configuration

REFLEX_NS(ULM::Detail)

struct Configuration
{
	static void InitDefaults(Configuration & config);

	FunctionPointer<CString()> get_host = nullptr;
	FunctionPointer<CString(Key32)> get_route = nullptr;
	FunctionPointer<Data::Archive()> get_api_secret = nullptr;
};

REFLEX_END
