#pragma once

#include "[require].h"




//
//Defines

REFLEX_NS(ULM)

REFLEX_DECLARE_KEY32(ProductInfo);
REFLEX_DECLARE_KEY32(vendor);
REFLEX_DECLARE_KEY32(name);

REFLEX_DECLARE_KEY32(UserID);
REFLEX_DECLARE_KEY32(User);
REFLEX_DECLARE_KEY32(LicenceID);
REFLEX_DECLARE_KEY32(Serial);

REFLEX_DECLARE_KEY32(MachineDescription);
REFLEX_DECLARE_KEY32(ProductID);
REFLEX_DECLARE_KEY32(FlavourID);
REFLEX_DECLARE_KEY32(Type);
REFLEX_DECLARE_KEY32(Expires);
REFLEX_DECLARE_KEY32(ActivationID);

REFLEX_DECLARE_KEY32(Success);
REFLEX_DECLARE_KEY32(ErrorNoConnection);

REFLEX_DECLARE_KEY32(Standard);

typedef UInt32 ActivationStatus;
extern const ActivationStatus & kActivationStatusNone;
extern const ActivationStatus & kActivationStatusDemo;
extern const ActivationStatus & kActivationStatusFull;

enum ResultStatus
{
	kResultNoConnection,
	kResultFail,
	kResultSuccess,
};

constexpr auto kUserEndpoint = K32("user");
constexpr auto kActivationEndpoint = K32("activation");
constexpr auto kProductsEndpoint = K32("products");

class Product;

typedef Array <WString> Message;

typedef Function <void()> Callback;

typedef Function <void(ResultStatus, Key32, const Message&)> ResultCallback;

struct Result : Object
{
	REFLEX_OBJECT(ULM::Result, Object);

	ResultStatus status = kResultNoConnection;
	Key32 code = kNullKey;
	Message message;
};

struct LoginResult : Result
{
	REFLEX_OBJECT(ULM::LoginResult, Result);

	UInt32 userid = 0;
	Data::Archive auth;
};

extern const WString::View kNoConnection;

REFLEX_END
