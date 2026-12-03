#pragma once

#include <string>
#include <iostream>
#include <thread>
#include <fstream>
#include <algorithm>
#include <vector>
#include <unordered_map>
#include <functional>
#include <iterator>
#include <fcgio.h>
#include <fcgiapp.h>
#ifdef __linux__
    #include <unistd.h>
#endif

#include "Tilc/Apps/Www/WwwApp.h"
#include "Tilc/Utils/Log.h"

namespace Tilc
{
    namespace Apps
    {
        namespace Www
        {
            using TRoutes = std::unordered_map<Tilc::TExtString, std::function<void(TRequestHandler&, const Tilc::TExtString&)>>;

            class DECLSPEC TRequestHandler
            {
            public:
                TRequestHandler(FCGX_Request* Request, TRoutes& Routes);
                ~TRequestHandler();
                void HandleRequest();

                void Init();
                void Cleanup();

                bool m_HeadersSent {false};
                void OutputHeaders();
                void ReadGetData();
                void ReadPostData();

                fcgi_streambuf cin_fcgi_streambuf;
                fcgi_streambuf cout_fcgi_streambuf;
                fcgi_streambuf cerr_fcgi_streambuf;
                std::ostream os;
                std::ostream errs;
                std::istream is;

                Tilc::TLog Log;

                Tilc::TExtString QueryString;
                Tilc::TExtString ScriptName;
                Tilc::TExtString RequestUri;
                Tilc::TExtString Referer;
                Tilc::TExtString UserAgent;
                Tilc::TExtString ScriptFileName;
                Tilc::TExtString ApplicationRootDir;
                std::vector<Tilc::TExtString> UriParts;
                ERequestMethod RequestMethod;
                Tilc::TExtString Lang;
                Tilc::TExtString ContentType{"text/html"};

                // PostData
                long int ContentLength{ 0 };
                Tilc::TExtString Body;
                Tilc::TExtString Bearer;
                Tilc::TExtString LoggedUser, GoogleClientId;
                std::vector<Tilc::TExtString> Headers;
                std::unordered_map<Tilc::TExtString, Tilc::TExtString> GetVars;
                std::unordered_map<Tilc::TExtString, Tilc::TExtString> PostVars;
                std::unordered_map<Tilc::TExtString, Tilc::TExtString> UriParams;

                TRequestHandler& operator<<(const std::string& val);
                TRequestHandler& operator<<(const char* val);
                TRequestHandler& operator<<(int val);

                // Total number of handled requests
                static long long int Count;

                FCGX_Request* GetRequest() const { return request; };

                TRoutes& m_RequestHandlers;

                static void ExtractVariablesFromQueryString(Tilc::TExtString& QueryString, std::unordered_map<Tilc::TExtString, Tilc::TExtString>& Map);
            protected:
                FCGX_Request* request = nullptr;
            };
        }
    }
}
