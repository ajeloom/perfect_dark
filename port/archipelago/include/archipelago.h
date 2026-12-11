#ifdef __cplusplus

bool Initialize();
void Message(std::string message);
void QueueItem(APClient::NetworkItem item);

extern "C" {
#endif

void APInitConsole();
void APCloseConsole();
void apSendCommand(char *line);
int IsConnected();
int IsDisconnected();
int IsConnecting();
void PollServer();
void ReachedGoal();
void InternalCollectAPItem(uint64_t location);
char SendDeathLink();
char *GetDeathLink();
void SetServerAddress(char *address);
void SetSlotName(char *name);
void SetPassword(char *newPassword);
char *GetServerAddress();
char *GetSlotName();
char *GetPassword();
char *GetStatus();
void SetStatus(char *value);
char *apGetVersion();
void PrintCommands();
void ConnectAP();
void DisconnectAP(bool joining);
void ClearConnectionInfo();
int LocationExists(int location);
int IsLocationCompleted(int location);
int GetSeed();

#ifdef __cplusplus
}
#endif
