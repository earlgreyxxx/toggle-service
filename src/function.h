//
LRESULT CALLBACK WndProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
void onMyNotifyIcon(HWND hWnd,WPARAM wParam, LPARAM lParam);

BOOL TrayMessage(HWND hWnd,DWORD dwMessage, UINT uID, int iconID, PSTR pszTip);
BOOL TrayMessage2(HWND hWnd,UINT uID, int iconID,const char* title,const char* desc);
void TaskbarRestarted(HWND hWnd);
void RemoveIcons(HWND hWnd);
bool QueryService(const char* service);


bool Toggle(HWND hWnd,WPARAM wParam);

void UpdateState(HWND hWnd);

//ƒnƒ“ƒhƒ‰
bool onCreate_WndProc(HWND hWnd,WPARAM wParam,LPARAM lParam);
void onDestroy_WndProc(HWND hWnd);
void onTimer_WndProc(HWND hWnd,WPARAM wParam,LPARAM lParam);

