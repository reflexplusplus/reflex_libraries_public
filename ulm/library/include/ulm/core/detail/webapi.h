#pragma once

#include "configuration.h"




//
//HTTP

REFLEX_NS(ULM::Detail)

REFLEX_DECLARE_KEY32(task);
REFLEX_DECLARE_KEY32(auth);
REFLEX_DECLARE_KEY32(email);
REFLEX_DECLARE_KEY32(password);
REFLEX_DECLARE_KEY32(status);
REFLEX_DECLARE_KEY32(data);

REFLEX_DECLARE_KEY32(Login);

constexpr Key32 kError = K32("Error");

Optional<Data::PropertySet> Post(System::HttpConnection & http, const Configuration & config, Key32 endpoint, Key32 task, Data::PropertySet & request);

// Blocking RBO requests. An unset result means transport failure or an invalid reply.
// A valid reply includes "status" even on account errors. No desktop session is read or changed.
Optional<Data::PropertySet> Login(System::HttpConnection & http, const Configuration & config, CString::View email, CString::View password);

Optional<Data::PropertySet> CreateAccount(System::HttpConnection & http, const Configuration & config, CString::View email, CString::View firstname, CString::View lastname);

Optional<Data::PropertySet> RequestTrial(System::HttpConnection & http, const Configuration & config, Data::Archive::View auth, UInt32 productid, Key32 flavour);

Optional<Data::PropertySet> GetCatalogue(System::HttpConnection & http, const Configuration & config, bool skus, Data::Archive::View auth);

Optional<Data::PropertySet> Custom(System::HttpConnection & http, const Configuration & config, Data::Archive::View auth, Key32 task, WillRetain <Data::PropertySet> request);

Optional<Data::PropertySet> Authenticate(System::HttpConnection & http, const Configuration & config, Data::Archive::View token, ArrayView <CString::View> fields);

Optional<Data::PropertySet> Logout(System::HttpConnection & http, const Configuration & config, Data::Archive::View token);

// Returns the complete reply, including application-level errors.
[[nodiscard]] Unretained <Async::Task> ActivationRequest(Key32 task, const Data::PropertySet & request);

REFLEX_END
