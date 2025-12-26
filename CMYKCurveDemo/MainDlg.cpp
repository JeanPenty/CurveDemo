// MainDlg.cpp : implementation of the CMainDlg class
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "MainDlg.h"	
#include <helper/SMenuEx.h>

CMainDlg::CMainDlg() : SHostWnd(_T("LAYOUT:XML_MAINWND"))
{
}

CMainDlg::~CMainDlg()
{
}

BOOL CMainDlg::OnInitDialog(HWND hWnd, LPARAM lParam)
{
	CCurveCtrl* pCCurve = FindChildByName2<CCurveCtrl>(L"curve_c");
	pCCurve->SetChannel(0);

	CCurveCtrl* pMCurve = FindChildByName2<CCurveCtrl>(L"curve_m");
	pMCurve->SetChannel(1);

	CCurveCtrl* pYCurve = FindChildByName2<CCurveCtrl>(L"curve_y");
	pYCurve->SetChannel(2);

	CCurveCtrl* pKCurve = FindChildByName2<CCurveCtrl>(L"curve_k");
	pKCurve->SetChannel(3);

	return 0;
}
//TODO:消息映射
void CMainDlg::OnClose()
{
	SNativeWnd::DestroyWindow();
}

void CMainDlg::OnMaximize()
{
	SendMessage(WM_SYSCOMMAND, SC_MAXIMIZE);
}
void CMainDlg::OnRestore()
{
	SendMessage(WM_SYSCOMMAND, SC_RESTORE);
}
void CMainDlg::OnMinimize()
{
	SendMessage(WM_SYSCOMMAND, SC_MINIMIZE);
}

void CMainDlg::OnSize(UINT nType, CSize size)
{
	SetMsgHandled(FALSE);	
	SWindow *pBtnMax = FindChildByName(L"btn_max");
	SWindow *pBtnRestore = FindChildByName(L"btn_restore");
	if(!pBtnMax || !pBtnRestore) return;
	
	if (nType == SIZE_MAXIMIZED)
	{
		pBtnRestore->SetVisible(TRUE);
		pBtnMax->SetVisible(FALSE);
	}
	else if (nType == SIZE_RESTORED)
	{
		pBtnRestore->SetVisible(FALSE);
		pBtnMax->SetVisible(TRUE);
	}
}

float CMainDlg::GetYFromCurve(float inputX, const std::vector<CurvePoint>& curvePts)
{
	float minDist = FLT_MAX;
	float resultY = 0;

	for (auto& p : curvePts)
	{
		float dist = fabs(p.x - inputX);
		if (dist < minDist)
		{
			minDist = dist;
			resultY = p.y;
		}
	}
	return resultY;
}

void CMainDlg::OnCtrlChangeC(EventArgs* pEvt)
{
	STabCtrl* pTab = FindChildByName2<STabCtrl>(L"tab_curve");
	SWindow* pPage = (SWindow*)pTab->GetPage(0);
	SEdit* pEdit100 = pPage->FindChildByName2<SEdit>(L"edit_100");
	SEdit* pEdit99 = pPage->FindChildByName2<SEdit>(L"edit_99");
	SEdit* pEdit98 = pPage->FindChildByName2<SEdit>(L"edit_98");
	SEdit* pEdit97 = pPage->FindChildByName2<SEdit>(L"edit_97");
	SEdit* pEdit96 = pPage->FindChildByName2<SEdit>(L"edit_96");
	SEdit* pEdit95 = pPage->FindChildByName2<SEdit>(L"edit_95");
	SEdit* pEdit94 = pPage->FindChildByName2<SEdit>(L"edit_94");
	SEdit* pEdit93 = pPage->FindChildByName2<SEdit>(L"edit_93");
	SEdit* pEdit92 = pPage->FindChildByName2<SEdit>(L"edit_92");
	SEdit* pEdit91 = pPage->FindChildByName2<SEdit>(L"edit_91");
	SEdit* pEdit90 = pPage->FindChildByName2<SEdit>(L"edit_90");
	SEdit* pEdit85 = pPage->FindChildByName2<SEdit>(L"edit_85");
	SEdit* pEdit80 = pPage->FindChildByName2<SEdit>(L"edit_80");
	SEdit* pEdit75 = pPage->FindChildByName2<SEdit>(L"edit_75");
	SEdit* pEdit70 = pPage->FindChildByName2<SEdit>(L"edit_70");
	SEdit* pEdit65 = pPage->FindChildByName2<SEdit>(L"edit_65");
	SEdit* pEdit60 = pPage->FindChildByName2<SEdit>(L"edit_60");
	SEdit* pEdit55 = pPage->FindChildByName2<SEdit>(L"edit_55");
	SEdit* pEdit50 = pPage->FindChildByName2<SEdit>(L"edit_50");
	SEdit* pEdit45 = pPage->FindChildByName2<SEdit>(L"edit_45");
	SEdit* pEdit40 = pPage->FindChildByName2<SEdit>(L"edit_40");
	SEdit* pEdit35 = pPage->FindChildByName2<SEdit>(L"edit_35");
	SEdit* pEdit30 = pPage->FindChildByName2<SEdit>(L"edit_30");
	SEdit* pEdit25 = pPage->FindChildByName2<SEdit>(L"edit_25");
	SEdit* pEdit20 = pPage->FindChildByName2<SEdit>(L"edit_20");
	SEdit* pEdit15 = pPage->FindChildByName2<SEdit>(L"edit_15");
	SEdit* pEdit10 = pPage->FindChildByName2<SEdit>(L"edit_10");
	SEdit* pEdit9 = pPage->FindChildByName2<SEdit>(L"edit_9");
	SEdit* pEdit8 = pPage->FindChildByName2<SEdit>(L"edit_8");
	SEdit* pEdit7 = pPage->FindChildByName2<SEdit>(L"edit_7");
	SEdit* pEdit6 = pPage->FindChildByName2<SEdit>(L"edit_6");
	SEdit* pEdit5 = pPage->FindChildByName2<SEdit>(L"edit_5");
	SEdit* pEdit4 = pPage->FindChildByName2<SEdit>(L"edit_4");
	SEdit* pEdit3 = pPage->FindChildByName2<SEdit>(L"edit_3");
	SEdit* pEdit2 = pPage->FindChildByName2<SEdit>(L"edit_2");
	SEdit* pEdit1 = pPage->FindChildByName2<SEdit>(L"edit_1");

	EventCtrlChanged* evt = (EventCtrlChanged*)pEvt;
	if (evt)
	{
		{
			float f = GetYFromCurve(1.0, evt->m_vecCurvePoint);
			pEdit100->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.99, evt->m_vecCurvePoint);
			pEdit99->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.98, evt->m_vecCurvePoint);
			pEdit98->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.97, evt->m_vecCurvePoint);
			pEdit97->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.96, evt->m_vecCurvePoint);
			pEdit96->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.95, evt->m_vecCurvePoint);
			pEdit95->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.94, evt->m_vecCurvePoint);
			pEdit94->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.93, evt->m_vecCurvePoint);
			pEdit93->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.92, evt->m_vecCurvePoint);
			pEdit92->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.91, evt->m_vecCurvePoint);
			pEdit91->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.9, evt->m_vecCurvePoint);
			pEdit90->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.85, evt->m_vecCurvePoint);
			pEdit85->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.8, evt->m_vecCurvePoint);
			pEdit80->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.75, evt->m_vecCurvePoint);
			pEdit75->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.7, evt->m_vecCurvePoint);
			pEdit70->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.65, evt->m_vecCurvePoint);
			pEdit65->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.6, evt->m_vecCurvePoint);
			pEdit60->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.55, evt->m_vecCurvePoint);
			pEdit55->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.5, evt->m_vecCurvePoint);
			pEdit50->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.45, evt->m_vecCurvePoint);
			pEdit45->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.4, evt->m_vecCurvePoint);
			pEdit40->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.35, evt->m_vecCurvePoint);
			pEdit35->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.3, evt->m_vecCurvePoint);
			pEdit30->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.25, evt->m_vecCurvePoint);
			pEdit25->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.2, evt->m_vecCurvePoint);
			pEdit20->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.15, evt->m_vecCurvePoint);
			pEdit15->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.1, evt->m_vecCurvePoint);
			pEdit10->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.09, evt->m_vecCurvePoint);
			pEdit9->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.08, evt->m_vecCurvePoint);
			pEdit8->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.07, evt->m_vecCurvePoint);
			pEdit7->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.06, evt->m_vecCurvePoint);
			pEdit6->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.05, evt->m_vecCurvePoint);
			pEdit5->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.04, evt->m_vecCurvePoint);
			pEdit4->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.03, evt->m_vecCurvePoint);
			pEdit3->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.02, evt->m_vecCurvePoint);
			pEdit2->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.01, evt->m_vecCurvePoint);
			pEdit1->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
	}
}

void CMainDlg::OnCtrlChangeM(EventArgs* pEvt)
{
	STabCtrl* pTab = FindChildByName2<STabCtrl>(L"tab_curve");
	SWindow* pPage = (SWindow*)pTab->GetPage(1);
	SEdit* pEdit100 = pPage->FindChildByName2<SEdit>(L"edit_100");
	SEdit* pEdit99 = pPage->FindChildByName2<SEdit>(L"edit_99");
	SEdit* pEdit98 = pPage->FindChildByName2<SEdit>(L"edit_98");
	SEdit* pEdit97 = pPage->FindChildByName2<SEdit>(L"edit_97");
	SEdit* pEdit96 = pPage->FindChildByName2<SEdit>(L"edit_96");
	SEdit* pEdit95 = pPage->FindChildByName2<SEdit>(L"edit_95");
	SEdit* pEdit94 = pPage->FindChildByName2<SEdit>(L"edit_94");
	SEdit* pEdit93 = pPage->FindChildByName2<SEdit>(L"edit_93");
	SEdit* pEdit92 = pPage->FindChildByName2<SEdit>(L"edit_92");
	SEdit* pEdit91 = pPage->FindChildByName2<SEdit>(L"edit_91");
	SEdit* pEdit90 = pPage->FindChildByName2<SEdit>(L"edit_90");
	SEdit* pEdit85 = pPage->FindChildByName2<SEdit>(L"edit_85");
	SEdit* pEdit80 = pPage->FindChildByName2<SEdit>(L"edit_80");
	SEdit* pEdit75 = pPage->FindChildByName2<SEdit>(L"edit_75");
	SEdit* pEdit70 = pPage->FindChildByName2<SEdit>(L"edit_70");
	SEdit* pEdit65 = pPage->FindChildByName2<SEdit>(L"edit_65");
	SEdit* pEdit60 = pPage->FindChildByName2<SEdit>(L"edit_60");
	SEdit* pEdit55 = pPage->FindChildByName2<SEdit>(L"edit_55");
	SEdit* pEdit50 = pPage->FindChildByName2<SEdit>(L"edit_50");
	SEdit* pEdit45 = pPage->FindChildByName2<SEdit>(L"edit_45");
	SEdit* pEdit40 = pPage->FindChildByName2<SEdit>(L"edit_40");
	SEdit* pEdit35 = pPage->FindChildByName2<SEdit>(L"edit_35");
	SEdit* pEdit30 = pPage->FindChildByName2<SEdit>(L"edit_30");
	SEdit* pEdit25 = pPage->FindChildByName2<SEdit>(L"edit_25");
	SEdit* pEdit20 = pPage->FindChildByName2<SEdit>(L"edit_20");
	SEdit* pEdit15 = pPage->FindChildByName2<SEdit>(L"edit_15");
	SEdit* pEdit10 = pPage->FindChildByName2<SEdit>(L"edit_10");
	SEdit* pEdit9 = pPage->FindChildByName2<SEdit>(L"edit_9");
	SEdit* pEdit8 = pPage->FindChildByName2<SEdit>(L"edit_8");
	SEdit* pEdit7 = pPage->FindChildByName2<SEdit>(L"edit_7");
	SEdit* pEdit6 = pPage->FindChildByName2<SEdit>(L"edit_6");
	SEdit* pEdit5 = pPage->FindChildByName2<SEdit>(L"edit_5");
	SEdit* pEdit4 = pPage->FindChildByName2<SEdit>(L"edit_4");
	SEdit* pEdit3 = pPage->FindChildByName2<SEdit>(L"edit_3");
	SEdit* pEdit2 = pPage->FindChildByName2<SEdit>(L"edit_2");
	SEdit* pEdit1 = pPage->FindChildByName2<SEdit>(L"edit_1");

	EventCtrlChanged* evt = (EventCtrlChanged*)pEvt;
	if (evt)
	{
		{
			float f = GetYFromCurve(1.0, evt->m_vecCurvePoint);
			pEdit100->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.99, evt->m_vecCurvePoint);
			pEdit99->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.98, evt->m_vecCurvePoint);
			pEdit98->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.97, evt->m_vecCurvePoint);
			pEdit97->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.96, evt->m_vecCurvePoint);
			pEdit96->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.95, evt->m_vecCurvePoint);
			pEdit95->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.94, evt->m_vecCurvePoint);
			pEdit94->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.93, evt->m_vecCurvePoint);
			pEdit93->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.92, evt->m_vecCurvePoint);
			pEdit92->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.91, evt->m_vecCurvePoint);
			pEdit91->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.9, evt->m_vecCurvePoint);
			pEdit90->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.85, evt->m_vecCurvePoint);
			pEdit85-> SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.8, evt->m_vecCurvePoint);
			pEdit80->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.75, evt->m_vecCurvePoint);
			pEdit75->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.7, evt->m_vecCurvePoint);
			pEdit70->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.65, evt->m_vecCurvePoint);
			pEdit65->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.6, evt->m_vecCurvePoint);
			pEdit60->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.55, evt->m_vecCurvePoint);
			pEdit55->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.5, evt->m_vecCurvePoint);
			pEdit50->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.45, evt->m_vecCurvePoint);
			pEdit45->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.4, evt->m_vecCurvePoint);
			pEdit40->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.35, evt->m_vecCurvePoint);
			pEdit35->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.3, evt->m_vecCurvePoint);
			pEdit30->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.25, evt->m_vecCurvePoint);
			pEdit25->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.2, evt->m_vecCurvePoint);
			pEdit20->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.15, evt->m_vecCurvePoint);
			pEdit15->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.1, evt->m_vecCurvePoint);
			pEdit10->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.09, evt->m_vecCurvePoint);
			pEdit9->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.08, evt->m_vecCurvePoint);
			pEdit8->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.07, evt->m_vecCurvePoint);
			pEdit7->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.06, evt->m_vecCurvePoint);
			pEdit6->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.05, evt->m_vecCurvePoint);
			pEdit5->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.04, evt->m_vecCurvePoint);
			pEdit4->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.03, evt->m_vecCurvePoint);
			pEdit3->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.02, evt->m_vecCurvePoint);
			pEdit2->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.01, evt->m_vecCurvePoint);
			pEdit1->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
	}
}

void CMainDlg::OnCtrlChangeY(EventArgs* pEvt)
{
	STabCtrl* pTab = FindChildByName2<STabCtrl>(L"tab_curve");
	SWindow* pPage = (SWindow*)pTab->GetPage(2);
	SEdit* pEdit100 = pPage->FindChildByName2<SEdit>(L"edit_100");
	SEdit* pEdit99 = pPage->FindChildByName2<SEdit>(L"edit_99");
	SEdit* pEdit98 = pPage->FindChildByName2<SEdit>(L"edit_98");
	SEdit* pEdit97 = pPage->FindChildByName2<SEdit>(L"edit_97");
	SEdit* pEdit96 = pPage->FindChildByName2<SEdit>(L"edit_96");
	SEdit* pEdit95 = pPage->FindChildByName2<SEdit>(L"edit_95");
	SEdit* pEdit94 = pPage->FindChildByName2<SEdit>(L"edit_94");
	SEdit* pEdit93 = pPage->FindChildByName2<SEdit>(L"edit_93");
	SEdit* pEdit92 = pPage->FindChildByName2<SEdit>(L"edit_92");
	SEdit* pEdit91 = pPage->FindChildByName2<SEdit>(L"edit_91");
	SEdit* pEdit90 = pPage->FindChildByName2<SEdit>(L"edit_90");
	SEdit* pEdit85 = pPage->FindChildByName2<SEdit>(L"edit_85");
	SEdit* pEdit80 = pPage->FindChildByName2<SEdit>(L"edit_80");
	SEdit* pEdit75 = pPage->FindChildByName2<SEdit>(L"edit_75");
	SEdit* pEdit70 = pPage->FindChildByName2<SEdit>(L"edit_70");
	SEdit* pEdit65 = pPage->FindChildByName2<SEdit>(L"edit_65");
	SEdit* pEdit60 = pPage->FindChildByName2<SEdit>(L"edit_60");
	SEdit* pEdit55 = pPage->FindChildByName2<SEdit>(L"edit_55");
	SEdit* pEdit50 = pPage->FindChildByName2<SEdit>(L"edit_50");
	SEdit* pEdit45 = pPage->FindChildByName2<SEdit>(L"edit_45");
	SEdit* pEdit40 = pPage->FindChildByName2<SEdit>(L"edit_40");
	SEdit* pEdit35 = pPage->FindChildByName2<SEdit>(L"edit_35");
	SEdit* pEdit30 = pPage->FindChildByName2<SEdit>(L"edit_30");
	SEdit* pEdit25 = pPage->FindChildByName2<SEdit>(L"edit_25");
	SEdit* pEdit20 = pPage->FindChildByName2<SEdit>(L"edit_20");
	SEdit* pEdit15 = pPage->FindChildByName2<SEdit>(L"edit_15");
	SEdit* pEdit10 = pPage->FindChildByName2<SEdit>(L"edit_10");
	SEdit* pEdit9 = pPage->FindChildByName2<SEdit>(L"edit_9");
	SEdit* pEdit8 = pPage->FindChildByName2<SEdit>(L"edit_8");
	SEdit* pEdit7 = pPage->FindChildByName2<SEdit>(L"edit_7");
	SEdit* pEdit6 = pPage->FindChildByName2<SEdit>(L"edit_6");
	SEdit* pEdit5 = pPage->FindChildByName2<SEdit>(L"edit_5");
	SEdit* pEdit4 = pPage->FindChildByName2<SEdit>(L"edit_4");
	SEdit* pEdit3 = pPage->FindChildByName2<SEdit>(L"edit_3");
	SEdit* pEdit2 = pPage->FindChildByName2<SEdit>(L"edit_2");
	SEdit* pEdit1 = pPage->FindChildByName2<SEdit>(L"edit_1");

	EventCtrlChanged* evt = (EventCtrlChanged*)pEvt;
	if (evt)
	{
		{
			float f = GetYFromCurve(1.0, evt->m_vecCurvePoint);
			pEdit100->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.99, evt->m_vecCurvePoint);
			pEdit99->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.98, evt->m_vecCurvePoint);
			pEdit98->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.97, evt->m_vecCurvePoint);
			pEdit97->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.96, evt->m_vecCurvePoint);
			pEdit96->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.95, evt->m_vecCurvePoint);
			pEdit95->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.94, evt->m_vecCurvePoint);
			pEdit94->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.93, evt->m_vecCurvePoint);
			pEdit93->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.92, evt->m_vecCurvePoint);
			pEdit92->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.91, evt->m_vecCurvePoint);
			pEdit91->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.9, evt->m_vecCurvePoint);
			pEdit90->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.85, evt->m_vecCurvePoint);
			pEdit85-> SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.8, evt->m_vecCurvePoint);
			pEdit80->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.75, evt->m_vecCurvePoint);
			pEdit75->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.7, evt->m_vecCurvePoint);
			pEdit70->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.65, evt->m_vecCurvePoint);
			pEdit65->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.6, evt->m_vecCurvePoint);
			pEdit60->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.55, evt->m_vecCurvePoint);
			pEdit55->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.5, evt->m_vecCurvePoint);
			pEdit50->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.45, evt->m_vecCurvePoint);
			pEdit45->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.4, evt->m_vecCurvePoint);
			pEdit40->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.35, evt->m_vecCurvePoint);
			pEdit35->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.3, evt->m_vecCurvePoint);
			pEdit30->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.25, evt->m_vecCurvePoint);
			pEdit25->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.2, evt->m_vecCurvePoint);
			pEdit20->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.15, evt->m_vecCurvePoint);
			pEdit15->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.1, evt->m_vecCurvePoint);
			pEdit10->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.09, evt->m_vecCurvePoint);
			pEdit9->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.08, evt->m_vecCurvePoint);
			pEdit8->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.07, evt->m_vecCurvePoint);
			pEdit7->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.06, evt->m_vecCurvePoint);
			pEdit6->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.05, evt->m_vecCurvePoint);
			pEdit5->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.04, evt->m_vecCurvePoint);
			pEdit4->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.03, evt->m_vecCurvePoint);
			pEdit3->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.02, evt->m_vecCurvePoint);
			pEdit2->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.01, evt->m_vecCurvePoint);
			pEdit1->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
	}
}

void CMainDlg::OnCtrlChangeK(EventArgs* pEvt)
{
	STabCtrl* pTab = FindChildByName2<STabCtrl>(L"tab_curve");
	SWindow* pPage = (SWindow*)pTab->GetPage(3);
	SEdit* pEdit100 = pPage->FindChildByName2<SEdit>(L"edit_100");
	SEdit* pEdit99 = pPage->FindChildByName2<SEdit>(L"edit_99");
	SEdit* pEdit98 = pPage->FindChildByName2<SEdit>(L"edit_98");
	SEdit* pEdit97 = pPage->FindChildByName2<SEdit>(L"edit_97");
	SEdit* pEdit96 = pPage->FindChildByName2<SEdit>(L"edit_96");
	SEdit* pEdit95 = pPage->FindChildByName2<SEdit>(L"edit_95");
	SEdit* pEdit94 = pPage->FindChildByName2<SEdit>(L"edit_94");
	SEdit* pEdit93 = pPage->FindChildByName2<SEdit>(L"edit_93");
	SEdit* pEdit92 = pPage->FindChildByName2<SEdit>(L"edit_92");
	SEdit* pEdit91 = pPage->FindChildByName2<SEdit>(L"edit_91");
	SEdit* pEdit90 = pPage->FindChildByName2<SEdit>(L"edit_90");
	SEdit* pEdit85 = pPage->FindChildByName2<SEdit>(L"edit_85");
	SEdit* pEdit80 = pPage->FindChildByName2<SEdit>(L"edit_80");
	SEdit* pEdit75 = pPage->FindChildByName2<SEdit>(L"edit_75");
	SEdit* pEdit70 = pPage->FindChildByName2<SEdit>(L"edit_70");
	SEdit* pEdit65 = pPage->FindChildByName2<SEdit>(L"edit_65");
	SEdit* pEdit60 = pPage->FindChildByName2<SEdit>(L"edit_60");
	SEdit* pEdit55 = pPage->FindChildByName2<SEdit>(L"edit_55");
	SEdit* pEdit50 = pPage->FindChildByName2<SEdit>(L"edit_50");
	SEdit* pEdit45 = pPage->FindChildByName2<SEdit>(L"edit_45");
	SEdit* pEdit40 = pPage->FindChildByName2<SEdit>(L"edit_40");
	SEdit* pEdit35 = pPage->FindChildByName2<SEdit>(L"edit_35");
	SEdit* pEdit30 = pPage->FindChildByName2<SEdit>(L"edit_30");
	SEdit* pEdit25 = pPage->FindChildByName2<SEdit>(L"edit_25");
	SEdit* pEdit20 = pPage->FindChildByName2<SEdit>(L"edit_20");
	SEdit* pEdit15 = pPage->FindChildByName2<SEdit>(L"edit_15");
	SEdit* pEdit10 = pPage->FindChildByName2<SEdit>(L"edit_10");
	SEdit* pEdit9 = pPage->FindChildByName2<SEdit>(L"edit_9");
	SEdit* pEdit8 = pPage->FindChildByName2<SEdit>(L"edit_8");
	SEdit* pEdit7 = pPage->FindChildByName2<SEdit>(L"edit_7");
	SEdit* pEdit6 = pPage->FindChildByName2<SEdit>(L"edit_6");
	SEdit* pEdit5 = pPage->FindChildByName2<SEdit>(L"edit_5");
	SEdit* pEdit4 = pPage->FindChildByName2<SEdit>(L"edit_4");
	SEdit* pEdit3 = pPage->FindChildByName2<SEdit>(L"edit_3");
	SEdit* pEdit2 = pPage->FindChildByName2<SEdit>(L"edit_2");
	SEdit* pEdit1 = pPage->FindChildByName2<SEdit>(L"edit_1");

	EventCtrlChanged* evt = (EventCtrlChanged*)pEvt;
	if (evt)
	{
		{
			float f = GetYFromCurve(1.0, evt->m_vecCurvePoint);
			pEdit100->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.99, evt->m_vecCurvePoint);
			pEdit99->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.98, evt->m_vecCurvePoint);
			pEdit98->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.97, evt->m_vecCurvePoint);
			pEdit97->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.96, evt->m_vecCurvePoint);
			pEdit96->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.95, evt->m_vecCurvePoint);
			pEdit95->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.94, evt->m_vecCurvePoint);
			pEdit94->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.93, evt->m_vecCurvePoint);
			pEdit93->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.92, evt->m_vecCurvePoint);
			pEdit92->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.91, evt->m_vecCurvePoint);
			pEdit91->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.9, evt->m_vecCurvePoint);
			pEdit90->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.85, evt->m_vecCurvePoint);
			pEdit85-> SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.8, evt->m_vecCurvePoint);
			pEdit80->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.75, evt->m_vecCurvePoint);
			pEdit75->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.7, evt->m_vecCurvePoint);
			pEdit70->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.65, evt->m_vecCurvePoint);
			pEdit65->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.6, evt->m_vecCurvePoint);
			pEdit60->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.55, evt->m_vecCurvePoint);
			pEdit55->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.5, evt->m_vecCurvePoint);
			pEdit50->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.45, evt->m_vecCurvePoint);
			pEdit45->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.4, evt->m_vecCurvePoint);
			pEdit40->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.35, evt->m_vecCurvePoint);
			pEdit35->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.3, evt->m_vecCurvePoint);
			pEdit30->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.25, evt->m_vecCurvePoint);
			pEdit25->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.2, evt->m_vecCurvePoint);
			pEdit20->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.15, evt->m_vecCurvePoint);
			pEdit15->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.1, evt->m_vecCurvePoint);
			pEdit10->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.09, evt->m_vecCurvePoint);
			pEdit9->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.08, evt->m_vecCurvePoint);
			pEdit8->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.07, evt->m_vecCurvePoint);
			pEdit7->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.06, evt->m_vecCurvePoint);
			pEdit6->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.05, evt->m_vecCurvePoint);
			pEdit5->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.04, evt->m_vecCurvePoint);
			pEdit4->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.03, evt->m_vecCurvePoint);
			pEdit3->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.02, evt->m_vecCurvePoint);
			pEdit2->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
		{
			float f = GetYFromCurve(0.01, evt->m_vecCurvePoint);
			pEdit1->SetWindowTextW(SStringW().Format(L"%.2f", f * 100));
		}
	}
}