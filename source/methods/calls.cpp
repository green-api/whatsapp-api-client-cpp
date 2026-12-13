#include "../../../whatsapp-api-client-cpp/include/methods/calls.hpp"

namespace greenapi
{
	Calls::Calls()
	{
		Logger::getInstance().log(std::string("Creating Calls class without parameters"), "error");
	};

	Calls::Calls(
		const std::string& apiUrl,
		const std::string& mediaUrl,
		const std::string& idInstance,
		const std::string& apiTokenInstance)
		: apiUrl(&apiUrl), mediaUrl(&mediaUrl), idInstance(&idInstance), apiTokenInstance(&apiTokenInstance) {

		Logger::getInstance().log(std::string("Creating Calls class with parameters {apiUrl:" + *(this->apiUrl) + ", mediaUrl : " + *(this->mediaUrl)\
			+ ", idInstance : " + *(this->idInstance) + ", apiTokenInstance : " + Logger::getInstance().hideStringPart(*(this->apiTokenInstance), 0, 10) + "}"), "info");
	};

	Response Calls::send(const Request& req) {

		Response response;

		try {
			return request(req);
		}
		catch (const std::runtime_error& e) {

			std::cerr << "Error: " << e.what() << std::endl;
			Logger::getInstance().log(std::string(e.what()), "error");
			response.error = true;
			response.bodyStr = std::string(e.what());
			return response;
		}
	}

	Response Calls::callsDial(const std::string& chatId) {

		Response response;

		if (chatId.find('@') == std::string::npos) {
			response.bodyStr = "The required @ symbol is lost in the chatId variable";
			return response;
		}
		if (chatId.size() < 11) {
			response.bodyStr = "chatId is not correct, the required chatId format for individual chat is XXXXXXXXXXX@c.us";
			return response;
		}

		nlohmann::json requestMessage{ { "chatId", chatId } };

		std::string url = *(this->apiUrl) + "/waInstance" + *(this->idInstance) + "/callsDial/" + *(this->apiTokenInstance);
		Request req{ url, "HTTP", "POST", requestMessage };

		return send(req);
	}

	Response Calls::callsAccept() {

		std::string url = *(this->apiUrl) + "/waInstance" + *(this->idInstance) + "/callsAccept/" + *(this->apiTokenInstance);
		Request req{ url, "HTTP", "POST", nlohmann::json::object() };

		return send(req);
	}

	Response Calls::callsReject() {

		std::string url = *(this->apiUrl) + "/waInstance" + *(this->idInstance) + "/callsReject/" + *(this->apiTokenInstance);
		Request req{ url, "HTTP", "POST", nlohmann::json::object() };

		return send(req);
	}

	Response Calls::callsHangUp() {

		std::string url = *(this->apiUrl) + "/waInstance" + *(this->idInstance) + "/callsHangUp/" + *(this->apiTokenInstance);
		Request req{ url, "HTTP", "POST", nlohmann::json::object() };

		return send(req);
	}

	Response Calls::callsState() {

		std::string url = *(this->apiUrl) + "/waInstance" + *(this->idInstance) + "/callsState/" + *(this->apiTokenInstance);
		Request req{ url };

		return send(req);
	}

	Response Calls::callsGetIceServers() {

		std::string url = *(this->apiUrl) + "/waInstance" + *(this->idInstance) + "/callsGetIceServers/" + *(this->apiTokenInstance);
		Request req{ url };

		return send(req);
	}

	Response Calls::getCallRecording(const std::string& idMessage) {

		Response response;

		if (idMessage.empty()) {
			response.bodyStr = "Required idMessage field is missing";
			return response;
		}

		nlohmann::json requestMessage{ { "idMessage", idMessage } };

		std::string url = *(this->apiUrl) + "/waInstance" + *(this->idInstance) + "/getCallRecording/" + *(this->apiTokenInstance);
		Request req{ url, "HTTP", "POST", requestMessage };

		return send(req);
	}

}// namespace greenapi
