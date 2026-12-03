// TCONTROL.CPP
// Copyright (c) A.Sobolev 2011, 2012, 2013, 2014, 2016, 2017, 2018, 2019, 2020, 2021, 2022, 2023, 2024, 2025, 2026
// @codepage UTF-8
//
#include <slib-internal.h>
#pragma hdrstop
#include <ppbrow.h>

CtrlIndicatorState::CtrlIndicatorState() : State(0ULL), Color(0ULL), Flags(0)
{
}
	
bool CtrlIndicatorState::IsUndef() const { return (State == 0ULL); }
bool FASTCALL CtrlIndicatorState::IsEq(const CtrlIndicatorState & rS) const { return (State == rS.State && Color == rS.Color && Flags == rS.Flags && Descr == rS.Descr); }

CtrlIndicatorState & CtrlIndicatorState::Z()
{
	State = 0ULL;
	Color = 0ULL;
	Flags = 0;
	Descr.Z();
	return *this;
}
//
// TStaticText
//
TStaticText::TStaticText(const TRect & rBounds, uint spcFlags, const char * pText) : TView(rBounds), SpcFlags(spcFlags), Text(pText)
{
	SubSign = TV_SUBSIGN_STATIC;
	ViewOptions |= (ofPreProcess|ofPostProcess); // @v12.2.6 ???
	Text.ShiftLeftChr(3);
}

int TStaticText::handleWindowsMessage(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	if(uMsg == WM_INITDIALOG) {
		SetupText(&Text);
		return 1;
	}
	else if(uMsg == WM_MOVE) {
		int x_pos = static_cast<int>(LOWORD(lParam)); // horizontal position 
		int y_pos = static_cast<int>(HIWORD(lParam)); // vertical position 
		return 0;
	}
	else
		return 0;
}

IMPL_HANDLE_EVENT(TStaticText)
{
	TView::handleEvent(event);
	if(event.isCmd(cmSetBounds)) {
		TView::HandleCmSetBounds(event);
	}
}

SString & TStaticText::GetText(SString & rBuf) const
{
	TView::SGetWindowText(GetDlgItem(Parent, Id), rBuf);
	return rBuf.Transf(CTRANSF_OUTER_TO_INNER);
}

int TStaticText::SetText(const char * pText)
{
	int    ok = -1;
	if(isempty(pText))
		Text.Z();
	else if(pText[0] != '@' || SLS.LoadString_(pText+1, Text) <= 0)
		Text = pText;
	Text.ShiftLeftChr('\003');
	if(Parent) {
		//
		// Замещаем конструкцию '~c~' на '$c'
		//
		SString temp_buf(Text);
		size_t _p = 0;
		while(temp_buf.SearchChar('~', &_p) && temp_buf.C(_p+1) && temp_buf.C(_p+2) == '~') {
			char new_item[4];
			new_item[0] = '&';
			new_item[1] = temp_buf.C(_p+1);
			new_item[2] = 0;
			temp_buf.Excise(_p, 3);
			temp_buf.Insert(_p, new_item);
		}
		temp_buf.Transf(CTRANSF_INNER_TO_OUTER);
		TView::SSetWindowText(GetDlgItem(Parent, Id), temp_buf);
		ok = 1;
	}
	return ok;
}
//
// TLabel
//
TLabel::TLabel(const TRect & bounds, const char * pText, TView * pLink) : TStaticText(bounds, 0, pText), P_Link(pLink)
{
	SubSign = TV_SUBSIGN_LABEL;
	ViewOptions |= (ofPreProcess|ofPostProcess);
}

IMPL_HANDLE_EVENT(TLabel)
{
	TStaticText::handleEvent(event);
	/* @v12.3.4 (TStaticText::handleEvent have done it) if(event.isCmd(cmSetBounds)) { // @v11.2.0
		const TRect * p_rc = static_cast<const TRect *>(TVINFOPTR);
		HWND h = getHandle();
		if(h) {
			::SetWindowPos(h, 0, p_rc->a.x, p_rc->a.y, p_rc->width(), p_rc->height(), SWP_NOZORDER|SWP_NOCOPYBITS);
			clearEvent(event);
		}
	}
	else*/if(TVBROADCAST)
		if(TVCMD == cmSearchLabel && P_Link && TVINFOVIEW == P_Link)
			clearEvent(event);
}
//
//
//
TFrame::SizingBlock::SizingBlock() : P_SizingLo(0), H_ParentWindow(0), CurrentPosition(-1)
{
}

bool TFrame::IsConsistentSizeBar() const { return (FKind & fkSizeBar && P_Owner); }
int  TFrame::GetSizingDirection() const { return IsConsistentSizeBar() ? ((State & stSizingVertical) ? DIREC_VERT : DIREC_HORZ) : DIREC_UNKN; }

int TFrame::DragSizingState(const SPoint2S & rCurrentClientPoint)
{
	int    ok = -1;
	if(IsConsistentSizeBar()) {
		if(State & stSizing && SzBlk.H_ParentWindow) {
			int    new_pos = -1;
			const  int direc = GetSizingDirection();
			HWND   h_wnd = getHandle();
			POINT  pt[2];
			pt[0] = SzBlk.StartPt;
			pt[1] = rCurrentClientPoint;
			::MapWindowPoints(h_wnd, SzBlk.H_ParentWindow, pt, SIZEOFARRAY(pt));
			if(direc == DIREC_VERT) {
				new_pos = pt[1].y;
			}
			else if(direc == DIREC_HORZ) {
				new_pos = pt[1].x;
			}
			ErasePreviewLine(); // Стираем старую линию
			SzBlk.CurrentPosition = new_pos;
			DrawPreviewLine(SzBlk.CurrentPosition); // Рисуем новую линию			
		}
	}
	return ok;
}

int TFrame::SetSizingState(const SPoint2S & rStartClientPoint)
{
	int    ok = -1;
	if(IsConsistentSizeBar()) {
		if(!(State & stSizing)) {
			SzBlk.StartPt = rStartClientPoint;
			State |= stSizing;
			ok = 1;
		}
	}
	else
		ok = 0;
	return ok;
}

int TFrame::ResetSizingState()
{
	int    ok = -1;
	if(State & stSizing) {
		bool   to_redraw = false;
		const SPoint2S start_pt(SzBlk.StartPt);
		const int current_position = SzBlk.CurrentPosition;
		ErasePreviewLine();
		State &= ~stSizing;
		SzBlk.CurrentPosition = -1;
		SzBlk.StartPt.Z();
		if(SzBlk.P_SizingLo) {
			const  int direc = GetSizingDirection();
			if(direc == DIREC_HORZ) {
				//
				HWND   h_wnd = getHandle();
				POINT  pt[1];
				pt[0] = start_pt;
				::MapWindowPoints(h_wnd, SzBlk.H_ParentWindow, pt, SIZEOFARRAY(pt));
				//
				SUiLayoutParam & r_lp = SzBlk.P_SizingLo->GetLayoutBlock();
				float _x = 0.0f;
				int   _szx = r_lp.GetSizeX(&_x);
				if(_szx == SUiLayoutParam::szFixed) {
					float _new_x = _x + (current_position - pt[0].x);
					r_lp.SetFixedSizeX(_new_x);
					to_redraw = true;
				}
				else if(_szx == SUiLayoutParam::szByContainer) {
					; // @todo
				}
			}
			else if(direc == DIREC_VERT) {
			}
		}
		if(to_redraw) {
			SUiLayout * p_lo_root = SzBlk.P_SizingLo->GetRoot();
			if(p_lo_root) {
				p_lo_root->Evaluate(0);
			}
		}
		ok = 1;
	}
	return ok;
}

int TFrame::DrawPreviewLine(int position)
{
	int    ok = -1;
	if(IsConsistentSizeBar()) {
		// position - позиция, в которой надо рисовать линию
		if(SzBlk.H_ParentWindow && position >= 0) {
			const  COLORREF line_color(RGB(0, 120, 215));
			const  int line_width = 2;
			// Рисуем на родительском окне!
			HWND   h_wnd = getHandle();
			HDC    hdc = ::GetDC(SzBlk.H_ParentWindow);
			// Сохраняем текущее состояние контекста
			int    n_old_rop = ::GetROP2(hdc);
			HPEN   h_old_pen = (HPEN)::GetCurrentObject(hdc, OBJ_PEN);
			// Создаем перо для линии
			LOGBRUSH lb;
			lb.lbStyle = BS_SOLID;
			lb.lbColor = line_color;
			// Создаем пунктирное перо
			DWORD  dash_pattern[2] = {3, 3}; // 3px черта, 3px пробел
			HPEN   h_pen = ::ExtCreatePen(PS_GEOMETRIC|PS_USERSTYLE, line_width, &lb, 2, dash_pattern);
			::SelectObject(hdc, h_pen);
			::SetROP2(hdc, R2_XORPEN);
			//RECT   rc_parent;
			RECT   rc_self;
			//::GetClientRect(SzBlk.H_ParentWindow, &rc_parent);
			::GetClientRect(h_wnd, &rc_self);
			::MapWindowPoints(h_wnd, SzBlk.H_ParentWindow, reinterpret_cast<POINT *>(&rc_self), 4);
			if(State & stSizingVertical) {
				// Горизонтальная линия
				::MoveToEx(hdc, rc_self.left, position, NULL);
				::LineTo(hdc, rc_self.right, position);
			}
			else {
				// Вертикальная линия
				::MoveToEx(hdc, position, rc_self.top, NULL);
				::LineTo(hdc, position, rc_self.bottom);
			}
			// Восстанавливаем контекст
			::SetROP2(hdc, n_old_rop);
			::SelectObject(hdc, h_old_pen);
			::DeleteObject(h_pen);
			::ReleaseDC(SzBlk.H_ParentWindow, hdc);
			ok = 1;
		}
	}
	return ok;
}

int TFrame::ErasePreviewLine()
{
	int    ok = -1;
	if(IsConsistentSizeBar()) {
		if(SzBlk.CurrentPosition >= 0) {
			// Рисуем линию еще раз в том же месте (XOR стирает ее)
			DrawPreviewLine(SzBlk.CurrentPosition);
			SzBlk.CurrentPosition = -1;
		}
	}
	return ok;
}

/*static*/LRESULT CALLBACK TFrame::DlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) // @callback(DLGPROC)
{
	TFrame * p_view = static_cast<TFrame *>(TView::GetWindowUserData(hWnd));
	switch(uMsg) {
		case WM_DESTROY: p_view->OnDestroy(hWnd); return 0;
		/*
		case WM_COMMAND:
			if(HIWORD(wParam) == 1)
				::SendMessageW(APPL->H_TopOfStack, uMsg, wParam, lParam);
			break;
		*/
		case WM_NCHITTEST:
			if(p_view && p_view->IsConsistentSizeBar()) {
				return HTCLIENT;  // или HTTRANSPARENT // ВАЖНО! Без этого окно не получит WM_MOUSEMOVE
			}
			break;
		case WM_LBUTTONDBLCLK:
			break;
		case WM_MBUTTONDOWN:
			break;
		case WM_LBUTTONDOWN:
			if(p_view && p_view->IsConsistentSizeBar()) {
				SPoint2S tp;
				tp.setwparam(static_cast<uint32>(lParam));
				if(p_view->SetSizingState(tp) > 0) {
					::SetCapture(hWnd);
				}
			}
			return 0;
		case WM_LBUTTONUP:
			if(p_view && p_view->IsConsistentSizeBar()) {
				if(p_view->ResetSizingState() > 0) {
					::ReleaseCapture();
					p_view->ErasePreviewLine();
					//UpdateLayout(m_nCurrentLinePos);
				}
			}
			return 0;
		case WM_CAPTURECHANGED:
			if(p_view && p_view->IsConsistentSizeBar()) {
				// Если потеряли захват мыши, сбрасываем состояние
				if(p_view->ResetSizingState() > 0) {
					//p_view->ErasePreviewLine();
				}
			}
			return 0;
		case WM_MOUSEWHEEL:
			break;
		case WM_MOUSEMOVE: // @v12.5.5
			if(p_view && p_view->IsConsistentSizeBar()) {
				HCURSOR cursor = 0;
				p_view->RegisterMouseTracking(1, 500); // @v12.7.4 10-->500
				if(p_view->State & TFrame::stSizing) {
					SPoint2S tp;
					tp.setwparam(static_cast<uint32>(lParam));
					p_view->DragSizingState(tp);
				}
				else {
					{
						SPaintToolBox * p_tb = APPL->GetUiToolBox();
						if(p_tb) {
							cursor = p_tb->GetCursor(TProgram::tbiCurResizeHorz);
						}
					}
				}
				if(cursor) {
					::SetCursor(cursor);
				}
				return 0;
			}
			break;
		case WM_MOUSEHOVER: // @v12.5.5
			if(p_view && p_view->IsConsistentSizeBar()) {
				SPaintToolBox * p_tb = APPL->GetUiToolBox();
				HCURSOR    cursor = p_tb ? p_tb->GetCursor(TProgram::tbiCurResizeHorz) : 0;
				if(cursor) {
					::SetCursor(cursor);
				}
				else {
					//::SetCursor(::LoadCursorW(0, IDC_ARROW));
				}
			}
			break;
		case WM_MOUSELEAVE: // @v12.5.5
			if(p_view && p_view->IsConsistentSizeBar()) {
				//::SetCursor(::LoadCursorW(0, IDC_ARROW));
			}
			break;
		case WM_PAINT: // @v12.5.5
		case WM_NCPAINT:
			{
				DRAWITEMSTRUCT di;
				MEMSZERO(di);
				di.CtlType = ODT_FRAME;
				di.CtlID = GetDlgCtrlID(hWnd);
				di.hwndItem = hWnd;
				di.hDC = GetWindowDC(hWnd);
				di.itemID = 0;
				di.itemAction = ODA_DRAWENTIRE; // @v12.3.3
				GetWindowRect(hWnd, &di.rcItem);
				di.rcItem.right  -= di.rcItem.left;
				di.rcItem.bottom -= di.rcItem.top;
				di.rcItem.left    = 0;
				di.rcItem.top     = 0;
				lParam = reinterpret_cast<LPARAM>(&di);
				const int dcr = APPL->DrawControl(hWnd, uMsg, wParam, reinterpret_cast<LPARAM>(&di));
				ReleaseDC(hWnd, di.hDC);
				if(dcr > 0) {
					/* Если в DrawControl используется RoundRect, то этот кусок необходимо включить в код
					InvalidateRect(hWnd, 0, TRUE);
					UpdateWindow(hWnd);
					*/
					return 0;
				}
			}
			break;
	}
	return (p_view && p_view->PrevWindowProc && p_view->PrevWindowProc != TFrame::DlgProc) ? 
		CallWindowProcW(p_view->PrevWindowProc, hWnd, uMsg, wParam, lParam) : 0;
}

TFrame::TFrame(int speciality) : TView(TRect::_defr_), FKind(speciality), State(0)
{
	assert(oneof2(FKind, fkGeneral, fkSizeBar));
	//
	// BUTTON with style BS_GROUPBOX
	//
	SubSign = TV_SUBSIGN_GROUPBOX;
	ViewOptions |= (ofPreProcess|ofPostProcess);
}

TFrame::~TFrame()
{
}

void TFrame::SetText(const char * pText)
{
	Text = pText;
}

int TFrame::SetupSizing(HWND hParentWindow, SUiLayout * pLo, int sizingDirection)
{
	assert(oneof2(sizingDirection, DIREC_HORZ, DIREC_VERT));
	int    ok = 0;
	State &= ~stSizingVertical;
	if(FKind & fkSizeBar) {
		SzBlk.H_ParentWindow = hParentWindow;
		SzBlk.P_SizingLo = pLo;
		if(sizingDirection == DIREC_VERT) {
			State |= stSizingVertical;
		}
		ok = 1;
	}
	else {
		SzBlk.H_ParentWindow = 0;
		SzBlk.P_SizingLo = 0;
	}
	return ok;
}

const  SString & TFrame::GetText() const { return Text; }

/*virtual*/int TFrame::handleWindowsMessage(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	if(uMsg == WM_INITDIALOG) {
		SetupText(&Text);
		{
			HWND   h_wnd = getHandle();
			//Draw_();
			TView::SetWindowProp(h_wnd, GWLP_USERDATA, this);
			if(PrevWindowProc != TFrame::DlgProc)
				PrevWindowProc = static_cast<WNDPROC>(TView::SetWindowProp(h_wnd, GWLP_WNDPROC, TFrame::DlgProc));
		}
		return 1;
	}
	else
		return 0;
}

IMPL_HANDLE_EVENT(TFrame)
{
	TView::handleEvent(event);
	if(event.isCmd(cmSetBounds)) {
		TView::HandleCmSetBounds(event);
	}
}
//
// TNumberStepper
//
TNumberStepper::TNumberStepper(const TRect & rBounds) : TView(rBounds)
{
	SubSign = TV_SUBSIGN_NUMSTEPPER;
	ViewOptions |= (ofPreProcess|ofPostProcess);
}

TNumberStepper::~TNumberStepper()
{
}

/*virtual*/int TNumberStepper::handleWindowsMessage(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	bool   debug_mark = false;
	if(uMsg == WM_INITDIALOG) {
		return 1;
	}
	else if(uMsg == WM_MOVE) {
		debug_mark = true;
		int x_pos = (int)(short)LOWORD(lParam);   // horizontal position 
		int y_pos = (int)(short)HIWORD(lParam);   // vertical position 
		return 0;
	}
	else
		return 0;
}

IMPL_HANDLE_EVENT(TNumberStepper)
{
	TView::handleEvent(event);
	if(event.isCmd(cmSetBounds)) {
		TView::HandleCmSetBounds(event);
	}
}
//
// TButton
//
static BOOL CALLBACK ButtonDialogProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	TButton * p_view = static_cast<TButton *>(TView::GetWindowUserData(hWnd));
	switch(uMsg) {
		case WM_DESTROY:
			p_view->OnDestroy(hWnd);
			return 0;
		case WM_SYSKEYDOWN:
		case WM_KEYDOWN:
			if((wParam >= VK_F1 && wParam <= VK_F12) || wParam == VK_ESCAPE || (wParam == VK_RETURN && (0x8000 & GetKeyState(VK_CONTROL)))) {
				p_view->SendToParent(hWnd, WM_VKEYTOITEM, MAKELPARAM((WORD)wParam, 0), reinterpret_cast<LPARAM>(hWnd));
				return 0;
			}
			else {
				if(!(GetKeyState(VK_CONTROL) & 0x8000) && !(GetKeyState(VK_MENU) & 0x8000)) {
					WORD   buf[12];
					BYTE   kb_state[256];
					GetKeyboardState(kb_state);
					ToAscii(MAKEWPARAM((WORD)wParam, 0), lParam, kb_state, buf, 0);
					p_view->SendToParent(hWnd, WM_CHAR, buf[0], reinterpret_cast<LPARAM>(hWnd));
				}
				if(wParam != VK_ESCAPE && wParam != VK_RETURN)
					p_view->SendToParent(hWnd, WM_USER_KEYDOWN, MAKELPARAM((WORD)wParam, 0), reinterpret_cast<LPARAM>(hWnd));
				return 0;
			}
			break;
		case WM_SETFOCUS:
		case WM_KILLFOCUS:
			if(p_view->IsInState(sfMsgToParent))
				TDialog::DialogProc(GetParent(hWnd), uMsg, wParam, reinterpret_cast<LPARAM>(hWnd));
			break;
		case WM_ERASEBKGND:
			/*
			if(p_view && APPL->EraseBackground(p_view, hWnd, reinterpret_cast<HDC>(wParam), ODT_BUTTON) > 0)
				return 1;
			*/
			return 0;
			break;
		case WM_SETTEXT: // @debug
			{
				//SString text;
				//text = reinterpret_cast<const char *>(lParam);
			}
			break;
		case WM_GETDLGCODE:
		case BM_SETSTYLE:
			if(p_view) {
				const int wvs = APPL->GetUiSettings().WindowViewStyle;
				if(oneof2(wvs, UserInterfaceSettings::wndVKFancy, UserInterfaceSettings::wndVKVector)) {
					if(uMsg == WM_GETDLGCODE) {
						return (p_view->IsDefault() ? DLGC_DEFPUSHBUTTON : DLGC_UNDEFPUSHBUTTON);
					}
					else {
						p_view->MakeDefault(LOGIC(wParam & BS_DEFPUSHBUTTON), false);
						if(LOWORD(lParam)) { // do redraw
							::InvalidateRect(hWnd, NULL, TRUE);
							::UpdateWindow(hWnd);
						}
						return 0;
					}
				}
			}
			break;
		// @v12.3.7 {
		case WM_WINDOWPOSCHANGING:
		case WM_WINDOWPOSCHANGED: 
			return ::DefWindowProc(hWnd, uMsg, wParam, lParam);
		// } @v12.3.7 
		// @v12.5.3 {
		case WM_MOUSEMOVE:
			if(p_view)
				p_view->RegisterMouseTracking(1, 500); // @v12.7.4 50-->500
			break;
		case WM_MOUSEHOVER:
			if(p_view)
				p_view->setState(sfHover, true);
			break;
		case WM_MOUSELEAVE:
			if(p_view)
				p_view->setState(sfHover, false);
			break;
		// } @v12.5.3 
		/*
		case WM_INPUTLANGCHANGE: // @v6.4.4 AHTOXA
			if(p_view->IsInState(sfMsgToParent))
				PostMessage(GetParent(hWnd), uMsg, wParam, lParam);
			break;
		*/
	}
	return CallWindowProc(p_view->PrevWindowProc, hWnd, uMsg, wParam, lParam);
}

TButton::TButton(const TRect & rBounds, const char * pTitle, uint command, uint spcFlags, uint bmpID) : TView(rBounds), 
	SpcFlags(spcFlags), Command(command), Text(pTitle), BmpID(bmpID), HBmp_(0), SupplementRole(0), SupplementLinkCtrlId(0)
{
	SubSign = TV_SUBSIGN_BUTTON;
	ViewOptions |= (ofSelectable|ofPreProcess|ofPostProcess);
	if(!commandEnabled(Command))
		Sf |= sfDisabled;
}

TButton::~TButton()
{
	ZDeleteWinGdiObject(&HBmp_);
	RestoreOnDestruction();
}

HBITMAP TButton::GetBitmap() const { return HBmp_; }
uint    TButton::GetBmpID() const { return BmpID; }
uint    TButton::GetCommand() const { return Command; }
bool    TButton::IsDefault() const { return LOGIC(SpcFlags & spcfDefault); }

bool TButton::SetSupplementFactors(uint role/*SUiCtrlSupplement::kXXX*/, uint linkCtrlId)
{
	bool   ok = true;
	if(SUiCtrlSupplement::IsValidKind(role)) {
		if(role == SUiCtrlSupplement::kUndef) {
			SupplementRole = role;
			SupplementLinkCtrlId = 0;
		}
		else {
			SupplementRole = role;
			SupplementLinkCtrlId = linkCtrlId;			
		}
	}
	else
		ok = false;
	return ok;
}

int TButton::LoadBitmap_(uint bmpID)
{
	BmpID = bmpID;
	ZDeleteWinGdiObject(&HBmp_);
	HBmp_ = (BmpID > 32000) ? ::LoadBitmap(0, MAKEINTRESOURCE(BmpID)) : APPL->LoadBitmap_(BmpID);
	return 1;
}

int TButton::SetBitmap(uint bmpID)
{
	int    ok = LoadBitmap_(bmpID);
	if(ok)
		::SendMessageW(getHandle(), BM_SETIMAGE, IMAGE_BITMAP, reinterpret_cast<LPARAM>(HBmp_));
	return ok;
}

int TButton::handleWindowsMessage(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	int    result = 1;
	HWND   h_wnd;
	switch(uMsg) {
		case WM_INITDIALOG:
			h_wnd = getHandle();
			EnableWindow(h_wnd, !IsInState(sfDisabled));
			TView::SetWindowProp(h_wnd, GWLP_USERDATA, this);
			PrevWindowProc = static_cast<WNDPROC>(TView::SetWindowProp(h_wnd, GWLP_WNDPROC, ButtonDialogProc));
			if(BmpID > 0 && TView::SGetWindowStyle(h_wnd) & BS_BITMAP) {
				LoadBitmap_(BmpID);
				::SendDlgItemMessage(Parent, Id, BM_SETIMAGE, IMAGE_BITMAP, reinterpret_cast<LPARAM>(HBmp_));
			}
			SetupText(&Text);
			RegisterMouseTracking(1, 50); // @v12.5.3
			break;
		case WM_COMMAND:
			if(HIWORD(wParam) == BN_CLICKED) {
				Press();
			}
			break;
		case WM_CHAR:
		case WM_VKEYTOITEM:
			result = 0;
			break;
	 }
	 return result;
}

IMPL_HANDLE_EVENT(TButton)
{
	TView::handleEvent(event);
	switch(event.what) {
		case TEvent::evCommand:
			switch(TVCMD) {
				case cmSetBounds:
					TView::HandleCmSetBounds(event);
					break;
			}
			break;
		case TEvent::evBroadcast:
			switch(TVCMD) {
				case cmDefault:
					if(SpcFlags & spcfDefault) {
						Press();
						clearEvent(event);
					}
					break;
				case cmGrabDefault:
				case cmReleaseDefault:
					if(SpcFlags & spcfDefault) {
						SETFLAG(SpcFlags, spcfDefault, TVCMD == cmReleaseDefault);
						Draw_();
					}
					break;
				case cmCommandSetChanged:
					{
						const bool is_enabled = LOGIC(P_Owner ? P_Owner->commandEnabled(Command) : commandEnabled(Command));
						if((is_enabled && IsInState(sfDisabled)) || (!is_enabled && !IsInState(sfDisabled))) {
							setState(sfDisabled, !is_enabled);
							EnableWindow(getHandle(), !IsInState(sfDisabled));
							Draw_();
						}
					}
					break;
				case cmSearchButton:
					if(Command && event.message.infoPtr == reinterpret_cast<void *>(Command)) {
						clearEvent(event);
					}
					break;
				case cmSearchSupplementButton: // @v12.7.0
					if(SupplementLinkCtrlId && event.message.infoLong == SupplementLinkCtrlId) { // @v12.8.6 event.message.infoInt-->event.message.infoLong
						clearEvent(event);
					}
					break;
				case cmInputLangChange: // @v12.6.9
					if(Command == cmKeyboardLayout) {
						if(TView::IsSubSign(P_Owner, TV_SUBSIGN_DIALOG)) {
							static_cast<TDialog *>(P_Owner)->SetupKeyboardLayoutIndicator(this);
						}
					}
					break;
				case cmKeyboardStateChange: // @v12.6.9
					if(Command == cmKbStateCapsLock) {
						if(TView::IsSubSign(P_Owner, TV_SUBSIGN_DIALOG)) {
							static_cast<TDialog *>(P_Owner)->SetupKeyboardStateCapsLockIndicator(this);
						}
					}
					break;
			}
			break;
	}
}

void TButton::SetText(const char * pText)
{
	Text = pText;
	if(Parent && Id)
		TView::SSetWindowText(getHandle(), Text);
}

void TButton::MakeDefault(bool enable, bool sendMsg)
{
	if(sendMsg) {
		if(!(SpcFlags & spcfDefault))
			TView::messageBroadcast(P_Owner, enable ? cmGrabDefault : cmReleaseDefault, this);
		if(enable)
			::SendMessageW(Parent, DM_SETDEFID, (WPARAM)Id, 0);
	}
	SETFLAG(SpcFlags, spcfDefault, enable);
}

void TButton::setState(uint aState, bool enable)
{
	TView::setState(aState, enable);
	if(aState & (sfSelected|sfActive|sfHover)) { // @v12.5.3 sfHover
		// @v12.5.3 Draw_();
		// @v12.5.3 {
		HWND   h_wnd = getHandle();
		if(h_wnd) {
			::InvalidateRect(h_wnd, 0, TRUE);
			::UpdateWindow(h_wnd);
		}
		// } @v12.5.3
	}
	if(aState & sfFocused)
		MakeDefault(enable);
}

int TButton::TransmitData(int dir, void * pData)
{
	int    s = 0;
	if(dir > 0) {
		Text = static_cast<const char *>(pData);
		TView::SSetWindowText(GetDlgItem(Parent, Id), Text);
	}
	else
		s = TView::TransmitData(dir, pData);
	return s;
}

void TButton::Press()
{
	if(!IsInState(sfDisabled)) {
		bool   done = false;
		if(oneof5(SupplementRole, SUiCtrlSupplement::kDateCalendar, SUiCtrlSupplement::kDateRangeCalendar, SUiCtrlSupplement::kTime, 
			SUiCtrlSupplement::kCalc, SUiCtrlSupplement::kPasswordRig)) {
			// @v12.5.5 SUiCtrlSupplement::kCalc
			if(P_Owner && SupplementLinkCtrlId) {
				TView * p_view = P_Owner->getCtrlView(SupplementLinkCtrlId);
				if(TView::IsSubSign(p_view, TV_SUBSIGN_INPUTLINE)) {
					SlExtraProcBlock epb;
					SLS.GetExtraProcBlock(&epb);
					if(epb.F_UiSupplementWindow) {
						bool   is_data_type_valid = false;
						TInputLine * p_il = static_cast<TInputLine *>(p_view);
						const TYPEID il_type_id = p_il->getType();
						SUiCtrlSupplement::DataBlock dblk;
						if(SupplementRole == SUiCtrlSupplement::kDateCalendar) {
							if(il_type_id == T_DATE) {
								p_il->TransmitData(-1, &dblk.Dtm.d);
								is_data_type_valid = true;
							}
							else if(GETSTYPE(il_type_id) == S_ZSTRING) {
							}
						}
						else if(SupplementRole == SUiCtrlSupplement::kDateRangeCalendar) {
							p_il->GetDateRange(0, &dblk.Period);
							is_data_type_valid = true;
						}
						else if(SupplementRole == SUiCtrlSupplement::kTime) {
							if(il_type_id == T_TIME) {
								p_il->TransmitData(-1, &dblk.Dtm.t);
								is_data_type_valid = true;
							}
							else if(GETSTYPE(il_type_id) == S_ZSTRING) {
							}
						}
						else if(SupplementRole == SUiCtrlSupplement::kCalc) { // @v12.5.5
							if(il_type_id == T_DOUBLE) {
								//p_il->TransmitData(-1, &dblk.Dtm.t);
								is_data_type_valid = true;
							}
							if(il_type_id == T_FLOAT) {
								is_data_type_valid = true;
							}
							if(il_type_id == T_INT32) {
								is_data_type_valid = true;
							}
							if(il_type_id == T_INT16) {
								is_data_type_valid = true;
							}
						}
						else if(SupplementRole == SUiCtrlSupplement::kPasswordRig) { // @v12.6.9
							HWND   h_wnd = p_il->getHandle();
							if(h_wnd && p_il->GetSpcFlags() & TInputLine::spcfPassword) {
								LRESULT pwc = ::SendMessageW(h_wnd, EM_GETPASSWORDCHAR, 0, 0);
								::SendMessageW(h_wnd, EM_SETPASSWORDCHAR, (pwc == 0) ? SlConst::DefaultPasswordSymbU : 0, 0);
								::InvalidateRect(h_wnd, NULL, TRUE); 
								SetBitmap((pwc == 0) ? PPDV_PASSWORDSHOW01 : PPDV_PASSWORDHIDE01);
							}
						}
						if(is_data_type_valid) {
							done = true;
							const   int swr = epb.F_UiSupplementWindow(SupplementRole, P_Owner, SupplementLinkCtrlId, &dblk);
							if(swr > 0) {
								//ok = SetupDate(dblk.Dtm.d);
								if(SupplementRole == SUiCtrlSupplement::kDateCalendar) {
									if(il_type_id == T_DATE) {
										p_il->TransmitData(+1, &dblk.Dtm.d);
										is_data_type_valid = true;
									}
									else if(GETSTYPE(il_type_id) == S_ZSTRING) {
									}
								}
								else if(SupplementRole == SUiCtrlSupplement::kDateRangeCalendar) {
									p_il->SetDateRange(&dblk.Period);
								}
								else if(SupplementRole == SUiCtrlSupplement::kTime) {
									if(il_type_id == T_TIME) {
										p_il->TransmitData(+1, &dblk.Dtm.t);
										is_data_type_valid = true;
									}
									else if(GETSTYPE(il_type_id) == S_ZSTRING) {
									}
								}
							}
						}
					}
				}
			}
		}
		if(!done) {
			if(SpcFlags & spcfBroadcast)
				TView::messageBroadcast(P_Owner, Command, this);
			else
				MessageCommandToOwner(Command);
		}
	}
}
//
// TInputLine
//
/*static*/const wchar_t * TInputLine::WndClsName = L"Edit";

TInputLine::InputStat::InputStat() : Last(0), TmSum(0), TmSqSum(0)
{
}

TInputLine::InputStat & TInputLine::InputStat::Z()
{
	Last = 0;
	TmSum = 0.0;
	TmSqSum = 0.0;
	return *this;
}

void TInputLine::InputStat::CheckIn()
{
	const clock_t c = clock();
	if(!Last) {
		Last = c;
		TmSum = 0.0;
		TmSqSum = 0.0;
	}
	else {
		const clock_t diff = (c - Last);
		TmSum += diff;
		TmSqSum += (diff*diff);
		Last = c;
	}
}

/*static*/LRESULT CALLBACK TInputLine::DlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) // @callback(DLGPROC)
{
	TInputLine * p_view = static_cast<TInputLine *>(TView::GetWindowUserData(hWnd));
	switch(uMsg) {
		case WM_DESTROY: 
			if(p_view) {
				if(p_view->Format & STRF_PASSWORD) { // @v12.6.5
					p_view->Data.Obfuscate(); 
				}
				p_view->OnDestroy(hWnd);
			}
			return 0;
		case WM_GETDLGCODE: // @v12.7.8
			{
				const  MSG * p_msg = reinterpret_cast<const MSG *>(lParam);
				if(p_msg && p_view) {
					if(p_msg->message == WM_KEYDOWN && p_msg->wParam == VK_RETURN && (p_view->SpcFlags & spcfSendReturnToOwner)) {
						return DLGC_WANTMESSAGE;
					}
				}
			}
			break;
		case WM_COMMAND:
			if(HIWORD(wParam) == 1) {
				::SendMessageW(APPL->H_TopOfStack, uMsg, wParam, lParam);
			}
			break;
		case WM_CHAR:
			if(p_view) {
				if(p_view->GetCombo() || p_view->HasWordSelector()) {
					if(!oneof2(wParam, VK_ESCAPE, VK_RETURN)) {
						if(!oneof2(wParam, '+', '-'))
							p_view->SendToParent(hWnd, uMsg, wParam, reinterpret_cast<LPARAM>(hWnd));
						return 0;
					}
				}
			}
			break;
		case WM_KEYUP: 
			CALLPTRMEMB(p_view, SendToParent(hWnd, uMsg, wParam, reinterpret_cast<LPARAM>(hWnd)));
			break;
		case WM_SYSKEYDOWN:
		case WM_KEYDOWN:
			if(p_view) {
				const  long _style = TView::SGetWindowStyle(hWnd);
				const  bool _is_multi_line = LOGIC(_style & ES_MULTILINE);
				const  bool is_ws_visible = p_view->IsWsVisible();
				const  int  _k = wParam;
				if((GetKeyState(VK_MENU) & 0x8000) && oneof4(_k, VK_LEFT, VK_RIGHT, VK_UP, VK_DOWN)) { // @v12.5.7 комбинации alt-left, alt-up, alt-right, alt-down уходят родителю
					if(p_view && p_view->P_Owner) {
						p_view->P_Owner->TView::HandleKeyboardEvent(LOWORD(wParam));
						return 0;
					}
				}
				else if(_k == VK_DOWN) {
					if(p_view->P_WordSel) {
						if(is_ws_visible)
							p_view->P_WordSel->Activate();
						else if(p_view->P_OuterWordSelBlk && p_view->P_OuterWordSelBlk->Flags & WordSel_ExtraBlock::fFreeText)
							p_view->P_WordSel->ViewRecent();
					}
				}
				else if(is_ws_visible && _k == VK_ESCAPE) {
					//p_view->SendToParent(hWnd, WM_COMMAND, MAKEWPARAM(IDCANCEL, BN_CLICKED), p_view->Id);
				}
				else if(is_ws_visible && _k == VK_RETURN) {
				}
				// @v12.5.7 (заменил один сложный услоный блок на несколько простых) {
				if(_k >= VK_F1 && _k <= VK_F12) {
					p_view->SendToParent(hWnd, WM_VKEYTOITEM, MAKELPARAM((WORD)_k, 0), reinterpret_cast<LPARAM>(hWnd));
					return 0;
				}
				else if(!_is_multi_line && oneof6(_k, VK_ADD, VK_SUBTRACT, VK_DOWN, VK_UP, VK_PRIOR, VK_NEXT)) {
					p_view->SendToParent(hWnd, WM_VKEYTOITEM, MAKELPARAM((WORD)_k, 0), reinterpret_cast<LPARAM>(hWnd));
					return 0;
				}
				else if(_k == VK_DELETE && (p_view->GetCombo() || p_view->HasWordSelector())) {
					p_view->SendToParent(hWnd, WM_VKEYTOITEM, MAKELPARAM((WORD)_k, 0), reinterpret_cast<LPARAM>(hWnd));
					return 0;
				}
				else if(_k == VK_RETURN && (GetKeyState(VK_CONTROL) & 0x8000)) {
					p_view->SendToParent(hWnd, WM_VKEYTOITEM, MAKELPARAM((WORD)_k, 0), reinterpret_cast<LPARAM>(hWnd));
					return 0;
				}
				// } @v12.5.7 
				/* @v12.5.7
				if((_k >= VK_F1 && _k <= VK_F12) || (!_is_multi_line && oneof6(_k, VK_ADD, VK_SUBTRACT, VK_DOWN, VK_UP, VK_PRIOR, VK_NEXT)) ||
					((p_view->GetCombo() || p_view->HasWordSelector()) && _k == VK_DELETE) ||
					(_k == VK_RETURN && (GetKeyState(VK_CONTROL) & 0x8000))) {
					p_view->SendToParent(hWnd, WM_VKEYTOITEM, MAKELPARAM((WORD)_k, 0), reinterpret_cast<LPARAM>(hWnd));
					return 0;
				}*/
				else {
					bool   local_skip = false;
					if(_k == VK_ESCAPE)
						local_skip = true;
					else if(_k == VK_RETURN) {
						if(!(p_view->SpcFlags & spcfSendReturnToOwner) || (p_view->SpcFlags & spcfWantReturn))
							local_skip = true;
					}
					if(!local_skip) {
						p_view->SendToParent(hWnd, WM_USER_KEYDOWN, MAKELPARAM((WORD)_k, 0), reinterpret_cast<LPARAM>(hWnd));
					}
				}
			}
			break;
		case WM_LBUTTONDBLCLK:
			CALLPTRMEMB(p_view, MessageCommandToOwner(cmInputDblClk));
			break;
		case WM_MBUTTONDOWN:
			if(p_view->GetCombo() || p_view->HasWordSelector()) {
				p_view->SendToParent(hWnd, WM_VKEYTOITEM, MAKELPARAM((WORD)VK_DELETE, 0), reinterpret_cast<LPARAM>(hWnd));
				return 0;
			}
			break;
		case WM_MOUSEWHEEL:
			if(p_view->GetCombo())
				p_view->SendToParent(hWnd, WM_VKEYTOITEM, MAKELPARAM((WORD)VK_DOWN, 0), reinterpret_cast<LPARAM>(hWnd));
			else
				p_view->OnMouseWheel((short)HIWORD(wParam));
			break;
		// @v12.7.7 {
		case WM_MOUSEMOVE:
			if(p_view)
				p_view->RegisterMouseTracking(1, 500);
			break;
		case WM_MOUSEHOVER:
			if(p_view) {
				p_view->setState(sfHover, true);
				TView::messageCommand(p_view->P_Owner, cmMouseHoverCtrl, p_view);
			}
			break;
		case WM_MOUSELEAVE:
			if(p_view)
				p_view->setState(sfHover, false);
			break;
		// } @v12.7.7 
		case WM_SETFOCUS:
		case WM_KILLFOCUS:
			if(p_view->IsInState(sfMsgToParent))
				TDialog::DialogProc(GetParent(hWnd), uMsg, wParam, reinterpret_cast<LPARAM>(hWnd));
			{
				const int wvs = APPL->GetUiSettings().WindowViewStyle;
				if(oneof2(wvs, UserInterfaceSettings::wndVKFancy, UserInterfaceSettings::wndVKVector))
					SetWindowPos(hWnd, 0, 0, 0, 0, 0, SWP_NOMOVE|SWP_NOSIZE|SWP_NOZORDER|SWP_NOOWNERZORDER|SWP_NOACTIVATE|SWP_FRAMECHANGED|SWP_DRAWFRAME);
			}
			break;
		case WM_PASTE:
			if(p_view) {
				// @v12.6.5 {
				if(p_view->Format & STRF_PASSWORD) {
					// return 0; // Блокируем вставку для пароля //
					p_view->OnPaste(); // Не уверен: многие практикую вставку пароля. Если отключу - будут проблемы.
				}
				else // } @v12.6.5 
				{
					p_view->OnPaste();
				}
			}
			break;
		// @v12.6.5 {
		case WM_COPY:
		case WM_CUT:
			if(p_view) {
				if(p_view->Format & STRF_PASSWORD) {
					return 0;  // Блокируем копирование пароля //
				}
			}
			break;
		case WM_UNDO:
		case EM_UNDO:
			if(p_view) {
				if(p_view->Format & STRF_PASSWORD) {
					return 0;  // Блокируем откат ввода пароля // 
				}
			}
			break;
		case WM_GETTEXT:
			if(p_view) {
				if(p_view->Format & STRF_PASSWORD) {
					; // @todo Тут надо как-то защититься от того, что чужой процесс либо червяк внутри нашего процесса прочтет содержимое поля.
				}
			}
			break;
		// } @v12.6.5 
		case WM_NCPAINT:
			{
				/*
					DRAWITEMSTRUCT * p_dis = reinterpret_cast<DRAWITEMSTRUCT *>(lParam);
					TDrawItemData di;
					di.CtlType = p_dis->CtlType;
					di.CtlID   = p_dis->CtlID;
					di.ItemID  = p_dis->itemID;
					di.ItemAction = p_dis->itemAction;
					di.ItemState  = p_dis->itemState;
					di.H_Item   = p_dis->hwndItem;
					di.H_DC     = p_dis->hDC;
					di.ItemRect = p_dis->rcItem;
					di.P_View   = getCtrlView(LOWORD(di.CtlID));
					di.ItemData = p_dis->itemData;
				*/ 
				HWND   focus_hwnd = GetFocus();
				DRAWITEMSTRUCT di;
				MEMSZERO(di);
				di.CtlType = ODT_EDIT;
				di.CtlID = GetDlgCtrlID(hWnd);
				di.hDC = GetWindowDC(hWnd);
				di.itemID = 0;
				di.itemAction = ODA_DRAWENTIRE; // @v12.3.3
				GetWindowRect(hWnd, &di.rcItem);
				di.rcItem.right  -= di.rcItem.left;
				di.rcItem.bottom -= di.rcItem.top;
				di.rcItem.left    = 0;
				di.rcItem.top     = 0;
				SETFLAG(di.itemState, ODS_FOCUS, focus_hwnd == hWnd);
				SETFLAG(di.itemState, ODS_DISABLED, !IsWindowEnabled(hWnd));
				// @v12.3.3 {
				if(p_view->P_Combo)
					di.itemState |= ODS_COMBOBOXEDIT;
				// } @v12.3.3 
				lParam = reinterpret_cast<LPARAM>(&di);
				if(APPL->DrawControl(hWnd, uMsg, wParam, reinterpret_cast<LPARAM>(&di)) > 0) {
					ReleaseDC(hWnd, di.hDC);
					/* Если в DrawControl используется RoundRect, то этот кусок необходимо включить в код
					InvalidateRect(hWnd, 0, TRUE);
					UpdateWindow(hWnd);
					*/
					return 0;
				}
				ReleaseDC(hWnd, di.hDC);
			}
			break;
		/*
		case WM_INPUTLANGCHANGE: // @v6.4.4 AHTOXA
			if(p_view->IsInState(sfMsgToParent))
				PostMessage(GetParent(hWnd), uMsg, wParam, lParam);
			break;
		*/
	}
	return (p_view && p_view->PrevWindowProc && p_view->PrevWindowProc != TInputLine::DlgProc) ? 
		::CallWindowProcW(p_view->PrevWindowProc, hWnd, uMsg, wParam, lParam) : 0;
}

int TInputLine::OnPaste()
{
	InlSt |= stPaste;
	if(HasWordSelector()) {
		SString symb;
		if(::OpenClipboard(0)) {
			HANDLE h_cb = ::GetClipboardData(CF_TEXT);
			if(h_cb) {
				wchar_t * p_str = static_cast<wchar_t *>(::GlobalLock(h_cb));
				if(p_str) {
					(symb = SUcSwitchW(p_str)).Transf(CTRANSF_OUTER_TO_INNER);
					::GlobalUnlock(h_cb);
				}
			}
			::CloseClipboard();
		}
		UiSearchTextBlock::ExecDialog(getHandle(), 0, symb, 1, P_WordSelBlk, 0);
	}
	return -1;
}

int TInputLine::OnMouseWheel(int delta)
{
	int    ok = -1;
	if(delta && !IsInState(sfReadOnly)) {
		if(GETSTYPE(Type) == S_DATE) {
			LDATE dt;
			TransmitData(-1, &dt);
			SETIFZ(dt, getcurdate_());
			dt = plusdate(dt, (delta > 0) ? +1 : -1);
			TransmitData(+1, &dt);
			ok = 1;
		}
		else if(GETSTYPE(Type) == S_INT) {
			size_t sz = GETSSIZE(Type);
			long   i = 0;
			TransmitData(-1, &i);
			i += (delta > 0) ? +1 : -1;
			TransmitData(+1, &i);
			ok = 1;
		}
		else if(GETSTYPE(Type) == S_FLOAT) {
			int p = GETSPRECD(Type);
			if(!p) {
				double v = 0.0;
				if(GETSSIZED(Type) == 8)
					TransmitData(-1, &v);
				else if(GETSSIZED(Type) == 4) {
					float f = 0.0f;
					TransmitData(-1, &f);
					v = static_cast<double>(f);
				}
				v += (delta > 0) ? +1.0 : -1.0;
				if(GETSSIZED(Type) == 8) {
					TransmitData(+1, &v);
					ok = 1;
				}
				else if(GETSSIZED(Type) == 4) {
					float f = static_cast<float>(v);
					TransmitData(+1, &f);
					ok = 1;
				}
			}
		}
	}
	return ok;
}

int TInputLine::Implement_GetText()
{
	constexpr uint32 default_len_limit = 4096-1;
	int    ok = 1;
	HWND   h_wnd = GetDlgItem(Parent, Id);
	if(h_wnd) {
		const  size_t max_len = GetMaxLen(); // MaxLen-->GetMaxLen()
		// @v12.6.11 {
		if(ViewOptions & ofUtf8) {
			TView::SGetWindowTextUtf8(h_wnd, Data);
			uint   _lenutf8 = Data.LenUtf8();
			if(max_len > 0) {
				if(_lenutf8 > max_len) {
					Data.TrimUtf8(max_len);
				}
			}
			else if(_lenutf8 > default_len_limit) {
				Data.TrimUtf8(default_len_limit);
			}
		}
		else // } @v12.6.11 
		{
			TView::SGetWindowText(h_wnd, Data);
			Data.Transf(CTRANSF_OUTER_TO_INNER);
			Data.Trim((max_len > 0) ? max_len : default_len_limit);
		}
	}
	else
		ok = 0;
	return ok;
}

void TInputLine::SetupPasswordProtection(void * pThisHandle, void * pParentHandle)
{
	HWND   hw_parent = static_cast<HWND>(pParentHandle);
	HWND   hw_this = static_cast<HWND>(pThisHandle);
	// @v12.6.5 ::SendDlgItemMessageW(hw_parent, Id, EM_SETPASSWORDCHAR, SlConst::DefaultPasswordSymb, 0);
	// @v12.6.5 {
	{
		long   style = ::GetWindowLongW(hw_this, GWL_STYLE);
		if(!(style & ES_PASSWORD)) {
			style |= ES_PASSWORD;
			::SetWindowLongW(hw_this, GWL_STYLE, style);
		}
		::SendDlgItemMessageW(hw_parent, Id, EM_SETPASSWORDCHAR, SlConst::DefaultPasswordSymbU, 0);
		::SendDlgItemMessageW(hw_parent, Id, EM_EMPTYUNDOBUFFER, 0, 0);
	}
	{
		typedef BOOL (WINAPI * Fn_SetWindowDisplayAffinity)(HWND, DWORD);
		SDynLibrary lib_user32("user32.dll");
		if(lib_user32.IsValid()) {
			Fn_SetWindowDisplayAffinity procSetWindowDisplayAffinity = reinterpret_cast<Fn_SetWindowDisplayAffinity>(lib_user32.GetProcAddr("SetWindowDisplayAffinity"));
			if(procSetWindowDisplayAffinity) {
#ifndef WDA_EXCLUDEFROMCAPTURE
	#define WDA_EXCLUDEFROMCAPTURE 0x00000011 // WinUser.h (Win10 2004+)
#endif
				procSetWindowDisplayAffinity(hw_this, WDA_EXCLUDEFROMCAPTURE);
			}
		}
	}
	// } @v12.6.5 
}

void TInputLine::Setup(void * pThisHandle, void * pParentHandle)
{
	HWND   hw_parent = static_cast<HWND>(pParentHandle);
	HWND   hw_this = static_cast<HWND>(pThisHandle);
	::SendDlgItemMessageW(hw_parent, Id, EM_SETLIMITTEXT, MaxLen ? (MaxLen-1) : 0, 0);
	if(Format & STRF_PASSWORD) {
		SetupPasswordProtection(pThisHandle, pParentHandle);
	}
	Draw_();
	TView::SetWindowProp(hw_this, GWLP_USERDATA, this);
	if(PrevWindowProc != TInputLine::DlgProc) { // @v12.3.3
		PrevWindowProc = static_cast<WNDPROC>(TView::SetWindowProp(hw_this, GWLP_WNDPROC, TInputLine::DlgProc));
	}
	if(TView::SGetWindowStyle(hw_this) & ES_READONLY)
		Sf |= sfReadOnly;
}

int TInputLine::handleWindowsMessage(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch(uMsg) {
		case WM_INITDIALOG:
			Setup(getHandle(), Parent);
			break;
		case WM_VKEYTOITEM:
			if(wParam == VK_DOWN) {
				TView::messageKeyDown(P_Owner, kbDown);
				CALLPTRMEMB(P_Combo, handleWindowsMessage(WM_COMMAND, 0, 0));
			}
			else if(oneof3(wParam, VK_UP, VK_PRIOR, VK_NEXT) && P_Owner) {
				TView::messageKeyDown(P_Owner, (wParam == VK_UP) ? kbUp : ((wParam == VK_PRIOR) ? kbPgUp : kbPgDn));
			}
			else if(wParam == VK_DELETE) {
				if(P_Combo)
					P_Combo->handleWindowsMessage(WM_USER_COMBO_CLEAR, wParam, lParam);
				else if(HasWordSelector())
					P_WordSelBlk->SetupData(0);
				else
					return 0;
			}
			else
				return 0;
			return -2;
		case WM_KEYUP:
			Implement_GetText();
			MessageCommandToOwner(cmInputUpdatedByBtn);
			return 0;
		case WM_CHAR:
			if(P_Combo)
				P_Combo->handleWindowsMessage(WM_USER_COMBO_ACTIVATEBYCHAR, wParam, lParam);
			else if(HasWordSelector()) {
				assert(P_WordSelBlk);
				if(P_WordSelBlk->Flags & WordSel_ExtraBlock::fFreeText) {
					/*if(P_WordSel) {
						P_WordSel->Refresh(Data);
					}*/
				}
				else {
					SString & r_symb = SLS.AcquireRvlStr();
					r_symb.CatChar(static_cast<char>(wParam));
					UiSearchTextBlock::ExecDialog(getHandle(), 0, r_symb, 1, P_WordSelBlk, 0);
				}
			}
			break;
		case WM_COMMAND:
			if(HIWORD(wParam) == EN_CHANGE) {
				const uint prev_len = Data.Len();
				Implement_GetText();
				if(Data.Len() == (prev_len+1)) {
					InlSt |= stSerialized; // @SevaSob @v11.4.02
					if(InlSt & stSerialized)
						Stat.CheckIn();
					else if(prev_len == 0) {
						Stat.Z().CheckIn();
						//InlSt |= stSerialized; @SevaSob @v11.4.02
					}
				}
				else {
					InlSt &= ~stSerialized;
					Stat.Z();
					if(Data.Len() == 0)
						InlSt &= ~stPaste;
				}
				if(!(InlSt & stDataSetting)) { // @v12.7.9 @condition
					CALLPTRMEMB(P_WordSel, Refresh(Data));
				}
				MessageCommandToOwner(cmInputUpdated);
			}
			break;
	 }
	 return 1;
}

void TInputLine::Init()
{
	SubSign = TV_SUBSIGN_INPUTLINE;
	MaxLen = DEFAULT_MAX_LEN;
	Sf      |= sfMsgToParent;
	ViewOptions |= ofSelectable;
	Format   = 0;
	Type     = 0;
	P_Combo = 0;
	InlSt = stValidStr;
}

TInputLine::TInputLine(const TRect & rBounds, uint spcFlags, TYPEID typ, long fmt) : TView(rBounds), Helper_WordSelector(0, 0), SpcFlags(spcFlags)
{
	TInputLine::Init();
	MaxLen = SFMTLEN(fmt);
	Format = fmt;
	Type   = typ;
}

TInputLine::~TInputLine() 
{ 
	RestoreOnDestruction(); 
}

const char * TInputLine::getText() { return Data.cptr(); }

bool TInputLine::SetupMaxTextLen(uint maxTextLen)
{
	bool   ok = true;
	if(maxTextLen < UINT16_MAX) {
		setFormat(MKSFMT(maxTextLen, 0));
		setType(MKSTYPE(S_ZSTRING, maxTextLen));
		setMaxLen(maxTextLen);
	}
	else
		ok = false;
	return ok;
}

size_t TInputLine::GetMaxLen() const
{
	size_t result = MaxLen;
	// @v12.6.0 {
	const  long st = getType();
	if(GETSTYPE(st) == S_ZSTRING) {
		const  size_t ss = GETSSIZE(st);
		SETMAX(result, ss);
	}
	// } @v12.6.0 
	return result;
}

void TInputLine::setMaxLen(int newMaxLen)
{
	MaxLen = newMaxLen;
	::SendDlgItemMessage(Parent, Id, EM_SETLIMITTEXT, (MaxLen > 0) ? (MaxLen-1) : 0, 0);
}

void TInputLine::selectAll(int enable)
{
	::SendDlgItemMessage(Parent, Id, EM_SETSEL, enable ? 0 : -1, -1);
}

void TInputLine::setupCombo(ComboBox * pCombo)
{
	P_Combo = pCombo;
	CALLPTRMEMB(pCombo, SetLink(this));
}

void TInputLine::setupFreeTextWordSelector(WordSel_ExtraBlock * pBlk)
{
	ZDELETE(Helper_WordSelector::P_WordSel);
	Helper_WordSelector::P_OuterWordSelBlk = pBlk;
	if(pBlk) {
		Helper_WordSelector::P_WordSel = new WordSelector(Helper_WordSelector::P_OuterWordSelBlk);
	}
	Helper_WordSelector::InputCtlId = Id;
}

void TInputLine::disableDeleteSelection(int _disable)
{
	SETFLAG(InlSt, stDisableDelSel, _disable);
	::SendDlgItemMessageW(Parent, Id, EM_SETSEL, -1, -1);
}

void TInputLine::Implement_Draw()
{
	HWND   h_wnd = getHandle();
	if(h_wnd) {
		if(Data.IsLegalUtf8() && !Data.IsCp866()) { // @v12.6.6 // @v12.6.9 некоторые осмысленные сочетания cp866-строк могут трактоваться как легальные utf8-строки (&& !Data.IsCp866())
			TView::SSetWindowTextUtf8(h_wnd, Data);
		}
		else {
			TView::SSetWindowText(h_wnd, SString(Data).Transf(CTRANSF_INNER_TO_OUTER));
		}
		if(IsInState(sfSelected)) {
			// @v12.6.11 ::SendDlgItemMessageW(Parent, Id, EM_SETSEL, (InlSt & stDisableDelSel) ? -1 : 0, -1);
			::SendMessageW(h_wnd, EM_SETSEL, (InlSt & stDisableDelSel) ? -1 : 0, -1); // @v12.6.11
		}
		if(InlSt & stDisableDelSel) {
			// @v12.6.11 ::SendDlgItemMessageW(Parent, Id, WM_KEYDOWN, VK_END, 0);
			::SendMessageW(h_wnd, WM_KEYDOWN, VK_END, 0); // @v12.6.11
		}
	}
}

void TInputLine::setType(TYPEID typ)
{
	Type = typ;
	setMaxLen(SFMTLEN(Format));
}

void TInputLine::setFormat(long f)
{
	if(f != Format) {
		char   buf[4096]; // @v12.5.10 [1024]-->[4096]
		TransmitData(-1, buf);
		Format = f;
		setMaxLen(SFMTLEN(Format));
		if(Format & STRF_PASSWORD) {
			// @v12.6.5 SendDlgItemMessageW(Parent, Id, EM_SETPASSWORDCHAR, SlConst::DefaultPasswordSymb, 0);
			SetupPasswordProtection(getHandle(), Parent); // @v12.6.5
		}
		TransmitData(+1, buf);
	}
}

int TInputLine::TransmitData(int dir, void * pData)
{
	int    s = stsize(Type);
	SString temp_buf;
	if(dir > 0) {
		if(HasWordSelector() && !P_WordSelBlk->IsTextMode()) {
			P_WordSelBlk->SetupData(pData ? *static_cast<long *>(pData) : 0);
		}
		else {
			/* @v12.5.10 
			char   temp[4096];
			if(pData == 0)
				temp[0] = 0;
			else {
				const long f = MKSFMTD(0, SFMTPRC(Format), SFMTFLAG(Format)) & ~(SFALIGNMASK|STRF_PASSWORD);
				sttostr(Type, pData, f, temp);
			}
			setText(temp);
			*/
			// @v12.5.10 {
			if(pData) {
				const long f = MKSFMTD(0, SFMTPRC(Format), SFMTFLAG(Format)) & ~(SFALIGNMASK|STRF_PASSWORD);
				sttosstr(Type, pData, f, temp_buf);
			}
			setText(temp_buf);
			// } @v12.5.10 
		}
	}
	else if(dir < 0) {
		if(P_Combo) {
			s = P_Combo->TransmitData(dir, pData);
		}
		else if(HasWordSelector() && !P_WordSelBlk->IsTextMode()) {
			long   id = 0L;
			P_WordSelBlk->GetData(&id, temp_buf);
			s = 4;
			ASSIGN_PTR(static_cast<long *>(pData), id);
		}
		else {
			if(Data.cptr() == 0)
				Data.Space().Z();
			SETFLAG(InlSt, stValidStr, stfromstr(Type, pData, Format, Data));
		}
	}
	return s;
}

size_t TInputLine::getCaret()
{
	POINT p;
	GetCaretPos(&p);
	const DWORD c = ::SendMessageW(getHandle(), EM_CHARFROMPOS, 0, MAKELPARAM(p.x, p.y));
	return LoWord(c);
}

void TInputLine::setCaret(size_t pos)
{
	const DWORD c = ::SendMessageW(getHandle(), EM_POSFROMCHAR, pos, pos /**/);
	SetCaretPos(LoWord(c), HiWord(c));
}

void TInputLine::getText(SString & rBuf) const
{
	rBuf = Data;
}

void TInputLine::setText(const char * b)
{
	InlSt |= stDataSetting; // @v12.7.9
	(Data = b).Strip();
	if(MaxLen)
		Data.Trim(MaxLen).Strip();
	Draw_();
	InlSt &= ~stDataSetting; // @v12.7.9
}

IMPL_HANDLE_EVENT(TInputLine)
{
	TView::handleEvent(event);
	if(event.isCmd(cmDraw)) {
		Implement_Draw();
	}
	else if(event.isCmd(cmNotifyCommit)) {
		CALLPTRMEMB(P_OuterWordSelBlk, OnAcceptInput(Data, 0));
	}
	else if(event.isCmd(cmSetBounds)) {
		TView::HandleCmSetBounds(event);
	}
	else if(TVCOMMAND && IsInState(sfSelected)) {
		if(event.message.infoPtr) {
			if(event.message.command == cmGetFocusedNumber)
				*static_cast<double *>(event.message.infoPtr) = Data.ToReal();
			else if(event.message.command == cmGetFocusedText)
				Data.CopyTo_Unsafe(static_cast<char *>(event.message.infoPtr));
			else
				return;
		}
		else
			return;
	}
	else
		return;
	clearEvent(event);
}

void TInputLine::setState(uint newState, bool enable)
{
	TView::setState(newState, enable);
	HWND   h_wnd = getHandle();
	if(newState == sfReadOnly)
		::SendMessageW(h_wnd, EM_SETREADONLY, enable, 0);
	// @v12.4.7 {
	if(newState == sfVisible) {
		if(Parent) {
			SlExtraProcBlock epb;
			SLS.GetExtraProcBlock(&epb);
			if(epb.F_UiFindSupplementWindow) {
				const int supplement_type_list[] = {
					SUiCtrlSupplement::kDateCalendar, SUiCtrlSupplement::kDateRangeCalendar, SUiCtrlSupplement::kTime
				}; // @v12.5.2 SUiCtrlSupplement::kTime
				HWND h_parent = Parent;
				for(uint i = 0; i < SIZEOFARRAY(supplement_type_list); i++) {
					const  int st = supplement_type_list[i];
					void * h_ctl = epb.F_UiFindSupplementWindow(st, Parent, Id);
					if(h_ctl) {
						if(newState & sfVisible) {
							::ShowWindow(reinterpret_cast<HWND>(h_ctl), enable ? SW_SHOW : SW_HIDE);
						}
					}
				}
			}
		}
	}
	// } @v12.4.7 
	// @v12.3.7 {
	if(newState & (sfSelected|sfActive|sfDisabled))
		::RedrawWindow(h_wnd, 0, 0, RDW_FRAME|RDW_INVALIDATE);
	// } @v12.3.7 
}

int TInputLine::SetIndicatorState(uint64 state, const char * pDescrUt8) // @v12.7.7
{
	const  uint64 preserve_state = IndSt.State;
	SString & r_preserve_descr = SLS.AcquireRvlStr();
	r_preserve_descr = pDescrUt8;
	if(state == 0) {
		IndSt.Z();
	}
	else {
		IndSt.State = state;
		IndSt.Descr = pDescrUt8;
	}
	return BIN(IndSt.State != preserve_state || r_preserve_descr != IndSt.Descr);
}

int TInputLine::GetIndicatorState(uint64 * pState, SString * pDescr) const // @v12.7.7
{
	ASSIGN_PTR(pState, IndSt.State);
	ASSIGN_PTR(pDescr, IndSt.Descr);
	return (IndSt.State == 0) ? 0 : 1;
}

int TInputLine::GetStatistics(Statistics * pStat) const
{
	int    ok = 1;
	if(pStat) {
		memzero(pStat, sizeof(*pStat));
		pStat->SymbCount = static_cast<int>(Data.Len());
		SETFLAG(pStat->Flags, Statistics::fSerialized, InlSt & stSerialized);
		SETFLAG(pStat->Flags, Statistics::fPaste, InlSt & stPaste);
		const int count = (pStat->SymbCount-1);
		if(count) {
			const double sum = Stat.TmSum;
			const double sq_sum = Stat.TmSqSum;
			const double mean = sum / count;
			pStat->IntervalMean = (1000.0 * mean) / CLOCKS_PER_SEC;
			if(count > 1) {
				const double var = sq_sum / count - mean * (2.0 * sum / count - mean);
		 		pStat->IntervalStdDev = (1000.0 * sqrt(var * count / (count-1))) / CLOCKS_PER_SEC;
			}
		}
	}
	else
		ok = 0;
	return ok;
}

bool TInputLine::SetDateRange(const DateRange * pData)
{
	bool   ok = false;
	if(oneof2(GETSTYPE(Type), S_ZSTRING, S_DATERANGE)) {
		SString temp_buf;
		if(pData) {
			pData->ToStr(0, temp_buf);
		}
		setText(temp_buf);
	}
	return ok;
}

bool TInputLine::GetDateRange(long strtoperiodFlags, DateRange * pData)
{
	bool   ok = false;
	DateRange period;
	period.Z();
	{
		SString temp_buf;
		getText(temp_buf);
		if(period.FromStr(temp_buf, strtoperiodFlags)) {
			if(checkdate(period.low, 1) && checkdate(period.upp, 1)) {
				const LDATE a_low = period.low.getactual(ZERODATE);
				const LDATE a_upp = period.upp.getactual(ZERODATE);
				ok = (!a_upp || !a_low || diffdate(a_upp, a_low) >= 0);
			}
		}
		if(!ok) {
			CALLPTRMEMB(P_Owner, SetCurrentView(this, normalSelect));
			SLS.SetError(SLERR_INVDATERANGETEXT, temp_buf);
		}
	}
	ASSIGN_PTR(pData, period);
	return ok;
}
//
// ComboBoxInputLine
//
ComboBoxInputLine::ComboBoxInputLine(ushort aId) : TInputLine(TRect(), 0/*spcFlags*/, 0, 0)
{
	Id = aId;
}

int ComboBoxInputLine::TransmitData(int dir, void * pData)
{
	int    s = 0;
	if(dir == 0)
		s = TInputLine::TransmitData(dir, pData);
	else if(dir > 0) {
		Data = static_cast<const char *>(pData);
		if(MaxLen)
			Data.Trim(MaxLen-1);
	}
	else if(dir < 0) {
		Implement_GetText();
	}
	return s;
}
//
// TCluster
//
TCluster::Item::Item() : Flags(0), AssociatedValue(0)
{
}

static BOOL CALLBACK ClusterDialogProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	TCluster * p_view = static_cast<TCluster *>(TView::GetWindowUserData(hWnd));
	switch(uMsg) {
		case WM_DESTROY:
			p_view->OnDestroy(hWnd);
			return 0;
		case WM_SYSKEYDOWN:
		case WM_KEYDOWN:
			if(wParam >= VK_F1 && wParam <= VK_F12 || wParam==VK_ESCAPE || (wParam == VK_RETURN && (0x8000 & GetKeyState(VK_CONTROL)))) {
				::SendMessageW(GetParent(hWnd), WM_VKEYTOITEM, MAKELPARAM((WORD)wParam, 0), reinterpret_cast<LPARAM>(hWnd));
				return 0;
			}
			else if(wParam != VK_ESCAPE && wParam != VK_RETURN)
				p_view->SendToParent(hWnd, WM_USER_KEYDOWN, MAKELPARAM((WORD)wParam, 0), reinterpret_cast<LPARAM>(hWnd));
			break;
		case WM_SETFOCUS:
		case WM_KILLFOCUS:
			TDialog::DialogProc(GetParent(hWnd), uMsg, wParam, reinterpret_cast<LPARAM>(hWnd));
			break;
		case WM_NCPAINT:
		case BM_SETCHECK:
		case WM_LBUTTONDOWN:
		case WM_LBUTTONUP:
		case WM_PAINT:
		case WM_CANCELMODE:
		case WM_ENABLE:
			/* if(p_view && p_view->Paint_(hWnd, uMsg, wParam, lParam) > 0)
				return 0;
			*/
			break;
		/*
		case WM_INPUTLANGCHANGE:
			if(p_view->IsInState(sfMsgToParent))
				PostMessage(GetParent(hWnd), uMsg, wParam, lParam);
			break;
		*/
	}
	return ::CallWindowProc(p_view->PrevWindowProc, hWnd, uMsg, wParam, lParam);
}

TCluster::TCluster(const TRect & rBounds, int clusterKind, uint spcFlags, const char * pTitle, const StringSet * pStrings) : 
	TView(rBounds), Value(0), Sel(0), Kind(clusterKind), SpcFlags(spcFlags), DisableMask(0), Text(pTitle)
{
	assert(oneof2(clusterKind, RADIOBUTTONS, CHECKBOXES));
	SubSign = TV_SUBSIGN_CLUSTER;
	ViewOptions |= (ofSelectable|ofPreProcess|ofPostProcess);
	if(pStrings) {
		SString temp_buf;
		for(uint i = 0; pStrings->get(&i, temp_buf);)
			AddItem(-1, temp_buf, 0);
	}
}

TCluster::~TCluster()
{
	//
	// Так как иногда экземпляр этого объекта разрушается до того, как будет
	// разрушено собственно окно, возвращаем назад подставную оконную процедуру.
	//
	// К сожалению, те же действия дублируются одновременно в самой подставной
	// процедуре (по сообщению WM_DESTROY). Это приводит к некоторой запутанности кода.
	//
	if(PrevWindowProc) {
		for(int i = 0; i < 33; i++) {
			HWND   h_wnd = GetDlgItem(Parent, MAKE_BUTTON_ID(Id, i+1));
			TView::SetWindowProp(h_wnd, GWLP_WNDPROC, PrevWindowProc);
		}
	}
}

IMPL_HANDLE_EVENT(TCluster)
{
	TView::handleEvent(event);
	if(event.isCmd(cmSetBounds)) { // @v12.3.5
		const  TRect * p_rc = static_cast<const TRect *>(TVINFOPTR);
		HWND   h = getHandle();
		if(h) {
			::SetWindowPos(h, 0, p_rc->a.x, p_rc->a.y, p_rc->width(), p_rc->height(), SWP_NOZORDER|SWP_NOCOPYBITS);
			ArrangeItems(DIREC_VERT, false);
			clearEvent(event);
		}
		else if(ItemList.getCount() == 1) {
			h = GetDlgItem(Parent, MAKE_BUTTON_ID(Id, 1));
			if(h) {
				::SetWindowPos(h, 0, p_rc->a.x, p_rc->a.y, p_rc->width(), p_rc->height(), SWP_NOZORDER|SWP_NOCOPYBITS);
				clearEvent(event);
			}
		}
	}
	else
		return;
	clearEvent(event);
}

#if 0 // @v9.1.3 {
/*virtual*/int TCluster::Paint_(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	int    r = 0;
	if(APPL->UICfg.WindowViewStyle >= UserInterfaceSettings::wndVKFancy) {
		int    kind = getKind();
		ushort btn_id = (ushort)GetWindowLong(hWnd, GWL_ID);
		if(uMsg == WM_LBUTTONDOWN || uMsg == BM_SETCHECK || uMsg == WM_CANCELMODE || uMsg == WM_ENABLE) {
			int updated = 0;
			if(uMsg == WM_LBUTTONDOWN) {
				press(btn_id);
				SetFocus(hWnd);
				if(kind == RADIOBUTTONS) {
					for(int i = 0; i < 33; i++) {
						int    button_id = MAKE_BUTTON_ID(Id, i+1);
						HWND   h_wnd = GetDlgItem(Parent, button_id);
						if(h_wnd) {
							InvalidateRect(h_wnd, NULL, TRUE);
							UpdateWindow(h_wnd);
						}
					}
					updated = 1;
				}
			}
			if(!updated) {
				InvalidateRect(hWnd, NULL, TRUE);
				UpdateWindow(hWnd);
			}
			r = 1;
		}
		else {
			int    checked = 0;
			int    focused = BIN(GetFocus() == hWnd);
			PAINTSTRUCT ps;
			DRAWITEMSTRUCT di;
			memzero(&di, sizeof(di));
			if(kind == RADIOBUTTONS)
				di.CtlType = ODT_RADIOBTN;
			else if(kind == CHECKBOXES)
				di.CtlType = ODT_CHECKBOX;
			checked = isChecked(btn_id);
			di.CtlID   = Id;
			di.itemID  = Id;
			di.itemAction = (GetFocus() == hWnd) ? ODA_FOCUS : ODA_DRAWENTIRE;
			SETFLAG(di.itemState, ODS_SELECTED, checked);
			SETFLAG(di.itemState, ODS_FOCUS, focused);
			SETFLAG(di.itemState, ODS_DISABLED, !isEnabled(btn_id));
			di.hwndItem = hWnd;
			GetClientRect(hWnd, &di.rcItem);
			BeginPaint(hWnd, (LPPAINTSTRUCT)&ps);
			di.hDC = ps.hdc;
			r = APPL->DrawControl(GetParent(hWnd), WM_DRAWITEM, 0, (LPARAM)&di);
			EndPaint(hWnd, (LPPAINTSTRUCT)&ps);
			ReleaseDC(hWnd, di.hDC);
		}
	}
	return r;
}
#endif // } 0 @v9.1.3

void TCluster::ArrangeItems(int direction, bool tuneOnInit)
{
	const uint items_count = getNumItems();
	HWND hw_cluster = getHandle();
	HWND hw_parent = hw_cluster ? ::GetParent(hw_cluster) : 0;
	if(hw_parent) {
		RECT   rc_cluster;
		::GetWindowRect(hw_cluster, &rc_cluster);
		if(direction == DIREC_VERT || direction <= 0) {
			const float fixed_item_y = TCluster::DefItemHeight;
			const float item_gap_y = TCluster::DefItemVerticalGap;
			const float padding_top = /*(lp.Padding.a.y > 0.0f) ? lp.Padding.a.y :*/TCluster::DefClusterPaddigTop;
			const float padding_left = /*(lp.Padding.a.x > 0.0f) ? lp.Padding.a.x :*/TCluster::DefClusterPaddigLeft;
			const float padding_right = /*(lp.Padding.b.x > 0.0f) ? lp.Padding.b.x :*/2.0f;
			const float max_item_width = (rc_cluster.right - rc_cluster.left) - padding_left - padding_right;
			int16  first_left = tuneOnInit ? 0 : 4;
			int    next_y = rc_cluster.top + static_cast<int>(padding_top);
			TRect  rc_prev; // Координаты предыдущего элемента
			for(uint i = 0; i < items_count; i++) {
				int    button_id = MAKE_BUTTON_ID(Id, i+1);
				HWND   h_wnd = GetDlgItem(Parent, button_id);
				if(h_wnd) {
					int    y_offs = 0;
					RECT   rc_temp;
					::GetWindowRect(h_wnd, &rc_temp);
					TRect rc_item(rc_temp);
					if(tuneOnInit) {
						if(!i)
							first_left = rc_item.a.x;
						else {
							const int min_gap_y = 1;
							if((rc_item.a.y - rc_prev.b.y) < min_gap_y)
								y_offs = rc_prev.b.y + min_gap_y - rc_item.a.y;
							if(y_offs || rc_item.a.x != first_left) {
								POINT   pt_lu;
								pt_lu.x = first_left; // rc_item.a.x;
								pt_lu.y = rc_item.a.y + y_offs;
								MapWindowPoints(NULL, hw_parent, &pt_lu, 1);
								::MoveWindow(h_wnd, pt_lu.x, pt_lu.y, rc_item.width(), rc_item.height(), FALSE);
								::GetWindowRect(h_wnd, &rc_temp);
								rc_item = rc_temp;
							}
						}
						rc_prev = rc_item;
					}
					else {
						POINT   pt_lu;
						pt_lu.x = rc_cluster.left + static_cast<int>(padding_left);
						pt_lu.y = next_y;
						MapWindowPoints(NULL, hw_parent, &pt_lu, 1);
						::MoveWindow(h_wnd, pt_lu.x, pt_lu.y, static_cast<int>(max_item_width), rc_item.height(), FALSE);
						next_y += (rc_item.height() + static_cast<int>(item_gap_y));
					}
				}
			}
		}
	}
}

int TCluster::handleWindowsMessage(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	int    result = 1;
	int    i;
	switch(uMsg) {
		case WM_INITDIALOG:
			{
				HWND hw_cluster = getHandle();
				if(hw_cluster) {
					if(IsInState(sfDisabled)) {
						EnableWindow(hw_cluster, 0);
						DisableMask = 0xffffffffU;
					}
					SetupText(0);
					RECT  rc_temp;
					::GetWindowRect(hw_cluster, &rc_temp);
					const  TRect rc_cluster(rc_temp);
					//HWND hw_parent = ::GetParent(hw_cluster);
					//::GetWindowRect(hw_parent, &rc_temp);
					//const  TRect  rc_parent(rc_temp);
					TRect  rc_prev; // Координаты предыдущего элемента
					int    dispersion_left = 0; // Разброс left-координат
					int    dispersion_top = 0;  // Разброс top-координат
                    int    direction = DIREC_UNKN; //DIREC_XXX
					int    items_count = 0;
					for(i = 0; i < 33; i++) {
						int    button_id = MAKE_BUTTON_ID(Id, i+1);
						HWND   h_wnd = GetDlgItem(Parent, button_id);
						if(h_wnd) {
							items_count++;
							{
								::GetWindowRect(h_wnd, &rc_temp);
								TRect rc_item(rc_temp);
								if(i > 0) {
									dispersion_left = MAX(dispersion_left, abs(rc_item.a.x - rc_prev.a.x));
									dispersion_top  = MAX(dispersion_top,  abs(rc_item.a.y - rc_prev.a.y));
								}
								rc_prev = rc_item;
							}
							TView::SetWindowProp(h_wnd, GWLP_USERDATA, this);
							WNDPROC prev_proc = static_cast<WNDPROC>(TView::SetWindowProp(h_wnd, GWLP_WNDPROC, ClusterDialogProc));
							SETIFZ(PrevWindowProc, prev_proc);
							if(Kind == RADIOBUTTONS) {
								WPARAM state = (i == Value) ? BST_CHECKED : BST_UNCHECKED;
								SendDlgItemMessage(Parent, button_id, BM_SETCHECK, state, 0);
							}
							else if(Value & (1<<i))
								SendDlgItemMessage(Parent, button_id, BM_SETCHECK, BST_CHECKED, 0);
							EnableWindow(h_wnd, (DisableMask & (1U<<i)) == 0);
						}
					}
					//
					// Arrange
					//
					if(dispersion_left <= 4)
						direction = DIREC_VERT;
					else if(dispersion_top <= 4)
						direction = DIREC_HORZ;
					ArrangeItems(direction, true);
				}
			}
			break;
		case WM_COMMAND:
			if(HIWORD(wParam) == BN_CLICKED)
				press(LOWORD(wParam));
			break;
		case WM_VKEYTOITEM:
			result = 0;
			break;
	 }
	 return result;
}

int TCluster::TransmitData(int dir, void * pData)
{
	int    s = sizeof(Value);
	if(dir > 0) {
		Value = *static_cast<const ushort *>(pData);
		Draw_();
		if(Kind == RADIOBUTTONS)
			Sel = Value;
		WPARAM state;
		for(uint i = 0; i < ItemList.getCount(); i++) {
			if(Kind == RADIOBUTTONS)
				state = (static_cast<int>(i) == Sel) ? BST_CHECKED : BST_UNCHECKED;
			else
				state = (Value & (1 << i)) ? BST_CHECKED : BST_UNCHECKED;
			SendDlgItemMessage(Parent, MAKE_BUTTON_ID(Id, i+1), BM_SETCHECK, state, 0);
		}
	}
	else if(dir < 0) {
		*static_cast<ushort *>(pData) = Value;
		Draw_();
	}
	return s;
}

void TCluster::setState(uint aState, bool enable)
{
	TView::setState(aState, enable);
	if(aState == sfDisabled) {
		DWORD dis = DisableMask;
		if(IsInState(sfDisabled))
			dis = 0xffffffff;
		for(uint i = 0; i < ItemList.getCount(); i++)
			EnableWindow(GetDlgItem(Parent, MAKE_BUTTON_ID(Id, i+1)), (dis &(1<<i))==0);
	}
	else if(aState == sfVisible) {
		for(uint i = 0; i < ItemList.getCount(); i++)
			ShowWindow(GetDlgItem(Parent, MAKE_BUTTON_ID(Id, i+1)), enable);
	}
	else if(aState == sfSelected)
		Draw_();
}

bool TCluster::mark(int item) { return LOGIC((Kind == RADIOBUTTONS) ? (item == Value) : (Value & (1 << item))); }

void TCluster::press(ushort item)
{
	const short citem = BUTTON_ID(item)-1;
	Value = (Kind == RADIOBUTTONS) ? citem : Value ^ (1 << citem);
	MessageCommandToOwner(cmClusterClk);
}

uint TCluster::GetItemId(uint itemIdx) const
{
	return MAKE_BUTTON_ID(Id, itemIdx+1);
}

HWND TCluster::getItemHandle(uint itemIdx)
{
	return GetDlgItem(Parent, GetItemId(itemIdx));
}

bool TCluster::IsEnabled(uint itemIdx) const
{
	bool   enabled = true;
	uint   citem = BUTTON_ID(itemIdx) - 1;
	DWORD  dis = DisableMask;
	if(IsInState(sfDisabled))
		dis = 0xffffffff;
	if(dis & (1 << citem))
		enabled = false;
	return enabled;
}

bool TCluster::IsChecked(uint itemIdx) const
{
	bool   checked = false;
	uint   citem = BUTTON_ID(itemIdx) - 1;
	if(Kind == RADIOBUTTONS)
		checked = (Value == citem);
	else {
		if(Value & (1 << citem))
			checked = true;
	}
	return checked;
}
/*
int TCluster::column(int item) const
{
	int    col = 0;
	if(item >= ViewSize.y) {
		col = -6;
		int    _len = 0;
		for(int i = 0, width = 0; i <= item; i++) {
			if((i % ViewSize.y) == 0) {
				col += width + 6;
				width = 0;
			}
			if(i < ItemList.getCountI()) {
				const Item * p_item = ItemList.at(i);
				_len = p_item ? sstrleni(p_item->Text) : 0;
			}
			if(_len > width)
				width = _len;
		}
	}
	return col;
}
*/
//int  TCluster::row(int item) const { return (item % ViewSize.y); }
uint TCluster::getNumItems() const { return ItemList.getCount(); }
bool TCluster::IsItemEnabled(int item) const { return !(DisableMask & (1U<<item)); }
void TCluster::deleteAll() { ItemList.freeAll(); }
int  TCluster::addAssoc(long pos, long val) { return ValAssoc.Update(pos, val, 0); }

void TCluster::AddItem(int item, const char * pText, const TRect * pRect)
{
	// @v12.6.8 if(pText) 
	{
		Item * p_new_item = new Item;
		if(p_new_item) {
			p_new_item->Text = pText;
			if(pRect)
				p_new_item->Bounds = *pRect;
			if(item == -1) {
				ItemList.insert(p_new_item);
			}
			else {
				ItemList.atInsert(item, p_new_item);
			}
			// @v12.3.3 ViewSize.y = ItemList.getCount();
		}
	}
}

void TCluster::deleteItem(int item)
{
	ItemList.atFree(item);
	ViewSize.y = ItemList.getCount();
}

void TCluster::disableItem(int item, bool disable)
{
	SETFLAG(DisableMask, (1<<item), disable);
	EnableWindow(GetDlgItem(Parent, MAKE_BUTTON_ID(Id, item+1)), !disable);
}

int TCluster::GetText(int pos, SString & rBuf)
{
	int    ok = 0;
	if(pos >= 0 && pos < static_cast<int>(getNumItems())) {
		TView::SGetWindowText(GetDlgItem(Parent, MAKE_BUTTON_ID(Id, pos+1)), rBuf);
		rBuf.Transf(CTRANSF_OUTER_TO_INNER);
		//rBuf = Strings.at(pos);
		ok = 1;
	}
	else
		rBuf.Z();
	return ok;
}

int TCluster::SetText(int pos, const char * pText)
{
	int    ok = 0;
	if(pos >= 0 && pos < ItemList.getCountI()) {
		SString temp_buf(pText);
		TView::SSetWindowText(GetDlgItem(Parent, MAKE_BUTTON_ID(Id, pos+1)), temp_buf.Transf(CTRANSF_INNER_TO_OUTER));
		Item * p_item = ItemList.at(pos);
		if(p_item) {
			p_item->Text = pText;
		}
		else {
			Item * p_new_item = new Item;
			if(p_new_item) {
				p_new_item->Text = pText;
				ItemList.atFree(pos);
				ItemList.atInsert(pos, p_new_item);
			}
		}
		ok = 1;
	}
	return ok;
}

bool TCluster::getItemByAssoc(long val, int * pItem) const
{
	bool   ok = false;
	LongArray key_list;
	ValAssoc.GetListByVal(val, key_list);
	for(uint i = 0; !ok && i < key_list.getCount(); i++) {
		const long key = key_list.get(i);
		if(key >= 0) {
			ASSIGN_PTR(pItem, key);
			ok = true;
		}
	}
	return ok;
}

int TCluster::setDataAssoc(long val)
{
	ushort v = 0;
	LAssoc * p_assoc;
	if(Kind == RADIOBUTTONS) {
		uint   i;
		int    found = 0;
		long   def_val = 0;
		long   def_key = 0;
		// Находим значение по умолчанию
		for(i = 0; ValAssoc.enumItems(&i, (void **)&p_assoc);) {
			if(p_assoc->Key == -1) {
				def_val = p_assoc->Val;
				break;
			}
		}
		for(i = 0; !found && ValAssoc.enumItems(&i, (void **)&p_assoc);) {
			if(p_assoc->Key != -1) {
				if(p_assoc->Val == val) {
					v = (ushort)p_assoc->Key;
					found = 1;
				}
				else if(p_assoc->Val == def_val)
					def_key = p_assoc->Key;
			}
		}
		if(!found)
			v = (ushort)def_key;
	}
	else if(Kind == CHECKBOXES) {
		for(uint i = 0; ValAssoc.enumItems(&i, (void **)&p_assoc);)
			if(val & p_assoc->Val)
				v |= (ushort)(1 << p_assoc->Key);
	}
	TransmitData(+1, &v);
	return 1;
}

bool TCluster::getDataAssoc(long * pVal)
{
	bool   ok = false;
	ushort v = 0;
	long   val = *pVal;
	TransmitData(-1, &v);
	if(Kind == RADIOBUTTONS) {
		if(ValAssoc.Search(static_cast<long>(v), &val, 0) || ValAssoc.Search(-1, &val, 0)) {
			ASSIGN_PTR(pVal, val);
			ok = true;
		}
	}
	else if(Kind == CHECKBOXES) {
		for(int i = 0; i < 16; i++) {
			long temp_val = 0;
			if(ValAssoc.Search(i, &temp_val, 0))
				SETFLAG(val, temp_val, (v & (1 << i)));
		}
		ASSIGN_PTR(pVal, val);
		ok = true;
	}
	return ok;
}
//
// ComboBox
//
#define OEMRESOURCE // OBM_COMBO definition

DECL_CMPFUNC(_PcharNoCase);

void ComboBox::Init(long flags)
{
	SubSign = TV_SUBSIGN_COMBOBOX;
	State = 0;
	State |= stUndef;
	NoDefID  = 0;
	SrchFunc = PTR_CMPFUNC(_PcharNoCase);
	P_Def = 0;
	Top = 0;
	Range = 0;
	P_ListWin = 0;
	hScrollBar = 0;
	Flags = flags;
}

ComboBox::ComboBox(const TRect & bounds, ListBoxDef * aDef) : TView(bounds)
{
	Init(0);
	setDef(aDef);
}

ComboBox::ComboBox(const TRect & bounds, long flags, TInputLine * pCorrespondCtrl) : TView(bounds) // @v12.8.3 (ushort aFlags)-->(long flags)
{
	Init(flags);
	CALLPTRMEMB(pCorrespondCtrl, setupCombo(this));
}

ComboBox::~ComboBox()
{
	RestoreOnDestruction();
	if(!P_ListWin || P_ListWin->P_Def != P_Def)
		delete P_Def;
	delete P_ListWin;
}

void ComboBox::setupListWindow(int noUpdateSize)
{
	if(P_ListWin) {
		HWND   h_box = P_ListWin->H();
		HWND   h_list = GetDlgItem(h_box, CTL_LBX_LIST);
		RECT   link_rect;
		RECT   list_rect;
		::GetWindowRect(P_ILink->getHandle(), &link_rect);
		::GetWindowRect(getHandle(), &list_rect);
		link_rect.right = list_rect.right;
		::GetWindowRect(h_box, &list_rect);
		int    h = P_Def ? ((P_Def->ViewHight + 1) * ::SendMessageW(h_list, LB_GETITEMHEIGHT, 0, 0)) : (list_rect.bottom - list_rect.top);
		const  int screen_y = GetSystemMetrics(SM_CYFULLSCREEN);
		const  int top = ((link_rect.bottom + h) < screen_y) ? link_rect.bottom : screen_y-h;
		::MoveWindow(h_box, link_rect.left, top, (link_rect.right - link_rect.left), h, 1);
		::GetClientRect(h_box, &list_rect);
		list_rect.right -= GetSystemMetrics(SM_CXVSCROLL);
		::MoveWindow(h_list, 0, 0, list_rect.right, list_rect.bottom, 1);
		::MoveWindow(GetDlgItem(h_box, MAKE_BUTTON_ID(CTL_LBX_LIST, 1)), list_rect.right, 0, GetSystemMetrics(SM_CXVSCROLL), list_rect.bottom, 1);
	}
}

void ComboBox::setupTreeListWindow(int noUpdateSize)
{
	if(P_ListWin) {
		RECT   rect;
		::GetWindowRect(getHandle(), &rect);
		P_ListWin->Move_(P_ILink->getHandle(), rect.right);
	}
}

int ComboBox::setListWindow(ListWindow * pListWin)
{
	int    ok = 1;
	if(pListWin) {
		setDef(pListWin->P_Def);
		//
		// @todo В этом месте необходимо принудительно завершить модальность
		// окна P_ListWin если оно активно и модально
		//
		if(P_ListWin && P_ListWin->IsInState(sfModal))
			P_ListWin = 0;
		else
			delete P_ListWin;
		P_ListWin = pListWin;
		P_ListWin->P_Lb->P_Combo = this;
	}
	else
		ok = 0;
	return ok;
}

int ComboBox::setListWindow(ListWindow * pListWin, long dataVal)
{
	int    r = setListWindow(pListWin);
	TransmitData(+1, &dataVal);
	return r;
}

/*static*/LRESULT CALLBACK ComboBox::DlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) // @callback(DLGPROC)
{
	ComboBox * p_view = static_cast<ComboBox *>(TView::GetWindowUserData(hWnd));
	switch(uMsg) {
		case WM_DESTROY: p_view->OnDestroy(hWnd); return 0;
		case WM_ENABLE:
			if(!lParam)
				::PostMessage(GetParent(hWnd), WM_CHAR, 0x9, 0);
			break;
		case WM_LBUTTONUP:
			if(p_view && p_view->P_ListWin/*&& !p_view->IsInState(sfMsgToParent)*/) {
				p_view->handleWindowsMessage(WM_COMMAND, 0, 0);
				return 0;
			}
			break;
		case WM_SYSKEYDOWN:
		case WM_KEYDOWN:
			if(!oneof2(wParam, VK_ESCAPE, VK_RETURN))
				p_view->SendToParent(hWnd, WM_USER_KEYDOWN, MAKELPARAM((WORD)wParam, 0), reinterpret_cast<LPARAM>(hWnd));
			break;
		case WM_ERASEBKGND:
			/*
			if(p_view && APPL->EraseBackground(p_view, hWnd, reinterpret_cast<HDC>(wParam), ODT_BUTTON) > 0)
				return 1;
			*/
			break;
	}
	return CallWindowProc(p_view->PrevWindowProc, hWnd, uMsg, wParam, lParam);
}

int ComboBox::handleWindowsMessage(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch(uMsg) {
		case WM_INITDIALOG:
			{
				long   prev_item_selected = 0;
				HWND   hcb  = getHandle();
				if(P_Def) {
					P_Def->TransmitData(-1, &prev_item_selected);
					setRange(P_Def->GetRecsCount());
				}
				TView::SetWindowProp(hcb, GWLP_USERDATA, this);
				PrevWindowProc = static_cast<WNDPROC>(TView::SetWindowProp(hcb, GWLP_WNDPROC, ComboBox::DlgProc)); 
				{
					HBITMAP h_bm = APPL->FetchSystemBitmap(OBM_COMBO);
					::SendMessageW(hcb, BM_SETIMAGE, IMAGE_BITMAP, reinterpret_cast<LPARAM>(h_bm));
				}
				SetWindowLong(hcb, GWL_STYLE, TView::SGetWindowStyle(hcb) & ~WS_TABSTOP);
				if(P_ILink) {
					RECT r, cr;
					if(::GetWindowRect(P_ILink->getHandle(), &r)) {
						::GetWindowRect(hcb, &cr);
						POINT p;
						p.x = r.right;
						p.y = r.top;
						::ScreenToClient(Parent, &p);
						::MoveWindow(hcb, p.x, p.y, cr.right-cr.left, r.bottom-r.top, TRUE);
					}
				}
			}
			break;
		case WM_USER_COMBO_CLEAR:
			if(!IsInState(sfReadOnly)) {
				if(Flags & cbxAllowEmpty) {
					TransmitData(+1, 0);
					MessageCommandToOwner(cmCBSelected);
				}
			}
			break;
		case WM_USER_COMBO_ACTIVATEBYCHAR:
			if(!P_ListWin || IsInState(sfReadOnly))
				break;
			P_ListWin->prepareForSearching(static_cast<int>(wParam));
		case WM_COMMAND:
			if(!IsInState(sfReadOnly)) { // @v12.7.4 @condition
				ListWindow * p_lw = P_ListWin;
				if(!(State & stExecSemaphore) && p_lw) {
					State |= stExecSemaphore;
					long   v = 0;
					const  HWND w_link = GetDlgItem(Parent, GetLink()->GetId());
					if(GetFocus() != w_link)
						SetFocus(w_link);
					if(!(State & stUndef))
						p_lw->getResult(&v);
					else
						v = NoDefID;
					const  int res = APPL->P_DeskTop->execView(p_lw);
					if(res == cmOK) {
						p_lw->getResult(&v);
					}
					//
					// Список P_ListWin был анулирован в функции ComboBox::setListWindow(ListWindow *)
					// Во избежании утечки памяти здесь необходимо разрушить оставшийся висячим p_list_win
					//
					if(p_lw != P_ListWin)
						delete p_lw;
					//
					TransmitData(+1, (v > 0) ? &v : 0);
					State &= ~stExecSemaphore;
					if(res == cmOK)
						MessageCommandToOwner(cmCBSelected);
				}
			}
			else {
				return 0; // @v12.7.11
			}
			break;
	 }
	 return 1;
}

int ComboBox::search(const void * pPattern, CompFunc fcmp, int srchMode)
{
	int    ok = 0;
	if(P_Def && P_Def->search(pPattern, fcmp, srchMode)) {
		long   scroll_delta, scroll_pos;
		P_Def->getScrollData(&scroll_delta, &scroll_pos);
		SendDlgItemMessage(Parent, MAKE_BUTTON_ID(Id, 1), SBM_SETPOS, scroll_pos, 1);
		Draw_();
		ok = 1;
	}
	return ok;
}

void ComboBox::search(const char * pFirstLetter, int srchMode)
{
	int    r = -1;
	if((srchMode & ~srchFlags) == srchFirst) {
		if(pFirstLetter) {
			if(*pFirstLetter == 0x08) {
				const  size_t x = SearchPattern.Len();
				SearchPattern.Trim(x ? x-1 : 0);
			}
			else {
				SearchPattern.Cat(pFirstLetter);
			}
			if(SearchPattern.C(0) != '*' || SearchPattern.C(1) != 0) {
				r = search(SearchPattern, SrchFunc, (SearchPattern.C(0) == '*') ? srchNext : srchFirst);
			}
		}
	}
	else if((srchMode & ~srchFlags) == srchNext && SearchPattern.NotEmpty()) {
		r = search(SearchPattern, SrchFunc, srchNext);
	}
	if(r >= 0) {
		Draw_();
	}
}

void FASTCALL ComboBox::setDef(ListBoxDef * pDef)
{
	if(pDef) {
		P_Def = pDef;
		setRange(P_Def->GetRecsCount());
		State |= stUndef;
		Draw_();
	}
	else
		P_Def = 0;
}

void ComboBox::setUndefTag(int set) { SETFLAG(State, stUndef, set); }
void ComboBox::setUndefID(long undefID) { NoDefID = undefID; }
void ComboBox::selectItem(long) { MessageCommandToOwner(cmLBItemSelected); }
void ComboBox::setRange(long aRange) { Range = aRange; }
TInputLine * ComboBox::GetLink() const { return P_ILink; }
void ComboBox::SetLink(TInputLine * pLink) { P_ILink = pLink; }

bool ComboBox::SetSettledTag(bool isSettled) // @v12.4.1
{
	const bool preserve_state = LOGIC(State & stSettled);
	SETFLAG(State, stSettled, isSettled);
	return preserve_state;
}

bool ComboBox::GetSettledTag() const { return LOGIC(State & stSettled); } // @v12.4.1

int ComboBox::setDataByUndefID()
{
	int    ok = -1;
	if(NoDefID) {
		TransmitData(+1, &NoDefID);
		ok = 1;
	}
	return ok;
}

int ComboBox::getInputLineText(char * pBuf, size_t bufLen)
{
	ASSIGN_PTR(pBuf, 0);
	TView::SGetWindowText(GetDlgItem(Parent, P_ILink->GetId()), Text);
	Text.Transf(CTRANSF_OUTER_TO_INNER).CopyTo(pBuf, bufLen);
	return Text.NotEmpty() ? 1 : -1;
}

void ComboBox::setInputLineText(const char * pBuf)
{
	(Text = pBuf).Transf(CTRANSF_INNER_TO_OUTER);
	TView::SSetWindowText(GetDlgItem(Parent, P_ILink->GetId()), Text);
}

int ComboBox::TransmitData(int dir, void * pData)
{
	int    s = 0;
	if(dir == 0) {
		s = P_Def ? P_Def->TransmitData(dir, pData) : 0;
	}
	else if(dir > 0) {
		if(P_Def == 0 && NoDefID) {
			NoDefID = pData ? *static_cast<long *>(pData) : 0;
			SETFLAG(State, stNoDefZero, !NoDefID);
		}
		else if(P_ListWin) {
			SmartListBox * p_lb = P_ListWin->GetListBox();
			p_lb->TransmitData(dir, pData);
			SETFLAG(State, stUndef, !(p_lb->State & SmartListBox::stDataFounded));
			if(P_ILink) {
				char   d[512];
				if(State & stUndef) {
					memzero(d, sizeof(d));
					// @v10.4.12 {
					/* @construction 
					if(!(p_lb->State & SmartListBox::stDataFounded)) {
						long temp_id = 0;
						if(p_lb->getCurID(&temp_id) && temp_id) {
							SString & r_temp_buf = SLS.AcquireRvlStr();
							r_temp_buf.CatEq("#NF", temp_id);
							STRNSCPY(d, r_temp_buf);
						}
					}*/
					// } @v10.4.12 
				}
				else
					P_ListWin->getListData(d);
				P_ILink->TransmitData(dir, d);
			}
		}
	}
	else if(dir < 0) {
		if(P_ListWin && !(State & stUndef) && P_ListWin->GetListBox()->P_Def)
			P_ListWin->GetListBox()->TransmitData(dir, pData);
		else if(P_Def == 0 && NoDefID)
			*static_cast<long *>(pData) = NoDefID;
		else if(P_Def == 0 && State & stNoDefZero)
			*static_cast<long *>(pData) = 0;
		else {
			const int ds = TransmitData(0, 0); // @recursion
			if(ds == sizeof(short))
				*static_cast<short *>(pData) = 0;
			else if(ds == sizeof(long))
				*static_cast<long *>(pData) = 0;
			else if(ds)
				*static_cast<char *>(pData) = 0;
		}
	}
	return s;
}

IMPL_HANDLE_EVENT(ComboBox)
{
	if(event.isCmd(cmCBActivate)) {
		if(Parent) {
			HWND   h_link = GetDlgItem(Parent, P_ILink->GetId());
			const  uint preserve_state = Sf;
			setState(sfDisabled, false);
			SetFocus(h_link);
			Sf = preserve_state;
			EnableWindow(h_link, 1);
			PostMessage(h_link, WM_KEYDOWN, VK_DOWN, 0);
		}
		clearEvent(event);
	}
	else if(event.isCmd(cmSetBounds)) {
		TView::HandleCmSetBounds(event);
	}
}

void ComboBox::setState(uint aState, bool enable)
{
	const  uint state_inducted_to_link[] = {sfDisabled, sfVisible};
	for(uint i = 0; i < SIZEOFARRAY(state_inducted_to_link); i++) {
		const   uint sf = state_inducted_to_link[i];
		if(aState & sf)
			P_ILink->setState(sf, enable);
	}
	TView::setState(aState, enable);
	// @v12.7.11 {
	if(aState == sfReadOnly) {
		TView::setState(sfDisabled, enable);
	}
	// } @v12.7.11 
	if(aState & (sfSelected|sfActive))
		Draw_();
}

int ComboBox::addItem(long id, const char * pS, long * pPos)
{
	int    r = -1;
	if(P_Def && (r = P_Def->addItem(id, pS, pPos)) > 0)
		setRange(P_Def->GetRecsCount());
	return r;
}

int ComboBox::removeItem(long pos)
{
	int    r = -1;
	if(P_Def && (r = P_Def->removeItem(pos)) > 0)
		setRange(P_Def->GetRecsCount());
	return r;
}

void ComboBox::freeAll()
{
	if(P_Def) {
		P_Def->freeAll();
		setRange(P_Def->GetRecsCount());
	}
}
//
//
//
/*static*/LRESULT CALLBACK TImageView::DlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) // @callback(DLGPROC)
{
	TImageView * p_view = static_cast<TImageView *>(TView::GetWindowUserData(hWnd));
	switch(uMsg) {
		case WM_DESTROY:
			if(TView::IsSubSign(p_view, TV_SUBSIGN_IMAGEVIEW)) {
				p_view->OnDestroy(hWnd);
			}
			return 0;
		case WM_COMMAND:
			if(HIWORD(wParam) == 1)
				::SendMessageW(APPL->H_TopOfStack, uMsg, wParam, lParam);
			break;
		case WM_LBUTTONDBLCLK:
			CALLPTRMEMB(p_view, MessageCommandToOwner(cmImageDblClk));
			break;
		case WM_PAINT:
			if(TView::IsSubSign(p_view, TV_SUBSIGN_IMAGEVIEW)) {
				PAINTSTRUCT ps;
				::BeginPaint(hWnd, &ps);
				RECT rc;
				::GetClientRect(hWnd, &rc);
				const  TRect rect_elem_i(rc);
				APPL->InitUiToolBox();
				SPaintToolBox * p_tb = APPL->GetUiToolBox();
				if(p_tb) {
					TCanvas2 canv(*p_tb, ps.hdc);
					if(p_view->P_Fig) {
						const  FRect rect_elem = rc;
						FRect  pic_bounds = rect_elem;
						LMatrix2D mtx;
						SViewPort vp;
						if(!p_view->ReplacedColor.IsEmpty()) {
							SColor replacement_color(p_tb->GetColor(TProgram::tbiIconRegColor));
							canv.SetColorReplacement(p_view->ReplacedColor, replacement_color);
						}
						canv.PushTransform();
						p_view->P_Fig->GetViewPort(&vp);
						{
							pic_bounds.a.SetZero();
							if(vp.GetSize().x <= rect_elem.Width() && vp.GetSize().y <= rect_elem.Height()) {
								pic_bounds.b = vp.GetSize();
								pic_bounds.MoveCenterTo(rect_elem.GetCenter());
							}
							else {
								;
							}
						}
						canv.AddTransform(vp.GetMatrix(pic_bounds, mtx));
						canv.Draw(p_view->P_Fig);
						canv.PopTransform();
					}
					else {
						canv.Rect(rect_elem_i, 0, TProgram::tbiButtonBrush);
					}
				}
				::EndPaint(hWnd, &ps);
			}
			return 0;
		case WM_SETFOCUS:
		case WM_KILLFOCUS:
			TDialog::DialogProc(GetParent(hWnd), uMsg, wParam, reinterpret_cast<LPARAM>(hWnd));
			break;
	}
	return CallWindowProc(p_view->PrevWindowProc, hWnd, uMsg, wParam, lParam);
}

int TImageView::handleWindowsMessage(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	if(uMsg == WM_INITDIALOG) {
		HWND   h_wnd = getHandle();
		TView::SetWindowUserData(h_wnd, this);
		PrevWindowProc = static_cast<WNDPROC>(TView::SetWindowProp(h_wnd, GWLP_WNDPROC, TImageView::DlgProc));
	 }
	 return 1;
}

TImageView::TImageView(const TRect & rBounds, uint spcFlags, const char * pFigSymb) : TView(rBounds), P_Fig(0), FigSymb(pFigSymb), SpcFlags(spcFlags)
{
	SubSign = TV_SUBSIGN_IMAGEVIEW;
	ReplacedColor.Set(0);
	ReplacedColor.Alpha = 0;
	if(FigSymb.NotEmpty()) {
		TWhatmanToolArray::Item tool_item;
		const SDrawFigure * p_fig = APPL->LoadDrawFigureBySymb(FigSymb, &tool_item);
		if(p_fig) {
			P_Fig = p_fig->Dup();
			ReplacedColor = tool_item.ReplacedColor;
		}
	}
}

TImageView::~TImageView()
{
	delete P_Fig;
	RestoreOnDestruction();
}

IMPL_HANDLE_EVENT(TImageView)
{
	TView::handleEvent(event);
	if(event.isCmd(cmSetBounds)) {
		TView::HandleCmSetBounds(event);
	}
}

void TImageView::SetOuterFigure(SDrawFigure * pFig)
{
	HWND    hw = getHandle();
	DELETEANDASSIGN(P_Fig, pFig);
	if(hw) {
		::InvalidateRect(hw, 0, /*erase=*/TRUE);
		::UpdateWindow(hw);
	}
}

int TImageView::TransmitData(int dir, void * pData)
{
	int    s = 0;
	if(dir > 0) {
		const char * p_path = static_cast<const char *>(pData);
		{
			HWND hw = getHandle();
			DELETEANDASSIGN(P_Fig, SDrawFigure::CreateFromFile(p_path, 0));
			::InvalidateRect(hw, 0, /*erase=*/TRUE);
			::UpdateWindow(hw);
		}
	}
	return s;
}
//
//
//
TToolTip::ToolItem::ToolItem() : Id(0), H(0), Param(0)
{
}

TToolTip::TToolTip(HWND hParent, uint maxWidthPix) : H(0), MaxWidthPix(maxWidthPix)
{
	if(hParent)
		Create(hParent);
}

TToolTip::~TToolTip()
{
	::DestroyWindow(H);
}

int TToolTip::Create(HWND hParent)
{
	H = ::CreateWindowExW(WS_EX_TOPMOST, TOOLTIPS_CLASS, NULL, WS_POPUP|TTS_NOPREFIX|TTS_ALWAYSTIP,
		CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, hParent, NULL, SLS.GetHInst(), 0);
	if(H) {
		SetWindowPos(H, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE);
		if(MaxWidthPix)
			::SendMessageW(H, TTM_SETMAXTIPWIDTH, 0, MaxWidthPix);
		::SendMessageW(H, TTM_SETTIPBKCOLOR, GetColorRef(SClrYellow), 0);
	}
	return BIN(H);
}

int TToolTip::AddTool(ToolItem & rItem)
{
	int    ok = 1;
	if(H) {
		//
		// @v10.5.2 Почему-то unicode-версия методов TOOLTIP не работает правильно. По-этому здесь явно используются //
		// multibyte-методы.
		//
		const uint _cur_count = GetToolsCount();
		TOOLINFOA ti;
		INITWINAPISTRUCT(ti);
		ti.uFlags = TTF_SUBCLASS;
		ti.hwnd = rItem.H;
		ti.hinst = SLS.GetHInst();
		ti.uId = _cur_count+1; //++Counter;
		if(rItem.Text.NotEmpty()) {
			ti.lpszText = const_cast<char *>(rItem.Text.cptr()); // @badcast
		}
		if(rItem.R.IsEmpty() && rItem.H) {
			GetClientRect(rItem.H, &ti.rect);
		}
		else {
			ti.rect = static_cast<RECT>(rItem.R);
		}
		ti.lParam = rItem.Param;
		::SendMessageW(H, TTM_ADDTOOLA, 0, reinterpret_cast<LPARAM>(&ti));
	}
	else
		ok = 0;
	return ok;
}

uint TToolTip::GetToolsCount()
{
	uint   c = 0;
	if(H)
		c = static_cast<uint>(::SendMessageW(H, TTM_GETTOOLCOUNT, 0, 0));
	return c;
}

int TToolTip::GetTool(uint idx, ToolItem & rItem)
{
	// @v9.8.0 Сообщение TTM_ENUMTOOLS почему-то не работает (я перепроверил максимум, пробовал явный вызов TTM_ENUMTOOLSW,  
	// пробовал увеличивать значение, передваемое в TOOLINFO::cbSize - не помогает. Функция всегда возвращает 0
	int    ok = 0;
	if(H) {
		STempBuffer text_buf(2048);
		TOOLINFO ti;
		INITWINAPISTRUCT(ti);
		ti.lpszText = static_cast<TCHAR *>(text_buf.vptr());
		if(::SendMessageW(H, TTM_ENUMTOOLS, idx, reinterpret_cast<LPARAM>(&ti))) {
			rItem.Id = static_cast<uint>(ti.uId);
			rItem.H = ti.hwnd;
			rItem.Param = static_cast<long>(ti.lParam);
			rItem.R = ti.rect;
			rItem.Text = SUcSwitch(static_cast<TCHAR *>(text_buf.vptr()));
			ok = 1;
		}
	}
	return ok;
}

int TToolTip::RemoveTool(uint idx)
{
	int    ok = 0;
	if(H) {
		ToolItem item;
		/*if(GetTool(idx, item))*/ { // @v9.8.0 С WIN-функцией TTM_ENUMTOOLS что-то не так
			TOOLINFO ti;
			INITWINAPISTRUCT(ti);
			ti.hwnd = item.H;
			ti.uId = idx+1; //item.Id;
			::SendMessageW(H, TTM_DELTOOL, 0, reinterpret_cast<LPARAM>(&ti));
			ok = 1;
		}
	}
	return ok;
}

int TToolTip::RemoveAllTools()
{
	//
	// @v9.8.0 Не понятно: не работают сообщения WINDOWS TTM_DELTOOL и TTM_ENUMTOOLS. 
	// Пришлось очищать все элементы через колено: удалять и создавать окно снова.
	//
	int    ok = 0;
	if(H) {
		HWND h_parent = GetParent(H);
		if(h_parent) {
			::DestroyWindow(H);
			H = 0;
			ok = Create(h_parent);
		}
		/*
		uint c = GetToolsCount();
		for(uint i = 0; i < c; i++) {
			RemoveTool(i);
		}
		uint test_c = GetToolsCount(); // @debug
		*/
		ok = 1;
	}
	return ok;
}
//
// @v12.8.3 @construction {
//
TFloatButton::TFloatButton(TWindow * pParent, TView * pTarget, uint iconDvId, uint cmdToTarget) : 
	Signature(SlConst::Signature_TFloatButton), H(0), IconDvId(iconDvId), ShowTimeoutMs(0), P_Parent(pParent), P_Target(pTarget), CmdToTarget(cmdToTarget)
{
	Create();
}
	
TFloatButton::~TFloatButton()
{
	Signature = 0;
	if(H) {
		::DestroyWindow(H);
		H = 0;
	}
}

bool TFloatButton::IsConsistent() const { return (Signature == SlConst::Signature_TFloatButton); }

/*static*/LRESULT CALLBACK TFloatButton::WindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	TFloatButton * p_this = reinterpret_cast<TFloatButton *>(::GetWindowLongW(hWnd, GWLP_USERDATA));
	switch(uMsg) {
		case WM_CREATE:
			{
				CREATESTRUCT * p_cs = reinterpret_cast<CREATESTRUCT *>(lParam);
				::SetWindowLongW(hWnd, GWLP_USERDATA, (LONG_PTR)p_cs->lpCreateParams);
				return 0;
			}
		case WM_DESTROY:
			{
				//HFONT h_font = (HFONT)::SendMessageW(hWnd, WM_GETFONT, 0, 0);
				//if(h_font)
					//::DeleteObject(h_font);
				if(p_this) {
					if(p_this->IsConsistent()) {
						p_this->H = 0;
						delete p_this;
					}
				}
				return 0;
			}
		case WM_TIMER:
			if(p_this) {
				if(wParam == tmrHide) {
					p_this->Show(false, 0);
					return 0;
				}
				else if(wParam == tmrClose) {
					::DestroyWindow(hWnd);
					return 0;
				}
			}
			break;
		case WM_ERASEBKGND:
			return 1; // Подавляем стирание, рисуем всё в WM_PAINT
		case WM_PAINT:
			{
				PAINTSTRUCT ps;
				HDC  hdc = ::BeginPaint(hWnd, &ps);
				RECT rc;
				::GetClientRect(hWnd, &rc);
				{
					const  TRect rect_elem_i(rc);
					APPL->InitUiToolBox();
					SPaintToolBox * p_tb = APPL->GetUiToolBox();
					if(p_tb) {
						TCanvas2 canv(*p_tb, ps.hdc);
						FRect fr(rc);
						//p_tb->GetObj(TProgram::tbiBlackPen);
						canv.Ellipse(fr);
						canv.Fill(TProgram::tbiFloatButtonBrush, 0);
						//canv._DrawTextUtf8(fr, "+", DT_LEFT|DT_VCENTER|DT_SINGLELINE);
						{
							if(p_this->IconDvId) {
								TWhatmanToolArray::Item tool_item;
								const SDrawFigure * p_fig = APPL->LoadDrawFigureById(p_this->IconDvId, &tool_item);
								if(p_fig) {
									if(!tool_item.ReplacedColor.IsEmpty()) {
										SColor replacement_color(p_tb->GetColor(TProgram::tbiFloatButtonPen));
										canv.SetColorReplacement(tool_item.ReplacedColor, replacement_color);
									}
									FRect fr_icon(fr);
									fr_icon.Grow(-fr_icon.Width()/4.0f, -fr_icon.Height()/4.0f);
									//fr_icon.Move__(static_cast<float>(rc_item.left), static_cast<float>(rc_item.top));
									LMatrix2D mtx;
									SViewPort vp;
									canv.PushTransform();
									p_fig->GetViewPort(&vp);
									canv.AddTransform(vp.GetMatrix(fr_icon, mtx));
									canv.Draw(p_fig);
									canv.PopTransform();
									canv.ResetColorReplacement();
								}
							}
						}
					}
				}
				::EndPaint(hWnd, &ps);
			}
			return 0;
		case WM_LBUTTONDOWN:
			if(p_this) {
				//return p_this->OnLButtonDown();
				// Отправляем сообщение родителю о нажатии
				HWND h_parent = ::GetParent(hWnd);
				if(h_parent) 
					::SendMessageW(h_parent, WM_COMMAND, MAKEWPARAM(1001, BN_CLICKED), (LPARAM)hWnd);
				if(p_this->P_Target && p_this->CmdToTarget) {
					TView::messageCommand(p_this->P_Target, p_this->CmdToTarget);
				}
				return 0;
			}
			break;
		case WM_MOUSEMOVE:
			{
				TRACKMOUSEEVENT tme = {0};
				tme.cbSize = sizeof(tme);
				tme.dwFlags = TME_LEAVE;
				tme.hwndTrack = hWnd;
				TrackMouseEvent(&tme);
            
				// Эффект при наведении
				InvalidateRect(hWnd, NULL, FALSE);
				return 0;
			}
		case WM_MOUSEHOVER:
			if(p_this) {
				//return p_this->OnMouseHover();
			}
			break;
		case WM_MOUSELEAVE:
			if(p_this) {
				//return p_this->OnMouseLeave();
				::InvalidateRect(hWnd, NULL, FALSE);
				return 0;
			}
			break;
	}
	return ::DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

const wchar_t * P_TFloatButton_ClsName = L"TFloatButton";
const SPoint2I TFloatButton_Size(36, 36); // Размер кнопки

/*static*/void * TFloatButton::Open(TWindow * pParent, TView * pTarget, uint iconDvId, uint cmdToTarget, uint showTimeoutMs)
{
	void * p_result = 0;
	TFloatButton * p_inst = new TFloatButton(pParent, pTarget, iconDvId, cmdToTarget);
	if(p_inst) {
		p_inst->Show(true, 0);
		::SetTimer(p_inst->H, tmrClose, showTimeoutMs, static_cast<TIMERPROC>(0));
	}
	return p_result;
}

/*static*/int TFloatButton::Close(void * h)
{
	int    ok = 0;
	if(h) {
		TFloatButton * p_inst = static_cast<TFloatButton *>(h);
		if(p_inst->IsConsistent()) {
			delete p_inst;
			ok = 1;
		}
	}
	return ok;
}

/*static*/bool TFloatButton::RegisterWindowClass()
{
	bool  ok = true;
	WNDCLASSEXW ex_wc;
	if(::GetClassInfoExW(SLS.GetHInst(), P_TFloatButton_ClsName, &ex_wc)) {
		;
	}
	else {
		WNDCLASSEXW wc;
		INITWINAPISTRUCT(wc);
		wc.style = CS_HREDRAW|CS_VREDRAW;
		wc.lpfnWndProc = WindowProc;
		wc.hInstance = SLS.GetHInst();
		wc.hCursor = ::LoadCursorW(NULL, IDC_ARROW);
		wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
		wc.lpszClassName = P_TFloatButton_ClsName;
		::RegisterClassExW(&wc);
	}
	return ok;
}
	
int TFloatButton::Create()
{
	int    ok = TRUE;
	if(!P_Parent || !P_Parent->H())
		ok = FALSE;
	else {
		TFloatButton::RegisterWindowClass();
		//m_hParent = hParent;
		//m_hTarget = hTargetControl;
		// Создаем кнопку как popup окно
		H = ::CreateWindowExW(WS_EX_TOOLWINDOW|WS_EX_TOPMOST|WS_EX_NOACTIVATE, P_TFloatButton_ClsName,
			L"", WS_POPUP|WS_VISIBLE, 0, 0, TFloatButton_Size.x, TFloatButton_Size.y, P_Parent->H(), NULL, SLS.GetHInst(), this);
		if(!H)
			ok = FALSE;
		else {
			// Сохраняем указатель на объект в окне
			::SetWindowLongPtrW(H, GWLP_USERDATA, (LONG_PTR)this);
			UpdatePosition(); // Позиционируем кнопку
			// Устанавливаем шрифт (жирный для "+")
			//HFONT hFont = ::CreateFontW(20, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
				//DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH|FF_DONTCARE, L"Segoe UI");
			//::SendMessageW(H, WM_SETFONT, (WPARAM)hFont, TRUE);
		}
	}
	return ok;
}

void TFloatButton::Show(bool doShow, uint showTimeoutMs)
{
	if(H) {
		::ShowWindow(H, doShow ? SW_SHOWNOACTIVATE : SW_HIDE);
		if(doShow && showTimeoutMs) {
			ShowTimeoutMs = showTimeoutMs;
			::SetTimer(H, tmrHide, ShowTimeoutMs, static_cast<TIMERPROC>(0));
		}
	}
}

void TFloatButton::UpdatePosition()
{
    if(H && P_Target && P_Target->getHandle()) {
		PositionButton();
	}
}

void TFloatButton::PositionButton()
{
	if(H && P_Target) {
		HWND h_target = P_Target->getHandle();
		if(h_target) {
			RECT rc_target;
			::GetWindowRect(h_target, &rc_target);
			// Экранные координаты для WS_POPUP
			int x = rc_target.right - TFloatButton_Size.x - 2;
			int y = rc_target.top + 2;
			// Опционально: ограничиваем экраном
			RECT rc_work;
			SystemParametersInfoW(SPI_GETWORKAREA, 0, &rc_work, 0);
			if(x + TFloatButton_Size.x > rc_work.right)
				x = rc_work.right - TFloatButton_Size.x;
			if(y + TFloatButton_Size.y > rc_work.bottom)
				y = rc_work.bottom - TFloatButton_Size.y;
			if(x < rc_work.left) 
				x = rc_work.left;
			if(y < rc_work.top)  
				y = rc_work.top;
			::SetWindowPos(H, HWND_TOP, x, y, TFloatButton_Size.x, TFloatButton_Size.y, SWP_SHOWWINDOW|SWP_NOACTIVATE);
		}
	}
}
//
// } @v12.8.3 @construction
//