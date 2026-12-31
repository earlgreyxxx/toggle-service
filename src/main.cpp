//---------------------------------------------------------------------------
#include <windows.h>
#pragma hdrstop

#include "define.h"
#include "function.h"

//---------------------------------------------------------------------------
HINSTANCE g_hInstance = NULL;
SC_HANDLE hscManDB = NULL;

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
  g_hInstance = hInstance;

  hscManDB = OpenSCManager(NULL,SERVICES_ACTIVE_DATABASE,SC_MANAGER_ALL_ACCESS);
  if(hscManDB == NULL)
    {
      MessageBox(NULL,EERROR_SERVICE_OPEN,NULL,MB_OK);
      return false;
    }
  
  WNDCLASS wc;
  wc.style = NULL;
  wc.lpfnWndProc = WndProc;
  wc.cbClsExtra = 0;
  wc.cbWndExtra = 0;
  wc.hInstance = hInstance;
  wc.hIcon = NULL;
  wc.hCursor = NULL;
  wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW);
  wc.lpszMenuName = NULL;
  wc.lpszClassName = "myControl";
  if(RegisterClass(&wc) == 0)
    return 0;
  
  HWND hwnd = CreateWindow(
    "myControl",
    NULL,
    WS_DLGFRAME ,
    0,
    0,
    0,
    0,
    NULL,
    NULL,
    NULL,
    NULL
    );
  
  if(hwnd == NULL)
    return 0;


  
  //ShowWindow(hwnd, SW_HIDE);
  //UpdateWindow(hwnd);
  
  MSG msg;
  while(GetMessage(&msg, NULL, 0, 0))
    {
      TranslateMessage(&msg);
      DispatchMessage(&msg);
    }

  if(!CloseServiceHandle(hscManDB))
    MessageBox(NULL,EERROR_SERVICE_CLOSE,NULL,MB_OK);

  return msg.wParam;
}
//---------------------------------------------------------------------------

LRESULT CALLBACK WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
  static UINT s_uTaskbarRestart;

	switch(uMsg)
	{
    case WM_CREATE:
      s_uTaskbarRestart = RegisterWindowMessage(TEXT("TaskbarCreated"));
      if(onCreate_WndProc(hWnd,wParam,lParam))
        TaskbarRestarted(hWnd);
      else
        return -1;
      break;
    case MYWM_NOTIFYICON:
      onMyNotifyIcon(hWnd,wParam,lParam);
      break;
	case WM_TIMER:
	  onTimer_WndProc(hWnd,wParam,lParam);
	  break;
    case WM_DESTROY:
	  onDestroy_WndProc(hWnd);
      PostQuitMessage(0);
      return 0;
    default:
      if(uMsg == s_uTaskbarRestart)
          TaskbarRestarted(hWnd);
      return DefWindowProc(hWnd, uMsg, wParam, lParam);
    }
  return 0;
}

void onMyNotifyIcon(HWND hWnd,WPARAM wParam, LPARAM lParam)
{
	switch((UINT)lParam)
	{
	case WM_MBUTTONDOWN:
	  UpdateState(hWnd);
	  break;
	case WM_LBUTTONDOWN:
      Toggle(hWnd,wParam);
      break;
    case WM_RBUTTONDOWN:
      RemoveIcons(hWnd);
      DestroyWindow(hWnd);
      break;
    }
}


