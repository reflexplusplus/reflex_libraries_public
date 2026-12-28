#pragma once

#include "../product.h"




//
//Util

REFLEX_NS(ULM::Detail)

inline WString MakeProductPath(const CString::View & vendor, const CString::View & product, const WString::View & filename)
{
	return Reflex::Bootstrap::Detail::MakeProductPath(System::kPathUserData, vendor, product, filename);
}


bool ValidateEmail(const CString::View & email);

bool ValidateLicenceCode(const CString::View & key);

bool ValidatePassword(const CString::View & key);


UInt32 FromUnixTimestamp(UInt64 unixtimestamp);

UInt64 ToUnixTimestamp(UInt32 ulmtimestamp);

Key32 GetLicenceInfoKey();


void Notify(Product & product);

REFLEX_END
