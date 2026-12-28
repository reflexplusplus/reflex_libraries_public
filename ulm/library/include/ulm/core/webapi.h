#pragma once

#include "configuration.h"




//
//Helpers

REFLEX_NS(ULM)

[[nodiscard]] Unretained<Async::Task> Login(CString::View email, CString::View password);	//-> LoginResult

[[nodiscard]] Unretained<Async::Task> CreateAccount(CString::View email, CString::View firstname, CString::View lastname);	//-> Result

[[nodiscard]] Unretained<Async::Task> RequestTrial(Data::Archive::View auth, UInt32 productid, Key32 flavour);	//-> Result

// Returns a PropertySet of products or SKUs. Only SKU requests use auth.
[[nodiscard]] Unretained<Async::Task> GetCatalogue(bool skus, Data::Archive::View auth = {});

// Empty auth allows anonymous requests. On success the payload is the extension's data PropertySet.
[[nodiscard]] Unretained<Async::Task> Custom(Data::Archive::View auth, Key32 task, WillRetain <Data::PropertySet> request);

REFLEX_END
