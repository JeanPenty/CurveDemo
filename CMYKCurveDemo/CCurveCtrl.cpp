#include "stdafx.h"
#include "CCurveCtrl.h"

CCurveCtrl::CCurveCtrl()
{
	m_evtSet.addEvent(EVENTID(EventCtrlChanged));
}

CCurveCtrl::~CCurveCtrl()
{
	//
}

void CCurveCtrl::OnLButtonDown(UINT nFlags, CPoint point)
{
	// 判断是否点在某个控制点圆圈内 → 进入拖动模式
	const int radius = 6;
	for (size_t i = 0; i < m_vecCtrlPts.size(); ++i)
	{
		if (i == 0 || i == m_vecCtrlPts.size() - 1 || i == 1 || i == m_vecCtrlPts.size() - 2) continue; // 首尾固定不可拖动

		CRect rcPoint(
			(LONG)m_vecCtrlPts[i].x - radius,
			(LONG)m_vecCtrlPts[i].y - radius,
			(LONG)m_vecCtrlPts[i].x + radius,
			(LONG)m_vecCtrlPts[i].y + radius
		);

		if (rcPoint.PtInRect(point))
		{
			m_dragIndex = (int)i;
			SetCapture();
			return;
		}
	}

	// 如果没点中控制点，继续原有逻辑：点击曲线添加新点
	if (IsPointNearCurve(m_vecCurvePoints, point, 10.0f))
	{
		//m_ctrlPts.insert(m_ctrlPts.end() - 1, Point(point.x, point.y));
		CurvePoint nearest = FindNearestCurvePoint(m_vecCurvePoints, point);
		InsertPointSortedByX(nearest); // 按 x 排序插入
		Invalidate();
	}

	__super::OnLButtonDown(nFlags, point);
}

void CCurveCtrl::OnLButtonUp(UINT nFlags, CPoint point)
{
	if (m_dragIndex >= 0)
	{
		m_dragIndex = -1;
		ReleaseCapture();

		auto percentPts = ConvertToPercentPoints(m_vecCurvePoints, m_rcAxisArea);

		EventCtrlChanged evt(this);
		evt.m_vecCurvePoint = percentPts;
		FireEvent(evt);
	}
	__super::OnLButtonUp(nFlags, point);
}

void CCurveCtrl::OnMouseMove(UINT nFlags, CPoint point)
{
	if (m_dragIndex >= 0)
	{
		// 当前点
		CurvePoint& curPt = m_vecCtrlPts[m_dragIndex];

		// 前一个点和后一个点
		const CurvePoint& prevPt = m_vecCtrlPts[m_dragIndex - 1];
		const CurvePoint& nextPt = m_vecCtrlPts[m_dragIndex + 1];

		// 限制 X 范围：不能小于前一个点的 X，不能大于后一个点的 X
		int newX = point.x;
		if (newX < prevPt.x) newX = prevPt.x;
		if (newX > nextPt.x) newX = nextPt.x;

		// 更新控制点坐标
		curPt.x = newX;
		curPt.y = point.y;  // Y 可以自由移动

		Invalidate(); // 重绘曲线
	}

	__super::OnMouseMove(nFlags, point);
}

void CCurveCtrl::OnRButtonUp(UINT nFlags, CPoint point)
{
	// 遍历控制点，判断是否点击到某个点
	int hitIndex = -1;
	const int radius = 6; // 命中半径，可根据需要调整

	for (size_t i = 0; i < m_vecCtrlPts.size(); ++i)
	{
		const CurvePoint& pt = m_vecCtrlPts[i];
		int dx = point.x - pt.x;
		int dy = point.y - pt.y;
		if (dx * dx + dy * dy <= radius * radius)
		{
			hitIndex = (int)i;
			break;
		}
	}

	// 如果命中某个点，删除它
	if (hitIndex >= 0)
	{
		// 保证首尾点不被删除（通常曲线需要固定端点）
		if (hitIndex > 0 && hitIndex < (int)m_vecCtrlPts.size() - 1)
		{
			m_vecCtrlPts.erase(m_vecCtrlPts.begin() + hitIndex);
			Invalidate(); // 重绘曲线

			auto percentPts = ConvertToPercentPoints(m_vecCurvePoints, m_rcAxisArea);
			EventCtrlChanged evt(this);
			evt.m_vecCurvePoint = percentPts;
			FireEvent(evt);
		}
	}

	__super::OnRButtonDown(nFlags, point);
}

void CCurveCtrl::OnPaint(IRenderTarget* pRT)
{
	pRT->SetAntiAlias(FALSE);
	CRect rcClient = GetClientRect();

	CRect rcAxisArea(rcClient);
	rcAxisArea.DeflateRect(40, 40, 40, 40);

	m_rcAxisArea = rcAxisArea;
	{
		CAutoRefPtr<IPenS> pen, oldpen;
		pRT->CreatePen(PS_SOLID, RGBA(0, 0, 0, 255), 1, &pen);
		pRT->SelectObject(pen, (IRenderObj**)&oldpen);
		//绘制边框
		pRT->DrawRectangle(rcAxisArea);
		pRT->SelectObject(oldpen, NULL);
	}
	//绘制网格线
	{
		CAutoRefPtr<IPenS> pen, oldpen;
		pRT->CreatePen(PS_SOLID, RGBA(100, 100, 100, 255), 1, &pen);
		pRT->SelectObject(pen, (IRenderObj**)&oldpen);
		for (int i = 1; i < 10; ++i)
		{
			double startX = rcAxisArea.left;
			double startY = rcAxisArea.top + i * rcAxisArea.Height() / 10;

			double endX = rcAxisArea.right;
			double endY = startY;

			CPoint pts[2];
			pts[0].x = (LONG)startX;
			pts[0].y = (LONG)startY;

			pts[1].x = (LONG)endX;
			pts[1].y = (LONG)endY;
			pRT->DrawLines(pts, 2);
		}
		for (int i = 1; i < 10; ++i)
		{
			double startX = rcAxisArea.left + i * rcAxisArea.Height() / 10;
			double startY = rcAxisArea.top;

			double endX = startX;
			double endY = rcAxisArea.bottom;

			CPoint pts[2];
			pts[0].x = (LONG)startX;
			pts[0].y = (LONG)startY;

			pts[1].x = (LONG)endX;
			pts[1].y = (LONG)endY;
			pRT->DrawLines(pts, 2);
		}
		pRT->SelectObject(oldpen, NULL);
	}
	//绘制左侧渐变条
	CRect rcLeftGradient(rcAxisArea.left - 30, rcAxisArea.top, rcAxisArea.left - 10, rcAxisArea.bottom);
	{
		std::vector<COLORREF> vecGradientClrs;
		vecGradientClrs.push_back(GETCOLOR(L"#000000"));
		vecGradientClrs.push_back(GETCOLOR(L"#FEFEFE"));
		CAutoRefPtr<IBrushS> brush, oldbrush;
		double dStep = 1.0 / (vecGradientClrs.size() - 1);

		std::vector<GradientItem> vecGradients;
		for (int i = 0; i < vecGradientClrs.size(); i++)
		{
			GradientItem gradient;
			gradient.cr = vecGradientClrs[i];
			gradient.pos = i * dStep;
			vecGradients.push_back(gradient);
		}

		GradientInfo gradinfo;
		gradinfo.type = linear;
		gradinfo.angle = 90;
		pRT->CreateGradientBrush(&vecGradients[0], vecGradients.size(), &gradinfo, 255, kClamp_TileMode, &brush);

		pRT->SelectObject(brush, (IRenderObj**)&oldbrush);
		pRT->FillRectangle(rcLeftGradient);
		pRT->SelectObject(oldbrush, NULL);
	}
	//绘制底部渐变条
	CRect rcBottomGradient(rcAxisArea.left, rcAxisArea.bottom + 10, rcAxisArea.right, rcAxisArea.bottom + 30);
	{
		std::vector<COLORREF> vecGradientClrs;
		vecGradientClrs.push_back(GETCOLOR(L"#FEFEFE"));
		vecGradientClrs.push_back(GETCOLOR(L"#000000"));
		CAutoRefPtr<IBrushS> brush, oldbrush;
		double dStep = 1.0 / (vecGradientClrs.size() - 1);

		std::vector<GradientItem> vecGradients;
		for (int i = 0; i < vecGradientClrs.size(); i++)
		{
			GradientItem gradient;
			gradient.cr = vecGradientClrs[i];
			gradient.pos = i * dStep;
			vecGradients.push_back(gradient);
		}

		GradientInfo gradinfo;
		gradinfo.type = linear;
		gradinfo.angle = 0;
		pRT->CreateGradientBrush(&vecGradients[0], vecGradients.size(), &gradinfo, 255, kClamp_TileMode, &brush);

		pRT->SelectObject(brush, (IRenderObj**)&oldbrush);
		pRT->FillRectangle(rcBottomGradient);
		pRT->SelectObject(oldbrush, NULL);
	}
	//绘制文本
	{
		CRect rcLBText(rcClient.left, rcAxisArea.bottom, rcAxisArea.left, rcClient.bottom);
		pRT->DrawText(L"0", 1, rcLBText, DT_VCENTER | DT_CENTER | DT_SINGLELINE);

		CRect rcLTText(rcClient.left, rcClient.top, rcAxisArea.left, rcAxisArea.top);
		pRT->DrawText(L"100", 3, rcLTText, DT_VCENTER | DT_CENTER | DT_SINGLELINE);

		CRect rcRBText(rcAxisArea.right, rcAxisArea.bottom, rcClient.right, rcClient.bottom);
		pRT->DrawText(L"100", 3, rcRBText, DT_VCENTER | DT_CENTER | DT_SINGLELINE);
	}

	//绘制曲线
	{
		if (m_vecCtrlPts.size() == 0)
		{
			m_vecCtrlPts.push_back(CurvePoint(rcAxisArea.left + 2, rcAxisArea.bottom + 2)); // 左下角
			m_vecCtrlPts.push_back(CurvePoint(rcAxisArea.left + 2, rcAxisArea.bottom + 2)); // 左下角

			m_vecCtrlPts.push_back(CurvePoint(rcAxisArea.CenterPoint().x, rcAxisArea.CenterPoint().y)); // 中点

			m_vecCtrlPts.push_back(CurvePoint(rcAxisArea.right, rcAxisArea.top));   // 右上角
			m_vecCtrlPts.push_back(CurvePoint(rcAxisArea.right, rcAxisArea.top));   // 右上角
		}

		m_vecCurvePoints.clear();
		const float step = 0.04f; // 插值步长
		// 遍历控制点，生成曲线点
		for (size_t i = 0; i + 3 < m_vecCtrlPts.size(); ++i)
		{
			for (float t = 0; t <= 1.0f; t += step)
			{
				CurvePoint p = catmullRom(m_vecCtrlPts[i], m_vecCtrlPts[i + 1], m_vecCtrlPts[i + 2], m_vecCtrlPts[i + 3], t);

				// 应用边界裁剪
				p = ClampPointToRect(p, rcAxisArea);

				m_vecCurvePoints.push_back(p);
			}
		}

		// 绘制曲线
		CAutoRefPtr<IPathS> path;
		GETRENDERFACTORY->CreatePath(&path);
		std::vector<POINT> vecPoly;
		for (auto& p : m_vecCurvePoints)
		{
			POINT pt = { (LONG)p.x, (LONG)p.y };
			vecPoly.push_back(pt);
		}
		if (!vecPoly.empty())
			path->addPoly(&vecPoly[0], (int)vecPoly.size(), false);

		CAutoRefPtr<IPenS> pen, oldpen;
		if (m_nChannel == 0)
			pRT->CreatePen(PS_SOLID, RGBA(0, 125, 255, 255), 2, &pen);
		else if (m_nChannel == 1)
			pRT->CreatePen(PS_SOLID, RGBA(255, 0, 255, 255), 2, &pen);
		else if (m_nChannel == 2)
			pRT->CreatePen(PS_SOLID, RGBA(255, 255, 0, 255), 2, &pen);
		else if (m_nChannel == 3)
			pRT->CreatePen(PS_SOLID, RGBA(0, 0, 0, 255), 2, &pen);

		pRT->SelectObject(pen, (IRenderObj**)&oldpen);
		pRT->DrawPath(path, nullptr);
		pRT->SelectObject(oldpen, NULL);
	}

	// 绘制控制点小圆圈
	{
		CAutoRefPtr<IBrushS> brush, oldBrush;
		CAutoRefPtr<IPenS> pen, oldPen;

		// 普通控制点颜色
		pRT->CreateSolidColorBrush(RGBA(255, 0, 0, 255), &brush);
		pRT->CreatePen(PS_SOLID, RGBA(0, 0, 0, 255), 1, &pen);

		pRT->SelectObject(brush, (IRenderObj**)&oldBrush);
		pRT->SelectObject(pen, (IRenderObj**)&oldPen);

		const int radius = 5; // 控制点半径

		for (size_t i = 0; i < m_vecCtrlPts.size(); ++i)
		{
			CRect rcPoint(
				(LONG)m_vecCtrlPts[i].x - radius,
				(LONG)m_vecCtrlPts[i].y - radius,
				(LONG)m_vecCtrlPts[i].x + radius,
				(LONG)m_vecCtrlPts[i].y + radius
			);

			// 首尾点用红色高亮
			if (i == 0 || i == m_vecCtrlPts.size() - 1)
			{
				pRT->FillEllipse(rcPoint);
			}
			else
			{
				pRT->FillEllipse(rcPoint);
			}

			pRT->DrawEllipse(rcPoint);
		}

		pRT->SelectObject(oldBrush, NULL);
		pRT->SelectObject(oldPen, NULL);
	}
}

CurvePoint CCurveCtrl::catmullRom(const CurvePoint& p0, const CurvePoint& p1, const CurvePoint& p2, const CurvePoint& p3, float t)
{
	float t2 = t * t;
	float t3 = t2 * t;

	float x = 0.5f * ((2 * p1.x) +
		(-p0.x + p2.x) * t +
		(2 * p0.x - 5 * p1.x + 4 * p2.x - p3.x) * t2 +
		(-p0.x + 3 * p1.x - 3 * p2.x + p3.x) * t3);

	float y = 0.5f * ((2 * p1.y) +
		(-p0.y + p2.y) * t +
		(2 * p0.y - 5 * p1.y + 4 * p2.y - p3.y) * t2 +
		(-p0.y + 3 * p1.y - 3 * p2.y + p3.y) * t3);

	return CurvePoint(x, y);
}

CurvePoint CCurveCtrl::ClampPointToRect(const CurvePoint& p, const CRect& rcAxisArea)
{
	CurvePoint result = p;

	if (result.x < rcAxisArea.left)
		result.x = rcAxisArea.left;
	else if (result.x > rcAxisArea.right)
		result.x = rcAxisArea.right;

	if (result.y < rcAxisArea.top)
		result.y = rcAxisArea.top;
	else if (result.y > rcAxisArea.bottom)
		result.y = rcAxisArea.bottom;

	return result;
}

std::vector<CurvePoint> CCurveCtrl::ConvertToPercentPoints(
	const std::vector<CurvePoint>& curvePts,
	const CRect& rcAxisArea)
{
	std::vector<CurvePoint> result;
	float width = (float)(rcAxisArea.right - rcAxisArea.left);
	float height = (float)(rcAxisArea.bottom - rcAxisArea.top);

	for (auto& p : curvePts)
	{
		CurvePoint pp;
		pp.x = (p.x - rcAxisArea.left) / width;

		// 原始百分比
		float yPct = (p.y - rcAxisArea.top) / height;

		// 改造后的 y：反转 + 偏移
		pp.y = 1.0f - yPct;   // 如果只要反转
		// 或者直接用外部参数
		// pp.yPct = 1.0f - val;

		result.push_back(pp);
	}
	return result;
}

// 判断点击是否在曲线上（基于采样点）
BOOL CCurveCtrl::IsPointNearCurve(const std::vector<CurvePoint>& curvePts, const POINT& clickPt, float tolerance /*=5.0f*/)
{
	for (size_t i = 1; i < curvePts.size(); ++i)
	{
		float x1 = curvePts[i - 1].x, y1 = curvePts[i - 1].y;
		float x2 = curvePts[i].x, y2 = curvePts[i].y;

		float dx = x2 - x1;
		float dy = y2 - y1;
		float len2 = dx * dx + dy * dy;
		if (len2 == 0) continue;

		float t = ((clickPt.x - x1) * dx + (clickPt.y - y1) * dy) / len2;
		t = (std::max)(0.0f, (std::min)(1.0f, t));

		float projX = x1 + t * dx;
		float projY = y1 + t * dy;

		float dist2 = (clickPt.x - projX) * (clickPt.x - projX) + (clickPt.y - projY) * (clickPt.y - projY);
		if (dist2 <= tolerance * tolerance)
			return TRUE;
	}
	return FALSE;
}

// 找到曲线上最近点
CurvePoint CCurveCtrl::FindNearestCurvePoint(const std::vector<CurvePoint>& curvePts, const POINT& clickPt)
{
	float minDist2 = FLT_MAX;
	CurvePoint nearest;
	for (auto& p : curvePts)
	{
		float dx = clickPt.x - p.x;
		float dy = clickPt.y - p.y;
		float dist2 = dx * dx + dy * dy;
		if (dist2 < minDist2)
		{
			minDist2 = dist2;
			nearest = p;
		}
	}
	return nearest;
}

void CCurveCtrl::InsertPointSortedByX(const CurvePoint& newPt)
{
	// 保证首尾点固定：第一个是左下角，最后一个是右上角
	if (m_vecCtrlPts.size() < 2) return;

	// 遍历中间点，找到合适的插入位置
	for (size_t i = 1; i < m_vecCtrlPts.size(); ++i)
	{
		if (newPt.x < m_vecCtrlPts[i].x)
		{
			m_vecCtrlPts.insert(m_vecCtrlPts.begin() + i, newPt);
			return;
		}
	}

	// 如果比所有点的 x 都大，就插入到最后一个点之前
	m_vecCtrlPts.insert(m_vecCtrlPts.end() - 1, newPt);
}