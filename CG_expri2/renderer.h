#pragma once
#include <windows.h>
#include <d2d1.h>
#include "color.h"
#pragma comment(lib, "d2d1.lib")

class Renderer
{
public:
	Renderer() : pFactory(nullptr), pRenderTarget(nullptr), pBrush(nullptr) {}

	void Initialize(HWND hwnd)
	{
		D2D1CreateFactory(D2D1_FACTORY_TYPE_MULTI_THREADED, &pFactory);
		RECT rc;
		GetClientRect(hwnd, &rc);
		pFactory->CreateHwndRenderTarget(
			D2D1::RenderTargetProperties(),
			D2D1::HwndRenderTargetProperties(hwnd, D2D1::SizeU(rc.right - rc.left, rc.bottom - rc.top)),
			&pRenderTarget
		);
		pRenderTarget->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::Black), &pBrush);
		pRenderTarget->BeginDraw();
		pRenderTarget->Clear(D2D1::ColorF(D2D1::ColorF::White));
		pRenderTarget->EndDraw();
	}

	void Cleanup()
	{
		if (pBrush) pBrush->Release();
		if (pRenderTarget) pRenderTarget->Release();
		if (pFactory) pFactory->Release();
	}

	void SetPixel(int x, int y, Color color)
	{
		if (!pRenderTarget) return;
		pBrush->SetColor(D2D1::ColorF(color.r, color.g, color.b, color.a));
		pRenderTarget->BeginDraw();
		pRenderTarget->FillRectangle(
			D2D1::RectF((float)x, (float)y, (float)x + 1, (float)y + 1), pBrush);
		pRenderTarget->EndDraw();
	}

	void Present()
	{
		if (!pRenderTarget) return;
		pRenderTarget->BeginDraw();
		pRenderTarget->EndDraw();
	}

	void Clear(D2D1::ColorF color = D2D1::ColorF(D2D1::ColorF::White))
	{
		if (!pRenderTarget) return;
		pRenderTarget->BeginDraw();
		pRenderTarget->Clear(color);
		pRenderTarget->EndDraw();
	}

private:
	ID2D1Factory* pFactory;
	ID2D1HwndRenderTarget* pRenderTarget;
	ID2D1SolidColorBrush* pBrush;
};
