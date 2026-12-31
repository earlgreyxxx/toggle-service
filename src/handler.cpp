#include <windows.h>
#include <strsafe.h>
#include <string>
#include <fstream>
#include <vector>

#include "define.h"
#include "function.h"
#include "resource.h"

using namespace std;

extern SC_HANDLE hscManDB;
extern HINSTANCE g_hInstance;

vector<string> services;

bool onCreate_WndProc(HWND hWnd,WPARAM wParam,LPARAM lParam)
{
  char service[MAX_PATH];

  try
  {
    char szfilename[MAX_PATH] = {0};
    GetModuleFileName(NULL,szfilename,MAX_PATH);

    string filename(szfilename);

    int pos = filename.rfind('\\');
    string config_file_path = filename.substr(0,pos+1) + string(CONFIG_FILE);

    ifstream fin(config_file_path.c_str());
    if(!fin.is_open())
      return false;

    while(fin.getline(service,MAX_PATH))
    {
      if(*service)
      {
        services.push_back(service);
      }
    }

  }
  catch(...)
  {
    return false;
  }

  SetTimer(hWnd,TIMER_ID,TIMER_INTERVAL,NULL);

  return true;
}

void onDestroy_WndProc(HWND hWnd)
{
  KillTimer(hWnd,TIMER_ID);
}


void onTimer_WndProc(HWND hWnd,WPARAM wParam,LPARAM lParam)
{
  if(wParam == TIMER_ID)
	UpdateState(hWnd);

#ifdef _DEBUG
  OutputDebugString(TIMER_DEBUG_MESSAGE);
#endif
}


BOOL TrayMessage(HWND hWnd, DWORD dwMessage, UINT uID, int iconID, PCSTR pszTip)
{
    BOOL           res;
    HICON          hIcon;
    NOTIFYICONDATA tnd;

    hIcon=LoadIcon( g_hInstance,MAKEINTRESOURCE(iconID));

	tnd.cbSize      = NOTIFYICONDATA_V2_SIZE;
    tnd.hWnd        = hWnd;
    tnd.uID         = uID;
    tnd.uFlags      = NIF_MESSAGE | NIF_ICON | NIF_TIP;
    tnd.uCallbackMessage    = MYWM_NOTIFYICON;
    tnd.hIcon       = hIcon;

    if(pszTip)
      StringCchCopy(tnd.szTip, sizeof(tnd.szTip), pszTip);
    else
     tnd.szTip[0] = '\0';

    res = Shell_NotifyIcon(dwMessage, &tnd);
    if(hIcon)
     DestroyIcon(hIcon);

    return res;
}

BOOL TrayMessage2(HWND hWnd,UINT uID, int iconID,const char* title,const char* desc)
{
    BOOL           res;
    HICON          hIcon = NULL;
    NOTIFYICONDATA tnd{};
    UINT flag = 0;

    if(iconID == NULL)
    {
      flag = NIF_INFO;
    }
    else
    {
      flag = NIF_ICON | NIF_INFO;
      hIcon=LoadIcon( g_hInstance,MAKEINTRESOURCE(iconID));
    }

	tnd.cbSize      = NOTIFYICONDATA_V2_SIZE;
    tnd.hWnd        = hWnd;
    tnd.uID         = uID;
    tnd.uFlags      = flag;
    tnd.hIcon       = hIcon;
    tnd.uTimeout    = 5000;//BALOONTO;
    tnd.dwInfoFlags = NIIF_INFO;

    if(desc)
     StringCchCopy(tnd.szInfo, sizeof(tnd.szInfo), desc);
    else
     tnd.szInfo[0] = '\0';

    if(title)
      StringCchCopy(tnd.szInfoTitle, sizeof(tnd.szInfoTitle), title);
    else
      tnd.szInfoTitle[0] = '\0';

    res = Shell_NotifyIcon(NIM_MODIFY, &tnd);

    if(hIcon)
      DestroyIcon(hIcon);

    return res;
}


void TaskbarRestarted(HWND hWnd)
{
	int iconID = 0;

	for(UINT i=0;i<services.size();i++)
  {
  	iconID = QueryService(services[i].c_str()) ? IDI_ICON1 : IDI_ICON2;
    TrayMessage(hWnd,NIM_ADD,i,iconID,services[i].c_str());
  }
}

void RemoveIcons(HWND hWnd)
{
    BOOL res;
    NOTIFYICONDATA tnid;

    tnid.cbSize = sizeof(NOTIFYICONDATA);
    tnid.hWnd = hWnd;

    for (UINT i=0;i<services.size();i++)
    {
      tnid.uID = i;
      Shell_NotifyIcon(NIM_DELETE, &tnid);
    }
}

void UpdateState(HWND hWnd)
{
  vector<string>::iterator end = services.end();
  int i = 0;

  for(vector<string>::iterator it=services.begin();it<end;it++)
  {
	int iconID = QueryService((*it).c_str()) ? IDI_ICON1 : IDI_ICON2;
	TrayMessage2(hWnd,i++,iconID,NULL,NULL);
  }
}

bool Toggle(HWND hWnd,WPARAM wParam)
{
	UINT uID = (UINT)wParam;
    bool status = QueryService(services[uID].c_str());
  SC_HANDLE hService = NULL;
  bool result = false;
   SERVICE_STATUS ss;
  //ここにサービスのスイッチ処理をする
  //
  hService = OpenService(hscManDB,services[uID].c_str(),SERVICE_ALL_ACCESS);
  if(!hService)
    return false;

  if(!status)
  {
    if(!StartService(hService,0,NULL))
    {
      result = false;
      goto last;
    }

    if(!QueryServiceStatus(hService,&ss))
    {
      result = false;
      goto last;
    }

    int i=0;
    while(ss.dwCurrentState ==  SERVICE_START_PENDING)
    {
      Sleep(1000);
      if(i++ > 30)
        break;

      if(!QueryServiceStatus(hService,&ss))
      {
        result = false;
        goto last;
      }
    }

    if(ss.dwCurrentState == SERVICE_RUNNING)
    {
      string desc = services[uID] + string(MESSAGE_START);
      TrayMessage2(hWnd,uID,IDI_ICON1,MESSAGE_TITLE,desc.c_str());
      result = true;
    }
    else
    {
      result = false;
    }
  }
  else
  {

    if(!ControlService( hService, SERVICE_CONTROL_STOP, &ss ))
    {
      result = false;
      goto last;
    }


    int i = 0;
    while ( ss.dwCurrentState != SERVICE_STOPPED )
    {
      Sleep(1000);
      if(!QueryServiceStatus( hService, &ss ))
      {
        result = false;
        goto last;
      }


      if ( ss.dwCurrentState == SERVICE_STOPPED )
      {
        result = true;
        break;
      }
      if(i++ > 30)
        break;

    }

    if(ss.dwCurrentState == SERVICE_STOPPED)
    {
      string desc = services[uID] + string(MESSAGE_STOP);
      TrayMessage2(hWnd,uID,IDI_ICON2,MESSAGE_TITLE,desc.c_str());
      result = true;
    }
    else
    {
      result = false;
    }

  }

last:
  //サービスコントロールハンドルを閉じる
  if(hService)
    CloseServiceHandle(hService);

	return result;
}

bool QueryService(const char* service)
{
  SC_HANDLE hService = NULL;
	SERVICE_STATUS ss;
  bool result = false;

  hService = OpenService(hscManDB,service,SERVICE_ALL_ACCESS);
  if(!hService)
  	return false;

  if(QueryServiceStatus(hService,&ss))
  {
			if(ss.dwCurrentState == SERVICE_STOPPED)
      {
				result = false;
			}
			else if(ss.dwCurrentState == SERVICE_RUNNING)
      {
      	result =  true;
			}
	}

	CloseServiceHandle(hService);
  return result;
}
