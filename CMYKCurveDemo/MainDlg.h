// MainDlg.h : interface of the CMainDlg class
//
/////////////////////////////////////////////////////////////////////////////
#pragma once

class CMainDlg : public SHostWnd
{
public:
	CMainDlg();
	~CMainDlg();

	void OnClose();
	void OnMaximize();
	void OnRestore();
	void OnMinimize();
	void OnSize(UINT nType, CSize size);
	BOOL OnInitDialog(HWND wndFocus, LPARAM lInitParam);

	void OnCtrlChangeC(EventArgs* pEvt);
	void OnCtrlChangeM(EventArgs* pEvt);
	void OnCtrlChangeY(EventArgs* pEvt);
	void OnCtrlChangeK(EventArgs* pEvt);
protected:
	//soui消息
	EVENT_MAP_BEGIN()
		EVENT_NAME_COMMAND(L"btn_close", OnClose)
		EVENT_NAME_COMMAND(L"btn_min", OnMinimize)
		EVENT_NAME_COMMAND(L"btn_max", OnMaximize)
		EVENT_NAME_COMMAND(L"btn_restore", OnRestore)


		EVENT_NAME_HANDLER(L"curve_c", EventCtrlChanged::EventID, OnCtrlChangeC)
		EVENT_NAME_HANDLER(L"curve_m", EventCtrlChanged::EventID, OnCtrlChangeM)
		EVENT_NAME_HANDLER(L"curve_y", EventCtrlChanged::EventID, OnCtrlChangeY)
		EVENT_NAME_HANDLER(L"curve_k", EventCtrlChanged::EventID, OnCtrlChangeK)
	EVENT_MAP_END()
		
	//HostWnd真实窗口消息处理
	BEGIN_MSG_MAP_EX(CMainDlg)
		MSG_WM_INITDIALOG(OnInitDialog)
		MSG_WM_CLOSE(OnClose)
		MSG_WM_SIZE(OnSize)
		CHAIN_MSG_MAP(SHostWnd)
		REFLECT_NOTIFICATIONS_EX()
	END_MSG_MAP()

private:
	float GetYFromCurve(float inputX, const std::vector<CurvePoint>& curvePts);
};
