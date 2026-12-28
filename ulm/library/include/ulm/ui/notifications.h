#pragma once

#include "[require].h"




//
//Primary API

REFLEX_NS(ULM)

REFLEX_DECLARE_KEY32(Notification);

void AttachNotificationHandler(GLX::Object & object);

bool EmitNotification(GLX::Object & src, WString::View msg);

void EmitGlobalNotification(WString::View msg);

REFLEX_END
