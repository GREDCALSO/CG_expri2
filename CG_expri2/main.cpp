#include<d2d1.h>
#include<Windows.h>
#include"CGalgorithms.h"
#include"graphic_modes.h"
#include"renderer.h"
#include"ui.h"

Renderer renderer;
POINT pos_start = { 0 };
POINT pos_end = { 0 };
std::vector<POINT> control_points;
bool is_drawing = false;

GraphicMode graphic_modes = GraphicMode::LineBresenham;

HWND main_hwnd = nullptr;

LRESULT CALLBACK WinProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch (uMsg)
	{
	case WM_CREATE:
		renderer.Initialize(hwnd);
		CreateUIControls(hwnd);
		return 0;

	case WM_LBUTTONDOWN:
		pos_start.x = LOWORD(lParam);
		pos_start.y = HIWORD(lParam);
		is_drawing = true;
		//自由曲线模式，线段连续，初始化上一点
		if (graphic_modes == GraphicMode::Brush)
		{
			pos_end = pos_start;
		}
		return 0;

	case WM_RBUTTONDOWN:
	{
		int x = LOWORD(lParam);
		int y = HIWORD(lParam);

		//有三种情况需要控制点
		switch (graphic_modes)
		{
		case GraphicMode::FillScanLine:
		case GraphicMode::FillFence:
		case GraphicMode::BSpline:
		case GraphicMode::RandomPolygon:
			control_points.push_back(POINT{ x, y });
			CGalgorithms::DrawMarkPoint(x, y, renderer);
			break;
		}

		return 0;
	}

	case WM_MOUSEMOVE:
		switch (graphic_modes)
		{
		case GraphicMode::Brush:
			if (is_drawing)
			{
				int x = LOWORD(lParam);
				int y = HIWORD(lParam);
				if (x != pos_end.x || y != pos_end.y)
				{
					CGalgorithms::DrawFreeLine(pos_end.x, pos_end.y, x, y, renderer);
					pos_end.x = x;
					pos_end.y = y;
				}
			}
			break;

		default:
			break;
		}
		return 0;

	case WM_LBUTTONUP:
	{
		int x = LOWORD(lParam);
		int y = HIWORD(lParam);
		pos_end.x = LOWORD(lParam);
		pos_end.y = HIWORD(lParam);
		bool was_drawing = is_drawing;
		is_drawing = false;
		switch (graphic_modes)
		{
		case GraphicMode::LineBresenham:
			CGalgorithms::DrawLineBresenham(pos_start.x, pos_start.y, pos_end.x, pos_end.y, renderer);
			break;

		case GraphicMode::LineMidpoint:
			CGalgorithms::DrawLineMidpoint(pos_start.x, pos_start.y, pos_end.x, pos_end.y, renderer);
			break;

		case GraphicMode::CircleBresenham:
			CGalgorithms::DrawCircleBresenham(pos_start.x, pos_start.y, pos_end.x, pos_end.y, renderer);
			break;

		case GraphicMode::CircleMidpoint:
			CGalgorithms::DrawCircleMidpoint(pos_start.x, pos_start.y, pos_end.x, pos_end.y, renderer);
			break;

		case GraphicMode::Rectangle:
			CGalgorithms::DrawRectangle(pos_start.x, pos_start.y, pos_end.x, pos_end.y, renderer);
			break;

		case GraphicMode::Brush:
			//尾端防止未触发最后一次鼠标移动
			if (was_drawing && (x != pos_end.x || y != pos_end.y))
			{
				CGalgorithms::DrawFreeLine(pos_end.x, pos_end.y, x, y, renderer);
			}
			break;

		case GraphicMode::RandomCurve:
			CGalgorithms::DrawArcD2D(pos_start.x, pos_start.y, pos_end.x, pos_end.y, renderer);
			break;

		case GraphicMode::FillScanLine:
			//CGalgorithms::FillRectangleScanline(pos_start.x, pos_start.y, pos_end.x, pos_end.y, renderer);
			CGalgorithms::CleanMarkPoint(control_points, renderer);
			CGalgorithms::FillRandomShapeScanline(control_points, renderer);
			break;

		case GraphicMode::FillFence:
			CGalgorithms::CleanMarkPoint(control_points, renderer);
			CGalgorithms::FillRandomShapeFence(control_points, renderer);
			break;

		case GraphicMode::BSpline:
			CGalgorithms::CleanMarkPoint(control_points, renderer);
			CGalgorithms::DrawRandomBSpline(control_points, renderer);
			break;

		case GraphicMode::RandomPolygon:
			CGalgorithms::CleanMarkPoint(control_points, renderer);
			CGalgorithms::DrawRandomPolygon(control_points, renderer);
			break;
		}
		InvalidateRect(hwnd, NULL, FALSE);
		return 0;
	}

	case WM_PAINT:
		renderer.Present();
		ValidateRect(hwnd, NULL);
		return 0;

	case WM_COMMAND:
	{
		const int id = LOWORD(wParam);
		const int code = HIWORD(wParam);

		//按钮事件
		if (id == ID_BTN_CLEANCANVAS && code == BN_CLICKED)
		{
			//清屏
			renderer.Clear();
			control_points.clear();	//还得清空控制点
			InvalidateRect(hwnd, nullptr, FALSE);
			return 0;
		}

		//下拉框事件
		if (id == ID_CB_SELECTGRAPHICS && code == CBN_SELCHANGE)
		{
			//获取选择索引
			int sel = SendMessageW(combo_SelectGraphics, CB_GETCURSEL, 0, 0);
			if (sel == CB_ERR)
			{
				MessageBoxW(hwnd, L"错误提示", L"下拉框有bug", MB_OK | MB_ICONERROR);
			}
			switch (sel)
			{
			case 0:
				graphic_modes = GraphicMode::LineBresenham;
				SetWindowTextW(label_OperationMode, L"按下鼠标左键位置为线段起点，释放鼠标左键位置为线段终点");
				break;

			case 1:
				graphic_modes = GraphicMode::LineMidpoint;
				SetWindowTextW(label_OperationMode, L"按下鼠标左键位置为线段起点，释放鼠标左键位置为线段终点");
				break;

			case 2:
				graphic_modes = GraphicMode::CircleBresenham;
				SetWindowTextW(label_OperationMode, L"按下鼠标左键位置为直径起点，释放鼠标左键位置为直径终点");
				break;

			case 3:
				graphic_modes = GraphicMode::CircleMidpoint;
				SetWindowTextW(label_OperationMode, L"按下鼠标左键位置为直径起点，释放鼠标左键位置为直径终点");
				break;

			case 4:
				graphic_modes = GraphicMode::Rectangle;
				SetWindowTextW(label_OperationMode, L"按下鼠标左键位置为对角线起点，释放鼠标左键位置为对角线终点");
				break;

			case 5:
				graphic_modes = GraphicMode::Brush;
				SetWindowTextW(label_OperationMode, L"按住鼠标左键即可绘制");
				break;

			case 6:
				graphic_modes = GraphicMode::BSpline;
				SetWindowTextW(label_OperationMode, L"按下鼠标右键位置添加控制点，点击鼠标左键抬起时即可绘制，小于4个控制点无法绘制");
				break;

			case 7:
				graphic_modes = GraphicMode::FillScanLine;
				SetWindowTextW(label_OperationMode, L"按下鼠标右键位置添加控制点，点击鼠标左键抬起时即可绘制，小于3个控制点无法绘制");
				break;

			case 8:
				graphic_modes = GraphicMode::FillFence;
				SetWindowTextW(label_OperationMode, L"按下鼠标右键位置添加控制点，点击鼠标左键抬起时即可绘制，小于3个控制点无法绘制");
				break;

			case 9:
				graphic_modes = GraphicMode::RandomPolygon;
				SetWindowTextW(label_OperationMode, L"按下鼠标右键位置添加控制点，点击鼠标左键抬起时即可绘制，小于2个控制点无法绘制");
				break;

			case 10:
				graphic_modes = GraphicMode::RandomCurve;
				SetWindowTextW(label_OperationMode, L"。。。");
				break;

			default:
				graphic_modes = GraphicMode::LineBresenham;
				SetWindowTextW(label_OperationMode, L"按下鼠标左键位置为线段起点，释放鼠标左键位置为线段终点");
				break;
			}
		}
		return 0;
	}


	case WM_DESTROY:
		renderer.Cleanup();
		PostQuitMessage(0);
		return 0;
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

	main_hwnd = CreateWindowExW(
		0,
		L"Experiment2",
		L"2023112534-黄贵宏",
		WS_OVERLAPPEDWINDOW ^ WS_THICKFRAME ^ WS_MAXIMIZEBOX | WS_CLIPCHILDREN,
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