#pragma once
#include "../api/api.hpp"
#include <curl/curl.h>

Network_Request_Status make_network_request(String8* url, std::string* response)
{
	Network_Request_Status request_status = NETWORK_NIL;
	CURL* curl = curl_easy_init();
	if (!curl) return NETWORK_BAD;
	std::unique_ptr<CURL, decltype(&curl_easy_cleanup)> handle(curl, curl_easy_cleanup);
	curl_easy_setopt(curl, CURLOPT_URL, url->string_data);
	curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, noaa::write_callback);
	curl_easy_setopt(curl, CURLOPT_WRITEDATA, response);
	curl_easy_setopt(curl, CURLOPT_PROTOCOLS_STR, "https");
	curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 10L);
	curl_easy_setopt(curl, CURLOPT_TIMEOUT, 30L);
	curl_easy_setopt(curl, CURLOPT_USERAGENT, "HudsonRiverTideSimulation/1.0");
	CURLcode result = curl_easy_perform(curl);


	

	//ASSERT(result == CURLE_OK, "NOAA request failed: %s", curl_easy_strerror(result));


	if(result != CURLE_OK)
	{
		request_status = NETWORK_BAD;
		fprintf(stderr,"NOAA request failed: %s", curl_easy_strerror(result));
		return request_status;
	}else{
		request_status = NETWORK_OK;
	}

	long status = 0;
	if (curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &status) != CURLE_OK || status != 200)
	{
		request_status = NETWORK_BAD;
		fprintf(stderr, "NOAA returned HTTP %ld", status);
		
	}

	return request_status;
}
