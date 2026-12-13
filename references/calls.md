# Calls Methods Reference

All call methods are accessed via `client.calls.<method>()`.

The methods control calls only. The call audio needs WebRTC, which this SDK does not include, so a call answered from C++ is silent. 1:1 calls only, one call at a time, on plans that include calls. Methods that need a call return `status_code` 409 with the reason in `bodyStr` when there is none.

The call journals are in `client.journals`: `lastIncomingCalls(minutes)` and `lastOutgoingCalls(minutes)`.

## callsDial

**Purpose**: Start an outgoing voice call.

**Docs**: https://green-api.com/en/docs/api/calls/callsDial/

**Signature**:
```cpp
Response Calls::callsDial(const std::string& chatId);
```

`bodyJson["callId"]` is the `idMessage` of the call webhooks and the input of `getCallRecording`. Outgoing calls work only to chats that wrote or called the instance in the last 72 hours. A malformed chatId returns 400.

**Example**:
```cpp
greenapi::Response dial = client.calls.callsDial("71234567890@c.us");
if (!dial.error) {
    std::string callId = dial.bodyJson["callId"].get<std::string>();
}
```

## callsAccept, callsReject, callsHangUp

**Docs**: https://green-api.com/en/docs/api/calls/callsAccept/, https://green-api.com/en/docs/api/calls/callsReject/, https://green-api.com/en/docs/api/calls/callsHangUp/

**Signature**:
```cpp
Response Calls::callsAccept();
Response Calls::callsReject();
Response Calls::callsHangUp();
```

Accept and reject work on a ringing incoming call (state `inc-call`), hang up on any current call.

## callsState

**Docs**: https://green-api.com/en/docs/api/calls/callsState/

**Signature**:
```cpp
Response Calls::callsState();
```

`bodyJson["state"]` is `idle`, `inc-call`, `out-call` or `on-call`.

## callsGetIceServers

**Docs**: https://green-api.com/en/docs/api/calls/callsGetIceServers/

**Signature**:
```cpp
Response Calls::callsGetIceServers();
```

ICE servers for a WebRTC client that handles the call audio.

## getCallRecording

**Signature**:
```cpp
Response Calls::getCallRecording(const std::string& idMessage);
```

`bodyJson["status"]` is `notFound` for an unknown call and for a call without audio, such as one answered only through these methods. The download link of a ready recording works for 1 hour.

## Call webhooks

Enable `incomingCallWebhook` and `outgoingCallWebhook` with `client.account.setSettings` to receive `incomingCall` and `outgoingCall` notifications through `client.receiving.receiveNotification()`. Their `idMessage` is the call ID.
