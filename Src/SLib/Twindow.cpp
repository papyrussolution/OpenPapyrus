// TWINDOW.CPP  Turbo Vision 1.0
// Copyright (c) 1991 by Borland International
// @codepage UTF-8
// Modified and adopted by A.Sobolev 1996-2001, 2002, 2003, 2005, 2006, 2007, 2008, 2010, 2011, 2013, 2015, 2016, 2017, 2018, 2019, 2020, 2021, 2022, 2023, 2024, 2025, 2026
//
#include <slib-internal.h>
#pragma hdrstop

#define MPST_ERROR         0x0001
#define MPST_PREVSEPARATOR 0x0002

TMenuPopup::TMenuPopup() : State(0), H(::CreatePopupMenu())
{
}

TMenuPopup::~TMenuPopup()
{
	if(H) {
		::DestroyMenu(static_cast<HMENU>(H));
		H = 0;
	}
}

uint TMenuPopup::GetCount() const { return L.getCount(); }
int  TMenuPopup::Add(const char * pText, int cmd) { return Add(pText, cmd, 0); }

int TMenuPopup::Add(const char * pText, int cmd, int keyCode)
{
	int    ok = 0;
	assert(pText);
	if(H) {
		SString temp_buf;
		if(pText[0] == '@') {
			if(!SLS.LoadString_(pText+1, temp_buf))
				temp_buf = pText+1;
			else
				temp_buf.Transf(CTRANSF_INNER_TO_OUTER);
			pText = temp_buf;
		}
		Item new_item;
		new_item.Cmd = cmd;
		new_item.KeyCode = keyCode;
		uint new_item_id = L.getCount()+1;
		UINT flags = MF_STRING|MF_ENABLED;
		SETFLAG(flags, MF_SEPARATOR, BIN(cmd == TV_MENUSEPARATOR));
		ok = BIN(::AppendMenu(static_cast<HMENU>(H), flags, (cmd == TV_MENUSEPARATOR) ? 0 : /*cmd*/new_item_id, SUcSwitch(pText)));
		if(ok) {
			L.insert(&new_item);
		}
		State &= ~MPST_PREVSEPARATOR;
	}
	return ok;
}

int TMenuPopup::AddSubstr(const char * pText, int idx, int cmd)
{
	SString temp_buf;
	return temp_buf.GetSubFrom(pText, ';', idx) ? Add(temp_buf, cmd) : 0;
}

int TMenuPopup::AddSeparator()
{
	int    ok = 0;
	if(H) {
		if(State & MPST_PREVSEPARATOR)
			ok = -1;
		else {
			ok = BIN(::AppendMenu(static_cast<HMENU>(H), MF_SEPARATOR, 0, 0));
			State |= MPST_PREVSEPARATOR;
		}
	}
	return ok;
}

int TMenuPopup::Execute(HWND hWnd, long flags, uint * pCmd, uint * pKeyCode)
{
	int    ok = 0;
	if(H) {
		POINT p;
		::GetCursorPos(&p);
		uint f = TPM_LEFTALIGN|TPM_LEFTBUTTON;
		if(flags & efRet)
			f |= TPM_RETURNCMD;
		uint item_id = ::TrackPopupMenu(static_cast<HMENU>(H), f, p.x, p.y, 0, hWnd, 0);
		if(item_id > 0 && item_id <= L.getCount()) {
			ASSIGN_PTR(pCmd, L.at(item_id-1).Cmd);
			ASSIGN_PTR(pKeyCode, L.at(item_id-1).KeyCode);
			ok = 1;
		}
	}
	return ok;
}
//
//
//
TWindow::LocalMenuPool::LocalMenuPool(TWindow * pWin) : SStrGroup(), List(sizeof(TWindow::LocalMenuPool::Item)), P_Win(pWin)
{
	// @v12.7.1 StrPool.add("$"); // zero index - is empty string
}

int TWindow::LocalMenuPool::AddItem(uint ctrlId, uint buttonId, long keyCode, const char * pText)
{
	int    ok = 1;
	Item   item;
	MEMSZERO(item);
	item.CtrlId = ctrlId;
	item.ButtonId = buttonId;
	item.KeyCode = keyCode;
	/* @v12.7.1
	if(pText)
		StrPool.add(pText, &item.StrPos);
	*/
	AddS(pText, &item.TextP); // @v12.7.1
	List.insert(&item);
	return ok;
}

int TWindow::LocalMenuPool::GetCtrlIdByButtonId(uint buttonId, uint * pCtrlId) const
{
	int    ok = 0;
	if(buttonId) {
		for(uint i = 0; !ok && i < List.getCount(); i++) {
			const Item * p_item = static_cast<const Item *>(List.at(i));
			if(p_item->ButtonId == buttonId && p_item->CtrlId) {
				ASSIGN_PTR(pCtrlId, p_item->CtrlId);
				ok = 1;
			}
		}
	}
	return ok;
}

int TWindow::LocalMenuPool::GetButtonIdByCtrlId(uint ctrlId, uint * pButtonId) const
{
	int    ok = 0;
	if(ctrlId) {
		for(uint i = 0; !ok && i < List.getCount(); i++) {
			const Item * p_item = static_cast<const Item *>(List.at(i));
			if(p_item->CtrlId == ctrlId && p_item->ButtonId) {
				ASSIGN_PTR(pButtonId, p_item->ButtonId);
				ok = 1;
			}
		}
	}
	return ok;
}

int TWindow::LocalMenuPool::ShowMenu(uint buttonId)
{
	int    ok = 1;
	if(P_Win) {
		uint   sel = 0;
		SString text;
		TMenuPopup menu;
		for(uint i = 0; ok > 0 && i < List.getCount(); i++) {
			const  Item * p_item = static_cast<const Item *>(List.at(i));
			if(p_item->ButtonId == buttonId && p_item->TextP) {
				if(p_item->CtrlId) {
					TView * p_view = P_Win->getCtrlView(p_item->CtrlId);
					if(p_view && p_view->IsInState(sfDisabled))
						ok = -1;
				}
				if(ok > 0) {
					// @v12.7.1 StrPool.get(p_item->StrPos, text);
					GetS(p_item->TextP, text); // @v12.7.1
					menu.Add(text, 0, p_item->KeyCode);
					SETIFZ(sel, p_item->CtrlId);
				}
			}
		}
		if(ok > 0 && sel) {
			uint   cmd = 0;
			uint   key = 0;
			if(menu.Execute(P_Win->H(), menu.efRet, &cmd, &key)) {
				if(cmd) {
					P_Win->selectCtrl(sel);
					TView::messageCommand(P_Win, cmd);
				}
				else if(key) {
					P_Win->selectCtrl(sel);
					TView::messageKeyDown(P_Win, key);
				}
			}
		}
	}
	return ok;
}
//
//
//
ToolbarItem::ToolbarItem() : Cmd(0), KeyCode(0), Flags(0), BitmapIndex(0)
{
	ToolTipText[0] = 0;
}

ToolbarList::ToolbarList() : SVector(sizeof(ToolbarItem)), Bitmap(0) {}
void  ToolbarList::setBitmap(uint b) { Bitmap = b; }
uint  ToolbarList::getBitmap() const { return Bitmap; }
uint  ToolbarList::getItemsCount() const { return getCount(); }
const ToolbarItem & FASTCALL ToolbarList::getItem(uint idx) const { return *static_cast<const ToolbarItem *>(at(idx)); }
void  ToolbarList::clearAll() { freeAll(); }
int   ToolbarList::addItem(const ToolbarItem * pItem) { return pItem ? insert(pItem) : -1; }

ToolbarList & FASTCALL ToolbarList::operator = (const ToolbarList & s)
{
	Bitmap = s.Bitmap;
	SVector::copy(s);
	return *this;
}

uint ToolbarList::getVisibleItemsCount() const
{
	uint visible_count = 0;
	for(uint i = 0; i < getItemsCount(); i++) {
		const ToolbarItem & r_item = getItem(i);
		if(!(r_item.Flags & ToolbarItem::fHidden))
			visible_count++;
	}
	return visible_count;
}

int ToolbarList::enumItems(uint * pIdx, ToolbarItem * pItem)
{
	ToolbarItem * p_item;
	if(SVector::enumItems(pIdx, (void **)&p_item) > 0) {
		ASSIGN_PTR(pItem, *p_item);
		return 1;
	}
	else
		return 0;
}

int ToolbarList::searchKeyCode(ushort keyCode, uint * pIdx) const
{
	for(uint i = 0; i < getCount(); i++) {
		if(getItem(i).KeyCode == keyCode) {
			ASSIGN_PTR(pIdx, i);
			return 1;
		}
	}
	ASSIGN_PTR(pIdx, 0);
	return 0;
}

int ToolbarList::moveItem(uint pos, int up)
{
	int    ok = 0;
	if(pos < getCount()) {
		if(up) {
			if(pos > 0) {
				ToolbarItem item = *static_cast<const ToolbarItem *>(at(pos));
				atFree(pos);
				atInsert(pos-1, &item);
				ok = 1;
			}
		}
		else {
			if(pos < getCount()-1) {
				ToolbarItem item = *static_cast<const ToolbarItem *>(at(pos));
				atFree(pos);
				atInsert(pos+1, &item);
				ok = 1;
			}
		}
	}
	return ok;
}
//
//
//
TWindow::StorableUserParams::StorableUserParams()
{
}

TWindow::StorableUserParams & TWindow::StorableUserParams::Z()
{
	Origin.Z();
	Size.Z();
	return *this;
}

static constexpr uint32 TWindow_StorableUserParams_Signature = 0x6A253569;

bool TWindow::StorableUserParams::FromJsonObj(const SJson * pJs)
{
	bool   ok = false;
	Z();
	if(SJson::IsObject(pJs)) {
		uint32 signature = 0;
		for(const SJson * p_cur = pJs->P_Child; p_cur; p_cur = p_cur->P_Next) {
			if(p_cur->Text.IsEqiAscii("signature")) {
				signature = p_cur->P_Child->Text.ToULong();
			}
			else if(p_cur->Text.IsEqiAscii("orgx")) {
				Origin.x = p_cur->P_Child->Text.ToLong();
			}
			else if(p_cur->Text.IsEqiAscii("orgy")) {
				Origin.y = p_cur->P_Child->Text.ToLong();
			}
			else if(p_cur->Text.IsEqiAscii("szx")) {
				Size.x = p_cur->P_Child->Text.ToLong();
			}
			else if(p_cur->Text.IsEqiAscii("szy")) {
				Size.y = p_cur->P_Child->Text.ToLong();
			}
		}
		if(signature == TWindow_StorableUserParams_Signature) {
			ok = true;
		}
		else {
			Z();
		}
	}
	return ok;
}
		
SJson * TWindow::StorableUserParams::ToJsonObj() const
{
	SJson * p_result = SJson::CreateObj();
	if(p_result) {
		p_result->InsertUInt("signature", TWindow_StorableUserParams_Signature);
		if(!IsEmpty()) {
			if(!Origin.IsZero()) {
				p_result->InsertInt("orgx", Origin.x);
				p_result->InsertInt("orgy", Origin.y);
			}
			if(!Size.IsZero()) {
				p_result->InsertInt("szx", Size.x);
				p_result->InsertInt("szy", Size.y);
			}
		}
	}
	return p_result;
}
//
//
//
TWindow::RedrawLocker::RedrawLocker(void * handle, bool condition)
{
	if(handle && condition) {
		HWND h_wnd = reinterpret_cast<HWND>(handle);
		if(::IsWindow(h_wnd)) {
			::SendMessageW(h_wnd, WM_SETREDRAW, FALSE, 0);
			Handle = handle;
		}
	}
}

TWindow::RedrawLocker::~RedrawLocker()
{
	if(Handle) {
		HWND h_wnd = reinterpret_cast<HWND>(Handle);
		::SendMessageW(h_wnd, WM_SETREDRAW, TRUE, 0);
		::InvalidateRect(h_wnd, nullptr, TRUE);
		::UpdateWindow(h_wnd);
	}
}

/*static*/int TWindow::IsMDIClientWindow(HWND h)
{
	SString cls_name;
	TView::SGetWindowClassName(h, cls_name);
	return (cls_name == "MDICLIENT");
}

/*static*/BOOL CALLBACK TWindow::SetupCtrlTextProc(HWND hwnd, LPARAM lParam)
{
	SString temp_buf;
	TView::SGetWindowText(hwnd, temp_buf);
	if(temp_buf.NotEmpty()) {
		SString subst;
		if(SLS.SubstString(temp_buf, 1, subst) > 0) {
			TView::SSetWindowText(hwnd, subst);
		}
		else if(SLS.ExpandString(temp_buf, CTRANSF_UTF8_TO_OUTER) > 0) {
			TView::SSetWindowText(hwnd, temp_buf);
		}
		else if(!temp_buf.IsAscii() && temp_buf.IsLegalUtf8()) {
			temp_buf.Transf(CTRANSF_UTF8_TO_OUTER);
			TView::SSetWindowText(hwnd, temp_buf);
		}
	}
	return TRUE;
}

/*static*/int TWindow::PassMsgToCtrl(HWND hwndDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	int    ok = 0;
	TWindow * p_this = static_cast<TWindow *>(TView::GetWindowUserData(hwndDlg));
	if(p_this) {
		const short  cntlid = GetDlgCtrlID(reinterpret_cast<HWND>(lParam));
		TView * v = p_this->P_Last;
		if(v) do {
			if(v->TestId(CLUSTER_ID(LOWORD(cntlid)))) {
				ok = v->handleWindowsMessage(uMsg, wParam, lParam) ? 1 : -1;
				break;
			}
			v = v->prev();
		} while(v != p_this->P_Last);
	}
	return ok;
}

int TWindow::RedirectDrawItemMessage(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	int    result = FALSE;
	if(H() && lParam) {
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
		TView::messageCommand(this, cmDrawItem, &di);
		if(APPL->DrawControl(H(), uMsg, wParam, lParam) > 0)
			di.ItemAction = p_dis->itemAction;
		if(!di.ItemAction)
			result = TRUE;
	}
	return result;
}

TWindow::TWindow(const TRect & rRect) : TViewGroup(rRect), WbCapability(0), P_Lmp(0), HW(0), PrevInStack(0), 
	P_SymbList(0), P_FontsAry(0), P_Lfc(0), P_StUsrP(0), P_PHC_List(0)
{
	Sign = SlConst::Signature_TWindow; // @v12.5.7
	ViewOptions |= ofSelectable;
}

TWindow::TWindow(long wbCapability) : 
	// Здесь мы применяем искусственно-непустой прямоугольник из-за того, что некоторые функции валидации могут воспринять 
	// пустой прямоугольник как "сигнал бедствия" и отказаться работать дальше.
	TViewGroup(TRect::_defr_), WbCapability(wbCapability), P_Lmp(0), HW(0), PrevInStack(0), P_SymbList(0), P_FontsAry(0), P_Lfc(0), 
	P_StUsrP(0), P_PHC_List(0)
{
	Sign = SlConst::Signature_TWindow; // @v12.5.7
}

TWindow::~TWindow()
{
	delete P_Lmp;
	ZDELETE(P_SymbList);
	if(HW) {
		//
		// Обнуляем ссылку на this в системной структуре окна во
		// избежании попытки повторного удаления оконной процедурой.
		//
		TView::SetWindowUserData(HW, static_cast<void *>(0));
	}
	if(P_FontsAry) {
		for(uint c = 0; c < P_FontsAry->getCount(); c++)
			::DeleteObject(*static_cast<HFONT *>(P_FontsAry->at(c)));
		ZDELETE(P_FontsAry);
	}
	// @v12.2.4 (moved from TWindowBase::~TWindowBase()) {
	if(P_Lfc && !(Sf & (sfOnDestroy|sfOnParentDestruction))) {
		if(!P_Lfc->FatherKillMe())
			delete P_Lfc;
		P_Lfc = 0;
	}
	// } @v12.2.4
	delete P_StUsrP; // @v12.2.6
	delete P_PHC_List; // @v12.7.1
}

void TWindow::endModal(ushort command)
{
	HWND   h_wnd = H();
	EndModalCmd = NZOR(command, cmCancel);
	if(Sf & sfModal) {
		::PostMessageW(h_wnd, WM_NULL, 0, 0L);
	}
	else {
		// @v12.6.1 {
		/* @v12.6.2
		Sf |= sfOnDestroy;
		::DestroyWindow(h_wnd);
		HW = 0;
		Sf &= ~sfOnDestroy;
		*/
		// } @v12.6.1 
		// @v12.6.1 ::DestroyWindow(h_wnd);
		::DestroyWindow(h_wnd); // @v12.6.2 (возвращаем назад)
		// После вызова DestroyWindow экземпляр this разрушается: никаких действий с ним далее проводить нельзя.
	}
}

int TWindow::AddLocalMenuItem(uint ctrlId, uint buttonId, long keyCode, const char * pText)
{
	return SETIFZ(P_Lmp, new LocalMenuPool(this)) ? P_Lmp->AddItem(ctrlId, buttonId, keyCode, pText) : (SLibError = SLERR_NOMEM, 0);
}

void TWindow::close()
{
	if(IsCommandValid(cmClose))
		delete this;
}

static bool searchItem(TView * v, void * ptr) { return v->TestId(*static_cast<const ushort *>(ptr)); }

TView * FASTCALL TWindow::getCtrlByHandle(HWND h)
{
	if(h) {
		TView * p_temp = P_Last;
		if(p_temp) {
			const TView * p_term = P_Last;
			do {
				p_temp = p_temp->P_Next;
				if(p_temp && p_temp->IsConsistent()) {
					if(p_temp->GetId() && GetDlgItem(HW, p_temp->GetId()) == h)
						return p_temp;
				}
				else
					return 0;
			} while(p_temp != p_term);
		}
	}
	return 0;
}

HWND FASTCALL TWindow::getCtrlHandle(ushort ctlID) { return GetDlgItem(HW, ctlID); }
void * TWindow::messageToCtrl(ushort ctlID, ushort cmd, void *ptr) { return TView::messageCommand(getCtrlView(ctlID), cmd, ptr); }

int TWindow::setSmartListBoxOption(uint ctlID, uint option)
{
	int    ok = 1;
	SmartListBox * p_list = static_cast<SmartListBox *>(getCtrlViewEnsureSubsign(ctlID, TV_SUBSIGN_LISTBOX));
	if(p_list) {
		CALLPTRMEMB(p_list->P_Def, SetOption(option, 1));
	}
	else
		ok = 0;
	return ok;
}

void STDCALL TWindow::setCtrlReadOnly(ushort ctlID, bool enable)
{
	TView * v = getCtrlView(ctlID);
	if(v) {
		v->setState(sfReadOnly, enable);
		if(enable && P_Current && (P_Current->IsInState(sfDisabled|sfReadOnly) || P_Current == v)) // @v12.3.7 @fix (&& P_Current)
			selectNext();
	}
}

void FASTCALL TWindow::drawCtrl(ushort ctlID)
{
	TView * v = getCtrlView(ctlID);
	if(v) {
		HWND h = v->getHandle();
		if(h) {
			::InvalidateRect(h, 0, 1);
			::UpdateWindow(h);
		}
	}
}

void STDCALL TWindow::disableCtrl(ushort ctlID, int toDisable)
{
	TView * v = getCtrlView(ctlID);
	if(v) {
		v->setState(sfDisabled, LOGIC(toDisable));
		if(toDisable && P_Current && (P_Current->IsInState(sfDisabled) || P_Current == v)) // ((P_Current->state & sfDisabled))
			selectNext();
		if(P_Lmp) {
			uint   button_id = 0;
			if(P_Lmp->GetButtonIdByCtrlId(ctlID, &button_id) && button_id != ctlID)
				disableCtrl(button_id, toDisable); // @recursion
		}
	}
}

void cdecl TWindow::disableCtrls(int toDisable, ...)
{
	va_list p;
	ushort ctl;
	va_start(p, toDisable);
	while((ctl = va_arg(p, ushort)) != 0)
		disableCtrl(ctl, toDisable);
	va_end(p);
}

TButton * FASTCALL TWindow::SearchButton(uint cmd)
{
	TView * p_view = static_cast<TView *>(TView::messageBroadcast(this, cmSearchButton, reinterpret_cast<void *>(cmd)));
	return TView::IsSubSign(p_view, TV_SUBSIGN_BUTTON) ? static_cast<TButton *>(p_view) : 0;
}

int TWindow::selectButton(ushort cmd)
{
	int    ok = 1;
	TButton * p_view = SearchButton(cmd);
	if(p_view)
		SetCurrentView(p_view, forceSelect);
	else
		ok = 0;
	return ok;
}

void TWindow::showButton(uint cmd, bool s)
{
	TButton * p_view = SearchButton(cmd);
	CALLPTRMEMB(p_view, Show(s));
}

void TWindow::showButtonAndEnableCommand(uint cmd, bool s/*1 - show, 0 - hide*/) // @v12.7.1
{
	TButton * p_view = SearchButton(cmd);
	if(p_view) {
		p_view->Show(s);
	}
	enableCommand(cmd, s);
}

int TWindow::SetButtonText(uint cmd, const char * pText)
{
	int    ok = 1;
	TButton * p_ctl = SearchButton(cmd);
	if(p_ctl)
		p_ctl->SetText(pText);
	else
		ok = 0;
	return ok;
}

int TWindow::setButtonBitmap(uint cmd, uint bmpID)
{
	TButton * p_ctl = SearchButton(cmd);
	return p_ctl ? p_ctl->SetBitmap(bmpID) : 0;
}

int TWindow::destroyCtrl(uint ctlID)
{
	int    ok = -1;
	if(ctlID) {
		TView * p_v = getCtrlView(ctlID);
		if(p_v) {
			DestroyWindow(p_v->getHandle());
			removeView(p_v);
			delete p_v;
			ok = 1;
		}
	}
	return ok;
}

TLabel * FASTCALL TWindow::GetCtrlLabel(TView * pV) { return pV ? static_cast<TLabel *>(TView::messageBroadcast(this, cmSearchLabel, pV)) : 0; }
TLabel * FASTCALL TWindow::GetCtrlLabel(uint ctlID) { return GetCtrlLabel(getCtrlView(ctlID)); }

int TWindow::getLabelText(uint ctlID, SString & rText)
{
	rText.Z();
	TLabel * p_label = GetCtrlLabel(ctlID);
	return p_label ? (p_label->GetText(rText), 1) : 0;
}

int TWindow::setLabelText(uint ctlID, const char * pText)
{
	TLabel * p_label = GetCtrlLabel(ctlID);
	return p_label ? p_label->SetText(pText) : 0;
}

int STDCALL TWindow::setCtrlData(ushort ctlID, void * data)
{
	TView * v = getCtrlView(ctlID);
	return v ? (v->TransmitData(+1, data), 1) : 0;
}

int STDCALL TWindow::getCtrlData(ushort ctlID, void * data)
{
	TView * v = getCtrlView(ctlID);
	return v ? (v->TransmitData(-1, data), 1) : 0;
}

long FASTCALL TWindow::getCtrlLong(uint ctlID)
{
	long   val = 0;
	TView * p_v = getCtrlView(ctlID);
	CALLPTRMEMB(p_v, TransmitData(-1, &val));
	return val;
}

int STDCALL TWindow::setCtrlUInt16(uint ctlID, int s)
{
	uint16 val = static_cast<uint16>(s);
	return setCtrlData(ctlID, &val);
}

uint16 FASTCALL TWindow::getCtrlUInt16(uint ctlID)
{
	uint16 val = 0;
	TView * p_v = getCtrlView(ctlID);
	CALLPTRMEMB(p_v, TransmitData(-1, &val));
	return val;
}

double FASTCALL TWindow::getCtrlReal(uint ctlID)
{
	double val = 0.0;
	TView * p_v = getCtrlView(ctlID);
	CALLPTRMEMB(p_v, TransmitData(-1, &val));
	return val;
}

LDATE FASTCALL TWindow::getCtrlDate(uint ctlID)
{
	LDATE dt = ZERODATE;
	return getCtrlData(ctlID, &dt) ? dt : ZERODATE;
}

LTIME FASTCALL TWindow::getCtrlTime(uint ctlID)
{
	LTIME tm = ZEROTIME;
	return getCtrlData(ctlID, &tm) ? tm : ZEROTIME;
}

int STDCALL TWindow::setCtrlString(uint ctlID, const SString & s)
{
	int    ok = 0;
	char   temp_buf[1024];
	size_t temp_len = sizeof(temp_buf);
	char * p_temp = temp_buf;
	int    is_temp_allocated = 0;
	TView * p_v = static_cast<TView *>(getCtrlView(ctlID));
	if(p_v) {
		const uint ctrl_subsign = p_v->GetSubSign();
		if(ctrl_subsign == TV_SUBSIGN_INPUTLINE) {
			const size_t max_len = static_cast<TInputLine *>(p_v)->GetMaxLen();
			if(max_len > temp_len && s.Len() >= temp_len) {
				temp_len = max_len+32;
				p_temp = static_cast<char *>(SAlloc::M(temp_len));
				if(p_temp) {
					is_temp_allocated = 1;
					temp_len = max_len+32;
				}
				else {
					p_temp = temp_buf;
					temp_len = sizeof(temp_buf);
				}
			}
			s.CopyTo(p_temp, temp_len);
			ok = setCtrlData(ctlID, p_temp);
		}
		else if(ctrl_subsign == TV_SUBSIGN_IMAGEVIEW) {
			s.CopyTo(temp_buf, sizeof(temp_buf));
			ok = setCtrlData(ctlID, temp_buf);
		}
		else if(ctrl_subsign == TV_SUBSIGN_STATIC) {
			static_cast<TStaticText *>(p_v)->SetText(s);
		}
	}
	if(is_temp_allocated)
		ZFREE(p_temp);
	return ok;
}

int STDCALL TWindow::getCtrlString(uint ctlID, SString & rS)
{
	int    ok = 0;
	char   temp_buf[1024];
	char * p_temp = temp_buf;
	int    is_temp_allocated = 0;
	TInputLine * p_il = static_cast<TInputLine *>(getCtrlViewEnsureSubsign(ctlID, TV_SUBSIGN_INPUTLINE));
	if(p_il) {
		size_t max_len = p_il->GetMaxLen();
		if(max_len > sizeof(temp_buf)) {
			p_temp = static_cast<char *>(SAlloc::M(max_len+32));
			if(p_temp)
				is_temp_allocated = 1;
		}
		if(getCtrlData(ctlID, p_temp)) {
			rS = p_temp;
			ok = 1;
		}
	}
	if(is_temp_allocated)
		ZFREE(p_temp);
	return ok;
}

int STDCALL TWindow::setCtrlLong(uint ctlID, long val) { return setCtrlData(ctlID, &val); }
int STDCALL TWindow::setCtrlReal(uint ctlID, double val) { return setCtrlData(ctlID, &val); }
int STDCALL TWindow::setCtrlDate(uint ctlID, LDATE val) { return setCtrlData(ctlID, &val); }
int STDCALL TWindow::setCtrlTime(uint ctlID, LTIME val) { return setCtrlData(ctlID, &val); }
bool TWindow::setCtrlDatetime(uint dtCtlID, uint tmCtlID, LDATETIME dtm) { return BIN(setCtrlData(dtCtlID, &dtm.d) && setCtrlData(tmCtlID, &dtm.t)); }
bool TWindow::setCtrlDatetime(uint dtCtlID, uint tmCtlID, LDATE dt, LTIME tm) { return BIN(setCtrlData(dtCtlID, &dt) && setCtrlData(tmCtlID, &tm)); }
int  TWindow::getCtrlDatetime(uint dtCtlID, uint tmCtlID, LDATETIME & rDtm) { return BIN(getCtrlData(dtCtlID, &rDtm.d) && getCtrlData(tmCtlID, &rDtm.t)); }

bool TWindow::setCtrlDatetime(uint dtCtlID, uint tmCtlID, ued_t uedTime) // @v12.6.11
{
	bool   ok = false;
	SUniTime_Internal ut;
	if(UED::_GetRaw_Time(uedTime, ut)) {
		LDATETIME dtm;
		if(ut.GetDatetime(&dtm)) {
			ok = setCtrlDatetime(dtCtlID, tmCtlID, dtm);
		}
	}
	return ok;
}

int TWindow::getCtrlDatetime(uint dtCtlID, uint tmCtlID, ued_t & rUedTm) // @v12.6.11
{
	rUedTm.Z();
	bool   ok = false;
	LDATETIME dtm;
	if(getCtrlDatetime(dtCtlID, tmCtlID, dtm)) {
		if(checkdate(dtm.d)) {
			SUniTime_Internal ut(dtm);
			rUedTm = UED::_SetRaw_Time(UED_META_TIME_MSEC, ut);
			if(!!rUedTm) {
				ok = true;
			}
		}
	}
	return ok;
}

bool TWindow::SetDefaultButton(uint ctlID, bool setDefault)
{
	bool   ok = false;
	TButton * p_ctl = static_cast<TButton *>(getCtrlView(ctlID));
	if(p_ctl) {
		p_ctl->MakeDefault(setDefault, true);
		ok = true;
	}
	return ok;
}

void TWindow::setCtrlOption(ushort ctlID, ushort flags, int s)
{
	TView * v = getCtrlView(ctlID);
	if(v)
		SETFLAG(v->ViewOptions, flags, s);
}

int TWindow::SetFont(const SFontDescr & rFd)
{
	int    ok = 0;
	if(rFd.Face.NotEmpty() && rFd.Size) {
		HFONT new_font = static_cast<HFONT>(TView::CreateFont_(rFd));
		if(new_font) {
			ok = SETIFZ(P_FontsAry, new SVector(sizeof(HFONT))) ? P_FontsAry->insert(&new_font) : 0;
			::SendMessageW(H(), WM_SETFONT, reinterpret_cast<WPARAM>(new_font), TRUE);
		}
	}
	return ok;
}

int TWindow::SetCtrlFont(uint ctlID, const SFontDescr & rFd)
{
	int    ok = 0;
	HWND   h_ctl = GetDlgItem(H(), ctlID);
	if(h_ctl && rFd.IsDefined()) {
		HFONT new_font = static_cast<HFONT>(TView::CreateFont_(rFd));
		if(new_font) {
			ok = SETIFZ(P_FontsAry, new SVector(sizeof(HFONT))) ? P_FontsAry->insert(&new_font) : 0;
			::SendMessageW(h_ctl, WM_SETFONT, reinterpret_cast<WPARAM>(new_font), TRUE);
			ok = 1;
		}
	}
	return ok;
}

int TWindow::SetCtrlFont(uint ctrlID, const char * pFontName, int height)
{
	int    ok = -1;
	HFONT  new_font = TView::setFont(GetDlgItem(H(), ctrlID), pFontName, height);
	if(new_font) {
		SETIFZ(P_FontsAry, new SVector(sizeof(HFONT)));
		ok = P_FontsAry ? P_FontsAry->insert(&new_font) : 0;
	}
	return ok;
}

int __cdecl TWindow::SetCtrlsFont(const char * pFontName, int height, ...)
{
	int   ok = -1;
	long  ctrl_id;
	va_list  vl;
	va_start(vl, height);
	ctrl_id = va_arg(vl, long);
	if(ctrl_id) {
		HFONT  new_font = TView::setFont(GetDlgItem(H(), ctrl_id), pFontName, height);
		if(new_font) {
			SETIFZ(P_FontsAry, new SVector(sizeof(HFONT)));
			ok = P_FontsAry ? P_FontsAry->insert(&new_font) : 0;
			if(ok > 0)
				while((ctrl_id = va_arg(vl, long)) != 0)
					::SendMessageW(::GetDlgItem(H(), ctrl_id), WM_SETFONT, reinterpret_cast<WPARAM>(new_font), TRUE);
		}
	}
	va_end(vl);
	return ok;
}

int TWindow::getStaticText(ushort ctlID, SString & rBuf)
{
	rBuf.Z();
	int    ok = 0;
	TView * p_v = getCtrlView(ctlID);
	if(p_v && p_v->GetSubSign() == TV_SUBSIGN_STATIC) {
		static_cast<TStaticText *>(p_v)->GetText(rBuf);
		ok = 1;
	}
	return ok;
}

int TWindow::setStaticText(ushort ctlID, const char * pText)
{
	int    ok = 0;
	TView * p_v = getCtrlView(ctlID);
	if(p_v) {
		if(p_v->GetSubSign() == TV_SUBSIGN_STATIC) {
			static_cast<TStaticText *>(p_v)->SetText(pText);
			ok = 1;
		}
		else if(p_v->GetSubSign() == TV_SUBSIGN_INPUTLINE) {
			static_cast<TInputLine *>(p_v)->setText(pText);
		}
	}
	return ok;
}

void TWindow::showCtrl(ushort ctlID, bool s)
{
	TView * v = getCtrlView(ctlID);
	if(v) {
		v->setState(sfVisible, LOGIC(s));
	}
	else {
		HWND   w_ctl = ::GetDlgItem(HW, ctlID);
		if(w_ctl) {
			::ShowWindow(w_ctl, s ? SW_SHOW : SW_HIDE);
		}
	}
}

void FASTCALL TWindow::setTitle(const char * pBuf) { return Helper_SetTitle(pBuf, 0); }
void FASTCALL TWindow::setOrgTitle(const char * pBuf) { return Helper_SetTitle(pBuf, 1); }
const SString & TWindow::getTitle() const { return Title; }

void STDCALL TWindow::Helper_SetTitle(const char * pBuf, int setOrgTitle)
{
	if(!isempty(pBuf)) {
		SString temp_title;
		{
			// @v12.5.6 {
			if((pBuf[0] == '@' && pBuf[1] != '{') && SLS.LoadString_(pBuf+1, temp_title) > 0) {
				;
			}
			else {
				temp_title = pBuf;
				SLS.ExpandString(temp_title, CTRANSF_UTF8_TO_INNER);
			}
			// } @v12.5.6 
			/*
			if(pBuf[0] != '@' || SLS.LoadString_(pBuf+1, temp_title) <= 0) // @v11.9.11
				temp_title = pBuf;
			*/
		}
		HWND   title_wnd = GetDlgItem(HW, SPEC_TITLEWND_ID);
		Title = temp_title;
		if(setOrgTitle)
			OrgTitle = Title;
		SETIFZQ(title_wnd, HW);
		temp_title.Transf(CTRANSF_INNER_TO_OUTER);
		TView::SSetWindowText(HW, temp_title);
		APPL->UpdateItemInMenu(temp_title, this);
	}
}

void FASTCALL TWindow::setSubTitle(const char * pBuf)
{
	char   temp_buf[32];
	if(pBuf == 0) {
		temp_buf[0] = 0;
		pBuf = temp_buf;
	}
	if(Title.NotEmpty() || OrgTitle.NotEmpty()) {
		SString temp_title;
		setTitle(temp_title.Printf(OrgTitle.NotEmpty() ? OrgTitle : Title, pBuf));
	}
	else
		setTitle(pBuf);
}

void TWindow::showLocalMenu()
{
	if(ToolbarL.getItemsCount()) {
		TMenuPopup menu;
		ToolbarItem item;
		for(uint i = 0; ToolbarL.enumItems(&i, &item);) {
			if(item.KeyCode != TV_MENUSEPARATOR)
				menu.Add(item.ToolTipText, 0, item.KeyCode);
			else if(i < ToolbarL.getItemsCount()) // Последний разделитель не заносим
				menu.AddSeparator();
		}
		uint   cmd = 0;
		uint   key = 0;
		if(menu.Execute(HW, TMenuPopup::efRet, &cmd, &key) > 0) {
			if(cmd)
				TView::messageCommand(this, cmd);
			else if(key)
				TView::messageKeyDown(this, key);
		}
	}
}

int TWindow::translateKeyCode(ushort keyCode, uint * pCmd) const
{
	int    ok = 0;
	uint   idx = 0;
	if(ToolbarL.searchKeyCode(keyCode, &idx)) {
		const ToolbarItem & r_item = ToolbarL.getItem(idx);
		if(r_item.Cmd) {
			ASSIGN_PTR(pCmd, static_cast<uint>(r_item.Cmd));
			ok = 1;
		}
	}
	return ok;
}

void TWindow::setupToolbar(const ToolbarList * pToolbar)
{
	if(!RVALUEPTR(ToolbarL, pToolbar))
		ToolbarL.clearAll();
}

int TWindow::LoadToolbarResource(uint toolbarResourceId)
{
	int    ok = 1;
	if(toolbarResourceId) {
		ToolbarList tb_list;
		THROW(P_SlRez);
		THROW(::LoadToolbar(P_SlRez, TV_EXPTOOLBAR, toolbarResourceId, &tb_list));
		setupToolbar(&tb_list);
	}
	else
		ok = -1;
	CATCHZOK
	return ok;
}

HWND TWindow::showToolbar()
{
	HWND   h_tool_bar = CreateWindowEx(0, TOOLBARCLASSNAME, 0, WS_CHILD|TBSTYLE_TOOLTIPS|CCS_TOP|WS_CLIPSIBLINGS, 
		0, 0, 0, 0, H(), reinterpret_cast<HMENU>(1), TProgram::GetInst(), 0);
	/*
	SendMessage(h_tool_bar, TB_BUTTONSTRUCTSIZE, (WPARAM)sizeof(TBBUTTON), 0);
	TBADDBITMAP tbab;
	tbab.hInst  = HINST_COMMCTRL;
	tbab.nID    = IDB_STD_SMALL_COLOR;
	std_images  = SendMessage(h_tool_bar, TB_ADDBITMAP, 15, (WPARAM)&tbab);
	tbab.hInst  = TProgram::GetInst();
	tbab.nID    = Toolbar.getBitmap();
	user_images = SendMessage(h_tool_bar, TB_ADDBITMAP, 100, (WPARAM)&tbab);
	*/
	HIMAGELIST himl = ImageList_Create(GetSystemMetrics(SM_CXSMICON), GetSystemMetrics(SM_CYSMICON), ILC_COLOR32, 16, 64);
 	::SendMessage(h_tool_bar, CCM_SETVERSION, 5, 0);
	ToolbarItem item;
	for(uint i = 0; ToolbarL.enumItems(&i, &item);) {
		if(!(item.Flags & ToolbarItem::fHidden)) {
			TBBUTTON btns;
			/*
			btns.fsState = TBSTATE_ENABLED;
			btns.dwData  = 0;
			btns.iString = 0;
			*/
			if(!isempty(item.ToolTipText)) {
				long image_idx = -1;
				if((image_idx = ImageList_Add(himl, APPL->FetchBitmap(item.BitmapIndex), (HBITMAP)0)) >= 0)
					btns.iBitmap = MAKELONG(1, image_idx);
				/*
				btns.iBitmap = item.BitmapIndex + ((item.BitmapIndex < TB_ICON_USER) ? std_images : (user_images-TB_ICON_USER));
				btns.fsStyle   = TBSTYLE_BUTTON;
				btns.idCommand = item.KeyCode;
				*/
			}
			else {
				btns.iBitmap   = 0;
				btns.fsStyle   = TBSTYLE_SEP;
				btns.idCommand = 0;
			}
			::SendMessage(h_tool_bar, TB_ADDBUTTONS, 1, reinterpret_cast<LPARAM>(&btns));
		}
	}
	::SendMessage(h_tool_bar, TB_SETIMAGELIST, 0, reinterpret_cast<LPARAM>(himl));
	ShowWindow(h_tool_bar, SW_SHOW);
	return h_tool_bar;
}

IMPL_HANDLE_EVENT(TWindow)
{
	TViewGroup::handleEvent(event);
	if(event.isCmd(cmClose)) {
		if(!TVINFOPTR || TVINFOPTR == this || TVINFOVIEW->P_Owner == this) {
			if(IsInState(sfModal))
				TView::messageCommand(this, cmCancel, this);
			else
				close();
		}
		else
			return;
	}
	else if(event.isCmd(cmLocalMenu)) {
		if(P_Lmp && event.getCtlID())
			P_Lmp->ShowMenu(event.getCtlID());
		else
			return;
	}
	else if(event.isKeyDown(kbShiftF10))
		showLocalMenu();
	else
		return;
	clearEvent(event);
}

void TWindow::setState(uint aState, bool enable)
{
	TViewGroup::setState(aState, enable);
	if(aState & sfSelected) {
		setState(sfActive, enable); // @recursion
	}
}
//
//
//
TRect TWindow::getClientRect() const
{
	RECT r;
	return ::GetClientRect(HW, &r) ? r : TRect();
}

TRect TWindow::getRect() const
{
	RECT r;
	return ::GetWindowRect(HW, &r) ? r : TRect();
}

void TWindow::invalidateRect(const TRect & rRect, bool erase)
{
	RECT r = rRect;
	::InvalidateRect(HW, &r, erase);
}

void TWindow::invalidateRect(const FRect & rRect, bool erase)
{
	RECT r;
	r.left = R0i(rRect.a.x);
	r.top = R0i(rRect.a.y);
	r.right = R0i(rRect.b.x);
	r.bottom = R0i(rRect.b.y);
	::InvalidateRect(HW, &r, erase);
}

void TWindow::invalidateRegion(const SRegion & rRgn, bool erase)
{
	if(HW) {
		const SPtrHandle * p_hdl = reinterpret_cast<const SPtrHandle *>(&rRgn); // @trick
		const HRGN h_rgn = static_cast<HRGN>(static_cast<void *>(*p_hdl));
		::InvalidateRgn(HW, h_rgn, erase);
	}
}

void FASTCALL TWindow::invalidateAll(bool erase)
{
	if(HW) {
		::InvalidateRect(HW, 0, erase);
	}
}

int TWindow::RegisterMouseTracking(int leaveNotify, int hoverTimeout)
{
	return TView::Helper_RegisterMouseTracking(HW, leaveNotify, hoverTimeout);
}

int TWindow::SetCtlSymb(uint id, const char * pSymb)
{
	int    ok = -1;
	if(!isempty(pSymb) && id > 0) {
		SETIFZ(P_SymbList, new StrAssocArray);
		if(P_SymbList) {
			P_SymbList->Add(static_cast<long>(id), pSymb);
			ok = 1;
		}
		else
			ok = 0;
	}
	return ok;
}

TView * FASTCALL TWindow::CtrlIdToView(long id) const
{
	TView * v = P_Last;
	if(v) do {
		if(v->TestId(id))
			return v;
		else
			v = v->prev();
	} while(v != P_Last);
	return 0;
}

int TWindow::GetCtlSymb(uint id, SString & rBuf) const
{
	rBuf.Z();
	return BIN(P_SymbList && P_SymbList->GetText(static_cast<long>(id), rBuf) > 0);
}

void TWindow::InvalidateLayoutRefList(const SUiLayout::RefCollection & rRedrawLoList, int erase)
{
	for(uint i = 0; i < rRedrawLoList.GetCount(); i++) {
		const SUiLayout * p_lo = rRedrawLoList.Get(i);
		if(p_lo->IsConsistent())
			invalidateRect(p_lo->GetFrameAdjustedToParent(), LOGIC(erase));
	}
}

int TWindow::InsertCtl(TView * pCtl, uint id, const char * pSymb)
{
	int    ok = 0;
	if(pCtl) {
		if(pCtl->IsSubSign(TV_SUBSIGN_COMBOBOX)) {
			ComboBox * p_cb = static_cast<ComboBox *>(pCtl);
			if(p_cb->GetLink())
				Insert_(p_cb->GetLink());
		}
		Insert_(&pCtl->SetId(id));
		SetCtlSymb(id, pSymb);
		ok = 1;
	}
	return ok;
}

int TWindow::InsertCtlWithCorrespondingNativeItem(TView * pCtl, uint id, const char * pSymb, void * extraPtr)
{
	int    ok = 0;
	if(InsertCtl(pCtl, id, pSymb)) {
		TView::CreateCorrespondingNativeItem(pCtl);
		ok = 1;
	}
	return ok;
}

bool TWindow::SetLayout(SUiLayout * pLo)
{
	if(P_Lfc) {
		delete P_Lfc;
	}
	P_Lfc = pLo;
	return true;
}

void TWindow::SetupLayoutItem(SUiLayout * pLayout)
{
	if(pLayout) {
		P_Lfc = pLayout;
		P_Lfc->SetCallbacks(0, TWindowBase::SetupLayoutItemFrame, this);
	}
}

SUiLayout * TWindow::GetLayout() { return P_Lfc; }

SUiLayout * TWindow::FindLayoutBySymb(const char * pSymb)
{
	SUiLayout * p_result = 0;
	if(P_Lfc && !isempty(pSymb)) {
		p_result = P_Lfc->FindBySymb(pSymb);
	}
	return p_result;
}

void TWindow::EvaluateLayout(const TRect & rR)
{
	if(P_Lfc) {
		SUiLayout::Param evp;
		evp.ForceSize.x = static_cast<float>(rR.width());
		evp.ForceSize.y = static_cast<float>(rR.height());
		P_Lfc->Evaluate(&evp);
	}
}

void TWindow::DeleteChildLayout(TView * pV) // @v12.6.2
{
	if(P_Lfc && pV) {
		P_Lfc->DeleteItemByManagedPtr(pV);
	}
}

int TWindow::Helper_SetChildLayoutExcludedStatus(const void * pTopProcessedLayoutId, SUiLayout * pLo) // @v12.7.1
{
	int    ok = -1;
	if(pLo) {
		const  void * p_mp = SUiLayout::GetManagedPtr(pLo);
		if(p_mp) {
			TView * p_v = const_cast<TView *>(static_cast<const TView *>(p_mp));
			if(p_v->IsConsistent()) {
				if(p_v->IsInState(sfVisible)) {
					p_v->setState(sfVisible, false);
				}
				else {
					if(p_v->GetId()) {
						uint   _idx = 0;
						PreserveHiddenCtrlItems * p_phc_item = 0;
						if(!P_PHC_List) {
							P_PHC_List = new TSCollection <PreserveHiddenCtrlItems>();
						}
						THROW(P_PHC_List);
						if(P_PHC_List->lsearch(&pTopProcessedLayoutId, &_idx, PTR_CMPFUNC(uintptr_t))) {
							p_phc_item = P_PHC_List->at(_idx);
						}
						else {
							p_phc_item = P_PHC_List->CreateNewItem();
							THROW(p_phc_item);
							p_phc_item->P_Lo = pTopProcessedLayoutId;
						}
						if(p_phc_item) {
							THROW(p_phc_item->HiddenCtlIdList.add(p_v->GetId()));
						}
					}
				}
			}
		}
		const  uint cc_ = pLo->GetChildrenCount();
		for(uint i = 0; i < cc_; i++) {
			SUiLayout * p_lo_child = pLo->GetChild(i);
			THROW(Helper_SetChildLayoutExcludedStatus(pTopProcessedLayoutId, p_lo_child)); // @recursion
		}
		ok = 1;
	}
	CATCHZOK
	return ok;
}

int TWindow::SetChildLayoutExcludedStatus(SUiLayout * pLo) // @v12.7.1
{
	int    ok = -1;
	if(pLo && P_Lfc) {
		SUiLayout * p_lo = P_Lfc->DoesContain(pLo) ? pLo : 0;
		if(p_lo && !p_lo->IsExcluded()) {
			p_lo->SetExcludedStatus();
			if(!Helper_SetChildLayoutExcludedStatus(pLo, p_lo))
				ok = 0;
			else {
				const TRect cr = getClientRect();
				if(P_Lfc && !P_Lfc->GetParent()) {
					P_Lfc->GetLayoutBlock().SetFixedSize(cr);
					P_Lfc->Evaluate(0);
				}
				invalidateAll(true);
				::UpdateWindow(H());
				ok = 1;
			}
		}
	}
	return ok;
}

int TWindow::Helper_ResetChildLayoutExcludedStatus(const void * pTopProcessedLayoutId, SUiLayout * pLo) // @v12.7.1
{
	int    ok = -1;
	if(pLo) {
		const  void * p_mp = SUiLayout::GetManagedPtr(pLo);
		if(p_mp) {
			TView * p_v = const_cast<TView *>(static_cast<const TView *>(p_mp));
			if(p_v->IsConsistent()) {
				if(!p_v->IsInState(sfVisible)) {
					bool   do_show = true;
					if(p_v->GetId()) {
						uint   _idx = 0;
						if(P_PHC_List && P_PHC_List->lsearch(&pTopProcessedLayoutId, &_idx, PTR_CMPFUNC(uintptr_t))) {
							PreserveHiddenCtrlItems * p_phc_item = P_PHC_List->at(_idx);
							if(p_phc_item && p_phc_item->HiddenCtlIdList.lsearch(p_v->GetId())) {
								do_show = false;
							}
						}
					}
					if(do_show)
						p_v->setState(sfVisible, true);
				}
			}
		}
		const  uint cc_ = pLo->GetChildrenCount();
		for(uint i = 0; i < cc_; i++) {
			SUiLayout * p_lo_child = pLo->GetChild(i);
			THROW(Helper_ResetChildLayoutExcludedStatus(pTopProcessedLayoutId, p_lo_child)); // @recursion
		}
		ok = 1;
	}
	CATCHZOK
	return ok;
}

int TWindow::ResetChildLayoutExcludedStatus(SUiLayout * pLo) // @v12.7.1 @construction
{
	int    ok = -1;
	if(pLo && P_Lfc) {
		SUiLayout * p_lo = P_Lfc->DoesContain(pLo) ? pLo : 0;
		if(p_lo && p_lo->IsExcluded()) {
			Helper_ResetChildLayoutExcludedStatus(pLo, p_lo);
			p_lo->ResetExcludedStatus();
			{
				uint   _idx = 0;
				if(P_PHC_List && P_PHC_List->lsearch(&p_lo, &_idx, PTR_CMPFUNC(uintptr_t))) {
					P_PHC_List->atFree(_idx);
					if(!P_PHC_List->getCount())
						ZDELETE(P_PHC_List);
				}
			}
			{
				const TRect cr = getClientRect();
				if(P_Lfc && !P_Lfc->GetParent()) {
					P_Lfc->GetLayoutBlock().SetFixedSize(cr);
					P_Lfc->Evaluate(0);
				}
				invalidateAll(true);
				::UpdateWindow(H());
			}
			ok = 1;
		}
	}
	return ok;
}

/*static*/void __stdcall TWindow::SetupLayoutItemFrame(SUiLayout * pItem, const SUiLayout::Result & rR)
{
	TView * p_view = static_cast<TView *>(SUiLayout::GetManagedPtr(pItem));
	if(p_view)
		p_view->ChangeBounds(TRect(rR));
}

void TWindow::SetStorableUserParamsSymb(const char * pSymb) // @v12.2.6
{
	StorableUserParamsSymb = pSymb;
}

bool TWindow::SetStorableUserParamsSymbSuffix(const char * pSuffix)
{
	bool   ok = false;
	if(!isempty(pSuffix) && sisascii(pSuffix, sstrlen(pSuffix)) && StorableUserParamsSymb.NotEmpty()) {
		const char * p_div = "::";
		size_t fpos = 0;
		if(StorableUserParamsSymb.Search(p_div, 0, 0, &fpos)) {
			StorableUserParamsSymb.Trim(fpos);
		}
		StorableUserParamsSymb.Cat(p_div).Cat(pSuffix);
		ok = true;
	}
	return ok;
}

int TWindow::StoreUserParams() // @v12.2.6
{
	int    ok = -1;
	if(StorableUserParamsSymb.NotEmpty()) {
		SJson * p_js = P_StUsrP->ToJsonObj();
		if(p_js) {
			SString js_buf;
			p_js->ToStr(js_buf);
			{
				WinRegKey reg_key(HKEY_CURRENT_USER, SlConst::P_WrKey_UiStorableUserParams, 0/*read-only*/);
				if(reg_key.IsValid()) {
					ok = reg_key.PutString(StorableUserParamsSymb, js_buf);
				}
			}
			ZDELETE(p_js);
		}
	}
	return ok;
}

int TWindow::RestoreUserParams() // @v12.2.6
{
	int    ok = -1;
	if(StorableUserParamsSymb.NotEmpty()) {
		WinRegKey reg_key(HKEY_CURRENT_USER, SlConst::P_WrKey_UiStorableUserParams, 1/*read-only*/);
		if(reg_key.IsValid()) {
			SString js_buf;
			if(reg_key.GetString(StorableUserParamsSymb, js_buf) && js_buf.NotEmptyS()) {
				SJson * p_js = SJson::Parse(js_buf);
				if(p_js) {
					StorableUserParams params;
					if(params.FromJsonObj(p_js)) {
						if(!P_StUsrP) {
							P_StUsrP = new StorableUserParams(params);
							if(P_StUsrP)
								ok = 1;
						}
						else {
							*P_StUsrP = params;
							ok = 1;
						}
					}
					ZDELETE(p_js);
				}
			}
		}
	}
	return ok;
}

int TWindow::ReckonUserPosition(const TRect & rRect) // @v12.2.6
{
	int    ok = -1;
	if(WbCapability & wbcStorableUserParams) {
		if(!P_StUsrP)
			P_StUsrP = new StorableUserParams();
		P_StUsrP->Origin.Set(rRect.a.x, rRect.a.y);
		P_StUsrP->Size.Set(rRect.width(), rRect.height());
		if(StoreUserParams() > 0)
			ok = 1;
	}
	return ok;
}
//
// Ассоциирует с элементом диалога специальный список выбора, который фильтруется по мере ввода текста.
// Если proc = 0, то используется GetListFromSmartLbx
// Если wordSelExtra = 0 и элемент ctlID является списком или комбобоксом, то wordSelExtra = (long)SmartListBox*
//
int TWindow::SetupWordSelector(uint ctlID, WordSel_ExtraBlock * pExtra, long id, int minSymbCount, long flags)
{
	int    ok = -1;
	TView * p_v = getCtrlView(ctlID);
	if(p_v) {
		if(p_v->IsSubSign(TV_SUBSIGN_LISTBOX) || p_v->IsSubSign(TV_SUBSIGN_COMBOBOX)) {
			if(SETIFZ(pExtra, new WordSel_ExtraBlock())) {
				TWindow * p_dlg = this;
				SmartListBox * p_list = 0;
				if(p_v->IsSubSign(TV_SUBSIGN_LISTBOX))
					p_list = static_cast<SmartListBox *>(p_v);
				else {
					ListWindow * p_lw = static_cast<ComboBox *>(p_v)->getListWindow();
					if(p_lw) {
						p_list = p_lw->GetListBox();
						p_dlg = p_lw;
					}
				}
				if(p_list) {
					// hInputDlg, в данном случае это значение будет подставлено при вызове UiSearchBlock, который является диалогом
					pExtra->Init_Env(CTL_LBX_LIST, 0, p_dlg, p_list->GetId(), minSymbCount, flags);
					p_list->SetWordSelBlock(pExtra);
					ok = 1;
				}
			}
		}
		else if(p_v->IsSubSign(TV_SUBSIGN_INPUTLINE)) {
			if(flags & WordSel_ExtraBlock::fFreeText) {
				//
				// В случае WordSel_ExtraBlock::fFreeText нулевой pExtra сбросит текущую установку селектора
				//
				TInputLine * p_il = static_cast<TInputLine *>(p_v);
				CALLPTRMEMB(pExtra, Init_Env(p_il->GetId(), /*H()*/0, this, p_il->GetId(), minSymbCount, flags));
				p_il->setupFreeTextWordSelector(pExtra);
				ok = 1;
			}
			else if(pExtra) {
				pExtra->Init_Env(CTL_LBX_LIST, 0, this, p_v->GetId(), minSymbCount, flags);
				p_v->SetWordSelBlock(pExtra);
				pExtra->SetupData(id);
				ok = 1;
			}
		}
	}
	if(ok <= 0)
		delete pExtra;
	return ok;
}

int TWindow::ResetWordSelector(uint ctlID)
{
	int    ok = -1;
	TView * p_v = getCtrlView(ctlID);
	if(p_v) {
		if(p_v->IsSubSign(TV_SUBSIGN_LISTBOX) || p_v->IsSubSign(TV_SUBSIGN_COMBOBOX)) {
			SmartListBox * p_list = 0;
			if(p_v->IsSubSign(TV_SUBSIGN_LISTBOX))
				p_list = static_cast<SmartListBox *>(p_v);
			else {
				ListWindow * p_lw = static_cast<ComboBox *>(p_v)->getListWindow();
				if(p_lw)
					p_list = p_lw->GetListBox();
			}
			if(p_list) {
				p_list->SetWordSelBlock(0);
				ok = 1;
			}
		}
		else if(p_v->IsSubSign(TV_SUBSIGN_INPUTLINE)) {
			p_v->SetWordSelBlock(0);
			ok = 1;
		}
	}
	return ok;
}
//
//
//
static wchar_t * P_SLibWindowBaseClsName = L"SLibWindowBase";

/*static*/int TWindowBase::RegWindowClass(int iconId)
{
	WNDCLASSEX wc;
	const HINSTANCE h_inst = TProgram::GetInst();
	if(!::GetClassInfoExW(h_inst, P_SLibWindowBaseClsName, &wc)) {
		INITWINAPISTRUCT(wc);
		wc.lpszClassName = P_SLibWindowBaseClsName;
		wc.hInstance     = h_inst;
		wc.lpfnWndProc   = TWindowBase::WndProc;
		wc.style = /*CS_HREDRAW|CS_VREDRAW|*/ /*CS_OWNDC|*/CS_SAVEBITS|CS_DBLCLKS;
		wc.hIcon = iconId ? ::LoadIconW(h_inst, MAKEINTRESOURCE(/*ICON_MAIN_P2*/ /*102*/iconId)) : 0;
		wc.cbClsExtra    = BRWCLASS_CEXTRA;
		wc.cbWndExtra    = BRWCLASS_WEXTRA;
		return ::RegisterClassExW(&wc);
	}
	else
		return -1;
}

/*static*/void TWindowBase::Helper_Finalize(HWND hWnd, TBaseBrowserWindow * pView)
{
	if(pView) {
		SETIFZ(pView->EndModalCmd, cmCancel);
		APPL->DelItemFromMenu(pView);
		pView->ResetOwnerCurrent();
		if(!pView->IsInState(sfModal)) {
			APPL->P_DeskTop->RemoveChild(pView);
			TView::SetWindowUserData(hWnd, 0);
			if(!(pView->Sf & sfOnDestroy)) { // @v12.5.4
				delete pView;
			}
		}
	}
}

/*static*/void TWindowBase::Helper_SetFocus(HWND hWnd, TBaseBrowserWindow * pView)
{
	if(!(TView::SGetWindowStyle(hWnd) & WS_CAPTION)) {
		SetWindowPos(hWnd, HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE|SWP_NOSIZE);
		APPL->NotifyFrame(0);
	}
	if(pView && pView->IsConsistent() && !(pView->Sf & sfOnDestroy)) { // @v12.6.1 (&& !(pView->Sf & sfOnDestroy))
		APPL->SelectTabItem(pView);
		TView::messageBroadcast(pView, cmReceivedFocus);
		pView->select();
		if(pView->P_Owner) {
			TView::messageCommand(pView->P_Owner, cmChildFocusReceived, pView);
		}
	}
}

TWindowBase::TWindowBase(const wchar_t * pWndClsName, long wbCapability) : ClsName(SUcSwitchW(pWndClsName)), TWindow(wbCapability), WbState(0)
{
}

TWindowBase::~TWindowBase()
{
	TWindowBase * p_this_view_from_wnd = 0;
	if(::IsWindow(HW)) {
		p_this_view_from_wnd = static_cast<TWindowBase *>(TView::GetWindowUserData(HW));
		if(p_this_view_from_wnd) {
			Sf |= sfOnDestroy;
			::DestroyWindow(HW);
			HW = 0;
			Sf &= ~sfOnDestroy;
		}
	}
}

int TWindowBase::Create(void * hParentWnd, long createOptions)
{
	const HINSTANCE h_inst = TProgram::GetInst();
	TWindowBase::RegWindowClass(102);
	SString title_buf = getTitle();
	title_buf.SetIfEmpty(ClsName).Transf(CTRANSF_INNER_TO_OUTER);
	HWND  hw_parent = static_cast<HWND>(hParentWnd);
	DWORD style = WS_HSCROLL|WS_VSCROLL /*| WS_CLIPSIBLINGS | WS_CLIPCHILDREN*/;
	int   x = ViewSize.x ? ViewOrigin.x : CW_USEDEFAULT;
	int   y = ViewSize.y ? ViewOrigin.y : CW_USEDEFAULT;
	int   cx = NZOR(ViewSize.x, CW_USEDEFAULT);
	int   cy = NZOR(ViewSize.y, CW_USEDEFAULT);
	if(APPL->H_MainWnd && createOptions & coMaxSize) {
		RECT par_rect, r;
		GetWindowRect(APPL->H_MainWnd, &par_rect);
		APPL->GetStatusBarRect(&r);
		int    status_height = r.bottom - r.top;
		int    tree_width = 0;
		if(APPL->IsTreeVisible()) {
			APPL->GetTreeRect(r);
			tree_width = r.right - r.left;
		}
		const int par_wd = par_rect.right-par_rect.left;
		const int par_ht = par_rect.bottom-par_rect.top;
		const int border_x = GetSystemMetrics(SM_CXBORDER);
		const int border_y = GetSystemMetrics(SM_CYBORDER);
		const int menu_y = GetSystemMetrics(SM_CYMENU);
		const int cap_y = GetSystemMetrics(SM_CYCAPTION);
		x   = tree_width + border_x + par_rect.left;
		y   = border_y + cap_y + menu_y + par_rect.top;
		cx  = par_wd - border_x * 2 - tree_width - x;
		cy  = par_ht - border_y * 2 - cap_y - menu_y - status_height - y;
	}
	else {

	}
	Parent = hw_parent; // @v11.2.4
	if(createOptions & coChild) {
		style = WS_CHILD|WS_TABSTOP;
		HW = CreateWindowExW(WS_EX_CLIENTEDGE, P_SLibWindowBaseClsName, SUcSwitchW(title_buf), style, 0, 0, cx, cy, hw_parent, 0, h_inst, this);
	}
	else { // coPopup
		style = WS_POPUP|WS_CAPTION|WS_SYSMENU|WS_THICKFRAME|WS_VISIBLE;
		if(createOptions & coMDI) {
			MDICREATESTRUCTW child;
			child.szClass = P_SLibWindowBaseClsName;
			child.szTitle = SUcSwitchW(title_buf);
			child.hOwner = h_inst;
			child.x  = CW_USEDEFAULT;
			child.y  = CW_USEDEFAULT;
			child.cx = CW_USEDEFAULT;
			child.cy = CW_USEDEFAULT;
			child.style  = style;
			child.lParam = reinterpret_cast<LPARAM>(this);
			HW = reinterpret_cast<HWND>(LOWORD(SendMessageW(hw_parent, WM_MDICREATE, 0, reinterpret_cast<LPARAM>(&child))));
		}
		else {
			HW = ::CreateWindowExW(0, P_SLibWindowBaseClsName, SUcSwitchW(title_buf), style, x, y, cx, cy, hw_parent, 0, h_inst, this);
			//RedrawWindow(HW, 0, 0, RDW_ERASE); // @v12.5.6
		}
	}
	return BIN(HW);
}

int TWindowBase::AddChild(TWindowBase * pWin, long createOptions, long zone)
{
	int    ok = 1;
	if(pWin) {
		pWin->Create(HW, createOptions);
		TWindow::Insert_(pWin);
		::ShowWindow(pWin->H(), SW_SHOWNORMAL);
		::UpdateWindow(H());
	}
	return ok;
}

int TWindowBase::AddChildWithLayout(TWindowBase * pChildWindow, long createOptions, SUiLayout * pLayout) 
{
	int    ok = 1;
	if(pChildWindow) {
		pChildWindow->Create(HW, createOptions);
		TWindow::Insert_(pChildWindow);
		if(pLayout) {
			assert(P_Lfc);
			if(P_Lfc) {
				pChildWindow->SetupLayoutItem(pLayout);
				P_Lfc->GetRoot()->Evaluate(0);
			}
		}
		::ShowWindow(pChildWindow->H(), SW_SHOWNORMAL);
		::UpdateWindow(H());
	}
	return ok;
}

IMPL_HANDLE_EVENT(TWindowBase)
{
	if(event.isCmd(cmExecute)) {
		ushort last_command = 0;
		SString buf(getTitle());
		buf.Transf(CTRANSF_INNER_TO_OUTER);
		if(APPL->H_MainWnd) {
			if(::IsIconic(APPL->H_MainWnd))
				::ShowWindow(APPL->H_MainWnd, SW_MAXIMIZE);
			if(IsMDIClientWindow(APPL->H_MainWnd))
				Create(APPL->H_MainWnd, coMDI);
			else
				Create(APPL->H_TopOfStack, coPopup);
		}
		if(APPL->PushModalWindow(this, HW)) {
			APPL->MsgLoop(this, EndModalCmd);
			last_command = EndModalCmd;
			EndModalCmd = 0;
			APPL->PopModalWindow(this, 0);
		}
		// @v12.2.4 {
		//::DestroyWindow(H());
		//HW = 0;
		// } @v12.2.4 
		clearEvent(event);
		event.message.infoLong = last_command;
	}
	else {
		TWindow::handleEvent(event);
		if(TVINFOPTR) {
			if(event.isCmd(cmInit)) {
				const TRect cr = getClientRect();
				if(P_Lfc && !P_Lfc->GetParent()) {
					P_Lfc->GetLayoutBlock().SetFixedSize(cr);
					P_Lfc->Evaluate(0);
				}
			}
			else if(event.isCmd(cmSetBounds)) {
				const TRect * p_rc = static_cast<const TRect *>(TVINFOPTR);
				::SetWindowPos(H(), 0, p_rc->a.x, p_rc->a.y, p_rc->width(), p_rc->height(), SWP_NOZORDER|SWP_NOREDRAW|SWP_NOCOPYBITS);
				clearEvent(event);
			}
			else if(event.isCmd(cmSize)) {
				//SizeEvent * p_se = static_cast<SizeEvent *>(TVINFOPTR);
				const TRect cr = getClientRect();
				if(P_Lfc && !P_Lfc->GetParent()) {
					P_Lfc->GetLayoutBlock().SetFixedSize(cr);
					P_Lfc->Evaluate(0);
				}
				// @v12.2.6 {
				if(WbCapability & wbcStorableUserParams) {
					ReckonUserPosition(getRect());
				}
				// } @v12.2.6 
				invalidateAll(true);
				::UpdateWindow(H());
				// Don't call clearEvent(event) there!
			}
		}
	}
}

void TWindowBase::SetDefaultCursor()
{
	::SetCursor(::LoadCursor(0, IDC_ARROW));
}

void FASTCALL TWindowBase::RegisterMouseTracking_(bool force)
{
	if(force || !(WbState & wbsMouseTrackRegistered)) {
		TWindow::RegisterMouseTracking(1, 0);
		WbState |= wbsMouseTrackRegistered;
	}
}

bool TWindowBase::MakeMouseEvent(uint msg, WPARAM wParam, LPARAM lParam, MouseEvent & rMe)
{
	bool   result = MakeMouseEvent_Base(msg, wParam, lParam, rMe);
	if(result) {
		switch(msg) {
			case WM_LBUTTONDOWN:
				::SetCapture(HW);
				break;
			case WM_LBUTTONUP:
				::ReleaseCapture();
				break;
			case WM_MOUSEMOVE:
				if(getClientRect().contains(rMe.Coord)) {
					RegisterMouseTracking_(false);
				}
				break;
			case WM_MOUSEHOVER:
				WbState &= ~wbsMouseTrackRegistered;
				break;
			case WM_MOUSELEAVE:
				WbState &= ~wbsMouseTrackRegistered;
				break;
		}
	}
	return result;
}

SetFontEvent::SetFontEvent(void * pFontHandle, int doRedraw) : FontHandle(pFontHandle), DoRedraw(doRedraw)
{
}

PaintEvent::PaintEvent() : PaintType(0), H_DeviceContext(0), Flags(0)
{
	Rect.Z();
}

/*static*/int TView::Helper_SendCmSizeAsReplyOnWmSize(TView * pV, WPARAM wParam, LPARAM lParam)
{
	int   result = -1;
	if(pV) {
		SizeEvent se;
		switch(wParam) {
			case SIZE_MAXHIDE:   se.ResizeType = SizeEvent::tMaxHide;   break;
			case SIZE_MAXIMIZED: se.ResizeType = SizeEvent::tMaximized; break;
			case SIZE_MAXSHOW:   se.ResizeType = SizeEvent::tMaxShow;   break;
			case SIZE_MINIMIZED: se.ResizeType = SizeEvent::tMinimized; break;
			case SIZE_RESTORED:  se.ResizeType = SizeEvent::tRestored;  break;
			default: se.ResizeType = 0; break;
		}
		se.PrevSize = pV->ViewSize;
		pV->ViewSize = se.NewSize.setwparam(static_cast<uint32>(lParam));
		if(TView::messageCommand(pV, cmSize, &se))
			result = 0;
	}
	return result;
}

/*static*/int TWindowBase::OnCreate(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	TWindowBase * p_view = 0;
	CreateBlock cr_blk;
	MEMSZERO(cr_blk);
	CREATESTRUCTW * p_init_data = reinterpret_cast<CREATESTRUCTW *>(lParam);
	if(IsMDIClientWindow(p_init_data->hwndParent)) {
		MDICREATESTRUCTW * p_mdi_init_data = static_cast<LPMDICREATESTRUCT>(p_init_data->lpCreateParams);
		p_view = reinterpret_cast<TWindowBase *>(p_mdi_init_data->lParam);
		p_view->WbState |= wbsMDI;
		cr_blk.Coord.setwidthrel(p_mdi_init_data->x, p_mdi_init_data->cx);
		cr_blk.Coord.setheightrel(p_mdi_init_data->y, p_mdi_init_data->cy);
		cr_blk.Param = reinterpret_cast<void *>(p_mdi_init_data->lParam);
		cr_blk.H_Process = p_mdi_init_data->hOwner;
		cr_blk.Style = p_mdi_init_data->style;
		cr_blk.ExStyle = 0;
		cr_blk.H_Parent = 0;
		cr_blk.H_Menu = 0;
		cr_blk.P_WndCls = SUcSwitchW(p_mdi_init_data->szClass);
		cr_blk.P_Title = SUcSwitchW(p_mdi_init_data->szTitle);
	}
	else {
		p_view = static_cast<TWindowBase *>(p_init_data->lpCreateParams);
		p_view->WbState &= ~wbsMDI;
		cr_blk.Coord.setwidthrel(p_init_data->x, p_init_data->cx);
		cr_blk.Coord.setheightrel(p_init_data->y, p_init_data->cy);
		cr_blk.Param = p_init_data->lpCreateParams;
		cr_blk.H_Process = p_init_data->hInstance;
		cr_blk.Style = p_init_data->style;
		cr_blk.ExStyle = p_init_data->dwExStyle;
		cr_blk.H_Parent = p_init_data->hwndParent;
		cr_blk.H_Menu = p_init_data->hMenu;
		cr_blk.P_WndCls = SUcSwitchW(p_init_data->lpszClass);
		cr_blk.P_Title = SUcSwitchW(p_init_data->lpszName);
	}
	if(p_view) {
		p_view->HW = hWnd;
		p_view->ViewOrigin.Set(p_init_data->x, p_init_data->y);
		p_view->ViewSize.Set(p_init_data->cx, p_init_data->cy);
		//p_view->RegisterMouseTracking(1);
		TView::SetWindowUserData(hWnd, p_view);
		TView::messageCommand(p_view, cmInit, &cr_blk);
		{
			SetupCtrlTextProc(p_view->H(), 0);
			TView * p_child_view = p_view->P_Last;
			if(p_child_view) {
				do {
					HWND   ctrl = GetDlgItem(hWnd, p_child_view->GetId());
					SETIFZ(ctrl, GetDlgItem(hWnd, MAKE_BUTTON_ID(p_child_view->GetId(), 1)));
					if(IsWindow(ctrl)) {
						p_child_view->Parent = hWnd;
						// Теоретически, в качестве первого аргумента должно быть message (WM_CREATE),
						// но учитывая то, что блок перенесен из TDialog для унификации взаимодействия с
						// управляющими элементами и из иных окон, пока для совместимости оставим WM_INITDIALOG
						p_child_view->handleWindowsMessage(WM_INITDIALOG, wParam, lParam);
						EnableWindow(ctrl, !p_child_view->IsInState(sfDisabled));
					}
				} while((p_child_view = p_child_view->prev()) != p_view->P_Last);
			}
			EnumChildWindows(hWnd, SetupCtrlTextProc, 0);
		}
		return 0;
	}
	else
		return -1;
}

/*static*/LRESULT CALLBACK TWindowBase::WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	TWindowBase * p_view = static_cast<TWindowBase *>(TView::GetWindowUserData(hWnd));
	switch(message) {
		case WM_HELP:
			{
				HelpEvent he;
				MEMSZERO(he);
				const HELPINFO * p_hi = reinterpret_cast<const HELPINFO *>(lParam);
				if(p_hi) {
					if(p_hi->iContextType == HELPINFO_MENUITEM)
						he.ContextType = HelpEvent::ctxtMenu;
					else if(p_hi->iContextType == HELPINFO_WINDOW)
						he.ContextType = HelpEvent::ctxtWindow;
					he.CtlId = p_hi->iCtrlId;
					he.H_Item = p_hi->hItemHandle;
					he.ContextId = p_hi->dwContextId;
					he.Mouse = p_hi->MousePos;
				}
				TView::messageCommand(p_view, cmHelp, &he);
			}
			break;
		case WM_CREATE:
			return TWindowBase::OnCreate(hWnd, message, wParam, lParam);
		case WM_DESTROY:
			if(p_view) {
				SETIFZQ(p_view->EndModalCmd, cmCancel);
				p_view->ResetOwnerCurrent();
				if(!p_view->IsInState(sfModal)) {
					APPL->P_DeskTop->RemoveChild(p_view);
					if(!(p_view->Sf & sfOnDestroy)) {
						delete p_view;
						TView::SetWindowUserData(hWnd, nullptr);
					}
				}
			}
			return 0;
		case WM_SETFONT:
			{
				SetFontEvent sfe(reinterpret_cast<void *>(wParam), LOWORD(lParam));
				if(TView::messageCommand(p_view, cmSetFont, &sfe))
					return 0;
			}
			break;
		case WM_SIZE:
			if(!TView::Helper_SendCmSizeAsReplyOnWmSize(p_view, wParam, lParam))
				return 0;
			break;
		case WM_MOVE:
			{
				p_view->ViewOrigin.setwparam(static_cast<uint32>(lParam));
				if(TView::messageCommand(p_view, cmMove))
					return 0;
			}
			break;
		case WM_PAINT:
			if(p_view) {
				void * p_ret = 0;
				PAINTSTRUCT ps;
				PaintEvent pe;
				pe.PaintType = PaintEvent::tPaint;
				BeginPaint(hWnd, &ps);
				SETFLAG(pe.Flags, PaintEvent::fErase, ps.fErase);
				pe.Rect = ps.rcPaint;
				const  bool use_draw_buf = LOGIC(static_cast<const TWindowBase *>(p_view)->WbCapability & wbcDrawBuffer);
				if(!use_draw_buf || !ps.fErase) {
					RECT   cr;
					HDC    h_dc_mem = 0;
					HBITMAP h_bmp = 0;
					HBITMAP h_old_bmp = 0;
					if(use_draw_buf) {
						GetClientRect(hWnd, &cr);
						h_dc_mem = CreateCompatibleDC(ps.hdc);
						h_bmp = CreateCompatibleBitmap(ps.hdc, cr.right - cr.left, cr.bottom - cr.top);
						h_old_bmp = static_cast<HBITMAP>(::SelectObject(h_dc_mem, h_bmp));
						pe.H_DeviceContext = h_dc_mem;
					}
					else
						pe.H_DeviceContext = ps.hdc;
					p_ret = TView::messageCommand(p_view, cmPaint, &pe);
					if(use_draw_buf) {
						BitBlt(ps.hdc, 0, 0, cr.right - cr.left, cr.bottom - cr.top, h_dc_mem, 0, 0, SRCCOPY);
						SelectObject(h_dc_mem, h_old_bmp);
						ZDeleteWinGdiObject(&h_bmp);
						DeleteDC(h_dc_mem);
					}
				}
				EndPaint(hWnd, &ps);
				//if(p_ret)
					return 0;
			}
			break;
		case WM_NCPAINT:
			{
				PaintEvent pe;
				pe.PaintType = PaintEvent::tNcPaint;
				HDC hdc = GetDCEx(hWnd, (HRGN)wParam, DCX_WINDOW|DCX_INTERSECTRGN);
				pe.H_DeviceContext = hdc;
				void * p_ret = TView::messageCommand(p_view, cmPaint, &pe);
				ReleaseDC(hWnd, hdc);
				if(p_ret)
					return 0;
			}
			break;
		case WM_ERASEBKGND:
			if(p_view) {
				PaintEvent pe;
				pe.PaintType = PaintEvent::tEraseBackground;
				pe.H_DeviceContext = reinterpret_cast<void *>(wParam);
				pe.Rect = p_view->getClientRect();
				void * p_ret = TView::messageCommand(p_view, cmPaint, &pe);
				//
				// Если получатель очистил фон, он должен акцептировть сообщение. Windows ожидает получить в этом случае !0.
				//
				return BIN(p_ret);
			}
			break;
		case WM_HSCROLL:
		case WM_VSCROLL:
			{
				ScrollEvent se;
				MEMSZERO(se);
				if(message == WM_HSCROLL)
					se.Dir = DIREC_HORZ;
				else if(message == WM_VSCROLL)
					se.Dir = DIREC_VERT;
				se.H_Wnd = reinterpret_cast<void *>(lParam);
				switch(LOWORD(wParam)) {
					case SB_TOP:       se.Type = ScrollEvent::tTop; break;
					case SB_BOTTOM:    se.Type = ScrollEvent::tBottom; break;
					case SB_ENDSCROLL: se.Type = ScrollEvent::tEnd; break;
					case SB_LINEDOWN:  se.Type = ScrollEvent::tLineDown; break;
					case SB_LINEUP:    se.Type = ScrollEvent::tLineUp; break;
					case SB_PAGEDOWN:  se.Type = ScrollEvent::tPageDown; break;
					case SB_PAGEUP:    se.Type = ScrollEvent::tPageUp; break;
					case SB_THUMBPOSITION:
						se.Type = ScrollEvent::tThumbPos;
						se.TrackPos = HiWord(wParam);
						break;
					case SB_THUMBTRACK:
						se.Type = ScrollEvent::tThumbTrack;
						se.TrackPos = HiWord(wParam);
						break;
				}
				TView::messageCommand(p_view, cmScroll, &se);
			}
			break;
		case WM_LBUTTONDOWN:
		case WM_MOUSEWHEEL:
			if(hWnd != GetFocus())
				SetFocus(hWnd);
			if(hWnd != GetCapture())
				::SetCapture(hWnd);
		case WM_LBUTTONUP:
		case WM_LBUTTONDBLCLK:
		case WM_RBUTTONDOWN:
		case WM_RBUTTONUP:
		case WM_RBUTTONDBLCLK:
		case WM_MBUTTONDOWN:
		case WM_MBUTTONUP:
		case WM_MBUTTONDBLCLK:
		case WM_MOUSEMOVE:
		case WM_MOUSELEAVE:
		case WM_MOUSEHOVER:
			if(p_view) {
				MouseEvent me;
				p_view->MakeMouseEvent(message, wParam, lParam, me);
				if(TView::messageCommand(p_view, cmMouse, &me))
					return 0;
			}
			break;
		case WM_KEYDOWN:
			p_view->HandleKeyboardEvent(LOWORD(wParam));
			return 0;
		case WM_CHAR:
			if(p_view && (wParam != VK_RETURN || LOBYTE(HIWORD(lParam)) != 0x1c))
				TView::messageKeyDown(p_view, static_cast<uint>(wParam));
			return 0;
		case WM_DRAWITEM:
			return p_view ? p_view->RedirectDrawItemMessage(message, wParam, lParam) : FALSE;
		case WM_CLOSE:
			if(p_view && p_view->IsInState(sfModal)) {
				TView::messageCommand(p_view, cmCancel, p_view);
				return 0;
			}
			break;
		case WM_COMMAND:
			// Этот участок кода почти в точности скопирован из класса TDialog. Вполне возможно, что возникнут проблемы!
			{
				const  uint16 hiw = HIWORD(wParam);
				const  uint16 low = LOWORD(wParam);
				if(GetKeyState(VK_CONTROL) & 0x8000 && low != cmaCalculate && hiw != EN_UPDATE && hiw != EN_CHANGE) {
					//return 0;
					;
				}
				else if(p_view) {
					if(hiw == 0 && low == IDCANCEL) {
						TView::messageCommand(p_view, cmCancel, p_view);
						//return 0;
					}
					else {
						if(!lParam) {
							if(hiw == 0) { // from menu
								TView::messageKeyDown(p_view, low);
								return 0;
							}
							else if(hiw == 1) { // from accelerator
								TEvent event;
								event.what = TEvent::evCommand;
								event.message.command = low;
								p_view->handleEvent(event);
							}
						}
						TView * v = p_view->CtrlIdToView(CLUSTER_ID(low));
						CALLPTRMEMB(v, handleWindowsMessage(message, wParam, lParam));
					}
				}
			}
			break;
		case WM_VKEYTOITEM: // @v11.2.4 (сделано по аналогии с аналогичным сообщением в TDialog::DialogProc)
			if(PassMsgToCtrl(hWnd, message, wParam, lParam) == -1) {
				CALLPTRMEMB(p_view, HandleKeyboardEvent(LOWORD(wParam)));
			}
			::SendMessage(hWnd, WM_USER_KEYDOWN, wParam, lParam);
			return 0;
		default:
			break;
	}
	return DefWindowProc(hWnd, message, wParam, lParam);
}
