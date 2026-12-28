#pragma once

#include "detail/configuration.h"




//
//Configuration

REFLEX_NS(ULM)

struct ProductDescription
{
	UInt32 id = 0;
	CString vendor;
	CString name;
	Key32 flavour = kStandard;
};

struct Configuration : public Detail::Configuration
{
	// Returns the defaults for the linked backend.
	static Configuration Default();

	static CString GetMachineDescription();

	ProductDescription main_product;

	FunctionPointer<void(Data::Archive &)> transform_login = nullptr;

	FunctionPointer <CString()> get_machine_description = &GetMachineDescription;

	FunctionPointer<Unretained<File::PersistentPropertySet>(UInt32, CString::View, CString::View)> restore_prefs = nullptr;
	FunctionPointer<void(Product &)> store_prefs = nullptr;

	Float32 demo_duration = REFLEX_DEBUG ? 60.0f : 3600.0f;
};

void UseBootstrapPrefs(Configuration & config);	//Use Bootstrap::global preferences for the main product

// Retain the main product until all sub-products have been released.
Unretained<Product> Start(const Configuration & config);

Unretained<Product> RegisterSubProduct(const ProductDescription & description);

ConstRef <Configuration> GetConfiguration();

bool IsAwake();

REFLEX_END
