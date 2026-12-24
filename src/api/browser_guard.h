#ifndef TORREST_BROWSER_GUARD_H
#define TORREST_BROWSER_GUARD_H

#include <string>

#include "oatpp/web/server/interceptor/RequestInterceptor.hpp"

namespace torrest { namespace api {

    /**
     *  Refuses requests that a browser sends on behalf of another website.
     */
    class BrowserGuard : public oatpp::web::server::interceptor::RequestInterceptor {
    public:
        explicit BrowserGuard(std::string pAddress);

        std::shared_ptr<OutgoingResponse> intercept(const std::shared_ptr<IncomingRequest> &pRequest) override;

    private:
        bool is_expected_host(const std::string &pHost) const;

        std::string mAddress;
        bool mLocalOnly;
    };

}}

#endif //TORREST_BROWSER_GUARD_H
