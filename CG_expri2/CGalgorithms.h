#pragma once

#include<d2d1.h>
#include<Windows.h>
#include<cmath>
#include"renderer.h"

void DrawLineBresenham(int x0, int y0, int x1, int y1, Renderer& renderer)
{
	int dx = abs(x1 - x0);
	int dy = abs(y1 - y0);
	int sx = (x0 < x1) ? 1 : -1;
	int sy = (y0 < y1) ? 1 : -1;
	int err = dx - dy;

	Color color = { 1.0f, 0.0f, 0.0f, 1.0f }; // red

	while (true)
	{
		renderer.SetPixel(x0, y0, color);
		if (x0 == x1 && y0 == y1) break;
		int e2 = 2 * err;
		if (e2 > -dy)
		{
			err -= dy;
			x0 += sx;
		}
		if (e2 < dx)
		{
			err += dx;
			y0 += sy;
		}
	}
}

