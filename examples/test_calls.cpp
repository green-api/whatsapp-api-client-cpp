#include "../include/greenapi.hpp"

#include <chrono>
#include <thread>

/*
* Examples of calls methods working
* Rename the function to main to use
* The methods control calls only: the call audio needs WebRTC, which this library does not include, so a call answered from C++ is silent.
* https://green-api.com/en/docs/api/calls/
*/
int main_calls() {

	/*
	* You need to provide your instance details from your personal account.
	* Calls work on plans that include them, 1:1 calls only, one call at a time.
	* https://console.green-api.com
	*/
	greenapi::GreenApi instance1101000001{ "https://api.green-api.com","https://media.green-api.com","1101123456","87be9e9532fc49748f2a44b9242e55f2e89f4bf97ed6498f80" };

	/*
	* Example of using the callsDial method
	* The method starts an outgoing voice call. Outgoing calls work only to chats that wrote or called the instance in the last 72 hours.
	* https://green-api.com/en/docs/api/calls/callsDial/
	*  @param chatId - chat to call
	*/
	greenapi::Response callsDial = instance1101000001.calls.callsDial("71234567890@c.us");

	if (callsDial.error) {
		std::cout << "callsDial error: {status code: " << callsDial.status_code << ", request time: " << callsDial.total_time << ", body: " << callsDial.bodyStr << "}" << "\n" << std::endl;
		return 1;
	}

	std::string callId = callsDial.bodyJson["callId"].get<std::string>();
	std::cout << "\tcallId: " << callId << "\n" << std::endl;

	std::this_thread::sleep_for(std::chrono::seconds(15));

	/*
	* Example of using the callsState method
	* The method returns the current call state: idle, inc-call, out-call or on-call.
	* https://green-api.com/en/docs/api/calls/callsState/
	*/
	greenapi::Response callsState = instance1101000001.calls.callsState();

	if (callsState.error) {
		std::cout << "callsState error: {status code: " << callsState.status_code << ", request time: " << callsState.total_time << ", body: " << callsState.bodyStr << "}" << "\n" << std::endl;
	}
	else {
		std::cout << "\tstate: " << callsState.bodyJson["state"] << "\n" << std::endl;
	}

	/*
	* Example of using the callsHangUp method
	* The method ends the current call.
	* https://green-api.com/en/docs/api/calls/callsHangUp/
	*/
	greenapi::Response callsHangUp = instance1101000001.calls.callsHangUp();

	if (callsHangUp.error) {
		std::cout << "callsHangUp error: {status code: " << callsHangUp.status_code << ", request time: " << callsHangUp.total_time << ", body: " << callsHangUp.bodyStr << "}" << "\n" << std::endl;
	}
	else {
		std::cout << "\tresponse body: " << callsHangUp.bodyStr << "\n" << std::endl;
	}

	/*
	* Example of using the getCallRecording method
	* The method returns the recording of a call by its idMessage. The status is notFound for a call without audio.
	*  @param idMessage - call ID from callsDial or the idMessage of a call webhook
	*/
	greenapi::Response getCallRecording = instance1101000001.calls.getCallRecording(callId);

	if (getCallRecording.error) {
		std::cout << "getCallRecording error: {status code: " << getCallRecording.status_code << ", request time: " << getCallRecording.total_time << ", body: " << getCallRecording.bodyStr << "}" << "\n" << std::endl;
	}
	else {
		std::cout << "\tresponse body: " << getCallRecording.bodyStr << "\n" << std::endl;
	}

	/*
	* Example of using the callsAccept and callsReject methods
	* The methods accept or reject a ringing incoming call (state inc-call).
	* https://green-api.com/en/docs/api/calls/callsAccept/
	* https://green-api.com/en/docs/api/calls/callsReject/
	*/
	greenapi::Response incomingState = instance1101000001.calls.callsState();

	if (!incomingState.error && incomingState.bodyJson["state"] == "inc-call") {
		greenapi::Response callsReject = instance1101000001.calls.callsReject();
		std::cout << "\tcallsReject status code: " << callsReject.status_code << "\n" << std::endl;
	}

	/*
	* Example of using the callsGetIceServers method
	* The method returns the ICE servers for a WebRTC client that handles the call audio.
	* https://green-api.com/en/docs/api/calls/callsGetIceServers/
	*/
	greenapi::Response callsGetIceServers = instance1101000001.calls.callsGetIceServers();

	if (callsGetIceServers.error) {
		std::cout << "callsGetIceServers error: {status code: " << callsGetIceServers.status_code << ", request time: " << callsGetIceServers.total_time << ", body: " << callsGetIceServers.bodyStr << "}" << "\n" << std::endl;
	}
	else {
		std::cout << "\tresponse body: " << callsGetIceServers.bodyStr << "\n" << std::endl;
	}

	return 0;
}
