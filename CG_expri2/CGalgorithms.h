#pragma once

#include<d2d1.h>
#include<Windows.h>
#include<cmath>
#include<vector>
#include<algorithm>
#include"renderer.h"

namespace CGalgorithms
{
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

	void DrawLineMidpoint(int x0, int y0, int x1, int y1, Renderer& renderer)
	{
		int dx = abs(x1 - x0);
		int dy = abs(y1 - y0);
		int sx = (x0 < x1) ? 1 : -1;
		int sy = (y0 < y1) ? 1 : -1;

		int x = x0, y = y0;

		if (dx > dy)
		{
			int d = 2 * dy - dx;
			for (int i = 0; i < dx; i++)
			{
				renderer.SetPixel(x, y, Color(0.0f, 1.0f, 0.0f, 1.0f));
				x += sx;
				if (d < 0)
				{
					d += 2 * dy;
				}
				else
				{
					y += sy;
					d += 2 * (dy - dx);
				}
			}
		}
		else
		{
			int d = 2 * dx - dy;
			for (int i = 0; i <= dy; i++)
			{
				renderer.SetPixel(x, y, Color(0.0f, 1.0f, 0.0f, 1.0f));
				y += sy;
				if (d < 0)
				{
					d += 2 * dx;
				}
				else
				{
					x += sx;
					d += 2 * (dx - dy);
				}
			}
		}
	}

	//对称点
	void plotCirclePoints(int xc, int yc, int x, int y, std::vector<std::pair<int, int>>& points)
	{
		points.push_back({ xc + x, yc + y });
		points.push_back({ xc - x, yc + y });
		points.push_back({ xc + x, yc - y });
		points.push_back({ xc - x, yc - y });
		points.push_back({ xc + y, yc + x });
		points.push_back({ xc - y, yc + x });
		points.push_back({ xc + y, yc - x });
		points.push_back({ xc - y, yc - x });
	}

	//中点画圆算法
	void DrawCircleMidpoint(int x0, int y0, int x1, int y1, Renderer& renderer)
	{
		int xc = (x1 + x0) / 2;
		int yc = (y1 + y0) / 2;
		double dx = static_cast<double>(x1 - x0);
		double dy = static_cast<double>(y1 - y0);
		int R = static_cast<int>(std::round(std::sqrt(dx * dx + dy * dy) / 2.0));
		if (R <= 0) return;

		std::vector<std::pair<int, int>> points;
		points.reserve(8 * R + 8);	//预留空间

		int x = 0;
		int y = R;
		int d = 1 - R;

		plotCirclePoints(xc, yc, x, y, points);
		Color color(0.225f, 0.66f, 0.39f, 1.0f);

		while (x < y)
		{
			x++;
			if (d < 0)
			{
				d += 2 * x + 3;
			}
			else
			{
				y--;
				d += 2 * (x - y) + 5;
			}
			plotCirclePoints(xc, yc, x, y, points);
		}

		for (const auto& point : points)
		{
			renderer.SetPixel(point.first, point.second, color);
		}
	}

	//BRESENHAM画圆
	void DrawCircleBresenham(int x0, int y0, int x1, int y1, Renderer& renderer)
	{
		int xc = (x1 + x0) / 2;
		int yc = (y1 + y0) / 2;
		double dx = static_cast<double>(x1 - x0);
		double dy = static_cast<double>(y1 - y0);
		int R = static_cast<int>(std::round(std::sqrt(dx * dx + dy * dy) / 2.0));
		if (R <= 0) return;

		int x = 0;
		int y = R;
		int d = 3 - 2 * R;
		Color color(0.576f, 0.478f, 0.11f, 0.8f);

		std::vector<std::pair<int, int>> points;

		plotCirclePoints(xc, yc, x, y, points);

		while (x <= y)
		{
			x++;
			if (d < 0)
			{
				d = d + 4 * x + 6;
			}
			else
			{
				d = d + 4 * (x - y) + 10;
				y--;
			}
			plotCirclePoints(xc, yc, x, y, points);
		}

		for (const auto& point : points)
		{
			renderer.SetPixel(point.first, point.second, color);
		}
	}

	inline void DrawFreeCurve(int x0, int y0, int x1, int y1, Renderer& renderer)
	{
		DrawLineBresenham(x0, y0, x1, y1, renderer);
	}

	void DrawRectangle(int x0, int y0, int x1, int y1, Renderer& renderer)
	{
		DrawLineBresenham(x0, y0, x1, y0, renderer);
		DrawLineBresenham(x0, y0, x0, y1, renderer);
		DrawLineBresenham(x0, y1, x1, y1, renderer);
		DrawLineBresenham(x1, y0, x1, y1, renderer);
	}


}
