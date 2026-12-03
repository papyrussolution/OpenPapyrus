// TDIALOG.CPP  TurboVision 1.0
// Copyright (c) 1991 by Borland International
// Modified by A.Sobolev 1994, 1996-2001, 2002, 2003, 2004, 2005, 2006, 2007, 2008, 2010, 2011, 2013, 2015, 2016, 2017, 2018, 2019, 2020, 2021, 2022, 2023, 2024, 2025, 2026
// @codepage UTF-8
// Release for WIN32
//
#include <slib-internal.h>
#pragma hdrstop
#include <ppdefs.h> // @Muxa При вызове findResource используется TAB_HELP, определенный в ppdefs.h

#define TV_DEBUG_STACK 0
//
CtrlGroup::CtrlGroup() : Id(0), State(0) 
{
}

CtrlGroup::~CtrlGroup() 
{
}

void   CtrlGroup::handleEvent(TDialog*, TEvent&) {}
int    CtrlGroup::setData(TDialog*, void *) { return -1; }
int    CtrlGroup::getData(TDialog*, void *) { return -1; }
//
//
//
ODC    OwnerDrawCtrls[32]; // @global
//
//
/*static*/void TDialog::centerDlg(HWND hWnd)
{
	const int sx = ::GetSystemMetrics(SM_CXSCREEN);
	const int sy = ::GetSystemMetrics(SM_CYSCREEN);
	RECT   r;
	::GetWindowRect(hWnd, &r);
	r.right  -= r.left;
	r.bottom -= r.top;
	r.left = (sx-r.right)  / 2;
	r.top  = (sy-r.bottom) / 2;
	::MoveWindow(hWnd, r.left, r.top, r.right, r.bottom, 1);
}

int TDialog::setupPosition()
{
	int    ok = -1;
	RECT   r;
	if(DlgFlags & fCascade) {
		RECT  pr;
		if(GetWindowRect(PrevInStack, &pr) && GetWindowRect(H(), &r))
			MoveWindow(H(), pr.left + 10, pr.top + 10, r.right - r.left, r.bottom - r.top, TRUE);
		else
			centerDlg(H());
		ok = 2;
	}
	else if(DlgFlags & fUserSettings) {
		if(GetWindowRect(H(), &r)) {
			int    x = Settings.Left;
			int    y = Settings.Top;
			const  int sizex = r.right - r.left;
			const  int sizey = r.bottom - r.top;
			const  int sx = GetSystemMetrics(SM_CXFULLSCREEN);
			const  int sy = GetSystemMetrics(SM_CYFULLSCREEN);
			SETMIN(x, sx-sizex);
			SETMAX(x, 0);
			SETMIN(y, sy - sizey);
			SETMAX(y, 0);
			::MoveWindow(H(), x, y, sizex, sizey, TRUE);
			ok = 1;
		}
		else
			ok = 0;
	}
	else {
		SPoint2S next_dialog_lu_pos = SLS.GetTLA().GetNextDialogLuPos();
		if(next_dialog_lu_pos.x >= 0 && next_dialog_lu_pos.y >= 0) {
			RECT  pr;
			if(::GetWindowRect(PrevInStack, &pr) && ::GetWindowRect(H(), &r))
				::MoveWindow(H(), next_dialog_lu_pos.x, next_dialog_lu_pos.y, r.right - r.left, r.bottom - r.top, TRUE);
			ok = 2;
		}
		else if(DlgFlags & fCentered) {
			centerDlg(H());
			ok = 2;
		}
	}
	return 1; // @?
}

SString & TProgram::MakeModalStackDebugText(SString & rBuf) const
{
	rBuf.Z();
	SString temp_buf;
	for(uint i = 0; i < ModalStack.getPointer(); i++) {
		HWND _hs = *static_cast<HWND *>(ModalStack.at(i));
		if(i)
			rBuf.Space().Cat(">>").Space();
		if(::IsWindow(_hs))
			TView::SGetWindowText(_hs, temp_buf);
		else
			temp_buf = "non window";
		rBuf.CatHex(reinterpret_cast<intptr_t>(_hs)).Space().CatBrackStr(temp_buf);
	}
	return rBuf;
}

int TProgram::TestWindowForEndModal(TWindow * pV)
{
	int    ok = 0;
	assert(pV);
	void * p_prev = ModalStack.SStack::peek();
	if(p_prev) {
		HWND   h_prev = *static_cast<HWND *>(p_prev);
		if(h_prev == pV->H()) {
			ok = 1;
		}
		else {
			SString msg_buf, temp_buf;
			MakeModalStackDebugText(temp_buf);
			(msg_buf = "Exit nontop window from modal mode (h_prev != pV->hWnd)").CatDiv(':', 2).Cat(temp_buf);
			SLS.LogMessage(0, msg_buf);
		}
	}
	else {
		SString msg_buf, temp_buf;
		MakeModalStackDebugText(temp_buf);
		(msg_buf = "Exit nontop window from modal mode (h_prev == 0)").CatDiv(':', 2).Cat(temp_buf);
		SLS.LogMessage(0, msg_buf);
	}
	return ok;
}

int TProgram::PushModalWindow(TWindow * pV, HWND h)
{
	int    ok = 0;
	assert(pV);
	if(::IsWindow(h)) {
#if TV_DEBUG_STACK
		void * p_prev = ModalStack.SStack::peek();
		if(p_prev) {
			HWND   h_prev = *static_cast<HWND *>(p_prev);
			// @debug {
			if(h_prev != H_TopOfStack) {
				SString msg_buf, temp_buf;
				MakeModalStackDebugText(temp_buf);
				(msg_buf = "Modal window stack order violation (h_prev != H_TopOfStack)").CatDiv(':', 2).Cat(temp_buf);
				SLS.LogMessage(0, msg_buf);
			}
			assert(h_prev == H_TopOfStack);
			// } @debug
		}
#endif
		pV->SetPrevInStackWindowHandle(H_TopOfStack);
		H_TopOfStack = h;
		ModalStack.push(h);
		ok = 1;
	}
	return ok;
}

int TProgram::PopModalWindow(TWindow * pV, HWND * pH)
{
	int    ok = 0;
	HWND   h = 0;
	assert(pV);
	if(ModalStack.pop(h)) {
#if TV_DEBUG_STACK
		// @debug {
		if(pV->hWnd != h) {
			SString msg_buf, temp_buf;
			MakeModalStackDebugText(temp_buf);
			(msg_buf = "Modal window stack order violation (pV->hWnd != h)").CatDiv(':', 2).Cat(temp_buf);
			SLS.LogMessage(0, msg_buf);
		}
		assert(pV->hWnd == h);
		if(H_TopOfStack != h) {
			SString msg_buf, temp_buf;
			MakeModalStackDebugText(temp_buf);
			(msg_buf = "Modal window stack order violation (H_TopOfStack != h)").CatDiv(':', 2).Cat(temp_buf);
			SLS.LogMessage(0, msg_buf);
		}
		assert(H_TopOfStack == h);
		// } @debug
#endif
		void * p_prev = ModalStack.SStack::peek();
		H_TopOfStack = pV->GetPrevInStackWindowHandle();
		EnableWindow(pV->GetPrevInStackWindowHandle(), 1);
		if(p_prev) {
			HWND   h_prev = *static_cast<HWND *>(p_prev);
#if TV_DEBUG_STACK
			// @debug {
			if(h_prev != pV->GetPrevInStackWindowHandle()) {
				SString msg_buf, temp_buf;
				MakeModalStackDebugText(temp_buf);
				(msg_buf = "Modal window stack order violation (h_prev != pV->PrevInStack)").CatDiv(':', 2).Cat(temp_buf);
				SLS.LogMessage(0, msg_buf);
			}
			assert(h_prev == pV->GetPrevInStackWindowHandle());
			// } @debug
#endif
			SetForegroundWindow(h_prev);
			SetActiveWindow(h_prev);
		}
		ShowWindow(h, SW_HIDE);
	}
	ASSIGN_PTR(pH, h);
	return ok;
}
//
// Load Dialog
//
static void loadLocalMenu(TVRez & rez, TDialog * dlg)
{
	/*
	char buf[128];
	int  button_count = 0;
	LocalMenuItem * m = new LocalMenuItem;
	while(rez.getUINT() != TV_END) {
		m = (LocalMenuItem*)SAlloc::R(m, (1+button_count)*sizeof(LocalMenuItem));
		fseek(rez.getStream(), -((long)sizeof(uint16)), SEEK_CUR);
		m[button_count].KeyCode = rez.getUINT();
		rez.getString(buf);
		OemToChar(buf, m[button_count++].Name);
	}
	dlg->setupLocalMenu(m, button_count);
	*/
}

int (* getUserControl)(TVRez*, TDialog*) = 0;

TDialog::BuildEmptyWindowParam::BuildEmptyWindowParam() : FontSize(0), HwParent(0)
{
}

/*static*/int TDialog::LoadDialog(TVRez * pRez, uint dialogID, TDialog * dlg, long flags)
{
	int    ok = 1;
	assert(dlg != 0);
	uint   cmd;
	long   format;
	TYPEID type;
	uint   id;
	uint   calc_inputline_id;
	uint   calc_button_id;
	uint   help_ctx;
	uint   options;
	uint   temp_id;
	TView * p_view = 0;
	TView * p_ctl = 0;
	SString temp_buf;
	SString symb;
	SString cmd_symb;
	char   buf[256];
	long   sz = 0L;
	long   ofs = 0L;
	StrAssocArray symb_list;
	THROW(pRez);
	THROW(pRez->findResource(dialogID, TV_DIALOG, &ofs, &sz));
	{
		TRect r = pRez->getRect();
		pRez->getString(buf);
		pRez->getString(symb, 0);
		if(flags & ldfDL600_Cvt && symb.NotEmptyS()) {
			dlg->SetCtlSymb(-1000, symb);
		}
		dlg->ChangeBounds(r);
		strip(buf);
		if(!(flags & ldfDL600_Cvt) && buf[0] == '@' && SLS.LoadString_(buf+1, temp_buf) > 0)
			dlg->setTitle(temp_buf);
		else
			dlg->setTitle(buf);
		dlg->Id = dialogID;
		while(pRez->getStreamPos() < (ofs + sz)) {
			const uint tag = pRez->getUINT();
			switch(tag) {
				case TV_INPUTLINE:
					{
						r = pRez->getRect();
						id = pRez->getUINT();
						pRez->getString(symb, 0);
						type = pRez->getType(0);
						format = pRez->getFormat(0);
						calc_inputline_id = pRez->getUINT();
						calc_button_id = pRez->getUINT();
						help_ctx = pRez->getUINT();
						if(calc_inputline_id)
							p_ctl = new TCalcInputLine(calc_inputline_id, calc_button_id, r, type, format);
						else
							p_ctl = new TInputLine(r, 0/*spcFlags*/, type, format);
						dlg->InsertCtl(p_ctl, id, (flags & ldfDL600_Cvt) ? symb.cptr() : 0);
					}
					break;
				case TV_BUTTON:
					{
						r  = pRez->getRect();
						id = pRez->getUINT();
						pRez->getString(symb, 0);
						pRez->getString(buf);
						cmd = pRez->getUINT();
						pRez->getString(cmd_symb, 0);
						options = pRez->getUINT();
						help_ctx = pRez->getUINT();
						const uint bmp_id = pRez->getUINT();
						dlg->InsertCtl(new TButton(r, buf, cmd, options, bmp_id), id, (flags & ldfDL600_Cvt) ? symb.cptr() : 0);
						if(flags & ldfDL600_Cvt && cmd_symb.NotEmptyS())
							dlg->SetCtlSymb(cmd+100000, cmd_symb);
					}
					break;
				case TV_CHECKBOXES:
				case TV_RADIOBUTTONS:
					{
						r  = pRez->getRect();
						id = pRez->getUINT();
						pRez->getString(symb, 0);
						help_ctx = pRez->getUINT();
						TCluster * p_clu = new TCluster(r, (tag == TV_CHECKBOXES) ? CHECKBOXES : RADIOBUTTONS, 0/*spcFlags*/, 0/*pTitle*/, 0);
						while(pRez->getUINT() != TV_END) {
							assert(p_clu->getNumItems() < 36);
							//fseek(pRez->getStream(), -((long)sizeof(uint16)), SEEK_CUR);
							pRez->Seek(-((long)sizeof(uint16)), SEEK_CUR);
							p_clu->AddItem(-1, pRez->getString(buf), 0);
						}
						dlg->InsertCtl(p_clu, id, (flags & ldfDL600_Cvt) ? symb.cptr() : 0);
					}
					break;
				case TV_LISTBOX:
					{
						SString columns_buf;
						r  = pRez->getRect();
						id = pRez->getUINT();
						pRez->getString(symb, 0);
						pRez->getUINT();    // options
						pRez->getType(0);   // type
						pRez->getFormat(0); // format
						help_ctx = pRez->getUINT();
						pRez->getString(columns_buf, 0);
						{
							const bool is_tree_list = columns_buf.IsEqiAscii("TREELISTVIEW");
							SmartListBox * p_lb = is_tree_list ? new SmartListBox(r, 0, SmartListBox::spcfTreeList, 0) : new SmartListBox(r, 0, 0, columns_buf);
							dlg->InsertCtl(p_lb, id, (flags & ldfDL600_Cvt) ? symb.cptr() : 0);
						}
					}
					break;
				case TV_INFOPANE:
					{
						r = pRez->getRect();
						id = pRez->getUINT();
						pRez->getString(symb, 0);
						//dlg->InsertCtl(new TInfoPane(r), id, 0);
					}
					break;
				case TV_STATIC:
					{
						char columns_buf[256];
						memzero(columns_buf, sizeof(columns_buf));
						r = pRez->getRect();
						id = pRez->getUINT();
						pRez->getString(symb, 0);
						pRez->getString(buf);
                		pRez->getString(columns_buf);
						pRez->getString(temp_buf.Z(), 0); // image_symbol
						if(sstreqi_ascii(columns_buf, "IMAGEVIEW"))
							p_ctl = new TImageView(r, 0, temp_buf);
						else
							p_ctl = new TStaticText(r, 0/*spcFlags*/, buf);
					}
					dlg->InsertCtl(p_ctl, id, (flags & ldfDL600_Cvt) ? symb.cptr() : 0);
					break;
				case TV_LABEL:
					{
						r = pRez->getRect();
						id = pRez->getUINT();
						pRez->getString(symb, 0);
						pRez->getString(buf);
						p_view = dlg->getCtrlView(pRez->getUINT());
						if(p_view)
							dlg->InsertCtl(new TLabel(r, buf, p_view), id, (flags & ldfDL600_Cvt) ? symb.cptr() : 0);
					}
					break;
				case TV_COMBO:
					{
						r  = pRez->getRect();
						id = pRez->getUINT();
						pRez->getString(symb, 0);
						options  = pRez->getUINT();
						temp_id  = pRez->getUINT();
						help_ctx = pRez->getUINT();
						pRez->getUINT(); // bmp_id == 0
						p_view = dlg->getCtrlView(temp_id);
						if(temp_id) {
							ComboBox * combo = new ComboBox(r,  options, static_cast<TInputLine *>(p_view));
							dlg->InsertCtl(combo, id, (flags & ldfDL600_Cvt) ? symb.cptr() : 0);
						}
					}
					break;
				case TV_LOCALMENU:
					loadLocalMenu(*pRez, dlg);
					break;
				default:
					if(getUserControl == 0 || getUserControl(pRez, dlg) == 0)
						return 0;
			}
		}
	}
	dlg->selectNext();
	dlg->Id = dialogID;
	//
	// @ Muxa {
	// Получение идентификатора топика контекстной справки для данного диалога
	//
	uint   num_flds = 0;
	long   res_size = 0;
	if(pRez->findResource(TAB_HELP, PP_RCDATA, NULL, &res_size) > 0) {
		num_flds = res_size / (sizeof(short) * 2);
		for(uint i = 0; i < num_flds; i++) {
			if(dlg->Id == pRez->getUINT()) {
				dlg->HelpCtx = pRez->getUINT();
				break;
			}
			pRez->getUINT();
		}
	}
	else
		dlg->HelpCtx = 0;
	// } @ Muxa
	CATCHZOK
	return ok;
}

/*static*/int TDialog::GetSymbolBody(const char * pSymb, SString & rBodyBuf)
{
	int    ok = 1;
	SString symb(pSymb);
	rBodyBuf.Z();
	if(symb.HasPrefixIAscii("DLGW_"))
		symb.Sub(5, symb.Len()-5, rBodyBuf);
	else if(symb.HasPrefixIAscii("DLG_"))
		symb.Sub(4, symb.Len()-4, rBodyBuf);
	else {
		rBodyBuf = symb;
		ok = 2;
	}
	return ok;
}

int TDialog::BuildEmptyWindow(const BuildEmptyWindowParam * pParam) // @v12.2.5
{
	int    ok = 0;
	if(HW)
		ok = -1;
	else {
		/*
		typedef struct {
			DWORD style;
			DWORD dwExtendedStyle;
			WORD  cdit;
			short x;
			short y;
			short cx;
			short cy;
			// Далее следуют:
			// z-string menu or (uint16)0x0000
			// z-string window-class or (uint16)0x0000 or (uint16)0xffff and 'the ordinal value of a predefined system window class'
			// z-string window-title or (uint16)0x0000
			// if(style & DS_SETFONT) then uint16 fontPointSize and z-string font-type-face
		} DLGTEMPLATE;
		*/
		SStringU menu;
		SStringU wnd_cls;
		SStringU title;
		{
			const SString & r_dlg_title = getTitle();
			title.CopyFromMb_INNER(r_dlg_title.cptr(), r_dlg_title.Len());
		}
		bool   set_font = true;
		// FONT 8, "MS Shell Dlg", 0, 0, 0x0
		const  char * p_font_face = "MS Shell Dlg";
		uint16 font_size = 10;
		HWND   h_parent = 0;
		bool   is_child_window = false;
		if(pParam) {
			if(pParam->FontFace.NotEmpty())
				p_font_face = pParam->FontFace;
			if(pParam->FontSize > 0)
				font_size = static_cast<uint16>(pParam->FontSize);
			// @v12.6.12 {
			if(pParam->HwParent && ::IsWindow(pParam->HwParent)) {
				h_parent = pParam->HwParent;
				is_child_window = true;
			}
			// } @v12.6.12 
		}
		if(!h_parent) {
			h_parent = APPL->H_TopOfStack;
		}
		SStringU font_face_u;//(L"MS Shell Dlg");
		font_face_u.CopyFromUtf8(p_font_face, sstrlen(p_font_face));
		size_t buf_size = sizeof(DLGTEMPLATE);
		buf_size += ((menu.Len()+1) * sizeof(wchar_t));
		buf_size += ((wnd_cls.Len()+1) * sizeof(wchar_t));
		buf_size += ((title.Len()+1) * sizeof(wchar_t));
		if(set_font) {
			buf_size += (sizeof(uint16) + ((font_face_u.Len()+1) * sizeof(wchar_t)));
		}
		DLGTEMPLATE * p_dlgt = static_cast<DLGTEMPLATE *>(SAlloc::M(buf_size));
		if(p_dlgt) {
			size_t p = 0;
			p_dlgt->dwExtendedStyle = 0;
			p_dlgt->cdit = 0;
			p_dlgt->style = (DS_FIXEDSYS);
			if(is_child_window) {
				p_dlgt->style |= (WS_CHILD|DS_CONTROL);
				p_dlgt->dwExtendedStyle |= WS_EX_CONTROLPARENT;
			}
			else {
				p_dlgt->style |= (WS_POPUP|WS_CAPTION|WS_SYSMENU|DS_MODALFRAME|WS_THICKFRAME);
			}
			if(set_font) {
				p_dlgt->style |= DS_SETFONT;
			}
			p_dlgt->x = ViewOrigin.x;
			p_dlgt->y = ViewOrigin.y;
			p_dlgt->cx = (ViewSize.x > 0) ? ViewSize.x : 60;
			p_dlgt->cy = (ViewSize.y > 0) ? ViewSize.y : 120;
			//
			p += sizeof(DLGTEMPLATE);
			sstrcpy(reinterpret_cast<wchar_t *>(PTR8(p_dlgt)+p), menu);
			p += ((menu.Len()+1) * sizeof(wchar_t));
			sstrcpy(reinterpret_cast<wchar_t *>(PTR8(p_dlgt)+p), wnd_cls);
			p += ((wnd_cls.Len()+1) * sizeof(wchar_t));
			sstrcpy(reinterpret_cast<wchar_t *>(PTR8(p_dlgt)+p), title);
			p += ((title.Len()+1) * sizeof(wchar_t));
			if(set_font) {
				*reinterpret_cast<uint16 *>(PTR8(p_dlgt)+p) = font_size;
				p += sizeof(uint16);
				sstrcpy(reinterpret_cast<wchar_t *>(PTR8(p_dlgt)+p), font_face_u);
				p += ((font_face_u.Len()+1) * sizeof(wchar_t));
			}
			assert(p == buf_size);
			HW = CreateDialogIndirectParamW(APPL->GetInst(), p_dlgt, h_parent, TDialog::DialogProc, reinterpret_cast<LPARAM>(this));
			SAlloc::F(p_dlgt);
			if(HW) {
				const bool preserve_wbc = LOGIC(WbCapability & wbcStorableUserParams);
				WbCapability &= ~wbcStorableUserParams;
				::SetWindowPos(HW, HWND_TOP, ViewOrigin.x, ViewOrigin.y, ViewSize.x, ViewSize.y, /*SWP_SHOWWINDOW*/SWP_NOACTIVATE);
				SETFLAG(WbCapability, wbcStorableUserParams, preserve_wbc);
				// @debug {
				/*
				RECT wr;
				GetWindowRect(HW, &wr); 
				*/
				// } @debug 
				ok = is_child_window ? 2 : 1;
			}
		}
	}
	return ok;
}

void TDialog::Helper_Constructor(uint resID, void * hParent, DialogPreProcFunc dlgPreFunc, void * extraPtr, ConstructorOption co)
{
	SubSign = TV_SUBSIGN_DIALOG;
	P_PrevData = 0;
	GrpCount = 0;
	PP_Groups = 0;
	DlgFlags = fCentered;
	SETFLAG(DlgFlags, fLarge, SLS.CheckUiFlag(sluifUseLargeDialogs));
	resourceID = resID;
	P_Frame  = 0;
	HW = 0;
	ToolTipsWnd = 0;
	MEMSZERO(ResizedRect);
	MEMSZERO(ToResizeRect);
	DefInputLine  = 0;
	if(resID) {
		int    outer_initialize_result = 0;
		if(co == coExport)
			DlgFlags |= fExport;
		else {
			SlExtraProcBlock epb;
			SLS.GetExtraProcBlock(&epb);
			if(epb.F_InitDialog) {
				SString ident_buf;
				outer_initialize_result = epb.F_InitDialog(this, hParent, ident_buf.Cat(resID).cptr(), 0);
			}
		}
		if(outer_initialize_result > 0) { 
			DlgFlags |= fImportedDl600; // @v12.6.7
		}
		else {
			TDialog::LoadDialog(P_SlRez, resID, this, (co == coExport) ? ldfDL600_Cvt : 0);
			if(dlgPreFunc)
				dlgPreFunc(this, extraPtr);
			//
			// @v4.2.5
			// Операция по сохранению текущего окна необходима из-за того, что при создании
			// диалога указатель APPL->P_DeskTop->P_Current обнуляется. Это, как правило не страшно,
			// но делает неработоспособными некоторые функции (например, не срабатывает функция //
			// TView::messageCommand(APPL->P_DeskTop, cmGetFocusedNumber, &c); в калькуляторе).
			//
			TView * preserve_current = APPL->P_DeskTop->GetCurrentView();
			HW = APPL->CreateDlg(resourceID, APPL->H_TopOfStack, TDialog::DialogProc, reinterpret_cast<LPARAM>(this));
			::ShowWindow(H(), SW_HIDE);
			APPL->P_DeskTop->SetCurrentView(preserve_current, leaveSelect);
		}
	}
	else if(co == coEmpty) {
		// Порожденный класс должен вызывать BuildEmptyWindow()
	}
}

TDialog::TDialog(const char * pTitle, long wbCapability, ConstructorOption co) : TWindow(wbCapability) // @v12.2.4
{
	setTitle(pTitle);
	Helper_Constructor(0, 0/*hParent*/, 0, 0, /*coNothing*/co); 
}

TDialog::TDialog(uint resID, DialogPreProcFunc dlgPreFunc, void * extraPtr) : TWindow(TRect())
{ 
	Helper_Constructor(resID, 0/*hParent*/, dlgPreFunc, extraPtr, coNothing); 
}

TDialog::TDialog(uint resID) : TWindow(TRect()) 
{ 
	Helper_Constructor(resID, 0/*hParent*/, 0, 0, coNothing); 
}

TDialog::TDialog(uint resID, void * hParent) : TWindow(TRect()) // @v12.6.12 Вариант с явно заданным родительским окном //
{
	Helper_Constructor(resID, hParent, 0, 0, coNothing); 
}

TDialog::TDialog(uint resID, ConstructorOption co) : TWindow(TRect()) 
{ 
	Helper_Constructor(resID, 0/*hParent*/, 0, 0, co); 
}

void TDialog::ToCascade() { DlgFlags |= fCascade; }
bool FASTCALL TDialog::CheckFlag(long f) const { return LOGIC(DlgFlags & f); }

TDialog::~TDialog()
{
	::DestroyWindow(ToolTipsWnd);
	::DestroyWindow(H());
	HW = 0;
	delete P_PrevData;
	if(PP_Groups) {
		for(uint i = 0; i < GrpCount; i++)
			if(PP_Groups[i] && PP_Groups[i]->Id > 0)
				delete PP_Groups[i];
		SAlloc::F(PP_Groups);
	}
}

int FASTCALL TDialog::addGroup(ushort grpID, CtrlGroup * pGroup)
{
	int    ok = 0;
	int    old_grp_idx = -1;
	if(PP_Groups) {
		for(uint i = 0; old_grp_idx < 0 && i < GrpCount; i++)
			if(PP_Groups[i] && PP_Groups[i]->Id == grpID) {
				ZDELETE(PP_Groups[i]);
				old_grp_idx = i;
			}
	}
	if(old_grp_idx >= 0) {
		if(pGroup)
			pGroup->Id = grpID;
		PP_Groups[old_grp_idx] = pGroup;
		ok = 1;
	}
	else if(pGroup) {
		PP_Groups = static_cast<CtrlGroup **>(SAlloc::R(PP_Groups, sizeof(CtrlGroup*) * (GrpCount+1)));
		pGroup->Id = grpID;
		ok = PP_Groups ? (PP_Groups[GrpCount++] = pGroup, 1) : (GrpCount = 0, 0);
	}
	if(ok && pGroup) {
		TEvent event;
		pGroup->handleEvent(this, event.setCmd(cmGroupInserted, this));
	}
	return ok;
}

int FASTCALL TDialog::setGroupData(ushort grpID, void * aData)
{
	CtrlGroup * p_grp = getGroup(grpID);
	return p_grp ? p_grp->setData(this, aData) : 0;
}

int FASTCALL TDialog::getGroupData(ushort grpID, void * aData)
{
	CtrlGroup * p_grp = getGroup(grpID);
	return p_grp ? p_grp->getData(this, aData) : 0;
}

CtrlGroup * FASTCALL TDialog::getGroup(ushort grpID)
{
	const uint _c = PP_Groups ? GrpCount : 0;
	for(uint i = 0; i < _c; i++) {
		CtrlGroup * p_grp = PP_Groups[i];
		if(p_grp && p_grp->Id == grpID)
			return p_grp;
	}
	return 0;
}

// @v12.2.6 int FASTCALL TDialog::valid(ushort command) // @cmValidateCommand
bool TDialog::ValidateCommand(TEvent & rEv) // @v12.2.6
{
	bool   ok = true;
	assert(rEv.isCmd(cmValidateCommand));
	if(rEv.isCmd(cmValidateCommand)) {
		const long cmd = rEv.message.infoLong;
		if(cmd == cmCancel) {
			;
		}
		else {
			if(cmd == cmValid) {
				if(ViewSize.IsZero())
					ok = false;
			}
			if(ok) {
				ok = TViewGroup::ValidateCommand(rEv);
			}
		}
	}
	return ok;
}

IMPL_HANDLE_EVENT(TDialog)
{
	if(event.isCmd(cmValidateCommand)) { // @v12.2.6
		const  long validated_cmd = event.message.infoLong;
		bool   local_ok = true;
		if(validated_cmd == cmValid) {
			if(ViewSize.IsZero())
				local_ok = false;
		}
		if(local_ok) {
			local_ok = TViewGroup::ValidateCommand(event);
			assert(local_ok || event.isCommandValidationFailed());
		}
		else {
			NegativeReplyOnValidateCommand(event);
		}
	}
	else if(event.isCmd(cmExecute)) {
		ushort retval = 0;
		if(H()) {
			bool   is_list_win = false;
			TView::SetWindowProp(H(), GWLP_USERDATA, this);
			if(APPL->PushModalWindow(this, H())) {
				setupPosition();
				InitRect = getRect();
				TView::messageCommand(this, cmSetupResizeParams);
				APPL->SetWindowViewByKind(H(), TProgram::wndtypDialog);
				// @v12.2.6 {
				if(RestoreUserParams() > 0) {
					const StorableUserParams * p_sup = GetStorableUserParams();
					if(p_sup)
						::SetWindowPos(H(), HWND_TOP, p_sup->Origin.x, p_sup->Origin.y, p_sup->Size.x, p_sup->Size.y, SWP_SHOWWINDOW);
				}
				// } @v12.2.6 
				::ShowWindow(H(), SW_SHOW);
				::SetForegroundWindow(H());
				::SetActiveWindow(H());
				::EnableWindow(PrevInStack, 0);
				if(P_Next && P_Next->IsConsistent() && P_Next->IsSubSign(TV_SUBSIGN_DIALOG) && static_cast<TDialog *>(P_Next)->resourceID == -1) {
					is_list_win = true;
					::EnableWindow(GetParent(PrevInStack), 0);
				}
				if(HW) {
					TEvent event;
					this->handleEvent(event.setCmd(cmModalPostCreate, this)); // @recursion
				}
				MSG msg;
				do {
					::GetMessageW(&msg, 0, 0, 0);
					if(!::TranslateAcceleratorW(msg.hwnd, APPL->H_Accel, &msg)) {
						if(!::IsDialogMessageW(H(), &msg)) {
							::TranslateMessage(&msg);
							::DispatchMessageW(&msg);
						}
					}
					if(EndModalCmd) {
						if(APPL->TestWindowForEndModal(this) && IsCommandValid(EndModalCmd))
							break;
						else
							EndModalCmd = 0;
					}
				} while(1);
				retval = EndModalCmd;
				EndModalCmd = 0;
				APPL->PopModalWindow(this, 0);
				if(is_list_win) {
					::EnableWindow(GetParent(PrevInStack), 1);
					::SetFocus(::GetDlgItem(PrevInStack, CTL_LBX_LIST));
				}
			}
		}
		else {
			::MessageBoxW(APPL->H_MainWnd, L"Error creating dialog box", L"PROJECT PAPYRUS", MB_OK);
		}
		clearEvent(event);
		event.message.infoLong = retval;
	}
	else {
		// @v12.6.12 {
		// Событие cmSetBounds обрабатываем до TWindow::handleEvent ибо после оного событие будет очищено
		if(event.isCmd(cmSetBounds)) {
			const TRect * p_rc = static_cast<const TRect *>(TVINFOPTR);
			::SetWindowPos(H(), 0, p_rc->a.x, p_rc->a.y, p_rc->width(), p_rc->height(), SWP_NOZORDER|SWP_NOREDRAW|SWP_NOCOPYBITS);
			clearEvent(event);
		}
		else {
		// } @v12.6.12
			TWindow::handleEvent(event);
			switch(event.what) {
				case TEvent::evCommand:
					switch(event.message.command) {
						case cmOK:
							{
								TView * p_temp = P_Last;
								if(p_temp) {
									const TView * p_term = P_Last;
									do {
										p_temp = p_temp->P_Next;
										if(p_temp && p_temp->IsConsistent())
											TView::messageCommand(p_temp, cmNotifyCommit, this);
										else
											break;
									} while(p_temp != p_term);
								}
							}
							// @fallthrough
						case cmCancel:
						case cmYes:
						case cmNo:
						case cmaAll:
							if(IsInState(sfModal)) {
								EndModalCmd = event.message.command;
								clearEvent(event);
							}
							else if(event.message.command == cmCancel) {
								close();
								return; // Окно разрушено - делать в этой процедуре больше нечего!
							}
							break;
						case cmKeyboardLayout: // @v12.6.12
							ToggleKeyboardLayout();
							break;
						case cmKbStateCapsLock: // @v12.6.12
							ToggleCapsLock();
							break;
						case cmaCalculate:
							{
								SlExtraProcBlock epb;
								SLS.GetExtraProcBlock(&epb);
								if(epb.F_CallCalc)
									epb.F_CallCalc(H(), 0);
							}
							clearEvent(event);
							break;
						/* @v6.6.2 case cmGetHelpContext:
							{
								uint * p = (uint *)event.message.infoPtr;
								ASSIGN_PTR(p, (Id+2000)); //_DLG_OFFSET   ppdefs.h
								clearEvent(event);
							}
							break;*/
						case cmResize:
							if(event.message.infoPtr) {
								if(!(DlgFlags & fMouseResizing))
									GetWindowRect(H(), &ResizedRect);
								ToResizeRect = *static_cast<RECT *>(event.message.infoPtr);
								DlgFlags |= fMouseResizing;
								clearEvent(event);
							}
							else if(DlgFlags & fMouseResizing) {
								// Если изменяется левая и/или верхняя координата, надо скорректировать ResizedRect
								ResizedRect.right  += ToResizeRect.left - ResizedRect.left;
								ResizedRect.left    = ToResizeRect.left;
								ResizedRect.bottom += ToResizeRect.top - ResizedRect.top;
								ResizedRect.top     = ToResizeRect.top;
								ResizeDlgToRect(&ToResizeRect);
								MEMSZERO(ResizedRect);
								MEMSZERO(ToResizeRect);
								DlgFlags &= ~fMouseResizing;
								clearEvent(event);
							}
							break;
						case cmSize: // @v12.2.5
							{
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
							break;
					}
					break;
			}
			for(uint i = 0; event.what && i < GrpCount; i++) {
				if(PP_Groups[i] && !PP_Groups[i]->IsPassive()) // @v12.0.7 (&& !PP_Groups[i]->IsPassive())
					PP_Groups[i]->handleEvent(this, event);
			}
		}
	}
}

int TDialog::TransmitData(int dir, void * pData)
{
	int    s = TWindow::TransmitData(0, 0);
	if(dir > 0) {
		TWindow::TransmitData(dir, pData);
		delete P_PrevData;
		if((P_PrevData = new char[s]) !=0)
			memcpy(P_PrevData, pData, s);
	}
	else if(dir < 0) {
		TWindow::TransmitData(dir, pData);
		if(P_PrevData && memcmp(P_PrevData, pData, s))
			DlgFlags |= fModified;
	}
	return s;
}

long TDialog::getVirtButtonID(uint ctlID)
{
	TView * v = getCtrlView(ctlID);
	return v ? reinterpret_cast<long>(TView::messageBroadcast(this, cmSearchVirtButton, v)) : 0;
}

int STDCALL TDialog::AddClusterAssoc(uint ctlID, long pos, long val)
{
	TCluster * p_clu = static_cast<TCluster *>(getCtrlView(ctlID));
	return p_clu ? p_clu->addAssoc(pos, val) : 0;
}

int STDCALL TDialog::AddClusterAssocDef(uint ctlID, long pos, long val)
{
	int    ok = 1;
	TCluster * p_clu = static_cast<TCluster *>(getCtrlView(ctlID));
	if(p_clu) {
		p_clu->addAssoc(pos, val);
		if(pos >= 0 && p_clu->GetKind() == RADIOBUTTONS)
			p_clu->addAssoc(-1, val);
	}
	else
		ok = 0;
	return ok;
}

uint TDialog::GetClusterItemsCount(uint ctlID) const
{
	const TCluster * p_clu = static_cast<const TCluster *>(getCtrlViewC(ctlID));
	return p_clu ? p_clu->getNumItems() : 0;
}

bool TDialog::GetClusterItemByAssoc(uint ctlID, long val, int * pPos) const
{
	const TCluster * p_clu = static_cast<const TCluster *>(getCtrlViewC(ctlID));
	return p_clu ? p_clu->getItemByAssoc(val, pPos) : false;
}

int STDCALL TDialog::SetClusterData(uint ctlID, long val)
{
	TCluster * p_clu = static_cast<TCluster *>(getCtrlView(ctlID));
	return p_clu ? p_clu->setDataAssoc(val) : 0;
}

int STDCALL TDialog::GetClusterData(uint ctlID, long * pVal)
{
	TCluster * p_clu = static_cast<TCluster *>(getCtrlView(ctlID));
	return p_clu ? p_clu->getDataAssoc(pVal) : 0;
}

int STDCALL TDialog::GetClusterData(uint ctlID, uint * pVal) // @v12.3.11
{
	static_assert(sizeof(uint) == sizeof(long));
	TCluster * p_clu = static_cast<TCluster *>(getCtrlView(ctlID));
	return p_clu ? p_clu->getDataAssoc(reinterpret_cast<long *>(pVal)) : 0;
}

int STDCALL TDialog::GetClusterData(uint ctlID, int * pVal)
{
	static_assert(sizeof(int) == sizeof(long));
	TCluster * p_clu = static_cast<TCluster *>(getCtrlView(ctlID));
	return p_clu ? p_clu->getDataAssoc(reinterpret_cast<long *>(pVal)) : 0;
}

long STDCALL TDialog::GetClusterData(uint ctlID)
{
	long   temp_long = 0;
	return GetClusterData(ctlID, &temp_long) ? temp_long : 0;
}

int STDCALL TDialog::GetClusterData(uint ctlID, int16 * pVal)
{
	long   temp_long = *pVal;
	int    r = GetClusterData(ctlID, &temp_long);
	if(r)
		*pVal = static_cast<int16>(temp_long);
	return r;
}

void TDialog::DisableClusterItem(uint ctlID, int itemNo, bool toDisable)
{
	TCluster * p_clu = static_cast<TCluster *>(getCtrlView(ctlID));
	CALLPTRMEMB(p_clu, disableItem(itemNo, toDisable));
}

void TDialog::DisableClusterItems(uint ctlID, const LongArray & rItemIdxList /* 0.. */, bool toDisable) // @v11.6.2
{
	TCluster * p_clu = static_cast<TCluster *>(getCtrlView(ctlID));
	if(TView::IsSubSign(p_clu, TV_SUBSIGN_CLUSTER)) {
		for(uint i = 0; i < rItemIdxList.getCount(); i++) {
			const int item_idx = rItemIdxList.get(i);
			if(item_idx >= 0)
				p_clu->disableItem(item_idx, toDisable);
		}
	}
}

int TDialog::SetClusterItemText(uint ctlID, int itemNo/*0..*/, const char * pText)
{
	TCluster * p_clu = static_cast<TCluster *>(getCtrlView(ctlID));
	return p_clu ? p_clu->SetText(itemNo, pText) : 0;
}

int TDialog::SetCtrlBitmap(uint ctlID, uint bmID)
{
	int    ok = 0;
	HBITMAP h_bm = APPL->FetchBitmap(bmID);
	if(h_bm) {
		TView * p_view = getCtrlView(ctlID);
		if(TView::IsSubSign(p_view, TV_SUBSIGN_STATIC) || TView::IsSubSign(p_view, TV_SUBSIGN_IMAGEVIEW)) {
			HWND   hw = p_view->getHandle();
			if(hw) {
				long   style = TView::SGetWindowStyle(hw);
				if(!(style & SS_BITMAP)) {
					style |= SS_BITMAP;
					TView::SetWindowProp(hw, GWL_STYLE, reinterpret_cast<void *>(style));
				}
				::SendMessageW(hw, STM_SETIMAGE, IMAGE_BITMAP, reinterpret_cast<LPARAM>(h_bm));
				ok = 1;
			}
		}
	}
	return ok;
}

int TDialog::SetupInputLine(uint ctlID, TYPEID typ, long format)
{
	int    ok = 0;
	TInputLine * p_v = static_cast<TInputLine *>(getCtrlView(ctlID));
	if(TView::IsSubSign(p_v, TV_SUBSIGN_INPUTLINE)) {
		p_v->setFormat(format);
		p_v->setType(typ);
		ok = 1;
	}
	return ok;
}

void TDialog::SetupSpin(uint ctlID, uint buddyCtlID, int low, int upp, int cur)
{
	HWND   hw = H();
	if(hw) {
		::SendDlgItemMessageW(hw, ctlID, UDM_SETBUDDY, reinterpret_cast<WPARAM>(GetDlgItem(hw, buddyCtlID)), 0);
		::SendDlgItemMessageW(hw, ctlID, UDM_SETRANGE, 0, MAKELONG(upp, low));
		::SendDlgItemMessageW(hw, ctlID, UDM_SETPOS, 0, MAKELONG(cur, 0));
	}
}
//
//
//
int TDialog::SetCtrlToolTip(uint ctrlID, const char * pToolTipText)
{
    int    ok = -1;
    HWND   ctrl_wnd = GetDlgItem(H(), ctrlID);
	if(ctrl_wnd) {
		if(!ToolTipsWnd) {
			ToolTipsWnd = ::CreateWindowExW(WS_EX_TOPMOST, TOOLTIPS_CLASS, NULL, WS_POPUP|TTS_NOPREFIX|TTS_ALWAYSTIP,
				CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, ctrl_wnd, NULL, TProgram::GetInst(), 0);
			SetWindowPos(ToolTipsWnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE|SWP_NOSIZE | SWP_NOACTIVATE);
		}
		RECT  ctrl_rect;
		GetWindowRect(ctrl_wnd, &ctrl_rect);
		TOOLINFO ti;
		INITWINAPISTRUCT(ti);
		ti.uFlags = TTF_SUBCLASS | TTF_IDISHWND;
		ti.hwnd   = ctrl_wnd;
		ti.hinst  = TProgram::GetInst();
		ti.uId    = reinterpret_cast<UINT_PTR>(ctrl_wnd);
		ti.lpszText = const_cast<TCHAR *>(SUcSwitch(pToolTipText));
		ti.rect     = ctrl_rect;
		::SendMessageW(ToolTipsWnd, TTM_ADDTOOL, 0, reinterpret_cast<LPARAM>(&ti));
		ok = 1;
	}
	return ok;
}

static const char * WrSubKey_DlgUserSetting = "Software\\Papyrus\\Dialog";

int TDialog::SaveUserSettings()
{
	char   param[32];
	RECT   rect;
	WinRegKey reg_key(HKEY_CURRENT_USER, WrSubKey_DlgUserSetting, 0);
	ltoa(resourceID, param, 10);
	// version, left, top
	char   ver[32], temp_buf[32];
	uint   pos = 0;
	int    num_cols = 0;
	StringSet ss(',', 0);
	ver[0] = '0';
	ver[1] = 0;
	ss.add(ver, &pos);
	GetWindowRect(H(), &rect);
	Settings.Left = rect.left;
	Settings.Top  = rect.top;
	DlgFlags |= fUserSettings;
	itoa(rect.left, temp_buf, 10);
	ss.add(temp_buf, &pos);
	itoa(rect.top, temp_buf, 10);
	ss.add(temp_buf, &pos);
	return reg_key.PutString(param, ss.getBuf());
}

int TDialog::RestoreUserSettings()
{
	int    ok = -1;
	SString spec_buf;
	char   param[32];
	WinRegKey reg_key(HKEY_CURRENT_USER, WrSubKey_DlgUserSetting, 1);
	ltoa(resourceID, param, 10);
	if(reg_key.GetString(param, spec_buf)) {
		char   ver[32], temp_buf[32];
		uint   pos = 0;
		uint   num_cols = 0;
		StringSet ss(',', spec_buf);
		ss.get(&pos, ver, sizeof(ver));
		Settings.Ver = satoi(ver);
		ss.get(&pos, temp_buf, sizeof(temp_buf));
		Settings.Left = satoi(temp_buf);
		ss.get(&pos, temp_buf, sizeof(temp_buf));
		Settings.Top = satoi(temp_buf);
		DlgFlags |= fUserSettings;
		ok = 1;
	}
	return ok;
}
//
// Изменение размеров окна диалога
//
int TDialog::SetCtrlResizeParam(long ctrlID, long lCtrl, long tCtrl, long rCtrl, long bCtrl, long ctrlResizeFlags)
{
	int    ok = 1;
	int    undef_ctrls = 0;
	if(lCtrl < 0) {
		undef_ctrls++;
		if(rCtrl < 0 || ctrlResizeFlags & crfLinkLeft)
			ok = -1;
	}
	if(ok > 0 && tCtrl < 0) {
		undef_ctrls++;
		if(bCtrl < 0 || ctrlResizeFlags & crfLinkTop)
			ok = -1;
	}
	if(ok > 0 && rCtrl < 0) {
		undef_ctrls++;
		if(ctrlResizeFlags & crfLinkRight)
			ok = -1;
	}
	if(ok > 0 && bCtrl < 0) {
		undef_ctrls++;
		if(ctrlResizeFlags & crfLinkBottom)
			ok = -1;
	}
	if(ok > 0 && (ctrlResizeFlags & crfResizeable) && undef_ctrls > 1)
		ok = -1;
	if(ok > 0) {
		ResizeParamEntry  rpe;
		rpe.CtrlID  = ctrlID;
		rpe.CtrlWnd = 0;
		rpe.Left    = lCtrl;
		rpe.Top     = tCtrl;
		rpe.Right   = rCtrl;
		rpe.Bottom  = bCtrl;
		rpe.Flags   = ctrlResizeFlags;
		ok = ResizeParamAry.insert(&rpe);
	}
	return ok;
}

int __cdecl TDialog::LinkCtrlsToDlgBorders(long ctrlResizeFlags, ...)
{
	int   ok = 1;
	int   left    = (ctrlResizeFlags & crfLinkLeft)  ? 0 : -1;
	int   top     = (ctrlResizeFlags & crfLinkTop)   ? 0 : -1;
	int   right   = (ctrlResizeFlags & crfLinkRight) ? 0 : -1;
	int   bottom  = (ctrlResizeFlags & crfLinkBottom)? 0 : -1;
	long  ctrl_id;
	va_list  vl;
	va_start(vl, ctrlResizeFlags);
	while(ok > 0 && ((ctrl_id = va_arg(vl, long)) != 0))
		ok = SetCtrlResizeParam(ctrl_id, left, top, right, bottom, ctrlResizeFlags);
	va_end(vl);
	return ok;
}

void TDialog::RecalcCtrlCoords(long firstCoord, long secondCoord, long * pFirstCtrlCoord, long * pSecondCtrlCoord, long ctrlSize, int recalcParam)
{
	if(pFirstCtrlCoord && pSecondCtrlCoord) {
		if(recalcParam == 1) {
			*pFirstCtrlCoord  = firstCoord;
			*pSecondCtrlCoord = firstCoord + ctrlSize;
		}
		else if(recalcParam == 2) {
			*pFirstCtrlCoord  = secondCoord - ctrlSize;
			*pSecondCtrlCoord = secondCoord;
		}
		else if(recalcParam == 3) {
			const double mult = fdivi(secondCoord - firstCoord - ctrlSize, *pFirstCtrlCoord + *pSecondCtrlCoord);
			*pFirstCtrlCoord  = firstCoord + R0i(*pFirstCtrlCoord * mult);
			*pSecondCtrlCoord = *pFirstCtrlCoord + ctrlSize;
		}
		else if(recalcParam == 4) {
			*pFirstCtrlCoord  = firstCoord;
			*pSecondCtrlCoord = secondCoord;
		}
	}
}

int TDialog::Helper_ToRecalcCtrlSet(const RECT * pNewDlgRect, const ResizeParamEntry & rCtrlParam, TSVector <ResizeParamEntry> * pCoordAry, LongArray * pCalcedCtrlAry, int isXDim)
{
	int    ok = 1;
	int    is_found;
	uint   p;
	double mult;
	HWND   ctrl_wnd;
	RECT   ctrl_rect;
	RECT   linked_rect;
	ResizeParamEntry * p_coord = 0;
	ResizeParamEntry new_coord;
	ResizeParamEntry linked_coord;
	LongArray ctrl_set_ary;
	ResizeParamEntry rpe = rCtrlParam;
	long   old_f_bound;
	long   old_s_bound;
	long   new_f_bound;
	long   new_s_bound;
	long   srch_flg_f = isXDim ? crfLinkLeft  : crfLinkTop;
	long   srch_flg_s = isXDim ? crfLinkRight : crfLinkBottom;
	long * p_param_f      = isXDim ? &rpe.Left           : &rpe.Top;
	long * p_param_s      = isXDim ? &rpe.Right          : &rpe.Bottom;
	long * p_old_dlg_f    = isXDim ? &ResizedRect.left   : &ResizedRect.top;
	long * p_old_dlg_s    = isXDim ? &ResizedRect.right  : &ResizedRect.bottom;
	const  long  * p_new_dlg_f    = isXDim ? &pNewDlgRect->left  : &pNewDlgRect->top;
	const  long  * p_new_dlg_s    = isXDim ? &pNewDlgRect->right : &pNewDlgRect->bottom;
	long * p_old_rect_f   = isXDim ? &ctrl_rect.left     : &ctrl_rect.top;
	long * p_old_rect_s   = isXDim ? &ctrl_rect.right    : &ctrl_rect.bottom;
	long * p_old_linked_f = isXDim ? &linked_rect.left   : &linked_rect.top;
	long * p_old_linked_s = isXDim ? &linked_rect.right  : &linked_rect.bottom;
	long * p_new_linked_f = isXDim ? &linked_coord.Left  : &linked_coord.Top;
	long * p_new_linked_s = isXDim ? &linked_coord.Right : &linked_coord.Bottom;
	long   size_to_resize = 0;
	ok  =  ctrl_set_ary.add(rpe.CtrlID);
	for(is_found = 0; ok > 0 && !is_found;) {
		if(rpe.Flags & crfResizeable) {
			ctrl_wnd = GetDlgItem(H(), rpe.CtrlID);
			if(SETIFZ(ctrl_wnd, GetDlgItem(H(), MAKE_BUTTON_ID(rpe.CtrlID, 1)))) {
				::GetWindowRect(ctrl_wnd, &ctrl_rect);
				size_to_resize += *p_old_rect_s - *p_old_rect_f;
			}
		}
		if(*p_param_f) {
			if(!(rpe.Flags & srch_flg_f)) {
				if(ResizeParamAry.lsearch(p_param_f, &(p = 0), CMPF_LONG)) {
					rpe = ResizeParamAry.at(p);
					ok = ctrl_set_ary.atInsert(0, &rpe.CtrlID);
				}
				else
					ok = -1;
			}
			else if(pCalcedCtrlAry->lsearch(*p_param_f) && pCoordAry->lsearch(p_param_f, &(p = 0), CMPF_LONG)) {
				linked_coord = pCoordAry->at(p);
				if(linked_coord.CtrlWnd) {
					::GetWindowRect(linked_coord.CtrlWnd, &linked_rect);
					old_f_bound = *p_old_linked_f;
					new_f_bound = *p_new_linked_f;
					is_found = 1;
				}
				else
					ok = -1;
			}
			else
				ok = -1;
		}
		else {
			old_f_bound = *p_old_dlg_f;
			new_f_bound = *p_new_dlg_f;
			is_found = 1;
		}
	}
	if(is_found) {
		const long first_ctrl_id = *p_param_f;
		rpe = rCtrlParam;
		rpe.Flags &= ~crfResizeable;
		for(is_found = 0; ok > 0 && !is_found;) {
			if(rpe.Flags & crfResizeable) {
				ctrl_wnd = GetDlgItem(H(), rpe.CtrlID);
				if(SETIFZ(ctrl_wnd, GetDlgItem(H(), MAKE_BUTTON_ID(rpe.CtrlID, 1)))) {
					::GetWindowRect(ctrl_wnd, &ctrl_rect);
					size_to_resize += *p_old_rect_s - *p_old_rect_f;
				}
			}
			if(*p_param_s) {
				if(!(rpe.Flags & srch_flg_s)) {
					if(ResizeParamAry.lsearch(p_param_s, &(p = 0), CMPF_LONG)) {
						rpe = ResizeParamAry.at(p);
						ok = ctrl_set_ary.add(rpe.CtrlID);
					}
					else
						ok = -1;
				}
				else if(pCalcedCtrlAry->lsearch(*p_param_s) && pCoordAry->lsearch(p_param_s, &(p = 0), CMPF_LONG)) {
					linked_coord = pCoordAry->at(p);
					if(linked_coord.CtrlWnd) {
						::GetWindowRect(linked_coord.CtrlWnd, &linked_rect);
						old_s_bound = *p_old_linked_s;
						new_s_bound = *p_new_linked_s;
						is_found = 1;
					}
					else
						ok = -1;
				}
				else
					ok = -1;
			}
			else {
				old_s_bound = *p_old_dlg_s;
				new_s_bound = *p_new_dlg_s;
				is_found = 1;
			}
		}
		if(is_found) {
			mult = fdivi(new_s_bound - new_f_bound - (old_s_bound - old_f_bound - size_to_resize), size_to_resize);
			if(first_ctrl_id) {
				pCoordAry->lsearch(&first_ctrl_id, &(p = 0), CMPF_LONG);
				new_coord = pCoordAry->at(p);
				GetWindowRect(new_coord.CtrlWnd, &ctrl_rect);
				linked_coord.Left   = new_coord.Right;
				linked_coord.Right  = new_coord.Left;
				linked_coord.Top    = new_coord.Bottom;
				linked_coord.Bottom = new_coord.Top;
				linked_rect.left    = ctrl_rect.right;
				linked_rect.right   = ctrl_rect.left;
				linked_rect.top     = ctrl_rect.bottom;
				linked_rect.bottom  = ctrl_rect.top;
			}
			else {
				linked_coord.Left   = pNewDlgRect->right;
				linked_coord.Right  = pNewDlgRect->left;
				linked_coord.Top    = pNewDlgRect->bottom;
				linked_coord.Bottom = pNewDlgRect->top;
				linked_rect.left    = ResizedRect.right;
				linked_rect.right   = ResizedRect.left;
				linked_rect.top     = ResizedRect.bottom;
				linked_rect.bottom  = ResizedRect.top;
			}
			for(uint i = 0; ok > 0 && i < ctrl_set_ary.getCount(); i++) {
				ResizeParamAry.lsearch(&ctrl_set_ary.at(i), &(p = 0), CMPF_LONG);
				rpe = ResizeParamAry.at(p);
				is_found = pCoordAry->lsearch(&rpe.CtrlID, &(p = 0), CMPF_LONG);
				if(is_found)
					p_coord = &pCoordAry->at(p);
				else {
					MEMSZERO(new_coord);
					new_coord.CtrlWnd = GetDlgItem(H(), rpe.CtrlID);
					if(SETIFZ(new_coord.CtrlWnd, GetDlgItem(H(), MAKE_BUTTON_ID(rpe.CtrlID, 1)))) {
						new_coord.CtrlID = rpe.CtrlID;
						new_coord.Flags  = rpe.Flags;
						p_coord = &new_coord;
					}
					else
						ok = -1;
				}
				if(ok > 0) {
					long * p_new_coord_f = isXDim ? &p_coord->Left  : &p_coord->Top;
					long * p_new_coord_s = isXDim ? &p_coord->Right : &p_coord->Bottom;
					GetWindowRect(p_coord->CtrlWnd, &ctrl_rect);
					size_to_resize = *p_old_rect_s - *p_old_rect_f;
					*p_new_coord_f = *p_new_linked_s + (*p_old_rect_f - *p_old_linked_s);
					*p_new_coord_s = *p_new_coord_f  + ((p_coord->Flags & crfResizeable) ? R0i(size_to_resize * mult) : size_to_resize);
					if(!is_found)
						ok = pCoordAry->insert(&new_coord);
					linked_coord = *p_coord;
					linked_rect  = ctrl_rect;
					if(ok)
						ok = pCalcedCtrlAry->insert(&p_coord->CtrlID);
				}
			}
		}
	}
	return ok;
}

int TDialog::Helper_ToResizeDlg(const RECT * pNewDlgRect)
{
	int   ok = 1;
	TSVector <ResizeParamEntry> new_coord_ary;
	ResizeParamEntry new_coord;
	if(!(DlgFlags & fImportedDl600)) {
		uint   p;
		LongArray x_calced;
		LongArray y_calced;
		for(int pass = 0; ok > 0 && pass < 3; pass++) {
			for(uint i = 0; ok > 0 && i < ResizeParamAry.getCount(); i++) {
				const ResizeParamEntry rpe = ResizeParamAry.at(i);
				int   recalc;
				int   recalc_param;
				int   is_x_calced = x_calced.lsearch(rpe.CtrlID);
				int   is_y_calced = y_calced.lsearch(rpe.CtrlID);
				long  first_of_diap;
				long  second_of_diap;
				RECT  ctrl_rect;
				RECT  linked_ctrl_rect;
				ResizeParamEntry * p_coord = 0;
				ResizeParamEntry new_linked_coord;
				if(!is_x_calced) {
					if((rpe.Left > 0 && !(rpe.Flags & crfLinkLeft)) || (rpe.Right > 0 && !(rpe.Flags & crfLinkRight))) {
						recalc = Helper_ToRecalcCtrlSet(pNewDlgRect, rpe, &new_coord_ary, &x_calced, 1);
						if(recalc > 0)
							is_x_calced = 1;
						else if(recalc == 0)
							ok = 0;
					}
					else {
						if(!is_y_calced) {
							MEMSZERO(new_coord);
							new_coord.CtrlWnd = GetDlgItem(H(), rpe.CtrlID);
							SETIFZ(new_coord.CtrlWnd, GetDlgItem(H(), MAKE_BUTTON_ID(rpe.CtrlID, 1)));
							if(new_coord.CtrlWnd) {
								new_coord.CtrlID = rpe.CtrlID;
								new_coord.Flags  = rpe.Flags;
								p_coord = &new_coord;
							}
							else
								continue;
						}
						else if(new_coord_ary.lsearch(&rpe.CtrlID, &(p = 0), CMPF_LONG))
							p_coord = &new_coord_ary.at(p);
						else
							ok = -1;
						if(ok > 0) {
							recalc = 1;
							GetWindowRect(p_coord->CtrlWnd, &ctrl_rect);
							if(rpe.Left <= 0) {
								p_coord->Left = ctrl_rect.left - ResizedRect.left;
								first_of_diap = pNewDlgRect->left + p_coord->Left;
							}
							else if(x_calced.lsearch(rpe.Left) && new_coord_ary.lsearch(&rpe.Left, &(p = 0), CMPF_LONG)) {
								new_linked_coord = new_coord_ary.at(p);
								GetWindowRect(new_linked_coord.CtrlWnd, &linked_ctrl_rect);
								p_coord->Left = ctrl_rect.left - linked_ctrl_rect.left;
								first_of_diap = new_linked_coord.Left + p_coord->Left;
							}
							else
								recalc = 0;
							if(recalc) {
								if(rpe.Right <= 0) {
									p_coord->Right = ResizedRect.right  - ctrl_rect.right;
									second_of_diap = pNewDlgRect->right - p_coord->Right;
								}
								else if(x_calced.lsearch(rpe.Right) && new_coord_ary.lsearch(&rpe.Right, &(p = 0), CMPF_LONG)) {
									new_linked_coord = new_coord_ary.at(p);
									GetWindowRect(new_linked_coord.CtrlWnd, &linked_ctrl_rect);
									p_coord->Right = linked_ctrl_rect.right - ctrl_rect.right;
									second_of_diap = new_linked_coord.Right - p_coord->Right;
								}
								else
									recalc = 0;
								if(recalc) {
									recalc_param = BIN(rpe.Left >= 0);
									if(rpe.Right >= 0)
										recalc_param += 2;
									if(recalc_param == 3 && rpe.Flags & crfResizeable)
										recalc_param = 4;
									RecalcCtrlCoords(first_of_diap, second_of_diap, &p_coord->Left, &p_coord->Right,
										ctrl_rect.right - ctrl_rect.left, recalc_param);
									ok = x_calced.insert(&rpe.CtrlID);
									is_x_calced = 1;
									if(ok && !is_y_calced)
										ok = new_coord_ary.insert(&new_coord);
								}
							}
						}
					}
				}
				if(ok > 0 && !is_y_calced) {
					if((rpe.Top > 0 && !(rpe.Flags & crfLinkTop)) || (rpe.Bottom > 0 && !(rpe.Flags & crfLinkBottom))) {
						recalc = Helper_ToRecalcCtrlSet(pNewDlgRect, rpe, &new_coord_ary, &y_calced, 0);
						if(recalc > 0)
							is_y_calced = 1;
						else if(recalc == 0)
							ok = 0;
					}
					else {
						if(!is_x_calced) {
							MEMSZERO(new_coord);
							new_coord.CtrlWnd = GetDlgItem(H(), rpe.CtrlID);
							SETIFZ(new_coord.CtrlWnd, GetDlgItem(H(), MAKE_BUTTON_ID(rpe.CtrlID, 1)));
							if(new_coord.CtrlWnd) {
								new_coord.CtrlID = rpe.CtrlID;
								new_coord.Flags  = rpe.Flags;
								p_coord = &new_coord;
							}
							else
								continue;
						}
						else if(new_coord_ary.lsearch(&rpe.CtrlID, &(p = 0), CMPF_LONG))
							p_coord = &new_coord_ary.at(p);
						else
							ok = -1;
						if(ok > 0) {
							recalc = 1;
							GetWindowRect(p_coord->CtrlWnd, &ctrl_rect);
							if(rpe.Top <= 0) {
								p_coord->Top  = ctrl_rect.top - ResizedRect.top;
								first_of_diap = pNewDlgRect->top + p_coord->Top;
							}
							else if(y_calced.lsearch(rpe.Top) && new_coord_ary.lsearch(&rpe.Top, &(p = 0), CMPF_LONG)) {
								new_linked_coord = new_coord_ary.at(p);
								GetWindowRect(new_linked_coord.CtrlWnd, &linked_ctrl_rect);
								p_coord->Top  = ctrl_rect.top - linked_ctrl_rect.top;
								first_of_diap = new_linked_coord.Top + p_coord->Top;
							}
							else
								recalc = 0;
							if(recalc) {
								if(rpe.Bottom <= 0) {
									p_coord->Bottom = ResizedRect.bottom  - ctrl_rect.bottom;
									second_of_diap  = pNewDlgRect->bottom - p_coord->Bottom;
								}
								else if(y_calced.lsearch(rpe.Bottom) && new_coord_ary.lsearch(&rpe.Bottom, &(p = 0), CMPF_LONG)) {
									new_linked_coord = new_coord_ary.at(p);
									GetWindowRect(new_linked_coord.CtrlWnd, &linked_ctrl_rect);
									p_coord->Bottom = linked_ctrl_rect.bottom - ctrl_rect.bottom;
									second_of_diap  = new_linked_coord.Bottom - p_coord->Bottom;
								}
								else
									recalc = 0;
								if(recalc) {
									recalc_param = BIN(rpe.Top >= 0);
									if(rpe.Bottom >= 0)
										recalc_param += 2;
									if(recalc_param == 3 && p_coord->Flags & crfResizeable)
										recalc_param = 4;
									RecalcCtrlCoords(first_of_diap, second_of_diap, &p_coord->Top, &p_coord->Bottom,
										ctrl_rect.bottom - ctrl_rect.top, recalc_param);
									ok = y_calced.insert(&rpe.CtrlID);
									if(ok && !is_x_calced)
										ok = new_coord_ary.insert(&new_coord);
								}
							}
						}
					}
				}
			}
		}
		{
			for(uint i = 0; ok > 0 && i < ResizeParamAry.getCount(); i++) {
				const ResizeParamEntry rpe = ResizeParamAry.at(i);
				HWND   ctrl_wnd = GetDlgItem(H(), rpe.CtrlID);
				if(ctrl_wnd && new_coord_ary.lsearch(&rpe.CtrlID, &(p = 0), CMPF_LONG)) {
					new_coord = new_coord_ary.at(p);
					ResizeParamEntry added_ctrl;
					RECT  ctrl_rect, added_rect;
					GetWindowRect(ctrl_wnd, &ctrl_rect);
					TLabel * p_label = GetCtrlLabel(new_coord.CtrlID);
					if(p_label && p_label->GetId() && (ctrl_wnd = GetDlgItem(H(), p_label->GetId())) != 0) {
						GetWindowRect(ctrl_wnd, &added_rect);
						added_ctrl.CtrlID  = p_label->GetId();
						added_ctrl.CtrlWnd = ctrl_wnd;
						added_ctrl.Left    = new_coord.Left + (added_rect.left   - ctrl_rect.left);
						added_ctrl.Right   = new_coord.Left + (added_rect.right  - ctrl_rect.left);
						added_ctrl.Top     = new_coord.Top  + (added_rect.top    - ctrl_rect.top);
						added_ctrl.Bottom  = new_coord.Top  + (added_rect.bottom - ctrl_rect.top);
						added_ctrl.Flags   = 0;
						ok = new_coord_ary.insert(&added_ctrl);
					}
					long  vb_id = getVirtButtonID(new_coord.CtrlID);
					if(vb_id && (ctrl_wnd = GetDlgItem(H(), vb_id)) != 0) {
						GetWindowRect(ctrl_wnd, &added_rect);
						added_ctrl.CtrlID  = vb_id;
						added_ctrl.CtrlWnd = ctrl_wnd;
						added_ctrl.Left    = new_coord.Right + (added_rect.left   - ctrl_rect.right);
						added_ctrl.Right   = new_coord.Right + (added_rect.right  - ctrl_rect.right);
						added_ctrl.Top     = new_coord.Top   + (added_rect.top    - ctrl_rect.top);
						added_ctrl.Bottom  = new_coord.Top   + (added_rect.bottom - ctrl_rect.top);
						added_ctrl.Flags   = 0;
						ok = new_coord_ary.insert(&added_ctrl);
					}
					if(new_coord.Flags & crfWClusters)
						for(p = 1; ok > 0 && (ctrl_wnd = GetDlgItem(H(), MAKE_BUTTON_ID(new_coord.CtrlID, p))) != 0; p++) {
							GetWindowRect(ctrl_wnd, &added_rect);
							added_ctrl.CtrlID  = MAKE_BUTTON_ID(rpe.CtrlID, p);
							added_ctrl.CtrlWnd = ctrl_wnd;
							added_ctrl.Left    = new_coord.Left + (added_rect.left   - ctrl_rect.left);
							added_ctrl.Right   = new_coord.Left + (added_rect.right  - ctrl_rect.left);
							added_ctrl.Top     = new_coord.Top  + (added_rect.top    - ctrl_rect.top);
							added_ctrl.Bottom  = new_coord.Top  + (added_rect.bottom - ctrl_rect.top);
							added_ctrl.Flags   = 0;
							ok = new_coord_ary.insert(&added_ctrl);
						}
				}
			}
		}
	}
	if(ok > 0) {
		int   sx = GetSystemMetrics((DlgFlags & fResizeable) ? SM_CXSIZEFRAME : SM_CXFIXEDFRAME);
		int   sy = GetSystemMetrics((DlgFlags & fResizeable) ? SM_CYSIZEFRAME : SM_CYFIXEDFRAME);
		int   cy = GetSystemMetrics(SM_CYCAPTION);
		::ShowWindow(H(), SW_HIDE);
		::MoveWindow(H(), pNewDlgRect->left, pNewDlgRect->top, pNewDlgRect->right - pNewDlgRect->left, pNewDlgRect->bottom - pNewDlgRect->top, 1);
		if(!(DlgFlags & fImportedDl600)) {
			for(uint i = 0; i < new_coord_ary.getCount(); i++) {
				new_coord = new_coord_ary.at(i);
				::MoveWindow(new_coord.CtrlWnd,
					new_coord.Left - (pNewDlgRect->left + sx), new_coord.Top - (pNewDlgRect->top + sy + cy),
					new_coord.Right - new_coord.Left, new_coord.Bottom - new_coord.Top, 1);
			}
		}
		::ShowWindow(H(), SW_SHOW);
		if(ToolTipsWnd) {
			::DestroyWindow(ToolTipsWnd);
			ToolTipsWnd = 0;
			TView::messageCommand(this, cmSetupTooltip);
		}
	}
	return ok;
}

int TDialog::ResizeDlgToRect(const RECT * pRect)
{
	return Helper_ToResizeDlg(pRect);
}

int TDialog::ResizeDlgToFullScreen()
{
	RECT  new_dlg_rect;
	new_dlg_rect.left   = -::GetSystemMetrics((DlgFlags & fResizeable) ? SM_CXSIZEFRAME : SM_CXFIXEDFRAME);
	new_dlg_rect.top    = -::GetSystemMetrics((DlgFlags & fResizeable) ? SM_CYSIZEFRAME : SM_CYFIXEDFRAME);
	new_dlg_rect.right  =  ::GetSystemMetrics(SM_CXFULLSCREEN) - new_dlg_rect.left;
	new_dlg_rect.bottom =  ::GetSystemMetrics(SM_CYCAPTION) + GetSystemMetrics(SM_CYFULLSCREEN) - new_dlg_rect.top;
	::GetWindowRect(H(), &ResizedRect);
	return Helper_ToResizeDlg(&new_dlg_rect);
}

void TDialog::SetDlgTrackingSize(MINMAXINFO * pMinMaxInfo)
{
	// @v12.3.7 {
	if(P_Lfc) {
		SPoint2F min_size;
		uint r = P_Lfc->GetMinSize(&min_size);
		if(r & 0x01) {
			pMinMaxInfo->ptMinTrackSize.x = static_cast<int>(min_size.x);
		}
		if(r & 0x02) {
			pMinMaxInfo->ptMinTrackSize.y = static_cast<int>(min_size.y);
		}
	}
	else {
		if(DlgFlags & fResizeable) {
			pMinMaxInfo->ptMinTrackSize.x = InitRect.width();
			pMinMaxInfo->ptMinTrackSize.y = InitRect.height();
		}
	}
	// } @v12.3.7 
	/* @v12.3.7 if(DlgFlags & fResizeable) {
		pMinMaxInfo->ptMinTrackSize.x = InitRect.width();
		pMinMaxInfo->ptMinTrackSize.y = InitRect.height();
	}*/
}

void TDialog::SetCtrlState(uint ctlID, uint state, bool enable)
{
	TView * p_v = getCtrlView(ctlID);
	CALLPTRMEMB(p_v, setState(state, enable));
}

void TDialog::SetupKeyboardLayoutIndicator(TButton * pButton)
{
	if(pButton) {
		HKL    input_locale = ::GetKeyboardLayout(0);
		LANGID input_lang = LOWORD(input_locale);
		char   lang_code[16];
		char   county_code[16];
		lang_code[0] = 0;
		county_code[0] = 0;
		int    r1 = ::GetLocaleInfoA(input_lang, LOCALE_SISO639LANGNAME, lang_code, SIZEOFARRAY(lang_code));
		int    r2 = ::GetLocaleInfoA(input_lang, LOCALE_SISO3166CTRYNAME, county_code, SIZEOFARRAY(county_code));
		pButton->SetText(lang_code);
	}
}

void TDialog::ToggleKeyboardLayout() // @v12.6.12
{
	HKL    kll[32];
	const  int kbl_count = ::GetKeyboardLayoutList(SIZEOFARRAY(kll), kll);
	if(kbl_count > 1) {
		HKL    current_input_locale = ::GetKeyboardLayout(0);
		for(int i = 0; i < kbl_count; i++) {
			if(kll[i] == current_input_locale) {
				int    next_idx = (i < (kbl_count-1)) ? i+1 : 0;
				HKL    prev_hkl = ActivateKeyboardLayout(kll[next_idx], 0);
				break;
			}
		}
	}
}

void TDialog::ToggleCapsLock() // @v12.6.12
{
	INPUT inputs[2] = {};
	// 1. Эмуляция нажатия клавиши (Key Down)
	inputs[0].type = INPUT_KEYBOARD;
	inputs[0].ki.wVk = VK_CAPITAL;
	// inputs[0].ki.dwFlags = 0; // По умолчанию 0, что означает нажатие

	// 2. Эмуляция отпускания клавиши (Key Up)
	inputs[1].type = INPUT_KEYBOARD;
	inputs[1].ki.wVk = VK_CAPITAL;
	inputs[1].ki.dwFlags = KEYEVENTF_KEYUP;

	// Отправляем 2 события
	::SendInput(2, inputs, sizeof(INPUT));
}

void TDialog::SetupKeyboardStateCapsLockIndicator(TButton * pButton)
{
	if(pButton) {
		bool is_caps_lock  = LOGIC(GetKeyState(VK_CAPITAL) & 1);
		bool is_num_lock   = LOGIC(GetKeyState(VK_NUMLOCK) & 1);
		bool is_scroll_lock = LOGIC(GetKeyState(VK_SCROLL) & 1);
		showButton(cmKbStateCapsLock, is_caps_lock);
		if(is_caps_lock) {
			pButton->SetBitmap(PPDV_CAPSLOCK01);
		}
	}
}

void TDialog::SetupKeyboardStateControls() // @v12.6.9
{
	{
		TButton * p_button = SearchButton(cmKeyboardLayout);
		if(p_button) {
			SetupKeyboardLayoutIndicator(p_button);
			DlgFlags |= fKeybStateCtrls;
		}
	}
	{
		TButton * p_button = SearchButton(cmKbStateCapsLock);
		if(p_button) {
			SetupKeyboardStateCapsLockIndicator(p_button);
			DlgFlags |= fKeybStateCtrls;
		}
	}
}

int TDialog::Insert()
{
	int    ret = 0;
	SString buf = getTitle();
	buf.SetIfEmpty("Dialog").Transf(CTRANSF_INNER_TO_OUTER);
	if(::IsIconic(APPL->H_MainWnd))
		::ShowWindow(APPL->H_MainWnd, SW_MAXIMIZE);
	if(HW) {
		HWND   hw_frame = APPL->GetFrameWindow();
		if(hw_frame) {
			APPL->SetWindowViewByKind(HW, TProgram::wndtypDialog);
			::ShowWindow(HW, SW_SHOW);
			::UpdateWindow(HW);
		}
		ret = -1;
	}
	return ret;
}
