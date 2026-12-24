// OBJACCT.CPP
// Copyright (c) A.Sobolev 1996, 1997, 1998, 1999, 2000, 2001, 2002, 2003, 2004, 2005, 2006, 2007, 2008, 2010, 2011, 2015, 2016, 2017, 2018, 2019, 2020, 2021, 2022, 2024, 2025, 2026
// @codepage UTF-8
//
#include <pp.h>
#pragma hdrstop

PPObjAccount::PPObjAccount(void * extraPtr) : PPObjReference(PPOBJ_ACCOUNT2, extraPtr)
{
	ImplementFlags |= (implStrAssocMakeList|implTreeSelector);
}

PPObjAccount::~PPObjAccount()
{
}

/*static*/Reference2Tbl::Key2 & PPObjAccount::MakeAcctKey(int ac, int sb, Reference2Tbl::Key2 & rKey)
{
    rKey.ObjType = PPOBJ_ACCOUNT2;
	rKey.Val1 = MakeLong((int16)sb, (int16)ac);
    return rKey;
}

/*static*/void PPObjAccount::GenerateCode(PPAccount & rRec)
{
	char   buf[48];
	Acct   acct;
	acct.ac = rRec.A.Ac;
	acct.sb = rRec.A.Sb;
	acct.ar = 0;
	acct.ToStr_Obsolete(ACCF_DEFAULT, buf);
	STRNSCPY(rRec.Code, buf);
}

/*static*/bool PPObjAccount::IsPredefPersonalAcc(const PPAccount & rRec) // @v12.7.9
{
	bool   result = false;
	if(rRec.Code[0]) {
		if(rRec.Type == ACY_PERSONAL && sstreqi_ascii(rRec.Code, PPConst::P_PredefAccountSymb_Exp)) {
			result = true;
		}
		else if(rRec.Type == ACY_PERSONAL && sstreqi_ascii(rRec.Code, PPConst::P_PredefAccountSymb_Inc)) {
			result = true;
		}
		else if(rRec.Type == ACY_PERSONAL && sstreqi_ascii(rRec.Code, PPConst::P_PredefAccountSymb_Cor)) {
			result = true;
		}
	}
	return result;
}

int PPObjAccount::SearchCode(const char * pCode, PPID curID, PPAccount * pRec)
{
	// @todo Это - дорогая функция. Для увеличения производительности необходимо оптимизировать
	int    ok = -1;
	PPAccount rec;
	for(SEnum en = Enum(0); ok < 0 && en.Next(&rec) > 0;) {
		if(stricmp866(pCode, rec.Code) == 0 && rec.CurID == curID) {
			ASSIGN_PTR(pRec, rec);
			ok = 1;
		}
	}
	if(ok < 0)
		PPSetError(PPERR_ACCNFOUND, pCode);
	return ok;
}

int PPObjAccount::ParseString(const char * pStr, int tok[])
{
	int    i = 0;
	PPAccount rec;
	char   temp_buf[256];
	char * p = strtok(STRNSCPY(temp_buf, pStr), ".,");
	if(p) {
		do {
			if(i == 0 && (!isdec(p[0]) || p[0] == '0'))
				tok[i++] = (SearchCode(p, 0L, &rec) > 0) ? rec.A.Ac : 0;
			else
				tok[i++] = satoi(p);
		} while(i < 3 && (p = strtok(0, ".,")) != 0);
	}
	while(i < 3)
		tok[i++] = 0;
	return 1;
}

/*virtual*/int PPObjAccount::MakeReserved(long flags) // @v12.7.7
{
	int    ok = -1;
	if(flags & mrfPersonalFinance) {
		PPObjAccSheet acs_obj;
		PPAccSheet2 acs_rec;
		PPAccount acc_rec;
		SString temp_buf;
		{
			const char * p_symb = PPConst::P_PredefAccountSymb_Exp;
			PPID   _id = 0;
			PPID   acs_id = 0;
			if(SearchBySymb(p_symb, &_id, &acc_rec) > 0) {
				;
			}
			else {
				if(acs_obj.SearchBySymb("rPSNACSEXPCAT", &acs_id, &acs_rec) > 0) {
					PPAccountPacket acc_pack;
					PPLoadString("account_reserved_exp", temp_buf);
					STRNSCPY(acc_pack.Rec.Name, temp_buf);
					STRNSCPY(acc_pack.Rec.Code, p_symb);
					acc_pack.Rec.Type = ACY_PERSONAL;
					acc_pack.Rec.Kind = ACCK_PA_EXP;
					acc_pack.Rec.AccSheetID = acs_id;
					{ // @v12.7.10 @fix
						acc_pack.Rec.Flags |= ACF_SYSNUMBER;
						THROW(GenerateNumber(&acc_pack.Rec));
					}
					THROW(PutPacket(&_id, &acc_pack, 0));
					ok = 1;
				}
				else {
					// Не найдена зарезервированная таблица статей для этого счета
				}
			}
		}
		{
			const char * p_symb = PPConst::P_PredefAccountSymb_Inc;
			PPID   _id = 0;
			PPID   acs_id = 0;
			if(SearchBySymb(p_symb, &_id, &acc_rec) > 0) {
				;
			}
			else {
				if(acs_obj.SearchBySymb("rPSNACSINCCAT", &acs_id, &acs_rec) > 0) {
					PPAccountPacket acc_pack;
					PPLoadString("account_reserved_inc", temp_buf);
					STRNSCPY(acc_pack.Rec.Name, temp_buf);
					STRNSCPY(acc_pack.Rec.Code, p_symb);
					acc_pack.Rec.Type = ACY_PERSONAL;
					acc_pack.Rec.Kind = ACCK_PA_INC;
					acc_pack.Rec.AccSheetID = acs_id;
					{ // @v12.7.10 @fix
						acc_pack.Rec.Flags |= ACF_SYSNUMBER;
						THROW(GenerateNumber(&acc_pack.Rec));
					}
					THROW(PutPacket(&_id, &acc_pack, 0));
					ok = 1;
				}
				else {
					// Не найдена зарезервированная таблица статей для этого счета
				}
			}
		}
		{
			const char * p_symb = PPConst::P_PredefAccountSymb_Cor;
			PPID   _id = 0;
			PPID   acs_id = 0;
			if(SearchBySymb(p_symb, &_id, &acc_rec) > 0) {
				;
			}
			else {
				PPAccountPacket acc_pack;
				PPLoadString("account_reserved_cor", temp_buf);
				STRNSCPY(acc_pack.Rec.Name, temp_buf);
				STRNSCPY(acc_pack.Rec.Code, p_symb);
				acc_pack.Rec.Type = ACY_PERSONAL;
				acc_pack.Rec.Kind = ACCK_PA_CORRECTION;
				{ // @v12.7.10 @fix
					acc_pack.Rec.Flags |= ACF_SYSNUMBER;
					THROW(GenerateNumber(&acc_pack.Rec));
				}
				THROW(PutPacket(&_id, &acc_pack, 0));
				ok = 1;
			}
		}
		{
			const char * p_symb = PPConst::P_PredefAccountSymb_Liq;
			PPID   _id = 0;
			PPID   acs_id = 0;
			if(SearchBySymb(p_symb, &_id, &acc_rec) > 0) {
				;
			}
			else {
				PPAccountPacket acc_pack;
				PPLoadString("account_reserved_liq", temp_buf);
				STRNSCPY(acc_pack.Rec.Name, temp_buf);
				STRNSCPY(acc_pack.Rec.Code, p_symb);
				acc_pack.Rec.Type = ACY_PERSONAL;
				acc_pack.Rec.Kind = ACCK_PA_LIQ;
				{ // @v12.7.10 @fix
					acc_pack.Rec.Flags |= ACF_SYSNUMBER;
					THROW(GenerateNumber(&acc_pack.Rec));
				}
				THROW(PutPacket(&_id, &acc_pack, 0));
				ok = 1;
			}
		}
	}
	CATCHZOK
	return ok;
}

int PPObjAccount::AddCurRecord(const PPAccount * pBaseRec, PPID curID)
{
	PPAccount cur_acc_rec = *pBaseRec;
	cur_acc_rec.ID = 0;
	cur_acc_rec.CurID = curID;
	cur_acc_rec.Limit = cur_acc_rec.Overdraft = 0;
	return StoreItem(Obj, 0, &cur_acc_rec, 0);
}

int PPObjAccount::PutPacket(PPID * pID, PPAccountPacket * pPack, int use_ta)
{
	int    ok = 1;
	uint   i;
	int16  acc_type = 0;
	PPIDArray cur_acc_list;
	PPIDArray cur_list;
	PPAccount cur_acc_rec;
	//PPAccount acc_rec;
	if(pPack) {
		THROW_PP(pPack->Rec.CurID == 0, PPERR_WACCSCURACC);
		if(*strip(pPack->Rec.Code) == 0 || pPack->Rec.Type == ACY_BAL) {
			PPObjAccount::GenerateCode(pPack->Rec);
		}
	}
	{
		PPTransaction tra(use_ta);
		THROW(tra);
		if(*pID == 0) {
			PPID   new_id = 0;
			acc_type = pPack->Rec.Type;
			if(acc_type == ACY_AGGR) {
				if(pPack->Rec.A.Ac == 0) {
					//GetAggrNumber(&pPack->Rec);
					//int AccountCore::GetAggrNumber(PPAccount * pRec)
					for(int _n = MINGENACCNUMBER; pPack->Rec.A.Ac == 0 && _n <= MAXGENACCNUMBER; _n++) {
						if(SearchNum(_n, 0, 0L) < 0) {
							pPack->Rec.A.Ac = _n;
						}
					}
				}
			}
			THROW(StoreItem(Obj, new_id, &pPack->Rec, 0));
			new_id = pPack->Rec.ID;
			ASSIGN_PTR(pID, new_id);
			if(pPack->Rec.CurID == 0 && pPack->CurList.getCount()) {
				for(i = 0; i < pPack->CurList.getCount(); i++) {
					THROW(AddCurRecord(&pPack->Rec, pPack->CurList.at(i)));
				}
			}
			// @v12.7.8 @fix (функция StoreItem создала уже это событие) DS.LogAction(PPACN_OBJADD, PPOBJ_ACCOUNT2, new_id, 0, 0);
		}
		else if(pPack) {
			PPAccountPacket org_pack;
			// @v12.7.8 PPAccount prev_rec;
			// @v12.7.8 THROW(Search(*pID, &prev_rec) > 0);
			THROW(GetPacket(*pID, &org_pack) > 0); // @v12.7.8
			pPack->Rec.ID = *pID;
			if(org_pack.IsEq(*pPack)) { // @v12.7.8 (отказ от транзакции если ничего не изменилось)
				ok = -1;
			}
			else {
				acc_type = pPack->Rec.Type;
				THROW(CheckRights(PPR_MOD)); // @v12.7.8
				THROW(P_Ref->UpdateItem(Obj, *pID, &pPack->Rec, 0/*logAction*/, 0));
				if(pPack->Rec.CurID == 0) {
					THROW(GetCurList(pPack->Rec.A.Ac, pPack->Rec.A.Sb, &cur_acc_list, &cur_list));
					for(i = 0; i < pPack->CurList.getCount(); i++) {
						const  PPID cur_id = pPack->CurList.at(i);
						uint   pos = 0;
						if(cur_list.lsearch(cur_id, &pos)) {
							const  PPID acc_id = cur_acc_list.at(pos);
							THROW(Search(acc_id, &cur_acc_rec) > 0);
							cur_acc_rec.A = pPack->Rec.A;
							STRNSCPY(cur_acc_rec.Name, pPack->Rec.Name);
							cur_acc_rec.AccSheetID = pPack->Rec.AccSheetID;
							cur_acc_rec.Kind  = pPack->Rec.Kind;
							cur_acc_rec.Limit = cur_acc_rec.Overdraft = 0;
							//THROW_DB(updateRecBuf(&cur_acc_rec));
							THROW(P_Ref->UpdateItem(Obj, acc_id, &cur_acc_rec, 0 /*logAction*/, 0));
							cur_list.atFree(pos);
							cur_acc_list.atFree(pos);
						}
						else {
							THROW(AddCurRecord(&pPack->Rec, cur_id));
						}
					}
					for(i = 0; i < cur_acc_list.getCount(); i++) {
						const  PPID acc_id = cur_acc_list.get(i);
						THROW_DB(deleteFrom(P_Ref, 0, (P_Ref->ObjType == Obj && P_Ref->ObjID == acc_id)));
					}
				}
				DS.LogAction(PPACN_OBJUPD, PPOBJ_ACCOUNT2, *pID, 0, 0);
			}
		}
		else {
			PPAccountPacket org_pack; // @v12.7.8
			THROW(CheckRights(PPR_DEL)); // @v12.7.8
			// @v12.7.8 THROW(Search(*pID, &acc_rec) > 0);
			THROW(GetPacket(*pID, &org_pack) > 0); // @v12.7.8
			acc_type = org_pack.Rec.Type;
			if(org_pack.Rec.A.Sb == 0) {
				THROW_PP(HasAnySubacct(org_pack.Rec.A.Ac) <= 0, PPERR_ACCHASBRANCH);
				// @v12.7.8 THROW(Search(*pID, &acc_rec) > 0);
			}
			THROW_DB(deleteFrom(P_Ref, 0, (P_Ref->ObjType == Obj && P_Ref->ObjID == *pID)));
			if(org_pack.Rec.CurID == 0) {
				THROW(GetCurList(org_pack.Rec.A.Ac, org_pack.Rec.A.Sb, &cur_acc_list, 0));
				for(i = 0; i < cur_acc_list.getCount(); i++) {
					const  PPID acc_id = cur_acc_list.get(i);
					THROW_DB(deleteFrom(P_Ref, 0, (P_Ref->ObjType == Obj && P_Ref->ObjID == acc_id)));
				}
			}
		}
		if(acc_type == ACY_AGGR) {
			THROW(P_Ref->PutPropArray(PPOBJ_ACCOUNT2, *pID, ACCPRP_GENACCLIST, pPack ? &pPack->GenList : 0, 0));
		}
		THROW(tra.Commit());
	}
	CATCHZOK
	return ok;
}

int PPObjAccount::GetPacket(PPID id, PPAccountPacket * pPack)
{
	int    ok = 1;
	pPack->Z(); // @v12.5.6
	/* @v12.5.6
	MEMSZERO(pPack->Rec);
	pPack->CurList.clear();
	pPack->GenList.clear();
	*/
	if(Search(id, &pPack->Rec) > 0) {
		THROW_PP(pPack->Rec.CurID == 0, PPERR_RACCSCURACC);
		if(pPack->Rec.CurID == 0 && pPack->Rec.Flags & ACF_CURRENCY)
			THROW(GetCurList(pPack->Rec.A.Ac, pPack->Rec.A.Sb, 0, &pPack->CurList));
		if(pPack->Rec.Type == ACY_AGGR)
			THROW(P_Ref->GetPropArray(PPOBJ_ACCOUNT2, id, ACCPRP_GENACCLIST, &pPack->GenList));
	}
	else
		ok = -1;
	CATCHZOK
	return ok;
}

int PPObjAccount::InitAccSheetForAcctID(AccIdent * pAcctId, PPID * pAccSheetID)
{
	int    r = 1;
	*pAccSheetID = 0;
	if(pAcctId->AcID) {
		PPAccount acc_rec;
		if(Search(pAcctId->AcID, &acc_rec) > 0) {
			*pAccSheetID = acc_rec.AccSheetID;
			if(*pAccSheetID == 0)
				pAcctId->ArID = 0;
		}
		else
			r = 0;
	}
	return r;
}

int PPObjAccount::GetCurList(int ac, int sb, PPIDArray * pAccList, PPIDArray * pCurList)
{
	int    ok = 1;
	Reference2Tbl::Key2 k2;
	MakeAcctKey(ac, sb, k2);
	if(P_Ref->search(2, &k2, spEq)) do {
		PPAccount rec;
		P_Ref->CopyBufTo(&rec);
		if(rec.A.Ac == (int16)ac && rec.A.Sb == (int16)sb) {
			if(rec.CurID) {
				THROW_SL(!pCurList || pCurList->addUnique(rec.CurID));
				THROW_SL(!pAccList || pAccList->addUnique(rec.ID));
			}
		}
		else
			break;
	} while(P_Ref->search(2, &k2, spNext));
	THROW_DB(BTROKORNFOUND);
	CATCHZOK
	return ok;
}

int PPObjAccount::GetIntersectCurList(PPID accID_1, PPID accID_2, PPIDArray * pCurList)
{
	PPIDArray cur_list, cur_list1;
	GetCurList(accID_1, 0, &cur_list);
	GetCurList(accID_2, 0, &cur_list1);
	if(accID_2)
		if(accID_1)
			cur_list.intersect(&cur_list1);
		else
			cur_list.copy(cur_list1);
	CALLPTRMEMB(pCurList, copy(cur_list));
	return 1;
}

int PPObjAccount::GetCurList(PPID accID, PPIDArray * pAccList, PPIDArray * pCurList)
{
	int    ok = -1;
	PPAccount rec;
	if(Search(accID, &rec) > 0) {
		if(rec.Flags & ACF_CURRENCY)
			ok = GetCurList(rec.A.Ac, rec.A.Sb, pAccList, pCurList);
		else {
			CALLPTRMEMB(pCurList, addUnique(0L));
			CALLPTRMEMB(pAccList, addUnique(accID));
			ok = 1;
		}
	}
	return ok;
}

int PPObjAccount::GetSubacctList(int ac, int sb, PPID curID, PPIDArray * pList)
{
	int    ok = -1;
	Reference2Tbl::Key2 k2;
	MakeAcctKey(ac, (sb >= 0) ? sb : 0, k2);
	if(P_Ref->search(2, &k2, spGe)) do {
		PPAccount rec;
		P_Ref->CopyBufTo(&rec);
		if(rec.A.Ac == (int16)ac && (sb < 0 || rec.A.Sb == (int16)sb)) {
			if((curID < 0 || rec.CurID == curID)) {
				THROW_SL(pList->addUnique(rec.ID));
				ok = 1;
			}
		}
		else
			break;
	} while(P_Ref->search(2, &k2, spNext));
	THROW_DB(BTROKORNFOUND);
	CATCHZOK
	return ok;
}

int PPObjAccount::HasAnySubacct(int ac)
{
	int    ok = -1;
	Reference2Tbl::Key2 k2;
	MakeAcctKey(ac, 0, k2);
	if(P_Ref->search(2, &k2, spGe)) do {
		PPAccount rec;
		P_Ref->CopyBufTo(&rec);
		if(rec.A.Ac == (int16)ac) {
			if(rec.A.Sb != 0) {
				ok = 1;
			}
		}
		else
			break;
	} while(ok < 0 && P_Ref->search(2, &k2, spNext));
	THROW_DB(BTROKORNFOUND);
	CATCHZOK
	return ok;
}

int PPObjAccount::SearchNum(int ac, int sb, PPID curID, PPAccount * pRec)
{
	int    ok = -1;
	Reference2Tbl::Key2 k2;
	MakeAcctKey(ac, sb, k2);
	if(P_Ref->search(2, &k2, spEq)) do {
		PPAccount rec;
		P_Ref->CopyBufTo(&rec);
		if(rec.A.Ac == (int16)ac && rec.A.Sb == (int16)sb) {
			if(rec.CurID == curID) {
				ASSIGN_PTR(pRec, rec);
				ok = 1;
			}
		}
		else
			break;
	} while(ok < 0 && P_Ref->search(2, &k2, spNext));
	THROW_DB(BTROKORNFOUND);
	if(ok < 0) {
		SString msg;
		msg.Cat(ac).Dot().Cat(sb);
		if(curID)
			msg.Colon().Cat(curID);
		PPSetError(PPERR_ACCNFOUND, msg);
	}
	CATCHZOK
	return ok;
}

int PPObjAccount::SearchBase(PPID curAccID, PPID * pBaseAccID, PPAccount * pRec)
{
	int    ok = 1;
	PPAccount rec;
	ASSIGN_PTR(pBaseAccID, 0);
	THROW(Search(curAccID, &rec) > 0);
	if(rec.CurID)
		THROW_PP(SearchNum(rec.A.Ac, rec.A.Sb, 0L, &rec) > 0, PPERR_BASEACCNFOUND);
	ASSIGN_PTR(pRec, rec);
	ASSIGN_PTR(pBaseAccID, rec.ID);
	CATCHZOK
	return ok;
}

int PPObjAccount::SearchCur(PPID accID, PPID curID, PPID * pCurAccID, PPAccount * pRec)
{
	int    ok = 1;
	PPAccount rec;
	ASSIGN_PTR(pCurAccID, 0);
	THROW(Search(accID, &rec) > 0);
	if(rec.CurID != curID)
		THROW_PP(SearchNum(rec.A.Ac, rec.A.Sb, curID, &rec) > 0, PPERR_CURACCNFOUND);
	ASSIGN_PTR(pRec, rec);
	ASSIGN_PTR(pCurAccID, rec.ID);
	CATCHZOK
	return ok;
}

int PPObjAccount::LockFRR(PPID accID, LDATE dt, int doUnlock)
{
	int    ok = -1;
	int    r = 1;
	int    try_count = 5;
	do {
		Reference2Tbl::Key0 k;
		k.ObjType = Obj;
		k.ObjID   = accID;
		if(P_Ref->searchForUpdate(0, &k, spEq)) {
			PPAccount rec;
			P_Ref->CopyBufTo(&rec);
			if(doUnlock) {
				rec.Flags &= ACF_FRRL;
				rec.Frrl_Date = ZERODATE;
			}
			else {
				rec.Flags |= ACF_FRRL;
				if(rec.Frrl_Date == 0 || dt < rec.Frrl_Date)
					rec.Frrl_Date = dt;
			}
			r = P_Ref->updateRecBuf(&rec); // @sfu
			if(!r) {
				THROW_DB(BtrError == BE_CONFLICT && try_count > 0);
				//
				// Если встречаем ошибку "Конфликт блокировок на уровне записи", то повторяем попытку чтения-изменения try_count раз.
				//
				P_Ref->unlock(0);
				SDelay(10);
				--try_count;
			}
			else
				ok = 1;
		}
		else {
			THROW_DB(BTROKORNFOUND);
		}
	} while(r == 0);
	CATCHZOK
	return ok;
}

int PPObjAccount::GenerateNumber(PPAccount * pRec)
{
	int    ok = -1;
	int    r;
	IntRange range;
	THROW_INVARG(pRec);
	pRec->A.Ac = 0;
	pRec->A.Sb = 0;
	switch(pRec->Type) {
		case ACY_OBAL:     range.Set(1000,   1999); break;
		case ACY_REGISTER: range.Set(2000,   9999); break;
		case ACY_AGGR:     range.Set(10000, 11999); break;
		case ACY_ALIAS:    range.Set(12000, 13999); break;
		case ACY_BUDGET:   range.Set(14000, 21999); break;
		case ACY_PERSONAL: range.Set(22000, 26999); break; // @v12.7.4
	}
	if(range.low > 0) {
		for(int ac = range.low; ok < 0 && ac <= range.upp; ac++) {
			THROW(r = SearchNum(ac, 0, 0L));
			if(r < 0) {
				pRec->A.Ac = ac;
				pRec->A.Sb = 0;
				ok = 1;
			}
		}
	}
	THROW_PP(ok >= 0, PPERR_CANTGENACCNUMBER);
	CATCHZOK
	return ok;
}

int PPObjAccount::GetListByAccSheet(PPID accSheetID, PPIDArray & rList)
{
	rList.clear();
	int    ok = 1;
	PPAccount rec;
    for(SEnum en = EnumByIdxVal(2, accSheetID); en.Next(&rec) > 0;) {
		if(rec.Type == ACY_BAL && rec.CurID == 0 && rec.AccSheetID == accSheetID) {
			THROW_SL(rList.add(rec.ID));
		}
    }
    CATCHZOK
    return ok;
}

StrAssocArray * PPObjAccount::MakeStrAssocList(void * extraPtr/*acySelType*/)
{
	const  long acy_sel_type = reinterpret_cast<long>(extraPtr);
	SString temp_buf;
	StrAssocArray * p_list = new StrAssocArray;
	PPAccount rec;
	THROW_MEM(p_list);
	{
		Reference2Tbl::Key2 k2;
		MEMSZERO(k2);
		BExtQuery q(P_Ref, 2);
		q.selectAll().where(P_Ref->ObjType == Obj);
		k2.ObjType = Obj;
		k2.Val1 = -MAXLONG;
		for(q.initIteration(false, &k2, spGe); q.nextIteration() > 0;) {
			P_Ref->CopyBufTo(&rec);
			int    _suite = 0;
			if(!rec.CurID && (PPMaster || ObjRts.CheckAccID(rec.ID, PPR_READ))) {
				switch(acy_sel_type) {
					case ACY_SEL_AGGR:
						if(rec.Type == ACY_AGGR)
							_suite = 1;
						break;
					case ACY_SEL_REGISTER:
						if(rec.Type == ACY_REGISTER)
							_suite = 1;
						break;
					case ACY_SEL_OBAL:
						if(rec.Type == ACY_OBAL)
							_suite = 1;
						break;
					case ACY_SEL_BAL:
						if(rec.Type == ACY_BAL)
							_suite = 1;
						break;
					case ACY_SEL_ALIAS:
						if(rec.Type == ACY_ALIAS)
							_suite = 1;
						break;
					case ACY_SEL_BUDGET:
						if(rec.Type == ACY_BUDGET)
							_suite = 1;
						break;
					case ACY_SEL_PERSONAL: // @v12.7.4
						if(rec.Type == ACY_PERSONAL) {
							_suite = 1;
						}
						break;
					case ACY_SEL_PERSONAL_PREDEF: // @v12.7.9
						if(rec.Type == ACY_PERSONAL && PPObjAccount::IsPredefPersonalAcc(rec)) {
							_suite = 1;
						}
						break;
					case ACY_SEL_PERSONAL_USER: // @v12.7.9
						if(rec.Type == ACY_PERSONAL && !PPObjAccount::IsPredefPersonalAcc(rec)) {
							_suite = 1;
						}
						break;
					case ACY_SEL_BALOBAL:
						if(oneof3(rec.Type, ACY_BAL, ACY_OBAL, ACY_REGISTER))
							_suite = 1;
						break;
					case ACY_SEL_BALCUR:
						if(rec.Type == ACY_BAL && rec.Flags & ACF_CURRENCY)
							_suite = 1;
						//p_temp_dbe = & (a->Flags & ACF_CURRENCY);
						//dbq = & (*dbq && (*p_temp_dbe == ACF_CURRENCY));
						break;
					case ACY_SEL_BALOBALALIAS:
						if(oneof4(rec.Type, ACY_BAL, ACY_OBAL, ACY_REGISTER, ACY_ALIAS))
							_suite = 1;
						break;
					default:
						if(acy_sel_type >= 1000L) {
							if(rec.Type == ACY_BAL && rec.AccSheetID == (acy_sel_type - 1000L))
								_suite = 1;
							//dbq = & (*dbq && P_Tbl->Type == (long)ACY_BAL && P_Tbl->AccSheetID == (acy_sel_type - 1000L));
						}
						else
							_suite = 1;
						break;
				}
				if(_suite) {
					if(oneof3(acy_sel_type, ACY_SEL_PERSONAL, ACY_SEL_PERSONAL_USER, ACY_SEL_PERSONAL_PREDEF)) {
						temp_buf = rec.Name;
					}
					else {
						temp_buf = rec.Code;
						temp_buf.Strip().CatDiv('-', 1).Cat(rec.Name);
					}
					THROW_SL(p_list->Add(rec.ID, rec.ParentID, temp_buf));
				}
			}
		}
	}
	CATCH
		ZDELETE(p_list);
	ENDCATCH
	return p_list;
}

int PPObjAccount::Browse(void * extraPtr /*accType*/)
{
	AccountFilt flt;
	flt.Type = reinterpret_cast<long>(extraPtr);
	flt.Flags = 0;
	return PPView::Execute(PPVIEW_ACCOUNT, &flt, 1, 0);
}

class GenAccountDialog : public ObjRestrictListDialog {
	DECL_DIALOG_DATA(PPAccountPacket);
public:
	GenAccountDialog() : ObjRestrictListDialog(DLG_ACCAGGR, CTL_ACCAGGR_LIST)
	{
	}
	DECL_DIALOG_SETDTS()
	{
		RVALUEPTR(Data, pData);
		setParams(PPOBJ_ACCOUNT2, &Data.GenList);
		setCtrlData(CTL_ACCAGGR_CODE, Data.Rec.Code);
		setCtrlData(CTL_ACCAGGR_NAME, Data.Rec.Name);
		setCtrlData(CTL_ACCAGGR_NUMBER, &Data.Rec.A.Ac);
		SetupPPObjCombo(this, CTLSEL_ACCAGGR_ACCSHEET, PPOBJ_ACCSHEET, Data.Rec.AccSheetID, 0, 0);
		disableCtrl(CTLSEL_ACCAGGR_ACCSHEET, LOGIC(Data.GenList.getCount()));
		AddClusterAssoc(CTL_ACCAGGR_FLAGS, 0, ACF_SYSNUMBER);
		AddClusterAssoc(CTL_ACCAGGR_FLAGS, 1, ACF_EXCLINNERTRNOVR);
		SetClusterData(CTL_ACCAGGR_FLAGS, Data.Rec.Flags);
		disableCtrl(CTL_ACCAGGR_NUMBER, LOGIC(Data.Rec.Flags & ACF_EXCLINNERTRNOVR));
		updateList(-1);
		return 1;
	}
	DECL_DIALOG_GETDTS()
	{
		int    ok  = 1;
		uint   sel = 0;
		getCtrlData(sel = CTL_ACCAGGR_NAME, Data.Rec.Name);
		THROW_PP(*strip(Data.Rec.Name), PPERR_NAMENEEDED);
		getCtrlData(sel = CTL_ACCAGGR_CODE, Data.Rec.Code);
		strip(Data.Rec.Code);
		getCtrlData(CTL_ACCAGGR_NUMBER, &Data.Rec.A.Ac);
		THROW_PP(*Data.Rec.Code || Data.Rec.A.Ac, PPERR_ACCNUMORCODENEEDED);
		if(Data.Rec.A.Ac < MINGENACCNUMBER || Data.Rec.A.Ac > MAXGENACCNUMBER) {
			sel = CTL_ACCAGGR_NUMBER;
			THROW_PP(Data.Rec.ID == 0 && Data.Rec.A.Ac == 0, PPERR_INVGENACCNUMBER);
		}
		getCtrlData(CTLSEL_ACCAGGR_ACCSHEET, &Data.Rec.AccSheetID);
		GetClusterData(CTL_ACCAGGR_FLAGS, &Data.Rec.Flags);
		AtObj.P_Tbl->SortGenAccList(&Data.GenList);
		ASSIGN_PTR(pData, Data);
		CATCHZOKPPERRBYDLG
		return ok;
	}
private:
	DECL_HANDLE_EVENT;
	virtual void getObjName(PPID objID, long objFlags, SString &);
	virtual void getExtText(PPID objID, long objFlags, SString &);
	virtual int  editItemDialog(ObjRestrictItem *);
	virtual int  addItem(long * pPos, long * pID);
	virtual int  delItem(long pos, long id);
	
	PPObjAccount AccObj;
	PPObjAccTurn AtObj;
};

IMPL_HANDLE_EVENT(GenAccountDialog)
{
	ObjRestrictListDialog::handleEvent(event);
	if(event.isCbSelected(CTLSEL_ACCAGGR_ACCSHEET)) {
		PPID   acc_sheet_id = getCtrlLong(CTLSEL_ACCAGGR_ACCSHEET);
		if(PPMessage(mfConf|mfYesNo, PPCFM_FILLACCAGGRLIST) == cmYes) {
			PPIDArray acc_list;
			Data.GenList.freeAll();
			AccObj.GetListByAccSheet(acc_sheet_id, acc_list);
			for(uint i = 0; i < acc_list.getCount(); i++) {
				ObjRestrictItem item(acc_list.at(i), ACO_2);
				Data.GenList.insert(&item);
			}
			selectCtrl(CTL_ACCAGGR_LIST);
			disableCtrl(CTLSEL_ACCAGGR_ACCSHEET, LOGIC(Data.GenList.getCount()));
			updateList(-1);
		}
		clearEvent(event);
	}
}

int GenAccountDialog::addItem(long * pPos, long * pID)
{
	int    r = ObjRestrictListDialog::addItem(pPos, pID);
	if(r > 0 && Data.GenList.getCount())
		disableCtrl(CTLSEL_ACCAGGR_ACCSHEET, true);
	return r;
}

int GenAccountDialog::delItem(long pos, long id)
{
	int    r = ObjRestrictListDialog::delItem(pos, id);
	if(r > 0 && !Data.GenList.getCount())
		disableCtrl(CTLSEL_ACCAGGR_ACCSHEET, false);
	return r;
}

void GenAccountDialog::getObjName(PPID objID, long objFlags, SString & rBuf)
{
	rBuf.Z();
	SString temp_buf;
	PPAccount acc_rec;
	if(abs(GetAcoByGenFlags(objFlags)) == ACO_3) {
		AcctRelTbl::Rec arel_rec;
		if(AtObj.P_Tbl->AccRel.Search(objID, &arel_rec) > 0) {
			Acct acct;
			acct.ac = arel_rec.Ac;
			acct.sb = arel_rec.Sb;
			acct.ar = arel_rec.Ar;
			acct.ToStr(ACCF_DEFAULT, rBuf);
			GetAcctName(&acct, 0L, 0, temp_buf);
			rBuf.Align(10, ADJ_LEFT).Space().Cat(temp_buf);
		}
		else
			ideqvalstr(objID, rBuf);
	}
	else if(AccObj.Search(objID, &acc_rec) > 0) {
		Acct acct;
		acct.ac = acc_rec.A.Ac;
		acct.sb = acc_rec.A.Sb;
		acct.ar = 0;
		acct.ToStr(ACCF_DEFAULT, rBuf);
		rBuf.Align(8, ADJ_LEFT).Space().Cat(acc_rec.Name);
	}
	else
		ideqvalstr(objID, rBuf);
}

void GenAccountDialog::getExtText(PPID, long objFlags, SString & rBuf)
{
	rBuf.Z();
	int    aco = abs(GetAcoByGenFlags(objFlags));
	if(aco == ACO_1)
		rBuf.CatChar('g').CatChar('1');
	else if(aco == ACO_2)
		rBuf.CatChar('g').CatChar('2');
	if(objFlags & ACGF_NEGATIVE)
		rBuf.CatChar('-');
}

int GenAccountDialog::editItemDialog(ObjRestrictItem * pItem)
{
#define ACCT_GROUP 1
	int    ok = -1;
	int    valid_data = 0;
	int    aco = abs(GetAcoByGenFlags(pItem->Flags));
	PPID   acc_sheet_id = 0;
	TDialog * dlg = new TDialog(DLG_ACCAGGRI);
	if(CheckDialogPtrErr(&dlg)) {
		ushort v = 0;
		getCtrlData(CTLSEL_ACCAGGR_ACCSHEET, &acc_sheet_id);
		AcctCtrlGroup::Rec ag_rec;
		AcctCtrlGroup * p_grp = new AcctCtrlGroup(CTL_ACCAGGRI_ACC, CTL_ACCAGGRI_ART, CTLSEL_ACCAGGRI_ACCNAME, CTLSEL_ACCAGGRI_ARTNAME);
		dlg->addGroup(ACCT_GROUP, p_grp);
		if(oneof2(aco, ACO_1, ACO_2))
			ag_rec.AcctId.AcID = pItem->ObjID;
		else
			AtObj.P_Tbl->AcctRelToID(pItem->ObjID, &ag_rec.AcctId, &ag_rec.AccSheetID);
		ag_rec.AccSelParam = acc_sheet_id ? (acc_sheet_id + 1000L) : 0;
		dlg->setGroupData(ACCT_GROUP, &ag_rec);
		if(pItem->ObjID) {
			dlg->disableCtrls(1, CTL_ACCAGGRI_ACC, CTLSEL_ACCAGGRI_ACCNAME, CTL_ACCAGGRI_ART, CTLSEL_ACCAGGRI_ARTNAME, 0);
			if(aco == ACO_3)
				dlg->disableCtrl(CTL_ACCAGGRI_ACCGRP, true);
		}
		v = 0;
		if(aco == ACO_1)
			v = 1;
		else if(aco == ACO_2)
			v = 2;
		else //if(aco == ACO_3)
			v = 0;
		dlg->setCtrlData(CTL_ACCAGGRI_ACCGRP, &v);
		v = 0;
		SETFLAG(v, 0x01, pItem->Flags & ACGF_NEGATIVE);
		dlg->setCtrlData(CTL_ACCAGGRI_FLAGS, &v);
		while(!valid_data && ExecView(dlg) == cmOK) {
			dlg->getGroupData(ACCT_GROUP, &ag_rec);
			pItem->ObjID = ag_rec.AcctId.AcID;
			pItem->Flags = 0;
			dlg->getCtrlData(CTL_ACCAGGRI_FLAGS, &v);
			SETFLAG(pItem->Flags, ACGF_NEGATIVE, v & 0x01);
			dlg->getCtrlData(CTL_ACCAGGRI_ACCGRP, &(v = 0));
			if(v == 0) {
				aco = ACO_3;
				AtObj.P_Tbl->AcctIDToRel(&ag_rec.AcctId, &pItem->ObjID);
			}
			else if(v == 1) {
				aco = ACO_1;
				pItem->ObjID = ag_rec.AcctId.AcID;
				pItem->Flags |= ACGF_ACO1GRP;
			}
			else if(v == 2) {
				aco = ACO_2;
				pItem->ObjID  = ag_rec.AcctId.AcID;
				pItem->Flags |= ACGF_ACO2GRP;
			}
			if(pItem->ObjID != 0)
				ok = valid_data = 1;
		}
		delete dlg;
	}
	else
		ok = 0;
	return ok;

#undef ACCT_GROUP
}
//
//
//
class AccountDialog : public PPListDialog {
	DECL_DIALOG_DATA(PPAccountPacket);
public:
	AccountDialog(uint dlgID) : PPListDialog(dlgID, CTL_ACCOUNT_CURLIST)
	{
		updateList(-1);
	}
	DECL_DIALOG_SETDTS()
	{
		ushort v = 0;
		bool   is_cur_acc = false;
		RVALUEPTR(Data, pData);
		setCtrlLong(CTL_ACCOUNT_ID, Data.Rec.ID); // @v12.7.4
		setCtrlData(CTL_ACCOUNT_CODE,      Data.Rec.Code);
		setCtrlData(CTL_ACCOUNT_NUMBER,    &Data.Rec.A.Ac);
		setCtrlData(CTL_ACCOUNT_SUBNUMBER, &Data.Rec.A.Sb);
		setCtrlData(CTL_ACCOUNT_NAME,      &Data.Rec.Name);
		setCtrlData(CTL_ACCOUNT_OVERDRAFT, &Data.Rec.Overdraft);
		setCtrlData(CTL_ACCOUNT_LIMIT,     &Data.Rec.Limit);
		if(Data.Rec.Type == ACY_PERSONAL) {
			AddClusterAssoc(CTL_ACCOUNT_TYPE, 0, ACCK_PA_CASH);
			AddClusterAssoc(CTL_ACCOUNT_TYPE, 1, ACCK_PA_BANKCCARD);
			AddClusterAssoc(CTL_ACCOUNT_TYPE, 2, ACCK_PA_BANKCHEQ);
			AddClusterAssoc(CTL_ACCOUNT_TYPE, 3, ACCK_PA_DEBT);
			AddClusterAssoc(CTL_ACCOUNT_TYPE, 4, ACCK_PA_CREDIT);
			AddClusterAssoc(CTL_ACCOUNT_TYPE, 5, ACCK_PA_INVESTMENT);
			AddClusterAssoc(CTL_ACCOUNT_TYPE, 6, ACCK_PA_ISVCACC);
			SetClusterData(CTL_ACCOUNT_TYPE, Data.Rec.Kind);
		}
		else {
			AddClusterAssoc(CTL_ACCOUNT_TYPE, 0, ACCK_ACTIVE);
			AddClusterAssoc(CTL_ACCOUNT_TYPE, 1, ACCK_PASSIVE);
			AddClusterAssoc(CTL_ACCOUNT_TYPE, 2, ACCK_AP);
			SetClusterData(CTL_ACCOUNT_TYPE, Data.Rec.Kind);
		}
		SetupPPObjCombo(this, CTLSEL_ACCOUNT_ACCSHEET, PPOBJ_ACCSHEET, Data.Rec.AccSheetID, OLW_CANINSERT, 0);
		if(Data.Rec.ID && !PPMaster) {
			disableCtrls(1, CTL_ACCOUNT_NUMBER, CTL_ACCOUNT_SUBNUMBER, 0);
			if(Data.Rec.AccSheetID)
				disableCtrl(CTLSEL_ACCOUNT_ACCSHEET, true);
		}
		setCtrlUInt16(CTL_ACCOUNT_FLAGS, BIN(Data.Rec.Flags & ACF_CURRENCY));
		setCtrlUInt16(CTL_ACCOUNT_OUTBAL, BIN(Data.Rec.Type == ACY_OBAL));
		disableCtrl(CTL_ACCOUNT_OUTBAL, true);
		updateList(-1);
		is_cur_acc = LOGIC(Data.Rec.Flags & ACF_CURRENCY);
		disableCtrls(!is_cur_acc, CTL_ACCOUNT_CURLIST, 0);
		enableCommand(cmaInsert, is_cur_acc);
		enableCommand(cmaDelete, is_cur_acc);
		if(getCtrlView(CTL_ACCOUNT_AUTONUMBER)) {
			v = BIN(Data.Rec.Flags & ACF_SYSNUMBER);
			setCtrlUInt16(CTL_ACCOUNT_AUTONUMBER, v);
			disableCtrls(v, CTL_ACCOUNT_NUMBER, CTL_ACCOUNT_SUBNUMBER, 0);
		}
		if(AtObj.VerifyChangingAccsheetOfAccount(Data.Rec.ID)) {
			disableCtrl(CTLSEL_ACCOUNT_ACCSHEET, false);
			setStaticText(CTL_ACCOUNT_ST_ACSMSG, 0);
		}
		else if(DS.CheckExtFlag(ECF_AVERAGE) && PPMaster) {
			SString msg_buf;
			PPLoadText(PPTXT_ACC_ACSUSED, msg_buf);
			setStaticText(CTL_ACCOUNT_ST_ACSMSG, msg_buf);
		}
		else
			disableCtrl(CTLSEL_ACCOUNT_ACCSHEET, true);
		if(Data.Rec.Type == ACY_BUDGET)
			SetupPPObjCombo(this, CTLSEL_ACCOUNT_PARENT,  PPOBJ_ACCOUNT2, Data.Rec.ParentID, OLW_CANSELUPLEVEL, reinterpret_cast<void *>(ACY_SEL_BUDGET));
		else if(Data.Rec.Type == ACY_PERSONAL) // @v12.7.4
			SetupPPObjCombo(this, CTLSEL_ACCOUNT_PARENT,  PPOBJ_ACCOUNT2, Data.Rec.ParentID, OLW_CANSELUPLEVEL, reinterpret_cast<void *>(ACY_SEL_PERSONAL));
		return 1;
	}
	DECL_DIALOG_GETDTS()
	{
		ushort v;
		getCtrlData(CTL_ACCOUNT_CODE,      Data.Rec.Code);
		getCtrlData(CTL_ACCOUNT_NUMBER,    &Data.Rec.A.Ac);
		getCtrlData(CTL_ACCOUNT_SUBNUMBER, &Data.Rec.A.Sb);
		getCtrlData(CTL_ACCOUNT_NAME,      &Data.Rec.Name);
		getCtrlData(CTL_ACCOUNT_OVERDRAFT, &Data.Rec.Overdraft);
		getCtrlData(CTL_ACCOUNT_LIMIT,     &Data.Rec.Limit);
		GetClusterData(CTL_ACCOUNT_TYPE, &Data.Rec.Kind);
		getCtrlData(CTLSEL_ACCOUNT_ACCSHEET, &Data.Rec.AccSheetID);
		v = getCtrlUInt16(CTL_ACCOUNT_FLAGS);
		SETFLAG(Data.Rec.Flags, ACF_CURRENCY, v & 1);
		v = getCtrlUInt16(CTL_ACCOUNT_AUTONUMBER);
		SETFLAG(Data.Rec.Flags, ACF_SYSNUMBER, v & 1);
		if(oneof2(Data.Rec.Type, ACY_BUDGET, ACY_PERSONAL)) { // @v12.7.8 ACY_PERSONAL
			getCtrlData(CTLSEL_ACCOUNT_PARENT,  &Data.Rec.ParentID);
		}
		if(validate()) {
			ASSIGN_PTR(pData, Data);
			return 1;
		}
		else
			return 0;
	}
private:
	DECL_HANDLE_EVENT;
	virtual int  setupList();
	virtual int  addItem(long * pos, long * id);
	virtual int  delItem(long pos, long id);
	int    validate();

	PPObjAccTurn AtObj;
};

int AccountDialog::validate()
{
	int    r = 1;
	int    err = 1;
	uint   sel = 0;
	PPObjAccount accobj;
	if(*strip(Data.Rec.Name) == 0) {
		PPSetError(PPERR_NAMENEEDED);
		sel = CTL_ACCOUNT_NAME;
	}
	else if(Data.Rec.A.Ac == 0/*&& !(Data.Rec.Flags & ACF_SYSNUMBER)*/) {
		PPSetError(PPERR_ACC1NEEDED);
		sel = CTL_ACCOUNT_NUMBER;
	}
	else if(Data.Rec.Limit < 0) {
		PPSetError(PPERR_NEGACCLIMIT);
		sel = CTL_ACCOUNT_LIMIT;
	}
	else
		err = 0;
	if(!err && Data.Rec.A.Sb) {
		r = accobj.SearchNum(Data.Rec.A.Ac, 0, 0);
		if(r < 0) {
			char   msg[48];
			PPSetError(PPERR_BALNOTEXISTS, itoa(Data.Rec.A.Ac, msg, 10));
			sel = CTL_ACCOUNT_NUMBER;
			err = 1;
		}
		else
			err = r ? 0 : 1;
	}
	if(!err && Data.Rec.ID == 0) {
		r = accobj.SearchNum(Data.Rec.A.Ac, Data.Rec.A.Sb, 0);
		if(r > 0) {
			PPSetError(PPERR_DUPACCOUNTNUM);
			sel = CTL_ACCOUNT_NUMBER;
			err = 1;
		}
		else
			err = r ? 0 : 1;
	}
	if(!err) {
		err = BIN(PPObjAccount::CheckRecursion(Data.Rec.ID, Data.Rec.ParentID) == 0);
	}
	if(err)
		PPErrorByDialog(this, sel);
	return !err;
}

IMPL_HANDLE_EVENT(AccountDialog)
{
	PPListDialog::handleEvent(event);
	if(event.isClusterClk(CTL_ACCOUNT_FLAGS)) {
		ushort v = getCtrlUInt16(CTL_ACCOUNT_FLAGS);
		bool   is_cur_acc = LOGIC(v & 1);
		if(!is_cur_acc) {
			for(uint i = 0; i < Data.CurList.getCount(); i++) {
				if(!AtObj.VerifyRevokingCurFromAccount(Data.Rec.ID, Data.CurList.at(i))) {
					PPError();
					is_cur_acc = true;
					setCtrlUInt16(CTL_ACCOUNT_FLAGS, 1);
					break;
				}
			}
		}
		disableCtrls(!is_cur_acc, CTL_ACCOUNT_CURLIST, 0);
		enableCommand(cmaInsert, is_cur_acc);
		enableCommand(cmaDelete, is_cur_acc);
		updateList(-1);
		clearEvent(event);
	}
	else if(event.isClusterClk(CTL_ACCOUNT_AUTONUMBER)) {
		ushort v = getCtrlUInt16(CTL_ACCOUNT_AUTONUMBER);
		SETFLAG(Data.Rec.Flags, ACF_SYSNUMBER, v & 1);
		if(v) {
			getCtrlData(CTL_ACCOUNT_NUMBER, &Data.Rec.A.Ac);
			getCtrlData(CTL_ACCOUNT_SUBNUMBER, &Data.Rec.A.Sb);
			if(Data.Rec.A.Ac == 0) {
				PPObjAccount acc_obj;
				if(acc_obj.GenerateNumber(&Data.Rec)) {
					setCtrlData(CTL_ACCOUNT_NUMBER, &Data.Rec.A.Ac);
					Data.Rec.A.Sb = 0;
					setCtrlData(CTL_ACCOUNT_SUBNUMBER, &Data.Rec.A.Sb);
				}
				else
					PPError();
			}
		}
		disableCtrls(v, CTL_ACCOUNT_NUMBER, CTL_ACCOUNT_SUBNUMBER, 0);
		clearEvent(event);
	}
}

int AccountDialog::setupList()
{
	for(uint i = 0; i < Data.CurList.getCount(); i++) {
		char   str[48];
		PPCurrency cur_rec;
		const  PPID  cur_id = Data.CurList.at(i);
		if(SearchObject(PPOBJ_CURRENCY, cur_id, &cur_rec) > 0) {
			if(*strip(cur_rec.Symb))
				STRNSCPY(str, cur_rec.Symb);
			else
				STRNSCPY(str, cur_rec.Name);
		}
		else {
			ltoa(cur_id, str, 10);
		}
		if(!addStringToList(cur_id, str))
			return 0;
	}
	return 1;
}

int AccountDialog::addItem(long *, long * pID)
{
	PPID   cur_id = 0;
	PPObjCurrency cur_obj;
	const  PPIDArray exclude_list(Data.CurList);
	const  int r = cur_obj.Select(1, 0, &exclude_list, &cur_id);
	if(r > 0) {
		*pID = cur_id;
		Data.CurList.insert(&cur_id);
		return 1;
	}
	else
		return r ? -1 : 0;
}

int AccountDialog::delItem(long, long id)
{
	int    ok = -1;
	uint   p;
	if(Data.CurList.lsearch(id, &p)) {
		if(AtObj.VerifyRevokingCurFromAccount(Data.Rec.ID, id)) {
			Data.CurList.atFree(p);
			ok = 1;
		}
		else
			ok = PPErrorZ();
	}
	return ok;
}

/*static*/int PPObjAccount::CheckRecursion(PPID id, PPID parentID)
{
	int    ok = 1;
	if(id) {
		PPObjAccount obj;
		do {
			 if(parentID) {
				PPAccount rec;
				THROW_PP(id != parentID, PPERR_RECURSIONFOUND);
				parentID = (obj.Search(parentID, &rec) > 0) ? rec.ParentID : 0;
			 }
		 } while(parentID);
	}
	CATCHZOK
	return ok;
}

int PPObjAccount::Edit(PPID * pID, void * extraPtr /*accType*/)
{
	const  int extra_acc_type = reinterpret_cast<int>(extraPtr);
	int    ok = -1;
	int    valid_data = 0;
	bool   is_new = false;
	int    acc_type = ACY_BAL;
	AccountDialog    * p_bal_dlg = 0;
	GenAccountDialog * p_gen_dlg = 0;
	PPAccountPacket acc_pack;
	THROW(CheckRightsModByID(pID));
	THROW(EditPrereq(pID, 0, &is_new));
	if(!is_new) {
		THROW(GetPacket(*pID, &acc_pack) > 0);
		acc_type = acc_pack.Rec.Type;
	}
	else {
		if(extra_acc_type <= 0) {
			int    r;
			uint   v = BIN(acc_type == ACY_AGGR);
			THROW(r = SelectorDialog(DLG_SELACTYP, CTL_SELACTYP_TYP, &v));
			acc_type = -1;
			if(r > 0)
				switch(v) {
					case 0: acc_pack.Rec.Type = acc_type = ACY_BAL;      break;
					case 1: acc_pack.Rec.Type = acc_type = ACY_OBAL;     break;
					case 2: acc_pack.Rec.Type = acc_type = ACY_REGISTER; break;
					case 3: acc_pack.Rec.Type = acc_type = ACY_AGGR;     break;
					// @v12.7.5 case 4: acc_pack.Rec.Type = acc_type = ACY_ALIAS;    break;
					// @v12.7.5 case 5: acc_pack.Rec.Type = acc_type = ACY_BUDGET;   break;
					case 4: acc_pack.Rec.Type = acc_type = ACY_PERSONAL; break; // @v12.7.5
				}
		}
		else {
			acc_pack.Rec.Type = acc_type = extra_acc_type;
		}
		if(oneof3(acc_pack.Rec.Type, ACY_REGISTER, ACY_BUDGET, ACY_PERSONAL)) { // @v12.7.4 ACY_PERSONAL
			acc_pack.Rec.Flags |= ACF_SYSNUMBER;
			THROW(GenerateNumber(&acc_pack.Rec));
		}
	}
	if(oneof6(acc_type, ACY_BAL, ACY_OBAL, ACY_REGISTER, ACY_ALIAS, ACY_BUDGET, ACY_PERSONAL)) { // @v12.7.4 ACY_PERSONAL
		SString dlg_title;
		uint   dlg_id = 0;
		switch(acc_type) {
			case ACY_BAL: dlg_id = DLG_ACCOUNT; break;
			case ACY_ALIAS: dlg_id = DLG_ACCALIAS; break;
			case ACY_BUDGET: dlg_id = DLG_ACCBUDGET; break;
			case ACY_PERSONAL: dlg_id = DLG_PERSONALACCOUNT; break; // @v12.7.4
			default: dlg_id = DLG_ACCREGISTER; break;
		}
		p_bal_dlg = new AccountDialog(dlg_id);
		THROW(CheckDialogPtr(&p_bal_dlg));
		THROW(EditPrereq(pID, p_bal_dlg, 0));
		PPGetSubStr(PPTXT_ACCTITLES, acc_type, dlg_title);
		p_bal_dlg->setTitle(dlg_title);
		p_bal_dlg->setDTS(&acc_pack);
		while(!valid_data && ExecView(p_bal_dlg) == cmOK) {
			int16  ac = acc_pack.Rec.A.Ac;
			int16  sb = acc_pack.Rec.A.Sb;
			valid_data = p_bal_dlg->getDTS(&acc_pack);
			if(valid_data) {
				int    num_changed = 0;
				if(*pID)
					num_changed = (ac != acc_pack.Rec.A.Ac || sb != acc_pack.Rec.A.Sb);
				if(num_changed) {
					SExchange(&acc_pack.Rec.A.Ac, &ac);
					SExchange(&acc_pack.Rec.A.Sb, &sb);
				}
				THROW(PutPacket(pID, &acc_pack, 1));
				if(num_changed) {
					PPObjAccTurn atobj;
					THROW(atobj.P_Tbl->UpdateAccNum(*pID, ac, sb, 1));
				}
				Dirty(*pID);
				ok = 1;
			}
		}
	}
	else if(acc_type == ACY_AGGR) {
		p_gen_dlg = new GenAccountDialog();
		THROW(CheckDialogPtr(&p_gen_dlg));
		THROW(EditPrereq(pID, p_gen_dlg, 0));
		p_gen_dlg->setDTS(&acc_pack);
		while(!valid_data && ExecView(p_gen_dlg) == cmOK) {
			if((valid_data = p_gen_dlg->getDTS(&acc_pack)) != 0) {
				THROW(PutPacket(pID, &acc_pack, 1));
				Dirty(*pID);
				ok = 1;
			}
		}
	}
	CATCHZOKPPERR
	delete p_bal_dlg;
	delete p_gen_dlg;
	return (ok > 0) ? cmOK : ((ok < 0) ? cmCancel : 0);
}

int PPObjAccount::HandleMsg(int msg, PPID _obj, PPID _id, void * extraPtr)
{
	PPAccount rec;
	if(msg == DBMSG_OBJDELETE) {
		if(_obj == PPOBJ_ACCSHEET) {
			SEnum en = EnumByIdxVal(2, _id); 
			if(en.Next(&rec) > 0)
				return RetRefsExistsErr(Obj, rec.ID);
		}
		else if(_obj == PPOBJ_CURRENCY) {
			for(SEnum en = Enum(0); en.Next(&rec) > 0;) {
				if(rec.CurID == _id) {
					return RetRefsExistsErr(Obj, rec.ID);
				}
			}
		}
	}
	return DBRPL_OK;
}

IMPL_DESTROY_OBJ_PACK(PPObjAccount, PPAccountPacket);

int PPObjAccount::SerializePacket(int dir, PPAccountPacket * pPack, SBuffer & rBuf, SSerializeContext * pSCtx)
{
	int    ok = 1;
	THROW_SL(P_Ref->SerializeRecord(dir, &pPack->Rec, rBuf, pSCtx));
	THROW_SL(pSCtx->Serialize(dir, &pPack->CurList, rBuf));
	THROW_SL(pSCtx->Serialize(dir, &pPack->GenList, rBuf));
	CATCHZOK
	return ok;
}

int PPObjAccount::Write(PPObjPack * p, PPID * pID, void * stream, ObjTransmContext * pCtx) // @srlz
{
	int    ok = 1;
	PPAccountPacket * p_pack = 0;
	THROW(p && p->Data);
	p_pack = static_cast<PPAccountPacket *>(p->Data);
	if(stream == 0) {
		if(*pID == 0) {
			PPAccount same_rec;
			const  int16 org_ac = p_pack->Rec.A.Ac;
			const  int16 org_sb = p_pack->Rec.A.Sb;
			int    r = SearchNum(p_pack->Rec.A.Ac, p_pack->Rec.A.Sb, p_pack->Rec.CurID, &same_rec);
			if(r > 0) {
				*pID = same_rec.ID;
			}
			else {
				if(r > 0) { // Счет в разделе найден, но с ним ассоциирована иная таблица статей: придется присвоить счету другой номер.
					for(int i = 1; i < 100; i++) {
						if(SearchNum(p_pack->Rec.A.Ac, i, 0L/*@curID*/) < 0) {
							p_pack->Rec.A.Sb = i;
							break;
						}
					}
					{
						// PPTXT_LOG_ACCEPTACCSAMENO      "Акцептируемый счет @zstr найден по номеру, но имеет иную таблицу статей - номер изменен на @zstr"
						SString msg_buf;
						PPFormatT(PPTXT_LOG_ACCEPTACCSAMENO, &msg_buf, (int)org_ac, (int)org_sb, (int)p_pack->Rec.A.Ac, (int)p_pack->Rec.A.Sb);
						pCtx->Output(msg_buf);
					}

				}
				p_pack->Rec.ID   = 0;
				p_pack->Rec.Type = ACY_BAL;
				if(!PutPacket(pID, p_pack, 1)) {
					pCtx->OutputAcceptErrMsg(PPTXT_ERRACCEPTACCOUNT, p_pack->Rec.ID, p_pack->Rec.Code);
					ok = -1;
				}
			}
		}
		else if(!PutPacket(pID, p_pack, 1)) {
			pCtx->OutputAcceptErrMsg(PPTXT_ERRACCEPTACCOUNT, p_pack->Rec.ID, p_pack->Rec.Code);
			ok = -1;
		}
	}
	else {
		SBuffer buffer;
		THROW(SerializePacket(+1, p_pack, buffer, &pCtx->SCtx));
		THROW_SL(buffer.WriteToFile(static_cast<FILE *>(stream), 0, 0))
	}
	CATCHZOK
	return ok;
}

int PPObjAccount::Read(PPObjPack * p, PPID id, void * stream, ObjTransmContext * pCtx)
	{ return Implement_ObjReadPacket<PPObjAccount, PPAccountPacket>(this, p, id, stream, pCtx); }

int PPObjAccount::ProcessObjRefs(PPObjPack * p, PPObjIDArray * ary, int replace, ObjTransmContext * pCtx)
{
	int    ok = 1;
	if(p && p->Data) {
		uint i;
		PPAccountPacket * p_pack = static_cast<PPAccountPacket *>(p->Data);
		for(i = 0; i < p_pack->CurList.getCount(); i++) {
			PPID & r_cur_id = p_pack->CurList.at(i);
			THROW(ProcessObjRefInArray(PPOBJ_CURRENCY, &r_cur_id, ary, replace));
		}
		for(i = 0; i < p_pack->GenList.getCount(); i++) {
			ObjRestrictItem & r_item = p_pack->GenList.at(i);
			THROW(ProcessObjRefInArray(PPOBJ_ACCOUNT2, &r_item.ObjID, ary, replace));
		}
		THROW(ProcessObjRefInArray(PPOBJ_ACCSHEET, &p_pack->Rec.AccSheetID, ary, replace));
	}
	else
		ok = -1;
	CATCHZOK
	return ok;
}
//
//
//
class AccountCache : public ObjCache {
public:
	AccountCache() : ObjCache(PPOBJ_ACCOUNT2, sizeof(Data))
	{
	}
	int    FetchNum(int ac, int sb, PPID curID, PPAccount * pRec);
private:
	virtual int  FetchEntry(PPID id, ObjCacheEntry * pEntry, void * /*extraData*/);
	virtual void EntryToData(const ObjCacheEntry * pEntry, void * pDataRec) const;
public:
	struct Data : public ObjCacheEntry {
		int16  Ac;
		int16  Sb;
		long   CurID;
		long   AccSheetID;
		LDATE  OpenDate;
		int16  Type;
		int16  Kind;
		long   Flags;
		double Limit;
		double Overdraft;
	};
};

IMPL_CMPFUNC(AccCacheNum, i1, i2) { RET_CMPCASCADE3(static_cast<const AccountCache::Data *>(i1), static_cast<const AccountCache::Data *>(i2), Ac, Sb, CurID); }

int AccountCache::FetchNum(int ac, int sb, PPID curID, PPAccount * pRec)
{
	int    ok = -1;
	AccountCache::Data key;
	key.Ac = ac;
	key.Sb = sb;
	key.CurID = curID;
	if(GetBySrchFunc(&key, PTR_CMPFUNC(AccCacheNum), pRec) > 0) {
		ok = 1;
	}
	else {
		PPObjAccount acc_obj;
		PPAccount acc_rec;
		ok = acc_obj.SearchNum(ac, sb, curID, &acc_rec);
		if(ok > 0) {
			//
			// Если запись в БД найдена, то добавляем ее в кэш и уже из кэша
			// получаем результат для вызывающей функции.
			// Это несколько замедляет первое обращение, но зато в дальнейшем
			// эта запись будет в кэше и в следующий раз мы ее получим очень быстро.
			//
			ok = Get(acc_rec.ID, pRec);
		}
	}
	return ok;
}

int AccountCache::FetchEntry(PPID id, ObjCacheEntry * pEntry, void * /*extraData*/)
{
	int    ok = 1;
	Data * p_cache_rec = static_cast<Data *>(pEntry);
	PPObjAccount acc_obj;
	PPAccount rec;
	if(acc_obj.Search(id, &rec) > 0) {
#define CPYFLD(Fld) p_cache_rec->Fld=rec.Fld
		CPYFLD(CurID);
		CPYFLD(AccSheetID);
		CPYFLD(OpenDate);
		CPYFLD(Type);
		CPYFLD(Kind);
		CPYFLD(Flags);
		CPYFLD(Limit);
		CPYFLD(Overdraft);
#undef CPYFLD
		p_cache_rec->Ac = rec.A.Ac;
		p_cache_rec->Sb = rec.A.Sb;
		PPStringSetSCD ss;
		ss.add(rec.Code);
		ss.add(rec.Name);
		PutName(ss.getBuf(), p_cache_rec);
	}
	else
		ok = -1;
	return ok;
}

void AccountCache::EntryToData(const ObjCacheEntry * pEntry, void * pDataRec) const
{
	PPAccount * p_data_rec = static_cast<PPAccount *>(pDataRec);
	const Data * p_cache_rec = static_cast<const Data *>(pEntry);
#define CPYFLD(Fld) p_data_rec->Fld=p_cache_rec->Fld
	CPYFLD(ID);
	CPYFLD(CurID);
	CPYFLD(AccSheetID);
	CPYFLD(OpenDate);
	CPYFLD(Type);
	CPYFLD(Kind);
	CPYFLD(Flags);
	CPYFLD(Limit);
	CPYFLD(Overdraft);
#undef CPYFLD
	p_data_rec->A.Ac = p_cache_rec->Ac;
	p_data_rec->A.Sb = p_cache_rec->Sb;
	char   temp_buf[2048];
	GetName(pEntry, temp_buf, sizeof(temp_buf));
	PPStringSetSCD ss;
	ss.setBuf(temp_buf, sstrlen(temp_buf)+1);
	uint   p = 0;
	ss.get(&p, p_data_rec->Code, sizeof(p_data_rec->Code));
	ss.get(&p, p_data_rec->Name, sizeof(p_data_rec->Name));
}

IMPL_OBJ_FETCH(PPObjAccount, PPAccount, AccountCache);
IMPL_OBJ_DIRTY(PPObjAccount, AccountCache);

int PPObjAccount::FetchNum(int ac, int sb, PPID curID, PPAccount * pRec)
{
	AccountCache * p_cache = GetDbLocalCachePtr <AccountCache> (Obj);
	return p_cache ? p_cache->FetchNum(ac, sb, curID, pRec) : SearchNum(ac, sb, curID, pRec);
}

int PPObjAccount::GetChildList_(PPID parentID, StrAssocArray * pChildList)
{
	int    ok = -1;
	StrAssocArray * p_list = MakeStrAssocList(reinterpret_cast<void *>(ACY_SEL_BUDGET));
	if(p_list) {
		for(uint i = 0; i < p_list->getCount(); i++) {
			StrAssocArray::Item item = p_list->Get(i);
			if(IsChildOf(item.Id, parentID) > 0) {
				CALLPTRMEMB(pChildList, Add(item.Id, item.ParentId, item.Txt));
				ok = 1;
			}
		}
	}
	ZDELETE(p_list);
	return ok;
}

int PPObjAccount::GetParentList_(PPID acctID, StrAssocArray * pParentList)
{
	int    ok = -1;
	StrAssocArray * p_list = MakeStrAssocList(reinterpret_cast<void *>(ACY_SEL_BUDGET));
	if(p_list) {
		for(uint i = 0; i < p_list->getCount(); i++) {
			StrAssocArray::Item item = p_list->Get(i);
			if(IsChildOf(acctID, item.Id) > 0) {
				CALLPTRMEMB(pParentList, Add(item.Id, item.ParentId, item.Txt));
				ok = 1;
			}
		}
	}
	ZDELETE(p_list);
	return ok;
}

int PPObjAccount::IsChildOf(PPID acctID, PPID parentID)
{
	int    ok = -1;
	PPAccount rec;
	rec.ID = acctID;
	while(ok < 0 && rec.ID && Search(rec.ID, &rec) > 0 && rec.ParentID) {
		if(rec.ParentID == parentID)
			ok = 1;
		else
			rec.ID = rec.ParentID;
	}
	return ok;
}

int PPObjAccount::GetChildList(PPID accID, bool recursive, PPIDArray & rIdList) // @v12.8.0
{
	rIdList.Z();
	int    ok = -1;
	if(accID) {
		PPAccount rec;
		PPIDArray local_list;
		for(SEnum en = P_Ref->Enum(Obj, 0); en.Next(&rec) > 0;) {
			if(rec.ParentID == accID) {
				local_list.add(rec.ID);
			}
		}
		if(local_list.getCount()) {
			if(recursive) {
				for(uint i = 0; i < local_list.getCount(); i++) {
					const  PPID local_id = local_list.get(i);
					THROW(GetChildList(local_id, recursive, rIdList));
				}
			}
			rIdList.add(&local_list);
		}
	}
	CATCHZOK
	return ok;
}
