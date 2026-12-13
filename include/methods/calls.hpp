#pragma once
#ifndef GREEN_API_CALLS_H
#define GREEN_API_CALLS_H

#include <string>
#include <iostream>

#include "../../../whatsapp-api-client-cpp/include/helpers/requests.hpp"
#include "../../../whatsapp-api-client-cpp/include/helpers/logger.hpp"


namespace greenapi {

	class Calls
	{
	private:
		const std::string* apiUrl{};
		const std::string* mediaUrl{};
		const std::string* idInstance{};
		const std::string* apiTokenInstance{};

		Response send(const Request& req);

	public:

		Calls();

		Calls(const std::string& apiUrl,
			const std::string& mediaUrl,
			const std::string& idInstance,
			const std::string& apiTokenInstance);

		/*
		* The method starts an outgoing voice call. Outgoing calls work only to chats that wrote or called the instance in the last 72 hours.
		* The call ID in bodyJson["callId"] is the idMessage of the call webhooks and the input of getCallRecording.
		* https://green-api.com/en/docs/api/calls/callsDial/
		*  @param chatId - chat to call, format XXXXXXXXXXX@c.us
		*/
		Response callsDial(const std::string& chatId);

		/*
		* The method accepts the incoming call.
		* https://green-api.com/en/docs/api/calls/callsAccept/
		*/
		Response callsAccept();

		/*
		* The method rejects the incoming call.
		* https://green-api.com/en/docs/api/calls/callsReject/
		*/
		Response callsReject();

		/*
		* The method ends the current call.
		* https://green-api.com/en/docs/api/calls/callsHangUp/
		*/
		Response callsHangUp();

		/*
		* The method returns the current call state in bodyJson["state"]: idle, inc-call, out-call or on-call.
		* https://green-api.com/en/docs/api/calls/callsState/
		*/
		Response callsState();

		/*
		* The method returns the ICE servers for a WebRTC client that handles the call audio.
		* https://green-api.com/en/docs/api/calls/callsGetIceServers/
		*/
		Response callsGetIceServers();

		/*
		* The method returns the recording of a call by its idMessage. The download link works for 1 hour.
		*  @param idMessage - call ID from callsDial or the idMessage of a call webhook
		*/
		Response getCallRecording(const std::string& idMessage);

	};

} // namespace greenapi

#endif // GREEN_API_CALLS_H
