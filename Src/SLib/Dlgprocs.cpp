// DLGPROCS.CPP
// Copyright (c) V.Antonov, A.Osolotkin 1999-2002, 2003, 2004, 2005, 2007, 2008, 2010, 2011, 2013, 2015, 2016, 2018, 2019, 2020, 2021, 2023, 2024, 2026
// @codepage UTF-8
//
#include <slib-internal.h>
#pragma hdrstop

struct __KeyAssoc {
	uint32 Vk;
	uint16 K;
	uint16 SK;
	uint16 CK;
	uint16 AK;
};

static const __KeyAssoc _KeyAssocTab[] = {
	{ VK_RETURN,   kbEnter,     0,          kbCtrlEnter, 0  },
	{ VK_ADD,      kbGrayPlus,  0,          0,           0  },
	{ VK_SUBTRACT, kbGrayMinus, 0,          0x4a00,      kbAltMinus },
	{ VK_INSERT ,  kbIns,       kbShiftIns, kbCtrlIns,   kbAltIns   },
	{ VK_DELETE,   kbDel,       kbShiftDel, kbCtrlDel,   0          },
	{ VK_F1,       kbF1,        kbShiftF1,  kbCtrlF1,    kbAltF1 },
	{ VK_F2,       kbF2,        kbShiftF2,  kbCtrlF2,    kbAltF2 },
	{ VK_F3,       kbF3,        kbShiftF3,  kbCtrlF3,    kbAltF3 },
	{ VK_F4,       kbF4,        kbShiftF4,  kbCtrlF4,    kbAltF4 },
	{ VK_F5,       kbF5,        kbShiftF5,  kbCtrlF5,    kbAltF5 },
	{ VK_F6,       kbF6,        kbShiftF6,  kbCtrlF6,    kbAltF6 },
	{ VK_F7,       kbF7,        kbShiftF7,  kbCtrlF7,    kbAltF7 },
	{ VK_F8,       kbF8,        kbShiftF8,  kbCtrlF8,    kbAltF8 },
	{ VK_F9,       kbF9,        kbShiftF9,  kbCtrlF9,    kbAltF9  },
	{ VK_F10,      kbF10,       kbShiftF10, kbCtrlF10,   kbAltF10 },
	{ VK_F11,      kbF11,       kbShiftF11, kbCtrlF11,   kbAltF11 },
	{ VK_F12,      kbF12,       kbShiftF12, kbCtrlF12,   kbAltF12 },
	{ VK_UP,       kbUp,        0,          0,           kbAltUp/*@v12.5.7*/ },
	{ VK_DOWN,     kbDown,      0,          0,           kbAltDown/*@v12.5.7*/ },
	{ VK_LEFT,     kbLeft,      0,          0,           kbAltLeft/*@v12.5.7*/ },
	{ VK_RIGHT,    kbRight,     0,          0,           kbAltRight/*@v12.5.7*/ },
	{ VK_TAB,      kbTab,       kbShiftTab, kbCtrlTab,   0 },
};

static uint16 FASTCALL __MapVk(uint32 vk, uint stateP)
{
	for(uint i = 0; i < SIZEOFARRAY(_KeyAssocTab); i++) {
		if(_KeyAssocTab[i].Vk == vk) {
			switch(stateP) {
				case 0: return _KeyAssocTab[i].K;
				case 1: return _KeyAssocTab[i].SK;
				case 2: return _KeyAssocTab[i].CK;
				case 3: return _KeyAssocTab[i].AK;
				default: return 0;
			}
		}
	}
	return 0;
}

bool TView::MakeMouseEvent_Base(uint msg, WPARAM wParam, LPARAM lParam, MouseEvent & rMe)
{
	bool   result = true;
	MEMSZERO(rMe);
	rMe.Coord.setwparam(static_cast<uint32>(lParam));
	switch(msg) {
		case WM_LBUTTONDOWN:
			rMe.Type = MouseEvent::tLDown;
			//::SetCapture(HW);
			break;
		case WM_LBUTTONUP:
			rMe.Type = MouseEvent::tLUp;
			//::ReleaseCapture();
			break;
		case WM_LBUTTONDBLCLK: rMe.Type = MouseEvent::tLDblClk; break;
		case WM_RBUTTONDOWN:   rMe.Type = MouseEvent::tRDown; break;
		case WM_RBUTTONUP:     rMe.Type = MouseEvent::tRUp; break;
		case WM_RBUTTONDBLCLK: rMe.Type = MouseEvent::tRDblClk; break;
		case WM_MBUTTONDOWN:   rMe.Type = MouseEvent::tMDown; break;
		case WM_MBUTTONUP:     rMe.Type = MouseEvent::tMUp; break;
		case WM_MBUTTONDBLCLK: rMe.Type = MouseEvent::tMDblClk; break;
		case WM_MOUSEMOVE:
			/*if(getClientRect().contains(rMe.Coord)) {
				RegisterMouseTracking_(false);
			}*/
			rMe.Type = MouseEvent::tMove;
			break;
		case WM_MOUSEHOVER:
			//WbState &= ~wbsMouseTrackRegistered;
			rMe.Type = MouseEvent::tHover;
			break;
		case WM_MOUSELEAVE:
			//WbState &= ~wbsMouseTrackRegistered;
			rMe.Type = MouseEvent::tLeave;
			break;
		case WM_MOUSEWHEEL:
			rMe.Type = MouseEvent::tWeel;
			rMe.WeelDelta = static_cast<signed short>(HIWORD(wParam));
			break;
		default:
			result = false;
			break;
	}
	if(result) {
		if(wParam & MK_CONTROL)
			rMe.Flags |= MouseEvent::fControl;
		if(wParam & MK_LBUTTON)
			rMe.Flags |= MouseEvent::fLeft;
		if(wParam & MK_MBUTTON)
			rMe.Flags |= MouseEvent::fMiddle;
		if(wParam & MK_RBUTTON)
			rMe.Flags |= MouseEvent::fRight;
		if(wParam & MK_SHIFT)
			rMe.Flags |= MouseEvent::fShift;
		if(wParam & MK_XBUTTON1)
			rMe.Flags |= MouseEvent::fX1;
		if(wParam & MK_XBUTTON2)
			rMe.Flags |= MouseEvent::fX2;
	}
	return result;
}

int TView::HandleKeyboardEvent(WPARAM wParam, int isPpyCodeType)
{
	bool   debug_mark = false;
	TEvent event;
	// @debug {
	/*if(wParam == 0x77) {
		debug_mark = true;
	}*/
	// } @debug 
	event.what = TEvent::evKeyDown;
	if(isPpyCodeType)
		event.keyDown.keyCode = static_cast<uchar>(wParam);
	else {
		if(GetKeyState(VK_SHIFT) & 0x8000)
			event.keyDown.keyCode = __MapVk(wParam, 1);
		else if(GetKeyState(VK_CONTROL) & 0x8000) {
			if(wParam == VK_F11)
				wParam = VK_RETURN;
			event.keyDown.keyCode = __MapVk(wParam, 2);
		}
		else if(GetKeyState(VK_MENU) & 0x8000)
			event.keyDown.keyCode = __MapVk(wParam, 3);
		else if(wParam == VK_ESCAPE)
			event.keyDown.keyCode = kbEsc;
		else
			event.keyDown.keyCode = __MapVk(wParam, 0);
	}
	if(event.keyDown.keyCode) {
		// @debug {
		/*if(event.keyDown.keyCode == kbF8) {
			debug_mark = true;
		}*/
		// } @debug 
		handleEvent(event);
		return 1;
	}
	else
		return 0;
#undef GETKEYCODE
}

void TDialog::RemoveUnusedControls()
{
	const HWND h_wnd = H();
	TView * v = P_Last;
	if(v) do {
		while(v) {
			const  uint ctl_id = v->GetId();
			if(GetDlgItem(h_wnd, ctl_id) || GetDlgItem(h_wnd, MAKE_BUTTON_ID(ctl_id, 1)))
				break;
			else {
				TView * p_to_remove_view = v;
				v = v->prev();
				TViewGroup::RemoveChild(p_to_remove_view);
				delete p_to_remove_view;
				if(v == P_Last)
					return;
			}
		}
		v = v->prev();
	} while(v != P_Last);
}

void TDialog::InitControls(HWND hwndDlg, WPARAM wParam, LPARAM lParam)
{
	TView * v = P_Last;
	if(v) {
		do {
			HWND   ctrl = GetDlgItem(hwndDlg, v->GetId());
			SETIFZ(ctrl, GetDlgItem(hwndDlg, MAKE_BUTTON_ID(v->GetId(), 1)));
			if(IsWindow(ctrl)) {
				v->Parent = hwndDlg;
				v->handleWindowsMessage(WM_INITDIALOG, wParam, lParam);
				EnableWindow(ctrl, !v->IsInState(sfDisabled));
			}
		} while((v = v->prev()) != P_Last);
	}
}

/*static*/INT_PTR CALLBACK TDialog::DialogProc(HWND hwndDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	TDialog * p_dlg;
	TView * v;
	TEvent event;
	RECT cli_rect;
	switch(uMsg) {
		case WM_INITDIALOG:
			if(lParam) {
				CreateBlock cr_blk;
				MEMSZERO(cr_blk);
				TView::SetWindowUserData(hwndDlg, reinterpret_cast<void *>(lParam));
				p_dlg = reinterpret_cast<TDialog *>(lParam);
				p_dlg->HW = hwndDlg;
				const bool export_mode = p_dlg->CheckFlag(TDialog::fExport);
				::GetClientRect(hwndDlg, &cli_rect);
				{
					cr_blk.Coord = cli_rect;
					cr_blk.Param = p_dlg;
					cr_blk.H_Process = 0;
					cr_blk.Style = TView::SGetWindowStyle(hwndDlg);
					cr_blk.ExStyle = TView::SGetWindowExStyle(hwndDlg);
					cr_blk.H_Parent = 0;
					cr_blk.H_Menu = 0;
					cr_blk.P_WndCls = 0;
					cr_blk.P_Title = 0;
					TView::messageCommand(p_dlg, cmInit, &cr_blk);
				}
				// @v12.7.0 {
				if(cr_blk.Style & WS_CHILD) {
					p_dlg->DlgFlags |= fChildWindow;
				}
				// } @v12.7.0 
				if(!export_mode) {
					SetupCtrlTextProc(p_dlg->H(), 0);
				}
				p_dlg->RemoveUnusedControls();
				p_dlg->InitControls(hwndDlg, wParam, lParam);
				if(!export_mode) {
					EnumChildWindows(hwndDlg, SetupCtrlTextProc, 0);
				}
				::GetClientRect(hwndDlg, &cli_rect); // @debug
			}
			return 1;
		case WM_DESTROY:
			p_dlg = static_cast<TDialog *>(TView::GetWindowUserData(hwndDlg));
			if(p_dlg) {
				if((v = p_dlg->P_Last) != 0) { // @todo Практически всегда, за редкими исключениями, 0. Из-за того, что p_dlg->P_Last обнуляется раньше, чем уничтожается данное окно. Требуется исправить.
					do {
						if(reinterpret_cast<long>(v) == 0xddddddddL)
							break;
						v->handleWindowsMessage(uMsg, wParam, lParam);
					} while((v = v->prev()) != p_dlg->P_Last);
				}
			}
			TView::SetWindowUserData(hwndDlg, static_cast<void *>(0));
			break;
		case WM_KILLFOCUS:
			p_dlg = static_cast<TDialog *>(TView::GetWindowUserData(hwndDlg));
			if(p_dlg) {
				const long prev_id = CLUSTER_ID(GetDlgCtrlID(reinterpret_cast<HWND>(lParam)));
				v = p_dlg->P_Last;
				if(v) do {
					if(v->TestId(prev_id)) {
						TView::messageBroadcast(p_dlg, cmReleasedFocus, v);
		 				if(!(p_dlg->MsgLockFlags & TViewGroup::fLockMsgChangedFocus)) {
							p_dlg->MsgLockFlags |= TViewGroup::fLockMsgChangedFocus;
							TView::messageBroadcast(p_dlg, cmChangedFocus, v);
							p_dlg->MsgLockFlags &= ~TViewGroup::fLockMsgChangedFocus;
						}
						break;
					}
				} while((v = v->prev()) != p_dlg->P_Last);
			}
			break;
		case WM_SETFOCUS:
			p_dlg = static_cast<TDialog *>(TView::GetWindowUserData(hwndDlg));
			if(p_dlg) {
				if(lParam) {
					const  long prev_id = CLUSTER_ID(GetDlgCtrlID(reinterpret_cast<HWND>(lParam)));
					v = p_dlg->P_Last;
					if(v) {
						do {
							if(v->TestId(prev_id)) {
								TView::messageBroadcast(p_dlg, cmReceivedFocus, v);
								v->setState(sfSelected, true);
								p_dlg->P_Current = v;
								break;
							}
							v = v->prev();
						} while(v != p_dlg->P_Last);
					}
				}
				else {
					v = p_dlg->P_Current;
					if(v) {
						HWND h_ctl = GetDlgItem(hwndDlg, v->GetId());
						if(h_ctl)
							SetFocus(h_ctl);
					}
				}
			}
			break;
		case WM_COMMAND:
			{
				uint16 hiw = HIWORD(wParam);
				uint16 low = LOWORD(wParam);
				p_dlg = static_cast<TDialog *>(TView::GetWindowUserData(hwndDlg));
				if(GetKeyState(VK_CONTROL) & 0x8000 && low != cmaCalculate && hiw != EN_UPDATE && hiw != EN_CHANGE) {
					return 0;
				}
				else if(p_dlg) {
					if(hiw == 0 && low == IDCANCEL) {
						TView::messageCommand(p_dlg, cmCancel, p_dlg);
						return 0;
					}
					else {
						if(!lParam) {
							if(hiw == 0) // from menu
								TView::messageKeyDown(p_dlg, low);
							else if(hiw == 1) { // from accelerator
								event.what = TEvent::evCommand;
								event.message.command = low;
								p_dlg->handleEvent(event);
							}
						}
						v = p_dlg->CtrlIdToView(CLUSTER_ID(low));
						if(v && v->IsConsistent())
							v->handleWindowsMessage(uMsg, wParam, lParam);
					}
				}
				else
					return 0;
			}
			break;
		case WM_LBUTTONDBLCLK:
			p_dlg = static_cast<TDialog *>(TView::GetWindowUserData(hwndDlg));
			if(p_dlg) {
				event.what = TEvent::evMouseDown;
				event.mouse.buttons = static_cast<uchar>(wParam);
				event.mouse.WhereX  = LOWORD(lParam);
				event.mouse.WhereY  = HIWORD(lParam);
				event.mouse.doubleClick = 1;
				p_dlg->handleEvent(event);
			}
			break;
		case WM_LBUTTONDOWN:
			p_dlg = static_cast<TDialog *>(TView::GetWindowUserData(hwndDlg));
			if(p_dlg) {
				event.what = TEvent::evMouseDown;
				event.mouse.buttons = static_cast<uchar>(wParam);
				event.mouse.WhereX = LOWORD(lParam);
				event.mouse.WhereY = HIWORD(lParam);
				p_dlg->handleEvent(event);
			}
			break;
		case WM_RBUTTONDOWN:
			p_dlg = static_cast<TDialog *>(TView::GetWindowUserData(hwndDlg));
			if(p_dlg && HIWORD(wParam) == 1) {
				CALLPTRMEMB(p_dlg->P_Current, handleWindowsMessage(uMsg, wParam, lParam));
			}
			break;
		case WM_LBUTTONUP:
			p_dlg = static_cast<TDialog *>(TView::GetWindowUserData(hwndDlg));
			if(p_dlg) {
				event.what = TEvent::evMouseUp;
				event.mouse.buttons = static_cast<uchar>(wParam);
				event.mouse.WhereX = LOWORD(lParam);
				event.mouse.WhereY = HIWORD(lParam);
				p_dlg->handleEvent(event);
			}
			break;
		case WM_RBUTTONUP:
			p_dlg = static_cast<TDialog *>(TView::GetWindowUserData(hwndDlg));
			if(p_dlg && HIWORD(wParam) != 1)
				TView::messageKeyDown(p_dlg, kbShiftF10);
			break;
		case WM_MOUSEMOVE:
			p_dlg = static_cast<TDialog *>(TView::GetWindowUserData(hwndDlg));
			if(p_dlg) {
				p_dlg->RegisterMouseTracking(1, 500); // @v12.8.6
				event.what = TEvent::evMouseMove;
				event.mouse.buttons = static_cast<uchar>(wParam);
				event.mouse.WhereX = LOWORD(lParam);
				event.mouse.WhereY = HIWORD(lParam);
				//p_dlg->handleEvent(event); // @v12.8.6 @construction
			}
			break;
		/*case WM_MOUSEHOVER: // @v12.8.6 @construction
			p_dlg = static_cast<TDialog *>(TView::GetWindowUserData(hwndDlg));
			if(p_dlg) {
				SPoint2S tp;
				tp.setwparam(static_cast<uint32>(lParam));
				TView::messageBroadcast(p_dlg, cmMouseHover, &tp);
			}
			break;*/
		case WM_VKEYTOITEM:
			if(PassMsgToCtrl(hwndDlg, uMsg, wParam, lParam) == -1) {
				p_dlg = static_cast<TDialog *>(TView::GetWindowUserData(hwndDlg));
				CALLPTRMEMB(p_dlg, HandleKeyboardEvent(LOWORD(wParam)));
			}
			::SendMessageW(hwndDlg, WM_USER_KEYDOWN, wParam, lParam);
			return -2;
		// (это сообщение до диалоговой процедуры не доходит) case WM_KEYDOWN: break;
		case WM_KEYUP:
			PassMsgToCtrl(hwndDlg, uMsg, wParam, lParam);
			return 0;
		case WM_USER_KEYDOWN:
			{
				const  int key_code = static_cast<int>(wParam);
				if(oneof3(key_code, VK_CAPITAL, VK_NUMLOCK, VK_SCROLL)) { // @v12.6.9
					TDialog * p_dlg = static_cast<TDialog *>(TView::GetWindowUserData(hwndDlg));
					TView::messageBroadcast(p_dlg, cmKeyboardStateChange, 0);
				}
				else if(checkirangef(key_code, VK_F1, VK_F12) || checkirangef(key_code, 48, 57) || checkirangef(key_code, 65, 90) || checkirangef(key_code, 97, 122)) {
					TDialog * p_dlg = static_cast<TDialog *>(TView::GetWindowUserData(hwndDlg));
					KeyDownCommand key_cmd;
					key_cmd.State = 0;
					if(GetKeyState(VK_MENU) & 0x8000)
						key_cmd.State |= KeyDownCommand::stateAlt;
					if(GetKeyState(VK_CONTROL) & 0x8000)
						key_cmd.State |= KeyDownCommand::stateCtrl;
					if(GetKeyState(VK_SHIFT) & 0x8000)
						key_cmd.State |= KeyDownCommand::stateShift;
					key_cmd.Code = static_cast<uint16>(key_code);
					event.what = TEvent::evCommand;
					event.message.command = cmWinKeyDown;
					event.message.infoPtr = &key_cmd;
					p_dlg->handleEvent(event);
				}
			}
			return 0;
		case WM_CHAR:
			p_dlg = static_cast<TDialog *>(TView::GetWindowUserData(hwndDlg));
			if(p_dlg) {
				const  short ctrl_id = GetDlgCtrlID(reinterpret_cast<HWND>(lParam));
				const  short def_inln_id = (p_dlg->DefInputLine && GetDlgItem(hwndDlg, p_dlg->DefInputLine)) ? p_dlg->DefInputLine : 0;
				if(def_inln_id && def_inln_id != ctrl_id) {
					::SetFocus(GetDlgItem(hwndDlg, def_inln_id));
					TView::SSetWindowText(GetDlgItem(hwndDlg, def_inln_id), SLS.AcquireRvlStr().CatChar(static_cast<char>(LOWORD(wParam))));
					::SendDlgItemMessage(hwndDlg, def_inln_id, WM_KEYDOWN, VK_END, 0);
					return 0;
				}
			}
			if(PassMsgToCtrl(hwndDlg, uMsg, wParam, lParam) == -1) {
				if(wParam != VK_RETURN) {
					p_dlg = static_cast<TDialog *>(TView::GetWindowUserData(hwndDlg));
					CALLPTRMEMB(p_dlg, HandleKeyboardEvent(LOWORD(wParam), 1));
					return -2;
				}
			}
			return 0;
		case WM_MOUSEWHEEL:
		case WM_VSCROLL:
			PassMsgToCtrl(hwndDlg, uMsg, wParam, lParam);
			break;
		case WM_NOTIFY:
			p_dlg = static_cast<TDialog *>(TView::GetWindowUserData(hwndDlg));
			if(p_dlg && (v = p_dlg->P_Last) != 0) {
				do {
					if(v->TestId(wParam)) {
						v->handleWindowsMessage(uMsg, wParam, lParam);
						break;
					}
				} while((v = v->prev()) != p_dlg->P_Last);
			}
			break;
		case WM_ACTIVATE:
			return TRUE;
		case WM_SIZE:
			p_dlg = static_cast<TDialog *>(TView::GetWindowUserData(hwndDlg));
			if(p_dlg) {
				if(!TView::Helper_SendCmSizeAsReplyOnWmSize(p_dlg, wParam, lParam))
					return 0;
			}
			break;
		case WM_SIZING:
			p_dlg = static_cast<TDialog *>(TView::GetWindowUserData(hwndDlg));
			if(p_dlg) {
				event.what = TEvent::evCommand;
				event.message.command = cmResize;
				event.message.infoPtr = reinterpret_cast<void *>(lParam);
				p_dlg->handleEvent(event);
				APPL->DrawControl(hwndDlg, uMsg, wParam, lParam);
			}
			break;
		case WM_GETMINMAXINFO:
			p_dlg = static_cast<TDialog *>(TView::GetWindowUserData(hwndDlg));
			CALLPTRMEMB(p_dlg, SetDlgTrackingSize(reinterpret_cast<MINMAXINFO *>(lParam)));
			return 0;
		case WM_MEASUREITEM:
			{
				MEASUREITEMSTRUCT * p_mis = reinterpret_cast<MEASUREITEMSTRUCT *>(lParam);
				for(int i = 0; i < 32; i++) {
					if(OwnerDrawCtrls[i].CtrlID == wParam) {
						p_mis->itemHeight = OwnerDrawCtrls[i].ExtraParam;
						break;
					}
				}
				APPL->DrawControl(hwndDlg, uMsg, wParam, lParam);
			}
			return TRUE;
		case WM_ERASEBKGND:
			/*
			p_dlg = static_cast<TDialog *>(TView::GetWindowUserData(hwndDlg));
			if(p_dlg && APPL->EraseBackground(p_dlg, hwndDlg, reinterpret_cast<HDC>(wParam), 0) > 0)
				return 1;
			*/
			return 0;
		case WM_DRAWITEM:
			p_dlg = static_cast<TDialog *>(TView::GetWindowUserData(hwndDlg));
			return p_dlg ? p_dlg->RedirectDrawItemMessage(uMsg, wParam, lParam) : FALSE;
		/*
		case WM_INPUTLANGCHANGE: // @v6.4.4 AHTOXA
			PostMessage(GetParent(hwndDlg), uMsg, wParam, lParam);
			break;
		*/
		// @v12.5.3 @construction {
	#if 1 // {
		/* Пока включать нельзя поскольку таким же цветом надо отрисовывать неклиентскую часть некоторых контролов и 
		фон текста STATIC (label в том числе)*/
		case WM_CTLCOLORDLG: 
		// @v12.7.9 (moved down) case WM_CTLCOLORSTATIC:
			{
				const  SPaintToolBox * p_tb = APPL->GetUiToolBox();
				if(p_tb) {
					COLORREF _clr = p_tb->GetColor(TProgram::tbiDialogBkgColor);
					HDC h_dc = reinterpret_cast<HDC>(wParam);
					//SetTextColor(h_dc, RGB(0, 0, 0));
					SetBkColor(h_dc, _clr);
					HGDIOBJ brush = p_tb->Get(TProgram::tbiDialogBkgBrush);
					return (BOOL)brush;
				}
				else {
					return 0;
				}
			}
			break;
	#endif // } 0
		// } @v12.5.3 @construction 
		// @v12.5.3 case WM_CTLCOLORSTATIC:
		case WM_CTLCOLOREDIT:
		case WM_CTLCOLORSCROLLBAR:
		case WM_CTLCOLORSTATIC: // @v12.7.9 (moved up-down) 
			{
				HGDIOBJ h_br = 0;
				p_dlg = static_cast<TDialog *>(TView::GetWindowUserData(hwndDlg));
				if(p_dlg) {
					TDrawCtrlData dc;
					switch(uMsg) {
						case WM_CTLCOLORSTATIC: dc.Src = TDrawCtrlData::cStatic; break;
						case WM_CTLCOLOREDIT: dc.Src = TDrawCtrlData::cEdit; break;
						case WM_CTLCOLORSCROLLBAR: dc.Src = TDrawCtrlData::cScrollBar; break;
						default: dc.Src = 0; break;
					}
					dc.H_Ctl = reinterpret_cast<HWND>(lParam);
					dc.H_DC  = reinterpret_cast<HDC>(wParam);
					dc.H_Br  = 0;
					if(TView::messageCommand(p_dlg, cmCtlColor, &dc)) {
						h_br = dc.H_Br;
					}
					// @v12.7.9 {
					else if(uMsg == WM_CTLCOLORSTATIC) {
						const  SPaintToolBox * p_tb = APPL->GetUiToolBox();
						if(p_tb) {
							COLORREF _clr = p_tb->GetColor(TProgram::tbiDialogBkgColor);
							HDC h_dc = reinterpret_cast<HDC>(wParam);
							//SetTextColor(h_dc, RGB(0, 0, 0));
							SetBkColor(h_dc, _clr);
							h_br = p_tb->Get(TProgram::tbiDialogBkgBrush);
						}
					}
					// } @v12.7.9 
				}
				return (BOOL)h_br;
			}
		case WM_PAINT:
			{
				p_dlg = static_cast<TDialog *>(TView::GetWindowUserData(hwndDlg));
				if(TView::IsSubSign(p_dlg, TV_SUBSIGN_DIALOG) && p_dlg->IsConsistent()) {
					// @v12.3.7 (Отрисовка уголка изменения размеров) {
					if(p_dlg->P_Lfc) {
						PAINTSTRUCT ps;
						HDC hdc = ::BeginPaint(hwndDlg, &ps);
						// Draw size grip only if resizable and not maximized
						if((::GetWindowLong(hwndDlg, GWL_STYLE) & WS_THICKFRAME) && !IsZoomed(hwndDlg)) {
							::GetClientRect(hwndDlg, &cli_rect);
							// Define grip area (bottom-right corner)
							int    grip_size = ::GetSystemMetrics(SM_CXVSCROLL);
							RECT   grip_rect = {cli_rect.right - grip_size, cli_rect.bottom - grip_size, cli_rect.right, cli_rect.bottom};
							// Draw standard size grip
							::DrawFrameControl(hdc, &grip_rect, DFC_SCROLL, DFCS_SCROLLSIZEGRIP);
						}
						::EndPaint(hwndDlg, &ps);
					}
					// } @v12.3.7 
					TView::messageCommand(p_dlg, cmPaint);
				}
			}
			return FALSE; // @v12.6.9 @fix 
		default:
			return FALSE;
	}
	return TRUE;
}
