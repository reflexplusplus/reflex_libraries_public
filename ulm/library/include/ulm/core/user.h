#pragma once

#include "detail/webapi.h"




//
//User

REFLEX_NS(ULM)

// Call on the main thread after a successful Login to persist the credentials.
void StoreLogin(const LoginResult & result);

void Logout();


UInt32 GetUserID();

Data::Archive::View GetUserLogin();


Unretained <Object> CreateLoginListener(const Callback & callback);

REFLEX_END
