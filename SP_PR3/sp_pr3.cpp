#include <windows.h> 
#include <tchar.h> 
#include <winuser.h> 
#include "resource.h"
#pragma comment(linker, "/SUBSYSTEM:WINDOWS /ENTRY:wWinMainCRTStartup")

LRESULT CALLBACK Pr2_WndProc(HWND, UINT, WPARAM, LPARAM); // Прототип оконной процедуры

LPCTSTR g_lpszApplicationTitle = TEXT("Главное окно приложения. Программист Гончаров Максим");
LPCTSTR g_lpszClassName = TEXT("sp_pr2_class");
LPCTSTR g_lpszDestroyMessage = TEXT("Поступило сообщение WM_DESTROY, из обработчика которого и выполнен "
	"данный вывод. Сообщение поступило в связи с разрушением окна приложения");
LPCTSTR g_lpszClickText = TEXT("Текст в позиции курсора мыши");
HINSTANCE g_hInst; // Глобальная переменная для хранения дескриптора экземпляра приложения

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
	static HMENU hEditMenu = NULL;   // Для доступа к меню "Правка"
	static HMENU hFileMenu = NULL;   // Для доступа к меню "Файл"

	HDC hDC;
	int wmId, wmEvent;
	switch (msg)
	{
	case WM_LBUTTONDOWN:
	{
		LPCTSTR g_lpszlbutton = TEXT("Обработка сообщения WB_LBUTTONDOWN, которое посылается в окно"
			" при щелчке левой кнопкой мыши");
		HDC hdc;
		hdc = GetDC(hWnd);
		RECT rect = { 0 };
		rect.left = (long)LOWORD(lParam);
		rect.bottom = CW_USEDEFAULT;
		rect.right = CW_USEDEFAULT;
		rect.top = (long)HIWORD(lParam);
		DrawText(hdc, g_lpszlbutton, lstrlen(g_lpszlbutton), &rect, DT_LEFT);
		ReleaseDC(hWnd, hdc);
		break;
	}

	case WM_PAINT:
	{
		LPCTSTR g_lpszPaint = TEXT("Обработка сообщения WM_PAINT. Это сообщение окно получает "
			"после того как оно было закрыто другим окном и затем открыто");
		PAINTSTRUCT ps;
		hDC = BeginPaint(hWnd, &ps);
		TextOut(hDC, 20, 100, g_lpszPaint, lstrlen(g_lpszPaint));
		EndPaint(hWnd, &ps);
		break;
	}

	case WM_CREATE: {
		MessageBox(NULL, TEXT("выполняется обработчик WM_CREATE"),
			TEXT("WM_CREATE"), MB_OK);
		HWND hBtExit;
		hBtExit = CreateWindowEx(0, TEXT("Button"), TEXT("Выход"), WS_CHILD | WS_VISIBLE,
			50, 50, 100, 30, hWnd, (HMENU)(IDCANCEL), g_hInst, NULL);
		if (!hBtExit) return -1;
		// Получаем главное меню
		HMENU hMainMenu = GetMenu(hWnd);

		// Получаем подменю "Файл" (индекс 0)
		hFileMenu = GetSubMenu(hMainMenu, 0);

		// Получаем подменю "Правка" (индекс 1)
		hEditMenu = GetSubMenu(hMainMenu, 1);

		// Добавляем "Закрыть документ" в меню "Файл" после разделителя (позиция 3)
		InsertMenu(hFileMenu, 3, MF_BYPOSITION | MF_STRING, IDM_FILE_CLOSE, TEXT("Закрыть документ"));

		// Делаем новый пункт и команды "Правка" недоступными
		EnableMenuItem(hFileMenu, IDM_FILE_CLOSE, MF_BYCOMMAND | MF_GRAYED);
		for (int i = 0; i < 4; i++) {
			EnableMenuItem(hEditMenu, i, MF_BYPOSITION | MF_GRAYED);
		}
	}
				  return 0;

	case WM_COMMAND:
		wmId = LOWORD(wParam);
		wmEvent = HIWORD(wParam);
		switch (wmId)
		{
		case IDCANCEL:
		case IDM_FILE_EXIT: // Обработка выхода из меню
			DestroyWindow(hWnd);
			break;

		case IDM_FILE_NEW:
			MessageBox(hWnd, TEXT("Создан новый документ"), TEXT("Меню Файл"), MB_OK);
			// Делаем доступными "Выделить" и "Закрыть документ"
			EnableMenuItem(hEditMenu, IDM_EDIT_SELECT, MF_BYCOMMAND | MF_ENABLED);
			EnableMenuItem(hFileMenu, IDM_FILE_CLOSE, MF_BYCOMMAND | MF_ENABLED);
			break;

		case IDM_EDIT_SELECT:
			MessageBox(hWnd, TEXT("Текст выделен"), TEXT("Меню Правка"), MB_OK);
			// Делаем доступным "Копировать"
			EnableMenuItem(hEditMenu, IDM_EDIT_COPY, MF_BYCOMMAND | MF_ENABLED);
			break;

		case IDM_FILE_CLOSE:
			MessageBox(hWnd, TEXT("Документ закрыт"), TEXT("Меню Файл"), MB_OK);
			// Отключаем все команды "Правка" и "Закрыть документ"
			for (int i = 0; i < 4; i++) {
				EnableMenuItem(hEditMenu, i, MF_BYPOSITION | MF_GRAYED);
			}
			EnableMenuItem(hFileMenu, IDM_FILE_CLOSE, MF_BYCOMMAND | MF_GRAYED);
			break;
		//case IDM_FILE_NEW:
		//	MessageBox(hWnd, TEXT("Выбрана команда 'Создать'"), TEXT("Меню Файл"), MB_OK);
		//	break;
		case IDM_FILE_OPEN:
			MessageBox(hWnd, TEXT("Выбрана команда 'Открыть'"), TEXT("Меню Файл"), MB_OK);
			break;

		//case IDM_EDIT_SELECT:
		case IDM_EDIT_CUT:
		case IDM_EDIT_COPY:
		case IDM_EDIT_PASTE:
			MessageBox(hWnd, TEXT("Команда в меню 'Правка' недоступна!"),
				TEXT("Меню Правка"), MB_OK | MB_ICONINFORMATION);
			break;

		case IDM_HELP_HELP:
			MessageBox(hWnd, TEXT("Выбрана команда 'Помощь'"), TEXT("Меню Справка"), MB_OK);
			break;
		case IDM_HELP_ABOUT:
			MessageBox(hWnd, TEXT("Выбрана команда 'О программе'"), TEXT("Меню Справка"), MB_OK);
			break;
		}
		break;

	case WM_RBUTTONDOWN: {
		// Создаем контекстное меню
		HMENU hContextMenu = CreatePopupMenu();
		AppendMenu(hContextMenu, MF_STRING, IDM_EDIT_SELECT, TEXT("Выделить"));
		AppendMenu(hContextMenu, MF_STRING, IDM_EDIT_COPY, TEXT("Копировать"));

		// Получаем состояние пунктов из главного меню
		UINT selectState = GetMenuState(hEditMenu, IDM_EDIT_SELECT, MF_BYCOMMAND);
		UINT copyState = GetMenuState(hEditMenu, IDM_EDIT_COPY, MF_BYCOMMAND);

		// Устанавливаем такое же состояние в контекстном меню
		EnableMenuItem(hContextMenu, IDM_EDIT_SELECT,
			(selectState & MF_GRAYED) ? MF_BYCOMMAND | MF_GRAYED : MF_BYCOMMAND | MF_ENABLED);
		EnableMenuItem(hContextMenu, IDM_EDIT_COPY,
			(copyState & MF_GRAYED) ? MF_BYCOMMAND | MF_GRAYED : MF_BYCOMMAND | MF_ENABLED);

		// Показываем меню в позиции курсора
		POINT pt = { LOWORD(lParam), HIWORD(lParam) };
		ClientToScreen(hWnd, &pt);
		TrackPopupMenu(hContextMenu, TPM_LEFTALIGN | TPM_TOPALIGN, pt.x, pt.y, 0, hWnd, NULL);

		// Уничтожаем меню после использования
		DestroyMenu(hContextMenu);
		break;
	}

	case WM_MENUSELECT: {
		UINT item = LOWORD(wParam);
		UINT flags = HIWORD(wParam);
		HDC hdc = GetDC(hWnd);
		RECT rc;
		GetClientRect(hWnd, &rc);

		// Очистка области подсказки
		LPCTSTR clearStr = TEXT("                                        ");
		TextOut(hdc, 10, rc.bottom - 30, clearStr, lstrlen(clearStr));

		// Проверка на корректный пункт меню
		if (!(flags & MF_POPUP) && !(flags & MF_SEPARATOR) && (flags & MF_HILITE))
		{
			TCHAR helpText[256];
			if (LoadString(g_hInst, item, helpText, 256) > 0)
			{
				TextOut(hdc, 10, rc.bottom - 30, helpText, lstrlen(helpText));
			}
		}
		ReleaseDC(hWnd, hdc);
		break;
	}

	case WM_DESTROY:
		MessageBox(NULL, g_lpszDestroyMessage,
			TEXT("WM_DESTROY"), MB_OK | MB_ICONERROR);
		PostQuitMessage(5);
		break;

	default:
		return DefWindowProc(hWnd, msg, wParam, lParam);
	}
	return FALSE;
}
//	hWnd = CreateWindowEx(NULL, g_lpszClassName, g_lpszApplicationTitle, // Создание окна с расширенными стилями
//		WS_OVERLAPPEDWINDOW ^ WS_MAXIMIZEBOX ^ WS_MINIMIZEBOX, // Стиль окна: обычное окно без кнопок максимизации и минимизации
//		0,
//		0,
//		CW_USEDEFAULT,
//		CW_USEDEFAULT,
//		NULL,
//		NULL,
//		hInstance,
//		NULL
//	); // Параметры создания окна: позиция (0,0), размер по умолчанию,
//	if (!hWnd)
//	{
//		MessageBox(NULL, TEXT("Окно не создано!"),
//			TEXT("Ошибка"), MB_OK | MB_ICONERROR);
//		return FALSE;
//	}
//
//	ShowWindow(hWnd, nCmdShow); // Отображение окна на экране с заданным параметром nCmdShow
//	UpdateWindow(hWnd); 
//
//	while (GetMessage(&msg, NULL, 0, 0)) // Цикл обработки сообщений
//	{
//		TranslateMessage(&msg);
//		DispatchMessage(&msg);
//	}
//	return msg.wParam; // Возвращает код завершения приложения
//}
//// Оконная процедура
//LRESULT CALLBACK Pr2_WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) // Обработчик сообщений окна
//{
//	HDC hDC; // Контекст устройства для рисования в окне
//	int wmId, wmEvent; // Идентификаторы сообщений, которые будут использоваться в обработке команд
//	switch (msg)
//	{
//	case WM_LBUTTONDOWN: 
//	 {
//		LPCTSTR g_lpszlbutton = TEXT("Обработка сообщения WB_LBUTTONDOWN, которое посылается в окно"
//			" при щелчке левой кнопкой мыши"); // Текст для вывода при щелчке мыши
//		HDC hdc; // Контекст устройства для рисования в окне
//		hdc = GetDC(hWnd); // Получение контекста устройства для рисования в окне
//		RECT rect = { 0 }; // Инициализация структуры RECT для хранения координат
//		rect.left = (long)LOWORD(lParam); // Получение координат щелчка мыши
//		rect.bottom = CW_USEDEFAULT; // Установка нижней границы прямоугольника
//		rect.right = CW_USEDEFAULT; // Установка правой границы прямоугольника
//		rect.top = (long)HIWORD(lParam); // Получение координат щелчка мыши
//		// Выводим текст в позиции курсора
//		DrawText(hdc, g_lpszlbutton, lstrlen(g_lpszlbutton), &rect, DT_LEFT);
//
//		ReleaseDC(hWnd, hdc); // Освобождение контекста устройства после рисования
//		break;
//	}
//
//	case WM_PAINT: // Вывод при обновлении окна
//	 { 
//		LPCTSTR g_lpszPaint = TEXT("Обработка сообщения WM_PAINT. Это сообщение окно получает "
//			"после того как оно было закрыто другим окном и затем открыто");
//		PAINTSTRUCT ps;
//		hDC = BeginPaint(hWnd, &ps); // Получение контекста для обновления окна
//		TextOut(hDC, 20, 100, g_lpszPaint, lstrlen(g_lpszPaint)); // Вывод в контекст
//		EndPaint(hWnd, &ps); // Завершение обновления окна
//		break;
//	}
//
//	case WM_CREATE: {
//		MessageBox(NULL, TEXT("выполняется обработчик WM_CREATE"), 
//			TEXT("WM_CREATE"), MB_OK); // Вывод сообщения при создании окна
//		HWND hBtExit; // Дескриптор кнопки "Выход"
//		hBtExit = CreateWindowEx(0, TEXT("Button"), TEXT("Выход"), WS_CHILD | WS_VISIBLE,
//			50, 50, 100, 30, hWnd, (HMENU)(IDCANCEL), g_hInst, NULL); // Создание кнопки "Выход"
//		if (!hBtExit) return -1; // Проверка успешности создания кнопки
//	}
//	return 0;
//
//	case WM_COMMAND: // Обработка команд, посылаемых окну
//
//		wmId = LOWORD(wParam); // Получение идентификатора команды из wParam
//		wmEvent = HIWORD(wParam); // Получение события из wParam
//		switch (wmId) 
//	 {
//		case IDCANCEL: // Если нажата кнопка "Выход"
//			DestroyWindow(hWnd);
//			break;
//		}
//		break;
//
//	case WM_DESTROY:// Завершение работы приложения
//		MessageBox(NULL, g_lpszDestroyMessage,
//			TEXT("WM_DESTROY"), MB_OK | MB_ICONERROR);
//		PostQuitMessage(5); // Посылка WM_QUIT приложению
//		break;
//	default: // Вызов "Обработчика по умолчанию"
//		return(DefWindowProc(hWnd, msg, wParam, lParam));
//	}
//	return FALSE;// Для ветвей с "break"
//}