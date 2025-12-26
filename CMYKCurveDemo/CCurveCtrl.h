#pragma once

#include <vector>

struct CurvePoint {
	float x, y;
	CurvePoint(float x = 0, float y = 0) :x(x), y(y) {}
};

DEF_EVT_EXT(EventCtrlChanged, EVT_EXTERNAL_BEGIN + 900009, {
	std::vector<CurvePoint> m_vecCurvePoint;
	});

class CCurveCtrl : public SWindow
{
	DEF_SOBJECT(SWindow, L"CurveCtrl")

public:
	CCurveCtrl();
	~CCurveCtrl();

protected:
	void OnPaint(IRenderTarget* pRT);
	void OnLButtonDown(UINT nFlags, CPoint point);
	void OnLButtonUp(UINT nFlags, CPoint point);
	void OnMouseMove(UINT nFlags, CPoint point);
	void OnRButtonUp(UINT nFlags, CPoint point);

protected:
	SOUI_MSG_MAP_BEGIN()
		MSG_WM_PAINT_EX(OnPaint)

		MSG_WM_LBUTTONDOWN(OnLButtonDown)
		MSG_WM_LBUTTONUP(OnLButtonUp)
		MSG_WM_MOUSEMOVE(OnMouseMove)
		MSG_WM_RBUTTONUP(OnRButtonUp)
		SOUI_MSG_MAP_END()

		SOUI_ATTRS_BEGIN()
		SOUI_ATTRS_END()

public:
	CRect m_rcAxisArea;

	std::vector<CurvePoint> m_vecCtrlPts;
	std::vector<CurvePoint> m_vecCurvePoints;

	int m_dragIndex = -1; // 当前拖动的控制点索引
	int m_nChannel = 0; //0 C、1 M、2 Y、3 K
protected:
	BOOL IsPointNearCurve(const std::vector<CurvePoint>& curvePts, const POINT& clickPt, float tolerance = 5.0f);
	CurvePoint FindNearestCurvePoint(const std::vector<CurvePoint>& curvePts, const POINT& clickPt);
	void InsertPointSortedByX(const CurvePoint& newPt);
	CurvePoint catmullRom(const CurvePoint& p0, const CurvePoint& p1, const CurvePoint& p2, const CurvePoint& p3, float t);
	CurvePoint ClampPointToRect(const CurvePoint& p, const CRect& rcAxisArea);
	std::vector<CurvePoint> ConvertToPercentPoints(
		const std::vector<CurvePoint>& curvePts,
		const CRect& rcAxisArea);

public:
	void SetChannel(int nChannel) {
		m_nChannel = nChannel;
	}
};

