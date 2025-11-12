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
	//画标志点，填充算法会用到
	inline void DrawMarkPoint(int x, int y, Renderer& renderer)
	{
		Renderer::DrawScope scope(renderer);

		renderer.SetMark(x, y);
	}

	//清除标志点，用背景白色覆盖
	inline void CleanMarkPoint(const std::vector<POINT>& points, Renderer& renderer)
	{
		Renderer::DrawScope scope(renderer);
		//D2D1::ColorF COLOR = D2D1::ColorF::White;

		for (auto point : points)
		{
			renderer.SetMark(point.x, point.y, D2D1::ColorF::White);
		}
	}

	inline void DrawLineBresenham(int x0, int y0, int x1, int y1, Renderer& renderer, Color color = { 1.0f,0.0f,0.0f,1.0f })
	{
		Renderer::DrawScope scope(renderer);
		//Bresenham，使用整数运算和误差项来决定下一个像素的位置
		//坐标差值
		int dx = abs(x1 - x0);
		int dy = abs(y1 - y0);

		//步进
		int sx = (x0 < x1) ? 1 : -1;
		int sy = (y0 < y1) ? 1 : -1;
		int err = dx - dy;	//误差项

		while (true)
		{
			//renderer.SetPixel(x0, y0, color);
			renderer.PlotPixel(x0, y0, color);
			if (x0 == x1 && y0 == y1) break;
			int e2 = 2 * err;	//两倍误差项（避免除法）
			//如果 2×err > -Δy：x方向步进，误差减少Δy
			//如果 2×err < Δx：y方向步进，误差增加Δx
			if (e2 > -dy)
			{
				err -= dy;
				x0 += sx;	//x步进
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
				renderer.PlotPixel(x, y, Color(0.0f, 0.0f, 1.0f, 1.0f));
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
				renderer.PlotPixel(x, y, Color(0.0f, 0.0f, 1.0f, 1.0f));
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

	//加入对称点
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

	//画笔，实际为直线算法，主要在WinProc里实现逻辑：收到信号WM_MOUSEMOVE调用
	inline void DrawFreeLine(int x0, int y0, int x1, int y1, Renderer& renderer)
	{
		//Color color(0.66f, 0.88f, 0.28f, 0.75f);
		DrawLineBresenham(x0, y0, x1, y1, renderer);
	}

	//矩形，实际为画4条直线
	inline void DrawRectangle(int x0, int y0, int x1, int y1, Renderer& renderer)
	{
		Color color(0.44f, 0.12f, 0.71f, 0.80f);
		DrawLineBresenham(x0, y0, x1, y0, renderer, color);
		DrawLineBresenham(x0, y0, x0, y1, renderer, color);
		DrawLineBresenham(x0, y1, x1, y1, renderer, color);
		DrawLineBresenham(x1, y0, x1, y1, renderer, color);
	}

	//任意多边形，也就是用直线连接控制点，操作方式和填充一样
	inline void DrawRandomPolygon(std::vector<POINT>& vertices, Renderer& renderer, Color color = Color(0.3f, 0.21f, 0.64f, 1.0f))
	{
		if (vertices.size() < 2) return;
		int i = 0;
		for (i = 0; i < vertices.size() - 1; i++)
		{
			DrawLineBresenham(vertices[i].x, vertices[i].y, vertices[i + 1].x, vertices[i + 1].y, renderer, color);
		}
		DrawLineBresenham(vertices[i].x, vertices[i].y, vertices[0].x, vertices[0].y, renderer, color);
		vertices.clear();
	}

	struct ScanlineEdge
	{
		int yMax;        // 该边参与扫描的最高y（包含），采用“上端不计”的约定后这里就是上端-1
		float x;         // 当前扫描线上的交点x
		float invSlope;  // 斜率：1/m = dx/dy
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
		//找到最大和最小Y坐标
		for (const auto& p : vertices)
		{
			if (p.y < globalMinY) globalMinY = p.y;
			if (p.y > globalMaxY) globalMaxY = p.y;
		}
		if (globalMinY == globalMaxY) return;	//如果再同一水平线上，无法填充

		// 构建边表（Bucket：以 yMin 为索引）
		//按边的起始Y坐标（yMin）分组存储所有非水平边
		const int bucketCount = globalMaxY - globalMinY + 1;
		std::vector<std::vector<ScanlineEdge>> ET(bucketCount);

		//添加边
		auto addEdge = [&](POINT a, POINT b)
			{
				// 忽略水平边（避免双计数）
				if (a.y == b.y) return;

				// 令 a 为较低端点（y小）
				if (a.y > b.y) std::swap(a, b);

				const int yMin = a.y;	//边的起始的Y坐标
				const int yMax = b.y - 1; // 边的结束的Y坐标；上端不计：避免顶点重复计入
				if (yMin > yMax) return;

				ScanlineEdge e;
				e.yMax = yMax;	//该边参与的最高扫描线
				e.x = static_cast<float>(a.x);	//当前扫描线与交点的X坐标（初始值）
				e.invSlope = static_cast<float>(b.x - a.x) / static_cast<float>(b.y - a.y);	//获取斜率
				ET[yMin - globalMinY].push_back(e);
			};

		//遍历控制点
		for (int i = 0; i < n; ++i)
		{
			POINT a = vertices[i];	//当前边起点
			POINT b = vertices[(i + 1) % n];	//当前边终点（首尾相接）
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
				//计算当前扫描线与两条边的交点X范围
				int xStart = static_cast<int>(std::ceil(AET[i].x));		//起始x，向上取整
				int xEnd = static_cast<int>(std::floor(AET[i + 1].x));	//结束x，向下取整
				if (xStart <= xEnd)
				{
					//在起始X和结束X之间填充像素
					for (int x = xStart; x <= xEnd; ++x)
						//renderer.SetPixel(x, y, fillColor);
						renderer.PlotPixel(x, y, fillColor);
				}
			}

			// 5) 更新AET中所有边的交点X坐标，x前进到下一条扫描线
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

	inline void FillPolygonFence(const std::vector<POINT>& vertices, Renderer& renderer, Color fillColor = Color(0.9f, 0.3f, 0.3f, 1.0f))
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
			//存储当前扫描线与多边形各边的交点X坐标
			std::vector<float> intersections;

			// 计算与多边形边的交点
			for (int i = 0; i < n; ++i)
			{
				POINT p1 = vertices[i];
				POINT p2 = vertices[(i + 1) % n];

				// 忽略水平边，因为水平边不会产生单一的交点
				if (p1.y == p2.y) continue;

				// 确保 p1.y < p2.y
				if (p1.y > p2.y) std::swap(p1, p2);

				// 若扫描线在边的范围内，计算交点
				if (y >= p1.y && y < p2.y)
				{
					//使用线性插值计算交点X坐标
					float x = p1.x + (float)(y - p1.y) * (float)(p2.x - p1.x) / (float)(p2.y - p1.y);
					intersections.push_back(x);
				}
			}

			// 没有交点 → 跳过
			if (intersections.empty()) continue;

			// 按 x 排序
			std::sort(intersections.begin(), intersections.end());

			// 奇偶规则：两两成对填充
			//从多边形外部开始，遇到第一个交点进入内部，遇到第二个交点回到外部，依此类推
			for (size_t i = 0; i + 1 < intersections.size(); i += 2)
			{
				int xStart = static_cast<int>(std::ceil(intersections[i]));
				int xEnd = static_cast<int>(std::floor(intersections[i + 1]));
				for (int x = xStart; x <= xEnd; ++x)
					renderer.PlotPixel(x, y, fillColor);
			}
		}
	}

	//用户右键输入点，左键点击后调用此函数
	inline void FillRandomShapeFence(std::vector<POINT>& poly, Renderer& renderer)
	{
		if (poly.size() < 3) return;
		Color color(0.96f, 0.76f, 0.26f, 1.0f); // 黄色
		FillPolygonFence(poly, renderer, color);
		poly.clear();
	}

	//B样条曲线
	inline void DrawBSpline(const std::vector<POINT>& ctrlPts, Renderer& renderer, Color color = Color(0.1f, 0.2f, 0.3f, 1.0f))
	{
		Renderer::DrawScope scope(renderer);
		const int n = static_cast<int>(ctrlPts.size());
		if (n < 4) return;  // 至少4个控制点

		//使用3次B样条曲线基函数计算型值点
		auto splinePoint = [&](float u, const POINT& p0, const POINT& p1, const POINT& p2, const POINT& p3) -> POINT
			{
				float u2 = u * u;
				float u3 = u2 * u;
				//P(u) = b0(u)P0 + b1(u)P1 + b2(u)P2 + b3(u)P3
				float b0 = (-u3 + 3 * u2 - 3 * u + 1) / 6.0f;
				float b1 = (3 * u3 - 6 * u2 + 4) / 6.0f;
				float b2 = (-3 * u3 + 3 * u2 + 3 * u + 1) / 6.0f;
				float b3 = u3 / 6.0f;
				POINT pt;
				//计算曲线上点的坐标：各控制点坐标乘以对应的基函数权重后求和
				pt.x = static_cast<int>(b0 * p0.x + b1 * p1.x + b2 * p2.x + b3 * p3.x);
				pt.y = static_cast<int>(b0 * p0.y + b1 * p1.y + b2 * p2.y + b3 * p3.y);
				return pt;
			};

		// 每4个点形成一段曲线
		for (int i = 1; i < n - 2; ++i)
		{
			//计算当前曲线段在参数u=0时的起点
			POINT prev = splinePoint(0.0f, ctrlPts[i - 1], ctrlPts[i], ctrlPts[i + 1], ctrlPts[i + 2]);
			//从u=0.01到u=1.0，以0.01为步长计算曲线上的点
			for (float u = 0.01f; u <= 1.0f; u += 0.01f)
			{
				//计算当前参数u对应的曲线点
				POINT curr = splinePoint(u, ctrlPts[i - 1], ctrlPts[i], ctrlPts[i + 1], ctrlPts[i + 2]);
				//用直线段连接相邻的曲线点，形成光滑曲线
				CGalgorithms::DrawLineBresenham(prev.x, prev.y, curr.x, curr.y, renderer, color);
				//更新前一个点位置
				prev = curr;
			}
		}
	}

	inline void DrawRandomBSpline(std::vector<POINT>& ctrlPts, Renderer& renderer)
	{
		if (ctrlPts.size() < 4) return;
		Color color(0.3f, 0.0f, 0.0f, 0.2f);
		for (int i = 0; i < ctrlPts.size() - 1; i++)
		{
			DrawLineBresenham(ctrlPts[i].x, ctrlPts[i].y, ctrlPts[i + 1].x, ctrlPts[i + 1].y, renderer, color);
		}
		DrawBSpline(ctrlPts, renderer);
		ctrlPts.clear();
	}

	inline void DrawArcD2D(int x0, int y0, int x1, int y1, Renderer& renderer)
	{
		if (!renderer.GetRenderTarget()) return;

		ID2D1HwndRenderTarget* target = renderer.GetRenderTarget();
		ID2D1Factory* factory = renderer.GetFactory();

		ID2D1PathGeometry* pGeometry = nullptr;
		ID2D1GeometrySink* pSink = nullptr;

		//创建路径几何对象
		factory->CreatePathGeometry(&pGeometry);
		pGeometry->Open(&pSink);

		//起点
		D2D1_POINT_2F startPoint = D2D1::Point2F((FLOAT)x0, (FLOAT)y0);

		//弧段定义（半径、方向、大小等）
		D2D1_ARC_SEGMENT arcSegment = D2D1::ArcSegment(
			D2D1::Point2F((FLOAT)x1, (FLOAT)y1),   //终点
			D2D1::SizeF(2.0f, 7.0f),             //半径，可改为参数
			1.0f,                                  //旋转角
			D2D1_SWEEP_DIRECTION_CLOCKWISE,        //顺时针
			D2D1_ARC_SIZE_SMALL                    //小弧
		);

		//绘制路径
		pSink->BeginFigure(startPoint, D2D1_FIGURE_BEGIN_HOLLOW);
		pSink->AddArc(arcSegment);
		pSink->EndFigure(D2D1_FIGURE_END_OPEN);
		pSink->Close();

		//使用刷子描边
		ID2D1SolidColorBrush* brush = nullptr;
		target->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::OrangeRed), &brush);

		renderer.Begin();
		target->DrawGeometry(pGeometry, brush, 2.0f);
		renderer.End();

		//释放资源
		brush->Release();
		pSink->Release();
		pGeometry->Release();
	}
}
