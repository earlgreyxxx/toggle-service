#define EERROR_SERVICE_OPEN   "サービスコントロールマネージャがオープンできません"
#define EERROR_SERVICE_CLOSE  "サービスコントロールマネージャがクローズできませんでした"

#define MYWM_NOTIFYICON	(WM_APP+100)
#define TM_TRAY	0

#define TIMEOUT 8000L
#define BALOONTO 1000

#define MESSAGE_START "サービスが開始されました"
#define MESSAGE_STOP "サービスが停止しました"

#define MESSAGE_TITLE "インフォメーション"

#define CONFIG_FILE "services.txt"

#define TIMER_ID (UINT_PTR)1

#ifdef _DEBUG
 #define TIMER_INTERVAL 10000L
 #define TIMER_DEBUG_MESSAGE "タイマーが来た！\n"
#else
 #define TIMER_INTERVAL 600000L
#endif

