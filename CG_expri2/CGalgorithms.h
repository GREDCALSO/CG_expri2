#pragma once

#include<d2d1.h>
#include<Windows.h>
#include<cmath>
#include<vector>
#include<numeric>
#include<functional>
#include<algorithm>
#include"renderer.h"

namespace CGalgorithms
{
	inline void DrawMarkPoint(int x, int y, Renderer& renderer)
	{
		Renderer::DrawScope scope(renderer);

		renderer.SetMark(x, y);
	}

	inline void CleanMarkPoint(const std::vector<POINT>& points, Renderer& renderer)
	{
		Renderer::DrawScope scope(renderer);
		//D2D1::ColorF COLOR = D2D1::ColorF::White;

		for (auto point : points)
		{
			renderer.SetMark(point.x, point.y, D2D1::ColorF::White);
		}
	}

	inline void DrawLineBresenham(int x0, int y0, int x1, int y1, Renderer& renderer)
	{
		Renderer::DrawScope scope(renderer);

		int dx = abs(x1 - x0);
		int dy = abs(y1 - y0);
		int sx = (x0 < x1) ? 1 : -1;
		int sy = (y0 < y1) ? 1 : -1;
		int err = dx - dy;

		Color color = { 1.0f, 0.0f, 0.0f, 1.0f }; // red

		while (true)
		{
			//renderer.SetPixel(x0, y0, color);
			renderer.PlotPixel(x0, y0, color);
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

	inline void DrawLineMidpoint(int x0, int y0, int x1, int y1, Renderer& renderer)
	{
		Renderer::DrawScope scope(renderer);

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
				renderer.PlotPixel(x, y, Color(0.0f, 1.0f, 0.0f, 1.0f));
				//renderer.SetPixel(x, y, Color(0.0f, 1.0f, 0.0f, 1.0f));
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
				renderer.PlotPixel(x, y, Color(0.0f, 1.0f, 0.0f, 1.0f));
				//renderer.SetPixel(x, y, Color(0.0f, 1.0f, 0.0f, 1.0f));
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
	inline void plotCirclePoints(int xc, int yc, int x, int y, std::vector<std::pair<int, int>>& points)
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
	inline void DrawCircleMidpoint(int x0, int y0, int x1, int y1, Renderer& renderer)
	{
		Renderer::DrawScope scope(renderer);

		int xc = (x1 + x0) / 2;
		int yc = (y1 + y0) / 2;
		double dx = static_cast<double>(x1 - x0);
		double dy = static_cast<double>(y1 - y0);
		int R = static_cast<int>(std::round(std::sqrt(dx * dx + dy * dy) / 2.0));
		if (R <= 0) return;

		std::vector<std::pair<int, int>> points;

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
			renderer.PlotPixel(point.first, point.second, color);
			//renderer.SetPixel(point.first, point.second, color);
		}
	}

	//BRESENHAM画圆
	inline void DrawCircleBresenham(int x0, int y0, int x1, int y1, Renderer& renderer)
	{
		Renderer::DrawScope scope(renderer);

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
			renderer.PlotPixel(point.first, point.second, color);
			//renderer.SetPixel(point.first, point.second, color);
		}
	}

	inline void DrawFreeCurve(int x0, int y0, int x1, int y1, Renderer& renderer)
	{
		DrawLineBresenham(x0, y0, x1, y1, renderer);
	}

	inline void DrawRectangle(int x0, int y0, int x1, int y1, Renderer& renderer)
	{
		DrawLineBresenham(x0, y0, x1, y0, renderer);
		DrawLineBresenham(x0, y0, x0, y1, renderer);
		DrawLineBresenham(x0, y1, x1, y1, renderer);
		DrawLineBresenham(x1, y0, x1, y1, renderer);
	}

	struct ScanlineEdge
	{
		int yMax;        // 该边参与扫描的最高y（包含），采用“上端不计”的约定后这里就是上端-1
		float x;         // 当前扫描线上的交点x
		float invSlope;  // 1/m = dx/dy
	};

	// 扫描线填充：偶奇规则（even-odd），vertices 按顺/逆时针给出
	inline void FillPolygonScanline(const std::vector<POINT>& vertices, Renderer& renderer, Color fillColor = Color(0.1f, 0.5f, 0.9f, 1.0f))
	{
		Renderer::DrawScope scope(renderer);

		const int n = static_cast<int>(vertices.size());
		if (n < 3) return;

		// 全局 y 范围
		int globalMinY = vertices[0].y;
		int globalMaxY = vertices[0].y;
		for (const auto& p : vertices)
		{
			if (p.y < globalMinY) globalMinY = p.y;
			if (p.y > globalMaxY) globalMaxY = p.y;
		}
		if (globalMinY == globalMaxY) return;

		// 构建边表（Bucket：以 yMin 为索引）
		const int bucketCount = globalMaxY - globalMinY + 1;
		std::vector<std::vector<ScanlineEdge>> ET(bucketCount);

		auto addEdge = [&](POINT a, POINT b)
			{
				// 忽略水平边（避免双计数）
				if (a.y == b.y) return;

				// 令 a 为较低端点（y小）
				if (a.y > b.y) std::swap(a, b);

				const int yMin = a.y;
				const int yMax = b.y - 1; // 上端不计：避免顶点重复计入
				if (yMin > yMax) return;

				ScanlineEdge e;
				e.yMax = yMax;
				e.x = static_cast<float>(a.x);
				e.invSlope = static_cast<float>(b.x - a.x) / static_cast<float>(b.y - a.y);
				ET[yMin - globalMinY].push_back(e);
			};

		for (int i = 0; i < n; ++i)
		{
			POINT a = vertices[i];
			POINT b = vertices[(i + 1) % n];
			addEdge(a, b);
		}

		std::vector<ScanlineEdge> AET;
		AET.reserve(16);

		// 扫描
		for (int y = globalMinY; y <= globalMaxY; ++y)
		{
			// 1) 将当前扫描线的边加入 AET
			const int bucketIndex = y - globalMinY;
			if (bucketIndex >= 0 && bucketIndex < bucketCount)
			{
				for (const auto& e : ET[bucketIndex]) AET.push_back(e);
			}

			// 2) 移除已失效的边（超过 yMax）
			AET.erase(std::remove_if(AET.begin(), AET.end(),
									 [y](const ScanlineEdge& e) { return y > e.yMax; }), AET.end());

			if (AET.empty()) continue;

			// 3) 按交点x排序
			std::sort(AET.begin(), AET.end(),
					  [](const ScanlineEdge& a, const ScanlineEdge& b)
					  {
						  if (a.x != b.x) return a.x < b.x;
						  return a.invSlope < b.invSlope;
					  });

			// 4) 成对填充
			for (size_t i = 0; i + 1 < AET.size(); i += 2)
			{
				int xStart = static_cast<int>(std::ceil(AET[i].x));
				int xEnd = static_cast<int>(std::floor(AET[i + 1].x));
				if (xStart <= xEnd)
				{
					for (int x = xStart; x <= xEnd; ++x)
						//renderer.SetPixel(x, y, fillColor);
						renderer.PlotPixel(x, y, fillColor);
				}
			}

			// 5) x 前进到下一条扫描线
			for (auto& e : AET) e.x += e.invSlope;
		}
	}

	//测试用：用两点矩形进行扫描线填充
	inline void FillRectangleScanline(int x0, int y0, int x1, int y1, Renderer& renderer, Color fillColor = Color(0.1f, 0.5f, 0.9f, 1.0f))
	{
		int left = min(x0, x1);
		int right = max(x0, x1);
		int top = min(y0, y1);
		int bottom = max(y0, y1);

		std::vector<POINT> poly = {
			{ left,  top    },
			{ right, top    },
			{ right, bottom },
			{ left,  bottom }
		};
		FillPolygonScanline(poly, renderer, fillColor);
	}

	inline void FillRandomShapeScanline(std::vector<POINT>& poly, Renderer& renderer)
	{
		if (poly.size() < 3) return;
		Color color(0.73f, 0.46f, 0.81f, 1.0f);
		FillPolygonScanline(poly, renderer, color);
		poly.clear();
	}

	inline void FillPolygonFence(const std::vector<POINT>& vertices, Renderer& renderer,
								 Color fillColor = Color(0.9f, 0.3f, 0.3f, 1.0f))
	{
		Renderer::DrawScope scope(renderer);

		const int n = static_cast<int>(vertices.size());
		if (n < 3) return;  // 至少三点才能形成封闭区域

		// 计算 Y 范围
		int yMin = vertices[0].y;
		int yMax = vertices[0].y;
		for (const auto& p : vertices)
		{
			if (p.y < yMin) yMin = p.y;
			if (p.y > yMax) yMax = p.y;
		}

		// 对每条扫描线
		for (int y = yMin; y <= yMax; ++y)
		{
			std::vector<float> intersections;

			// 计算与多边形边的交点
			for (int i = 0; i < n; ++i)
			{
				POINT p1 = vertices[i];
				POINT p2 = vertices[(i + 1) % n];

				// 忽略水平边
				if (p1.y == p2.y) continue;

				// 确保 p1.y < p2.y
				if (p1.y > p2.y) std::swap(p1, p2);

				// 若扫描线在边的范围内，计算交点
				if (y >= p1.y && y < p2.y)
				{
					float x = p1.x + (float)(y - p1.y) * (float)(p2.x - p1.x) / (float)(p2.y - p1.y);
					intersections.push_back(x);
				}
			}

			// 没有交点 → 跳过
			if (intersections.empty()) continue;

			// 按 x 排序
			std::sort(intersections.begin(), intersections.end());

			// 奇偶规则：两两成对填充
			for (size_t i = 0; i + 1 < intersections.size(); i += 2)
			{
				int xStart = static_cast<int>(std::ceil(intersections[i]));
				int xEnd = static_cast<int>(std::floor(intersections[i + 1]));
				for (int x = xStart; x <= xEnd; ++x)
					renderer.PlotPixel(x, y, fillColor);
			}
		}
	}

	// 用户右键输入点，左键点击后调用此函数
	inline void FillRandomShapeFence(std::vector<POINT>& poly, Renderer& renderer)
	{
		if (poly.size() < 3) return;
		Color color(0.96f, 0.76f, 0.26f, 1.0f); // 黄色
		FillPolygonFence(poly, renderer, color);
		poly.clear();
	}

	//B样条曲线
	inline void DrawBSpline(const std::vector<POINT>& ctrlPts, Renderer& renderer, Color color = Color(0.1f, 0.7f, 0.3f, 1.0f))
	{
		Renderer::DrawScope scope(renderer);
		const int n = static_cast<int>(ctrlPts.size());
		if (n < 4) return;  // 至少4个控制点

		auto splinePoint = [&](float u, const POINT& p0, const POINT& p1, const POINT& p2, const POINT& p3) -> POINT
			{
				float u2 = u * u;
				float u3 = u2 * u;
				float b0 = (-u3 + 3 * u2 - 3 * u + 1) / 6.0f;
				float b1 = (3 * u3 - 6 * u2 + 4) / 6.0f;
				float b2 = (-3 * u3 + 3 * u2 + 3 * u + 1) / 6.0f;
				float b3 = u3 / 6.0f;
				POINT pt;
				pt.x = static_cast<int>(b0 * p0.x + b1 * p1.x + b2 * p2.x + b3 * p3.x);
				pt.y = static_cast<int>(b0 * p0.y + b1 * p1.y + b2 * p2.y + b3 * p3.y);
				return pt;
			};

		// 每4个点形成一段曲线
		for (int i = 1; i < n - 2; ++i)
		{
			POINT prev = splinePoint(0.0f, ctrlPts[i - 1], ctrlPts[i], ctrlPts[i + 1], ctrlPts[i + 2]);
			for (float u = 0.01f; u <= 1.0f; u += 0.01f)
			{
				POINT curr = splinePoint(u, ctrlPts[i - 1], ctrlPts[i], ctrlPts[i + 1], ctrlPts[i + 2]);
				CGalgorithms::DrawLineBresenham(prev.x, prev.y, curr.x, curr.y, renderer);
				prev = curr;
			}
		}
	}

	// 用户右键添加控制点，左键触发绘制
	inline void DrawRandomBSpline(std::vector<POINT>& ctrlPts, Renderer& renderer)
	{
		if (ctrlPts.size() < 4) return;
		DrawBSpline(ctrlPts, renderer);
		ctrlPts.clear();
	}

}
