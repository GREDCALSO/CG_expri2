#include<d2d1.h>
#include<Windows.h>
#include<cmath>
#pragma comment(lib,"d2d1")

ID2D1HwndRenderTarget* pRenderTarget = nullptr;
ID2D1Factory* pFactory = nullptr;
ID2D1SolidColorBrush* pBrush = nullptr;

// 菜单命令ID
#define ID_FILE_EXIT   1001
#define ID_HELP_ABOUT  1002

// 按钮与显示状态
#define ID_TOGGLE_DRAW 2001
HWND g_hToggleButton = nullptr;
bool g_ShowShapes = false;

// 列表框
#define ID_LISTBOX_DRAE 3001
HWND g_list = nullptr;

// 下拉
#define ID_COMBOBOX_DRAW 4001
HWND comboCG = nullptr;

HRESULT CreateGraphicsResources(HWND hwnd)
{
	HRESULT hr = S_OK;

	if (!pRenderTarget)
	{
		RECT rc;
		GetClientRect(hwnd, &rc);

		D2D1_SIZE_U size = D2D1::SizeU(rc.right, rc.bottom);

		hr = pFactory->CreateHwndRenderTarget(
			D2D1::RenderTargetProperties(),
			D2D1::HwndRenderTargetProperties(hwnd, size),
			&pRenderTarget
		);

		if (SUCCEEDED(hr))
		{
			hr = pRenderTarget->CreateSolidColorBrush(
				D2D1::ColorF(D2D1::ColorF::Black), &pBrush
			);
		}
	}

	return hr;
}

void DiscardGraphicsResources() {
	if (pBrush)
	{
		pBrush->Release(); pBrush = nullptr;
	}
	if (pRenderTarget)
	{
		pRenderTarget->Release(); pRenderTarget = nullptr;
	}
}

void OnPaint(HWND hwnd)
{
	HRESULT hr = CreateGraphicsResources(hwnd);

	PAINTSTRUCT ps;
	BeginPaint(hwnd, &ps);

	pRenderTarget->BeginDraw();
	pRenderTarget->Clear(D2D1::ColorF(D2D1::ColorF::White));

	if (g_ShowShapes)
	{
		float OFFSET_X = 500.0f;
		float OFFSET_Y = 300.0f;

		D2D1_ROUNDED_RECT inside_rounded_rect = D2D1::RoundedRect(
			D2D1::RectF(-215.0f + OFFSET_X, -150.0f + OFFSET_Y, 215.0f + OFFSET_X, 150.0f + OFFSET_Y),
			30.0f,
			30.0f
		);
		pRenderTarget->DrawRoundedRectangle(inside_rounded_rect, pBrush, 4.0f);

		D2D1_ROUNDED_RECT outside_rounded_rect = D2D1::RoundedRect(
			D2D1::RectF(-330.0f + OFFSET_X, -230.0f + OFFSET_Y, 330.0f + OFFSET_X, 230.0f + OFFSET_Y),
			70.0f,
			70.0f
		);
		pRenderTarget->DrawRoundedRectangle(outside_rounded_rect, pBrush, 4.0f);

		float RADIUS = 35.0f;//小圆孔的半径
		D2D1_ELLIPSE circle1 = D2D1::Ellipse(D2D1::Point2F(-260.0f + OFFSET_X, -160.0f + OFFSET_Y), RADIUS, RADIUS);
		D2D1_ELLIPSE circle2 = D2D1::Ellipse(D2D1::Point2F(260.0f + OFFSET_X, -160.0f + OFFSET_Y), RADIUS, RADIUS);
		D2D1_ELLIPSE circle3 = D2D1::Ellipse(D2D1::Point2F(-260.0f + OFFSET_X, 160.0f + OFFSET_Y), RADIUS, RADIUS);
		D2D1_ELLIPSE circle4 = D2D1::Ellipse(D2D1::Point2F(260.0f + OFFSET_X, 160.0f + OFFSET_Y), RADIUS, RADIUS);

		pRenderTarget->DrawEllipse(circle1, pBrush, 4.0f);
		pRenderTarget->DrawEllipse(circle2, pBrush, 4.0f);
		pRenderTarget->DrawEllipse(circle3, pBrush, 4.0f);
		pRenderTarget->DrawEllipse(circle4, pBrush, 4.0f);
	}

	pRenderTarget->EndDraw();

	EndPaint(hwnd, &ps);
}

LRESULT CALLBACK D2DWinProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch (uMsg)
	{
	case WM_PAINT:
		OnPaint(hwnd);
		return 0;
	case WM_SIZE:
		if (pRenderTarget)
		{
			RECT rc;
			GetClientRect(hwnd, &rc);
			D2D1_SIZE_U size = D2D1::SizeU(rc.right, rc.bottom);
			pRenderTarget->Resize(size);
		}
		// 让按钮保持在左上角
		if (g_hToggleButton)
		{
			MoveWindow(g_hToggleButton, 10, 10, 120, 30, TRUE);
		}
		return 0;
	case WM_COMMAND:
	{
		const int id = LOWORD(wParam);
		const int code = HIWORD(wParam);

		// 按钮点击
		if (id == ID_TOGGLE_DRAW && code == BN_CLICKED)
		{
			g_ShowShapes = !g_ShowShapes;
			SetWindowTextW(g_hToggleButton, g_ShowShapes ? L"隐藏图形" : L"显示图形");
			InvalidateRect(hwnd, nullptr, FALSE);
			return 0;
		}

		// 菜单命令
		switch (id)
		{
		case ID_FILE_EXIT:
			PostMessage(hwnd, WM_CLOSE, 0, 0);
			return 0;
		case ID_HELP_ABOUT:
			MessageBoxW(hwnd, L"Direct2D 示例程序\n使用菜单与按钮控制绘制显示。", L"关于", MB_OK | MB_ICONINFORMATION);
			return 0;
		default:
			break;
		}
	}
	break;
	case WM_DESTROY:
		DiscardGraphicsResources();
		PostQuitMessage(0);
		return 0;
	default:
		break;
	}
	return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, PWSTR, int nCmdShow)
{
	D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &pFactory);

	WNDCLASS wnd_class = {};
	wnd_class.lpfnWndProc = D2DWinProc;
	wnd_class.hInstance = hInstance;
	wnd_class.lpszClassName = L"D2D_expri1";
	RegisterClass(&wnd_class);

	HWND hwnd = CreateWindowExW(
		0,
		L"D2D_expri1",
		L"D2D_Experiment1",
		WS_OVERLAPPEDWINDOW,
		CW_USEDEFAULT,
		CW_USEDEFAULT,
		1280,
		720,
		nullptr,
		nullptr,
		hInstance,
		nullptr
	);
	// 创建并设置菜单栏
	HMENU hMenuBar = CreateMenu();
	HMENU hFileMenu = CreateMenu();
	HMENU hHelpMenu = CreateMenu();

	AppendMenuW(hFileMenu, MF_STRING, ID_FILE_EXIT, L"退出(&X)");
	AppendMenuW(hHelpMenu, MF_STRING, ID_HELP_ABOUT, L"关于(&A)");

	AppendMenuW(hMenuBar, MF_POPUP, (UINT_PTR)hFileMenu, L"文件(&F)");
	AppendMenuW(hMenuBar, MF_POPUP, (UINT_PTR)hHelpMenu, L"帮助(&H)");

	SetMenu(hwnd, hMenuBar);
	DrawMenuBar(hwnd);

	// 创建切换显示按钮（默认不显示图形）
	g_hToggleButton = CreateWindowExW(
		0, L"BUTTON", L"显示图形",
		WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
		10, 10, 120, 30,
		hwnd, (HMENU)ID_TOGGLE_DRAW, hInstance, nullptr
	);

	// 创建列表框
	g_list = CreateWindowExW(
		0, L"ListBox", L"列表框",
		WS_VISIBLE | WS_CHILD | LBS_STANDARD,
		140, 10, 250, 50,
		hwnd, (HMENU)ID_LISTBOX_DRAE, hInstance, nullptr
	);

	SendMessageW(g_list, LB_ADDSTRING, 0, (LPARAM)L"选项1");
	SendMessageW(g_list, LB_ADDSTRING, 0, (LPARAM)L"选项2");

	// 创建下拉框
	comboCG = CreateWindowExW(
		0, L"ComboBox", nullptr,
		WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST | WS_VSCROLL,
		500, 10, 100, 200,
		hwnd, (HMENU)ID_COMBOBOX_DRAW, hInstance, nullptr
	);

	SendMessageW(comboCG, CB_ADDSTRING, 0, (LPARAM)L"直线");
	SendMessageW(comboCG, CB_ADDSTRING, 0, (LPARAM)L"圆");
	SendMessageW(comboCG, CB_ADDSTRING, 0, (LPARAM)L"自由曲线");
	SendMessageW(comboCG, CB_ADDSTRING, 0, (LPARAM)L"矩形");
	SendMessageW(comboCG, CB_SETCURSEL, 0, 2);
	SetWindowPos(comboCG, NULL, 500, 10, 540, 200, SWP_NOZORDER);

	ShowWindow(hwnd, nCmdShow);

	MSG msg = {};
	while (GetMessage(&msg, nullptr, 0, 0) > 0)
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}

	if (pFactory)
		pFactory->Release();
	return 0;
}