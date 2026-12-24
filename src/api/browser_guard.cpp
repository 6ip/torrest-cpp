#include "browser_guard.h"

#include "oatpp/web/protocol/http/Http.hpp"

namespace torrest { namespace api {

    BrowserGuard::BrowserGuard(std::string pAddress)
            : mAddress(std::move(pAddress)),
              mLocalOnly(mAddress == "localhost" || mAddress.compare(0, 4, "127.") == 0) {}

    std::shared_ptr<BrowserGuard::OutgoingResponse>
    BrowserGuard::intercept(const std::shared_ptr<IncomingRequest> &pRequest) {
        auto host = pRequest->getHeader("Host");
        auto origin = pRequest->getHeader("Origin");
        auto site = pRequest->getHeader("Sec-Fetch-Site");

        bool allowed = (!host || is_expected_host(*host))
                       && (!origin || (host && *origin == "http://" + *host))
                       && (!site || *site == "same-origin" || *site == "none");

        OATPP_ASSERT_HTTP(allowed, oatpp::web::protocol::http::Status::CODE_403, "Requests from websites are refused");
        return nullptr;
    }

    // A website can point its own name at 127.0.0.1, and only the Host header gives that away.
    bool BrowserGuard::is_expected_host(const std::string &pHost) const {
        auto name = pHost.substr(0, pHost.find(':'));
        return !mLocalOnly || name == "localhost" || name == "127.0.0.1" || name == mAddress;
    }

}}
