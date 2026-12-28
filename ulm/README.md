# ULM

ULM connects Reflex applications to a service for user accounts, product licences and activation. You can make blocking account requests without starting a product session, or use the asynchronous API to manage a signed-in user and one or more products.

## Add ULM to a project

Include `ulm/library/package.cfg` and add the targets you need to your application’s dependencies. Regenerate the project after changing dependencies.

| Target | Provides | Depends on |
| --- | --- | --- |
| `UlmCore` | Account requests, product registry and shared APIs | Reflex |
| `UlmBasic` | Default routes, Basic activation and demo sessions | `UlmCore` |
| `UlmUi` | Shared dialogs, notifications and markup | `UlmCore` |

For the examples below, link `UlmBasic`. It supplies the configuration defaults even when you only use the blocking API. Add `UlmUi` for the shared dialogs.

The public SDK includes headers and UI sources. Extract the matching Windows, macOS or Linux library archive into the same directory for Debug and Release binaries. Leave `reflex_libraries_source` disabled when using these binaries.

If you only need markup, compile `ulm/library/src/ui/ulm_markup.cpp` directly and include `ulm/ui/markup.h`. Choose either individual UI sources or the complete `UlmUi` library to avoid duplicate definitions.

With a full source checkout, enable `reflex_libraries_source` to build the libraries through `ulm/library/project.cfg`. For manual builds, compile `ulm/library/src/ulm_core.cpp`, `ulm/library/src/ulm_basic.cpp` and optionally `ulm/library/src/ulm_ui.cpp`. Each includes its implementation files.

For Pro, include `ulm_pro/package.cfg` and link `UlmPro` in place of `UlmBasic`. Add `UlmProUi` for Pro dialogs. The standalone adapter in `ulm_pro/api.h` is currently non-functional and needs updating to the current Reflex API.

### Headers

Use `ulm/core.h` for the complete core API or include individual headers from `ulm/library/include/`.

| Header | Purpose |
| --- | --- |
| `ulm/core/configuration.h` | Configure and start the library |
| `ulm/core/product.h` | Manage products, licences and activation |
| `ulm/core/user.h` | Store, read and observe the local login |
| `ulm/core/webapi.h` | Run asynchronous web requests |
| `ulm/core/detail/webapi.h` | Make blocking requests on a caller-owned connection |
| `ulm/ui.h` | Use the optional dialogs |

## Blocking account requests

Include `ulm/core/detail/webapi.h`. The caller owns the HTTP connection and can reuse it for successive requests to the same host. These calls run synchronously and leave the desktop session unchanged.

```cpp
ULM::Detail::Configuration config;
ULM::Detail::Configuration::InitDefaults(config);

auto http = Make<System::HttpConnection>(true, "accounts.example.com");
auto reply = ULM::Detail::Login(*http, config, email, password);
if (reply && Data::GetBool(reply.value, ULM::Detail::kstatus))
{
    // The server accepted the login.
}
```

The blocking calls return `Optional<Data::PropertySet>`. An unset result means the connection failed or the reply was invalid. A set result contains the full reply, including `status = false` when the server rejected the request.

`ULM::Detail` provides `Login`, `CreateAccount`, `RequestTrial`, `GetCatalogue` and `Custom`. Pass the connection and configuration first. For `GetCatalogue`, supply the auth argument explicitly, using `{}` for public data. Use `Authenticate` to validate a token and request account fields, and `Logout` to send a logout request for a token.

The connection supplies the host. You can omit `get_host`, `main_product` and `Start()`. An existing `ULM::Configuration` also works.

For a standalone source build of just these calls, compile `ulm/library/src/core/http.cpp`, `ulm/library/src/core/detail_webapi.cpp` and `ulm/library/src/core/basic/basic_configuration.cpp` together in the project.

## Desktop sessions

Include `ulm/core.h` for the asynchronous API and `ulm/ui.h` for the optional dialogs.

```cpp
auto config = ULM::Configuration::Default();
config.get_host = []() -> CString { return "accounts.example.com"; };
config.main_product = { 123, "Example", "Editor" };

Retained<ULM::Product> main_product = ULM::Start(config);
Retained<ULM::Product> expansion = ULM::RegisterSubProduct({ 456, "Example", "Expansion" });
```

Each product description supplies a nonzero ID, vendor, name and optional flavour. The flavour defaults to `kStandard`. Registering the same ID again returns the existing live product. Repeated calls to `Start()` must use the same host and main product ID.

**Keep the main product alive for the entire session.** Release all sub-products before releasing the main product. Run the Reflex clock to deliver task completions and activation callbacks.

To share the main product’s preferences with Bootstrap, call `ULM::UseBootstrapPrefs(config)` before `Start()`. Bootstrap must outlive the session. Sub-products use their own vendor and product preference files.

### Asynchronous web requests

After `Start()`, these functions return `Unretained<Async::Task>`. The worker performs the request and decodes the reply. Retain the task while polling it yourself or use `Async::AttachAwait` with an owner that stays alive until completion. Give concurrent operations on the same owner distinct keys.

| Call | Completion payload |
| --- | --- |
| `ULM::Login(email, password)` | `ULM::LoginResult` with `userid` and `auth` on success |
| `ULM::CreateAccount(email, firstname, lastname)` | `ULM::Result` |
| `ULM::RequestTrial(auth, productid, flavour)` | `ULM::Result` |
| `ULM::GetCatalogue(false)` | `Data::PropertySet` of products |
| `ULM::GetCatalogue(true, auth)` | `Data::PropertySet` of SKUs. Omit `auth` for public SKUs. |
| `ULM::Custom(auth, task, request)` | The extension's `data` property set |

For login, account creation and trials, inspect `result->status` even when the task completed successfully. It distinguishes `ULM::kResultSuccess`, `ULM::kResultFail` and `ULM::kResultNoConnection`. The result also carries `code` and `message`.

For catalogue and custom requests, check the completion callback's `ok` flag before accessing the payload. It is false for an invalid or missing reply, a failed outer `status` or a missing `data` property set. Any `status` inside `data` belongs to the application. `Custom` accepts `{}` for anonymous access and retains the request property set. Leave it unchanged until completion.

### Storing a login

`Login` and `CreateAccount` leave the current login unchanged. To sign in locally, call `StoreLogin` on the main thread after a successful login. Here `owner` is a long-lived `Data::PropertySet`.

```cpp
Async::AttachAwait(owner, K32("Login"), ULM::Login(email, password),
    [](bool, Reflex::Object & object)
    {
        auto result = Cast<ULM::LoginResult>(object);
        if (result->status == ULM::kResultSuccess)
            ULM::StoreLogin(*result);
    });
```

For a temporary login, keep a copy of `result->auth` and pass it directly to requests such as `RequestTrial`. To use the stored account, pass `ULM::GetUserLogin()`. It returns a borrowed view, so copy the bytes if you need them across login changes. `ULM::GetUserID()` returns zero when signed out.

Basic keeps the login in memory. Pro uses the main product's preferences. `ULM::Logout()` clears the local login. To observe changes, retain the object returned by `ULM::CreateLoginListener(callback)`. Storing a fresh login for the same user also triggers the listener.

### Basic activation

Product activation operations still use callbacks. Retain each operation until its callback completes.

Basic keeps the account session in memory and saves activation data separately for each product. The local record is editable. Check with the server when an access decision requires authoritative licence information.

| Operation | Behaviour |
| --- | --- |
| `AutoActivate()` | Uses the signed-in account. |
| `Activate()` | Accepts an email and serial, or an email and password when the password flag is set. |
| `GetActivationStatus()` | Reads the local record. |
| `Validate()` | Refreshes the record online. A network failure leaves the cached activation intact. The application decides when to validate. |
| `Deactivate()` | Removes the server activation and clears local state on success. |
| `CreateOfflineRequest()` and `SubmitOfflineResponse()` | Support serial activation. Treat the request as sensitive because it contains the email and serial in readable form. |
| `StartDemo()` | Runs an in-memory timer. Retain the operation for the duration of the demo. |

## Service configuration

`get_route` maps endpoint IDs to paths relative to the host. The request body identifies the task within each endpoint.

| Endpoint | Default path |
| --- | --- |
| `kUserEndpoint` | `ulm/apis/user.php` |
| `kActivationEndpoint` | `ulm/apis/activation.php` |
| `kProductsEndpoint` | `ulm/apis/products.php` |

### Account creation

Binary account registration requires a matching `app_api_secret`. In **Admin → Config → API Tokens**, enter two hexadecimal digits per byte, preserving leading zeros. Omit prefixes and separators. For example, `00a1ff` stores three bytes. When upgrading from the text field, re-enter the original hex value and save it. Reset Config preserves existing values.

After initialising either client configuration, set `get_api_secret` to a function returning the decoded bytes as a `Data::Archive`. The default callback returns an empty archive. Coordinate key changes with deployed clients so they can continue registering accounts. This setting helps deter abuse. Browser registration uses the configured reCAPTCHA policy.

## Hosting the service

The licensed source distribution includes the PHP service in `ulm/server/v2/ulm/` and a Reflex console project in `ulm/server/v2/ulm/basic/`. The public client SDK omits both.

PHP manages licences and activation records. For Basic activation, build the matching helper from `ulm/server/v2/ulm/basic/project.cfg` and deploy it as `bin/ulm` relative to the PHP installation. Use a separate installation when evaluating Basic alongside an existing service that uses a different helper.

The helper decodes activation requests, encodes results and validates saved activations. It takes one hexadecimal RBO argument and writes one hexadecimal RBO line. Restrict process visibility and keep command arguments out of logs because they can contain account and licence data.
