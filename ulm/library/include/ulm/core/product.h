#pragma once

#include "defines.h"




//
//Product

class ULM::Product : public Data::PropertySet
{
public:

	REFLEX_OBJECT(ULM::Product, Data::PropertySet);

	static Product & null;

	struct DemoSession : public Object
	{
		virtual Float32 GetRemainingTime() const = 0;
	};

	using TestObject = DemoSession;	//legacy name

	using DemoStartCallback = Function <void(DemoSession&)>;
	using DemoEndCallback = Function <void()>;
	using ActivateCallback = ResultCallback;
	using CreateOfflineRequestCallback = Function <void(const Data::Archive::View&)>;

	
	
	//global
	
	static void Enumerate(const Function <void(Product&)> & callback);

	

	//product info

	virtual UInt32 GetID() const = 0;

	virtual Pair <CString::View> GetName() const = 0;

	virtual Key32 GetDefaultFlavour() const = 0;



	//activation

	virtual Unretained <Object> AutoActivate(const ActivateCallback & callback = {}) = 0;	//works if logged in

	virtual Unretained <Object> Activate(const CString::View & email, const CString::View & key, bool pwd, const ActivateCallback & callback = {}) = 0;

	virtual Unretained <Object> CreateOfflineRequest(const CString::View & email, const CString::View & serial, const CreateOfflineRequestCallback & callback) = 0;

	virtual Unretained <Object> SubmitOfflineResponse(const Data::Archive::View & response, const ActivateCallback & callback) = 0;

	virtual Unretained <Object> Deactivate(const ActivateCallback & callback) = 0;

	virtual Unretained <Object> Validate(const ActivateCallback & callback) = 0;

	// Retain the returned operation for the duration of the demo.

	virtual Unretained <Object> StartDemo(Key32 flavour, const DemoStartCallback & onstart, const DemoEndCallback & timeout) = 0;

	virtual Pair <ActivationStatus,Key32> GetActivationStatus() const = 0;


	
	//prefs

	const AlreadyRetained <File::PersistentPropertySet> prefs;



protected:

	explicit Product(File::PersistentPropertySet & prefs) : prefs(prefs) {}

};

REFLEX_SET_TRAIT(ULM::Product, IsSingleThreadExclusive);
REFLEX_EXTERN_NULL(ULM::Product::DemoSession);
REFLEX_SET_TRAIT(ULM::Product::DemoSession, IsSingleThreadExclusive);

REFLEX_NS(ULM)

Unretained <Object> CreateActivationStatusListener(Product & product, const Function<void(ActivationStatus status, Key32 flavour)> & listener);

ConstAlreadyRetained <Data::PropertySet> GetLicenceInfo(const Product & product);

REFLEX_END
