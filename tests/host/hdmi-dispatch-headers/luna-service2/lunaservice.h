#pragma once
#include <glib.h>
struct LSHandle{};struct LSMessage;struct LSError{int error_code;};using LSMessageToken=unsigned long;
constexpr LSMessageToken LSMESSAGE_TOKEN_INVALID=0;
using LSFilterFunc=bool(*)(LSHandle*,LSMessage*,void*);
enum LSMethodFlags { LUNA_METHOD_FLAGS_NONE=0 };
struct LSMethod { const char* name; LSFilterFunc function; LSMethodFlags flags; };
struct LSSignal;
struct LSProperty;
extern "C"{
bool LSRegisterCategory(LSHandle*,const char*,LSMethod*,LSSignal*,LSProperty*,LSError*);
bool LSCategorySetData(LSHandle*,const char*,void*,LSError*);
const char* LSMessageGetCategory(LSMessage*);
const char* LSMessageGetMethod(LSMessage*);
void LSErrorInit(LSError*);void LSErrorFree(LSError*);bool LSRegisterPubPriv(const char*,LSHandle**,bool,LSError*);
const char* LSHandleGetName(LSHandle*);bool LSGmainContextAttach(LSHandle*,GMainContext*,LSError*);
bool LSSetDisconnectHandler(LSHandle*,void(*)(LSHandle*,void*),void*,LSError*);
bool LSCallOneReply(LSHandle*,const char*,const char*,LSFilterFunc,void*,LSMessageToken*,LSError*);
bool LSCall(LSHandle*,const char*,const char*,LSFilterFunc,void*,LSMessageToken*,LSError*);
bool LSMessageIsHubErrorMessage(LSMessage*);
LSMessageToken LSMessageGetResponseToken(LSMessage*);
const char* LSMessageGetSenderServiceName(LSMessage*);
const char* LSMessageGetSender(LSMessage*);
bool LSCallCancel(LSHandle*,LSMessageToken,LSError*);bool LSUnregister(LSHandle*,LSError*);const char* LSMessageGetPayload(LSMessage*);
}
