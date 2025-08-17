#include <windows.h>
#include <windowsx.h>
#include <tchar.h> 
#include <winuser.h> 
#include "resource.h"
#pragma comment(linker, "/SUBSYSTEM:WINDOWS /ENTRY:wWinMainCRTStartup")

LRESULT CALLBACK Pr2_WndProc(HWND, UINT, WPARAM, LPARAM); // Прототип оконной процедуры
// Прототипы функций-обработчиков
BOOL OnCreate(HWND hWnd, LPCREATESTRUCT lpCreateStruct);
void OnCommand(HWND hWnd, int id, HWND hWndCtl, UINT codeNotify);
void OnDestroy(HWND hWnd);
void OnPaint(HWND hWnd);
void OnLButtonDown(HWND hWnd, BOOL fDoubleClick, int x, int y, UINT keyFlags);
void OnRButtonDown(HWND hWnd, BOOL fDoubleClick, int x, int y, UINT keyFlags);
void OnMenuSelect(HWND hWnd, HMENU hMenu, int item, UINT flags);

LPCTSTR g_lpszApplicationTitle = TEXT("Главное окно приложения. Программист Гончаров Максим");
LPCTSTR g_lpszClassName = TEXT("sp_pr2_class");
LPCTSTR g_lpszDestroyMessage = TEXT("Поступило сообщение WM_DESTROY, из обработчика которого и выполнен "
	"данный вывод. Сообщение поступило в связи с разрушением окна приложения");
LPCTSTR g_lpszClickText = TEXT("Текст в позиции курсора мыши");
HINSTANCE g_hInst; // Глобальная переменная для хранения дескриптора экземпляра приложения
// g_hInst используется для загрузки ресурсов, таких как иконки и меню
// g_lpszClassName используется для регистрации класса окна
// g_lpszApplicationTitle используется для установки заголовка окна приложения
// g_lpszDestroyMessage используется для вывода сообщения при разрушении окна
// g_lpszClickText используется для вывода текста в позиции курсора мыши при нажатии кнопки мыши
// g_hInst - дескриптор экземпляра приложения, используется для загрузки ресурсов
static HMENU g_hEditMenu = NULL;
static HMENU g_hFileMenu = NULL;

// Основная функция приложения
int APIENTRY _tWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPTSTR lpszCmdLine ,int nCmdShow)
{
	g_hInst = hInstance;
	WNDCLASSEX wc = { 0 }; // Объявление переменной типа WNDCLASSEX 
	MSG msg; // Структура для хранения сообщений Windows
	HWND hWnd; // Дескриптор (идентификатор) создаваемого окна
	memset(&wc, 0, sizeof(WNDCLASSEX)); // Инициализация структуры нулевыми значениями (очистка)
	wc.cbSize = sizeof(WNDCLASSEX); // Размер структуры WNDCLASSEX в байтах
	wc.lpszClassName = g_lpszClassName; // Имя класса окна, которое будет создано
	wc.lpfnWndProc = Pr2_WndProc; // Указатель на оконную процедуру, которая будет 
									// обрабатывать сообщения окна
	wc.style = CS_VREDRAW | CS_HREDRAW; // Стиль класса окна: перерисовка по вертикали и горизонтали
	wc.hInstance = hInstance; // Дескриптор экземпляра приложения, который будет использоваться для создания окна
	wc.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_ICON1)); // Иконка, которая будет отображаться в заголовке окна
	wc.hIconSm = (HICON)LoadImage(hInstance, MAKEINTRESOURCE(IDI_ICON1),
		IMAGE_ICON, 16, 16, LR_DEFAULTCOLOR);; // Маленький значок для панели задач
	wc.hCursor = LoadCursor(NULL, IDC_ARROW); // Курсор, который будет использоваться в окне
	wc.hbrBackground = CreateSolidBrush(RGB(0, 0, 255)); // Фон окна, создается с помощью кисти заданного цвета ()
	wc.lpszMenuName = NULL; // Имя меню, которое будет использоваться в окне (NULL означает отсутствие меню)
	wc.cbClsExtra = 0; // Дополнительные данные класса окна (не используются, поэтому 0)
	wc.cbWndExtra = 0; // Дополнительные данные окна (не используются, поэтому 0)
	if (!RegisterClassEx(&wc)) // Проверка регистрации класса окна
	{
		MessageBox(NULL, TEXT("Ошибка регистрации класса окна!"), 
			TEXT("Ошибка"), MB_OK | MB_ICONERROR);
		return FALSE;
	}
	// Загрузка меню
	HMENU hMenu = LoadMenu(hInstance, MAKEINTRESOURCE(IDR_MAIN_MENU));

	hWnd = CreateWindowEx(
		NULL,
		g_lpszClassName,
		g_lpszApplicationTitle,
		WS_OVERLAPPEDWINDOW ^ WS_MAXIMIZEBOX ^ WS_MINIMIZEBOX,
		0,
		0,
		CW_USEDEFAULT,
		CW_USEDEFAULT,
		NULL,
		hMenu, // Передаем загруженное меню
		hInstance,
		NULL
	);

	if (!hWnd)
	{
		MessageBox(NULL, TEXT("Окно не создано!"),
			TEXT("Ошибка"), MB_OK | MB_ICONERROR);
		return FALSE;
	}

	// Загрузка акселераторов
	HACCEL hAccel = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDR_ACCELERATOR));

	ShowWindow(hWnd, nCmdShow);
	UpdateWindow(hWnd);

	while (GetMessage(&msg, NULL, 0, 0))
	{
		// Обработка акселераторов
		if (!TranslateAccelerator(hWnd, hAccel, &msg))
		{
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
	}
	return msg.wParam;
}

LRESULT CALLBACK Pr2_WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{

	switch (msg)
	{
		HANDLE_MSG(hWnd, WM_CREATE, OnCreate);
		HANDLE_MSG(hWnd, WM_COMMAND, OnCommand);
		HANDLE_MSG(hWnd, WM_DESTROY, OnDestroy);
		HANDLE_MSG(hWnd, WM_PAINT, OnPaint);
		HANDLE_MSG(hWnd, WM_LBUTTONDOWN, OnLButtonDown);
		HANDLE_MSG(hWnd, WM_RBUTTONDOWN, OnRButtonDown);

		// WM_MENUSELECT не имеет стандартного обработчика в windowsx.h
	case WM_MENUSELECT:
        OnMenuSelect(hWnd, (HMENU)lParam, LOWORD(wParam), HIWORD(wParam));
        return 0;

	default:
		return DefWindowProc(hWnd, msg, wParam, lParam);
	}
	return 0;
}
BOOL OnCreate(HWND hWnd, LPCREATESTRUCT lpCreateStruct)
{
    MessageBox(NULL, TEXT("выполняется обработчик WM_CREATE"),
        TEXT("WM_CREATE"), MB_OK);

    // Создание кнопки "Выход"
    HWND hBtExit = CreateWindowEx(0, TEXT("Button"), TEXT("Выход"), WS_CHILD | WS_VISIBLE,
        50, 50, 100, 30, hWnd, (HMENU)(IDCANCEL), g_hInst, NULL);
    if (!hBtExit) return -1;

    // Инициализация меню
    HMENU hMainMenu = GetMenu(hWnd);
    g_hFileMenu = GetSubMenu(hMainMenu, 0);
    g_hEditMenu = GetSubMenu(hMainMenu, 1);

    // Добавление пункта "Закрыть документ"
    InsertMenu(g_hFileMenu, 3, MF_BYPOSITION | MF_STRING, IDM_FILE_CLOSE, TEXT("Закрыть документ"));
    EnableMenuItem(g_hFileMenu, IDM_FILE_CLOSE, MF_BYCOMMAND | MF_GRAYED);

    // Изначально все команды "Правка" недоступны
    for (int i = 0; i < 4; i++) {
        EnableMenuItem(g_hEditMenu, i, MF_BYPOSITION | MF_GRAYED);
    }

    return TRUE;
}

void OnCommand(HWND hWnd, int id, HWND hWndCtl, UINT codeNotify)
{
    switch (id)
    {
    case IDCANCEL:
    case IDM_FILE_EXIT:
        DestroyWindow(hWnd);
        break;

    case IDM_FILE_NEW:
        MessageBox(hWnd, TEXT("Создан новый документ"), TEXT("Меню Файл"), MB_OK);
        EnableMenuItem(g_hEditMenu, IDM_EDIT_SELECT, MF_BYCOMMAND | MF_ENABLED);
        EnableMenuItem(g_hFileMenu, IDM_FILE_CLOSE, MF_BYCOMMAND | MF_ENABLED);
        break;

    case IDM_FILE_OPEN:
        MessageBox(hWnd, TEXT("Выбрана команда 'Открыть'"), TEXT("Меню Файл"), MB_OK);
        break;

    case IDM_EDIT_SELECT:
        MessageBox(hWnd, TEXT("Текст выделен"), TEXT("Меню Правка"), MB_OK);
        EnableMenuItem(g_hEditMenu, IDM_EDIT_COPY, MF_BYCOMMAND | MF_ENABLED);
        break;

    case IDM_EDIT_COPY:
        MessageBox(hWnd, TEXT("Текст скопирован"), TEXT("Меню Правка"), MB_OK);
        break;

    case IDM_FILE_CLOSE:
        MessageBox(hWnd, TEXT("Документ закрыт"), TEXT("Меню Файл"), MB_OK);
        for (int i = 0; i < 4; i++) {
            EnableMenuItem(g_hEditMenu, i, MF_BYPOSITION | MF_GRAYED);
        }
        EnableMenuItem(g_hFileMenu, IDM_FILE_CLOSE, MF_BYCOMMAND | MF_GRAYED);
        break;

    case IDM_HELP_HELP:
        MessageBox(hWnd, TEXT("Выбрана команда 'Помощь'"), TEXT("Меню Справка"), MB_OK);
        break;

    case IDM_HELP_ABOUT:
        MessageBox(hWnd, TEXT("Выбрана команда 'О программе'"), TEXT("Меню Справка"), MB_OK);
        break;
    }
}

void OnDestroy(HWND hWnd)
{
    MessageBox(NULL, g_lpszDestroyMessage,
        TEXT("WM_DESTROY"), MB_OK | MB_ICONERROR);
    PostQuitMessage(5);
}

void OnPaint(HWND hWnd)
{
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hWnd, &ps);

    LPCTSTR g_lpszPaint = TEXT("Обработка сообщения WM_PAINT. Это сообщение окно получает "
        "после того как оно было закрыто другим окном и затем открыто");
    TextOut(hdc, 20, 100, g_lpszPaint, lstrlen(g_lpszPaint));

    EndPaint(hWnd, &ps);
}

void OnLButtonDown(HWND hWnd, BOOL fDoubleClick, int x, int y, UINT keyFlags)
{
    HDC hdc = GetDC(hWnd);
    RECT rect = { x, y, 0, 0 };

    LPCTSTR g_lpszlbutton = TEXT("Обработка сообщения WB_LBUTTONDOWN, которое посылается в окно"
        " при щелчке левой кнопкой мыши");

    DrawText(hdc, g_lpszlbutton, lstrlen(g_lpszlbutton), &rect, DT_LEFT);
    ReleaseDC(hWnd, hdc);
}

void OnRButtonDown(HWND hWnd, BOOL fDoubleClick, int x, int y, UINT keyFlags)
{
    // Создание контекстного меню
    HMENU hContextMenu = CreatePopupMenu();
    AppendMenu(hContextMenu, MF_STRING, IDM_EDIT_SELECT, TEXT("Выделить"));
    AppendMenu(hContextMenu, MF_STRING, IDM_EDIT_COPY, TEXT("Копировать"));

    // Получение состояния пунктов из главного меню
    UINT selectState = GetMenuState(g_hEditMenu, IDM_EDIT_SELECT, MF_BYCOMMAND);
    UINT copyState = GetMenuState(g_hEditMenu, IDM_EDIT_COPY, MF_BYCOMMAND);

    // Установка состояния в контекстном меню
    EnableMenuItem(hContextMenu, IDM_EDIT_SELECT,
        (selectState & MF_GRAYED) ? MF_BYCOMMAND | MF_GRAYED : MF_BYCOMMAND | MF_ENABLED);

    EnableMenuItem(hContextMenu, IDM_EDIT_COPY,
        (copyState & MF_GRAYED) ? MF_BYCOMMAND | MF_GRAYED : MF_BYCOMMAND | MF_ENABLED);

    // Отображение меню
    POINT pt = { x, y };
    ClientToScreen(hWnd, &pt);
    TrackPopupMenu(hContextMenu, TPM_LEFTALIGN | TPM_TOPALIGN, pt.x, pt.y, 0, hWnd, NULL);

    DestroyMenu(hContextMenu);
}

void OnMenuSelect(HWND hWnd, HMENU hMenu, int item, UINT flags)
{
    HDC hdc = GetDC(hWnd);
    RECT rc;
    GetClientRect(hWnd, &rc);

    // Очистка области
    LPCTSTR clearStr = TEXT("                                        ");
    TextOut(hdc, 10, rc.bottom - 30, clearStr, lstrlen(clearStr));

    // Вывод подсказки только для обычных пунктов меню
    if (item > 0 && !(flags & (MF_SEPARATOR | MF_POPUP)))
    {
        TCHAR helpText[256];
        if (LoadString(g_hInst, item, helpText, 256) > 0)
        {
            TextOut(hdc, 10, rc.bottom - 30, helpText, lstrlen(helpText));
        }
    }
    ReleaseDC(hWnd, hdc);
}