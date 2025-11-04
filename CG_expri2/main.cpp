#include<d2d1.h>
#include<Windows.h>
#include"CGalgorithms.h"
#include"renderer.h"

Renderer renderer;
POINT pStart_draw = { 0 };
POINT pEnd_draw = { 0 };
bool is_drawing = false;

LRESULT CALLBACK WinProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch (uMsg)
	{
	case WM_CREATE:
		renderer.Initialize(hwnd);
		return 0;

	case WM_LBUTTONDOWN:
		pStart_draw.x = LOWORD(lParam);
		pStart_draw.y = HIWORD(lParam);
		is_drawing = true;
		return 0;

	case WM_LBUTTONUP:
		pEnd_draw.x = LOWORD(lParam);
		pEnd_draw.y = HIWORD(lParam);
		is_drawing = false;
		DrawLineBresenham(pStart_draw.x, pStart_draw.y, pEnd_draw.x, pEnd_draw.y, renderer);
		InvalidateRect(hwnd, NULL, FALSE);
		return 0;

	case WM_PAINT:
		renderer.Present();
		ValidateRect(hwnd, NULL);
		return 0;

	case WM_DESTROY:
		renderer.Cleanup();
		PostQuitMessage(0);
		return 0;

	default:
		break;
	}

	return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, PWSTR pCmdLine, int nCmdShow)
{
	WNDCLASS wnd_class = {};
	wnd_class.lpfnWndProc = WinProc;
	wnd_class.lpszClassName = L"Experiment2";
	wnd_class.hInstance = hInstance;
	RegisterClass(&wnd_class);

	HWND main_hwnd = CreateWindowExW(
		0,
		L"Experiment2",
		L"2023112534-»Æ¹óºê",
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

	ShowWindow(main_hwnd, nCmdShow);
	UpdateWindow(main_hwnd);

	MSG msg = {};
	while (GetMessage(&msg, nullptr, 0, 0) > 0)
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}

	return 0;
}