// V_TODO.CPP
// Copyright (c) A.Sobolev 2005, 2006, 2007, 2008, 2009, 2010, 2011, 2012, 2013, 2015, 2016, 2017, 2018, 2019, 2020, 2021, 2022, 2024, 2025, 2026
// @codepage UTF-8
//
#include <pp.h>
#pragma hdrstop
//
// VCalendar
//
static const SIntToSymbTabEntry ICalTokenList[] = {
	{ VCalendar::tokCALSCALE,        "CALSCALE" },
	{ VCalendar::tokMETHOD,       	 "METHOD" },
	{ VCalendar::tokPRODID,       	 "PRODID" },
	{ VCalendar::tokVERSION,      	 "VERSION" },
	{ VCalendar::tokATTACH,          "ATTACH" },
	{ VCalendar::tokCATEGORIES,      "CATEGORIES" },
	{ VCalendar::tokCLASS,           "CLASS" },
	{ VCalendar::tokCOMMENT,         "COMMENT" },
	{ VCalendar::tokDESCRIPTION,     "DESCRIPTION" },
	{ VCalendar::tokGEO,             "GEO" },
	{ VCalendar::tokLOCATION,        "LOCATION" },
	{ VCalendar::tokPERCENTCOMPLETE, "PERCENT-COMPLETE" },
	{ VCalendar::tokPRIORITY,        "PRIORITY" },
	{ VCalendar::tokRESOURCES,       "RESOURCES" },
	{ VCalendar::tokSTATUS,          "STATUS" },
	{ VCalendar::tokSUMMARY,         "SUMMARY" },
	{ VCalendar::tokCOMPLETED,       "COMPLETED" },
	{ VCalendar::tokDTEND,           "DTEND" },
	{ VCalendar::tokDUE,             "DUE" },
	{ VCalendar::tokDTSTART,         "DTSTART" },
	{ VCalendar::tokDURATION,        "DURATION" },
	{ VCalendar::tokFREEBUSY,        "FREEBUSY" },
	{ VCalendar::tokTRANSP,          "TRANSP" },
	{ VCalendar::tokTZID,            "TZID" },
	{ VCalendar::tokTZNAME,          "TZNAME" },
	{ VCalendar::tokTZOFFSETFROM,    "TZOFFSETFROM" },
	{ VCalendar::tokTZOFFSETTO,      "TZOFFSETTO" },
	{ VCalendar::tokTZURL,           "TZURL" },
	{ VCalendar::tokATTENDEE,        "ATTENDEE" },
	{ VCalendar::tokCONTACT,         "CONTACT" },
	{ VCalendar::tokORGANIZER,       "ORGANIZER" },
	{ VCalendar::tokRECURRENCEID,    "RECURRENCE-ID" },
	{ VCalendar::tokRELATEDTO,       "RELATED-TO" },
	{ VCalendar::tokURL,             "URL" },
	{ VCalendar::tokUID,             "UID" },
	{ VCalendar::tokDTSTAMP,         "DTSTAMP" },
	{ VCalendar::tokLASTMODIFIED,    "LAST-MODIFIED" },
	{ VCalendar::tokSEQUENCE,        "SEQUENCE" },
	{ VCalendar::tokDCREATED,        "DCREATED" },
	{ VCalendar::tokNEEDSACTION,     "NEEDS-ACTION" },
	{ VCalendar::tokINPROCESS,       "IN-PROCESS" },
	{ VCalendar::tokCANCELLED,       "CANCELLED" },
	{ VCalendar::tokTENTATIVE,       "TENTATIVE" },
	{ VCalendar::tokCONFIRMED,       "CONFIRMED" },
	{ VCalendar::tokDRAFT,           "DRAFT" },
	{ VCalendar::tokFINAL,           "FINAL" },
	{ VCalendar::tokCHAIR,           "CHAIR" },
	{ VCalendar::tokREQPARTICIPANT,  "REQ-PARTICIPANT" },
	{ VCalendar::tokOPTPARTICIPANT,  "OPT-PARTICIPANT" },
	{ VCalendar::tokNONPARTICIPANT,  "NON-PARTICIPANT" },
	{ VCalendar::tokCREATED,         "CREATED" },
	{ VCalendar::tokXPAPYRUSID,      "X-PAPYRUS-ID" },
	{ VCalendar::tokXPAPYRUSCODE,    "X-PAPYRUS-CODE" },
	{ VCalendar::tokBEGIN,           "BEGIN" },
	{ VCalendar::tokEND,             "END" },
	{ VCalendar::tokVCALENDAR,       "VCALENDAR" },
	{ VCalendar::tokVEVENT,          "VEVENT" },
	{ VCalendar::tokVTODO,           "VTODO" },
	{ VCalendar::tokVJOURNAL,        "VJOURNAL" },
	{ VCalendar::tokVFREEBUSY,       "VFREEBUSY" }, 
	{ VCalendar::tokVTIMEZONE,       "VTIMEZONE" },
	{ VCalendar::tokVALARM,          "VALARM" },
	{ VCalendar::tokSTANDARD,        "STANDARD" },
	{ VCalendar::tokDAYLIGHT,        "DAYLIGHT" },  
	{ VCalendar::tokRSVP,            "RSVP" },
	{ VCalendar::tokMEMBER,          "MEMBER" },
	{ VCalendar::tokROLE,            "ROLE" },
	{ VCalendar::tokPARTSTAT,        "PARTSTAT" },
	{ VCalendar::tokCN,              "CN" },
	{ VCalendar::tokDELEGATEDFROM,   "DELEGATED-FROM" },
	{ VCalendar::tokDELEGATEDTO,     "DELEGATED-TO" },
	{ VCalendar::tokDIR,             "DIR" },
	{ VCalendar::tokCUTTYP,          "CUTYPE" },
	{ VCalendar::tokSENTBY,          "SENT-BY" },
	{ VCalendar::tokLANGUAGE,        "LANGUAGE" },
	{ VCalendar::tokXRUINN,          "X-RU-INN" },
	{ VCalendar::tokXRUKPP,          "X-RU-KPP" },
	{ VCalendar::tokXPHONE,          "X-PHONE" }
};

/*static*/int VCalendar::GetToken(const char * pText)
{
	return SIntToSymbTab_GetId(ICalTokenList, SIZEOFARRAY(ICalTokenList), pText);
}

/*static*/int VCalendar::WriteComponentProlog(int tok, const char * pProduct, const SVerT * pVer, SString & rBuf) // BEGIN:tok
{
	WriteToken(tokBEGIN, rBuf);
	rBuf.Colon();
	if(WriteToken(tok, rBuf)) {
		rBuf.CRB();
		if(!isempty(pProduct)) {
			WriteToken(tokPRODID, rBuf);
			rBuf.Colon().Cat(pProduct);
			rBuf.CRB();
			if(pVer) {
				WriteToken(tokVERSION, rBuf);
				rBuf.Colon().Cat("2.0");
				rBuf.CRB();
			}
		}
		return 1;
	}
	else
		return 0;
}

/*static*/int VCalendar::WriteComponentEpilog(int tok, SString & rBuf) // END:tok
{
	WriteToken(tokEND, rBuf);
	rBuf.Colon();
	if(WriteToken(tok, rBuf)) {
		rBuf.CRB();
		return 1;
	}
	else
		return 0;

}

/*static*/int VCalendar::WriteToken(int tok, SString & rBuf)
{
	SString & r_temp_buf = SLS.AcquireRvlStr();
	if(SIntToSymbTab_GetSymb(ICalTokenList, SIZEOFARRAY(ICalTokenList), tok, r_temp_buf)) {
		rBuf.Cat(r_temp_buf);
		return 1;
	}
	else
		return 0;
}

/*static*/int VCalendar::WriteDatetime(LDATETIME dtm, SString & rBuf)
{
	if(checkdate(dtm.d)) {
		if(dtm.t == ZEROTIME)
			dtm.t = MAXDAYTIMESEC;
		rBuf.Cat(dtm.d, DATF_ISO8601|DATF_NODIV|DATF_CENTURY);
		rBuf.CatChar('T').Cat(dtm.t, TIMF_HMS|TIMF_NODIV);
		return 1;
	}
	else
		return 0;
}

/*static*/SString & VCalendar::PreprocessText(SString & rBuf)
{
	rBuf.ReplaceStr("\xD\xA", " ", 0);
	rBuf.ReplaceStr("\\", "\\\\", 0);
	rBuf.ReplaceStr(",", "\\,", 0);
	rBuf.ReplaceStr(";", "\\;", 0);
	return rBuf;
}

/*static*/int VCalendar::ParseLine(const char * pBuf, Entry & rResult)
{
	rResult.Z();
	int    ok = 1;
	long   re_ident = 0;
	int    tok = 0;
	SString temp_buf;
	SString val_buf;
	SStrScan scan(pBuf);
	THROW(scan.RegisterRe("^[a-zA-Z][a-zA-Z0-9\\-]*", &re_ident));
	// ident[;prop=prop-val]*:val
	THROW(scan.GetRe(re_ident, temp_buf));
	tok = VCalendar::GetToken(temp_buf);
	if(tok > 0)
		rResult.Token = tok;
	else
		rResult.Token = tokUnkn;
	while(scan[0] == ';') {
		scan.Incr();
		if(scan.GetRe(re_ident, temp_buf)) {
			tok = VCalendar::GetToken(temp_buf);
			if(!tok)
				tok = tokUnkn;
			val_buf.Z();
			THROW(scan[0] == '=');
			scan.Incr();
			while(!scan.IsEnd() && !oneof2(scan[0], ':', ';')) {
				if(scan[0] == '\\') {
					const char next_c = scan[1];
					if(next_c == 'n')
						val_buf.CR();
					else // ,; etc
						val_buf.CatChar(next_c);
					scan.Incr(2);
				}
				else {
					val_buf.CatChar(scan[0]);
					scan.Incr();
				}
			}
			val_buf.Strip().StripQuotes();
			rResult.ParamList.AddFast(tok, val_buf);
			THROW(!scan.IsEnd());
		}
	}
	THROW(scan[0] == ':');
	scan.Incr();
	while(!scan.IsEnd()) {
		if(scan[0] == '\\') {
			const char next_c = scan[1];
			if(next_c == 'n')
				rResult.Value.CR();
			else // ,; etc
				rResult.Value.CatChar(next_c);
			scan.Incr(2);
		}
		else {
			rResult.Value.CatChar(scan[0]);
			scan.Incr();
		}
	}
	CATCHZOK
	return ok;
}

/*static*/int VCalendar::ParseDatetime(const char * pBuf, LDATETIME & rDtm, int * pTz)
{
	rDtm.Z();
	int    tz = 0;
	int    ok = strtodatetime(pBuf, rDtm, DATF_ISO8601, TIMF_HMS|TIMF_NODIV);
	ASSIGN_PTR(pTz, tz);
	return ok;
}

VCalendar::Todo::Todo()
{
	Init();
}

void VCalendar::Todo::Init()
{
	CreatedDtm.Z();
	CompletedDtm.Z();
	StartDtm.Z();
	EndDtm.Z();
	DueDtm.Z();
	Sequence = 0;
	Priority = 0;
	Status = stNeedsAction;
	Classification = clPublic;
	Category.Z();
	Owner.Z();
	Summary.Z();
	Location.Z();
	Contact.Z();
	Attendee.Z();
	Descr.Z();
}

VCalendar::Entry::Entry() : Token(0)
{
}

VCalendar::Entry & VCalendar::Entry::Z()
{
	Token = 0;
	ParamList.Z();
	Value.Z();
	return *this;
}

VCalendar::VCalendar(const char * pFileName /*=0*/, int forExport /*=1*/) : P_Stream(0)
{
	PPLoadText(PPTXT_VCAL_PROPERTIES,     Properties);
	PPLoadText(PPTXT_VCAL_STATUSLIST,     Status);
	PPLoadText(PPTXT_VCAL_CLASSIFICATION, Classification);
	PPLoadText(PPTXT_VCAL_PROPATTRIBUTE,  PropAttrib);
	Open(pFileName, forExport);
}

VCalendar::~VCalendar()
{
	Close();
}

int VCalendar::Open(const char * pFileName, int forExport)
{
	int    ok = -1;
	Close();
	if(pFileName && sstrlen(pFileName)) {
		Export = forExport;
		THROW_MEM(P_Stream = new SFile(pFileName, (Export) ? SFile::mWrite : SFile::mRead));
		if(P_Stream->IsValid()) {
			if(forExport) {
				SString temp_buf;
				temp_buf.GetSubFrom(Properties, ';', prpBeginCal);
				temp_buf.CR().Cat("VERSION:2.0").CR();
				P_Stream->WriteLine(temp_buf);
			}
			ok = 1;
		}
	}
	CATCHZOK
	return ok;
}

void VCalendar::Close()
{
  	if(P_Stream) {
		SString temp_buf;
		temp_buf.GetSubFrom(Properties, ';', prpEndCal);
		P_Stream->WriteLine(temp_buf.CR());
		ZDELETE(P_Stream);
	}
}

int VCalendar::PutEvent(VCalendar::Event * pData)
{
	return -1;
}

int VCalendar::PutTodo(const VCalendar::Todo * pData)
{
	int    ok = -1;
	if(pData && P_Stream && P_Stream->IsValid() && Export) {
		SString temp_buf;
		temp_buf.GetSubFrom(Properties, ';', prpBeginTodo);
		P_Stream->WriteLine(temp_buf.CR());
		THROW(PutTodoProperty(prpCreatedDtm,     &pData->CreatedDtm,     0));
		THROW(PutTodoProperty(prpCompletedDtm,   &pData->CompletedDtm,   0));
		THROW(PutTodoProperty(prpStartDtm,       &pData->StartDtm,       0));
		THROW(PutTodoProperty(prpEndDtm,         &pData->EndDtm,         0));
		THROW(PutTodoProperty(prpEndDtm,         &pData->DueDtm,         0));
		THROW(PutTodoProperty(prpSequence,       &pData->Sequence,       0));
		THROW(PutTodoProperty(prpStatus,         &pData->Status,         0));
		THROW(PutTodoProperty(prpCategory,       &pData->Category,       0));
		THROW(PutTodoProperty(prpClassification, &pData->Classification, 0));
		THROW(PutTodoProperty(prpPriority,       &pData->Priority,       0));
		THROW(PutTodoProperty(prpOwner,          &pData->Owner,          0));
		THROW(PutTodoProperty(prpLocation,       &pData->Location,       0));
		THROW(PutTodoProperty(prpSummary,        &pData->Summary,        0));
		THROW(PutTodoProperty(prpDescr,          &pData->Descr,          0));
		THROW(PutTodoProperty(prpAttendee,       &pData->Attendee,       0));
		THROW(PutTodoProperty(prpContact,        &pData->Contact,        0));
		temp_buf.GetSubFrom(Properties, ';', prpEndTodo);
		P_Stream->WriteLine(temp_buf.CR());
		ok = 1;
	}
	CATCHZOK
	return ok;
}

int VCalendar::PutTodoProperty(TodoProperty prop, const void * pVal, long addedParam)
{
	int    ok = -1;
	if(P_Stream && P_Stream->IsValid() && prop && pVal && Export) {
		SString temp_buf;
		switch(prop) {
			case prpCreatedDtm:
			case prpCompletedDtm:
			case prpStartDtm:
			case prpEndDtm:
			case prpDueDtm:
				{
					LDATETIME dtm = *static_cast<const LDATETIME *>(pVal);
					if(checkdate(dtm.d)) {
						if(dtm.t == ZEROTIME)
							dtm.t = MAXDAYTIMESEC;
						temp_buf.Cat(dtm.d, DATF_ISO8601|DATF_NODIV|DATF_CENTURY);
						temp_buf.CatChar('T').Cat(dtm.t, TIMF_HMS|TIMF_NODIV);
						//temp_buf.Cat(dtm.d, DATF_CENTURY|DATF_YMD).ReplaceStr(".", "", 0);
						//temp_buf.ReplaceStr("\\", "", 0);
						//temp_buf.ReplaceStr("/", "", 0);
						//temp_buf.CatChar('T').Cat(dtm.t, TIMF_HMS).ReplaceStr(":", "", 0);
					}
				}
				break;
			case prpSequence:
				temp_buf.Cat(*static_cast<const int16 *>(pVal));
				break;
			case prpStatus:
				temp_buf.GetSubFrom(Status, ';', *static_cast<const int16 *>(pVal));
				break;
			case prpClassification:
				temp_buf.GetSubFrom(Classification, ';', *static_cast<const int16 *>(pVal));
				break;
			case prpPriority:
				temp_buf.Cat(*static_cast<const int16 *>(pVal));
				break;
			case prpCategory:
			case prpOwner:
			case prpSummary:
			case prpLocation:
			case prpDescr:
			case prpContact:
			case prpAttendee:
				temp_buf = *static_cast<const SString *>(pVal);
				break;
		}
		if(temp_buf.Len()) {
			SString buf;
			temp_buf.ReplaceStr("\xD\xA", " ", 0);
			temp_buf.ReplaceStr("\\", "\\\\", 0);
			temp_buf.ReplaceStr(",", "\\,", 0);
			temp_buf.ReplaceStr(";", "\\;", 0);
			buf.GetSubFrom(Properties, ';', (int)prop);
			if(prop == prpOwner) {
				SString role_owner;
				role_owner.GetSubFrom(PropAttrib, ';', prpatrRoleOwner);
				buf.Colon().Cat(temp_buf).Semicol().Cat(role_owner).Transf(CTRANSF_INNER_TO_UTF8).CR();
			}
			else {
				buf.Colon().Cat(temp_buf).Transf(CTRANSF_INNER_TO_UTF8).CR();
			}
			P_Stream->WriteLine(buf);
		}
	}
	return ok;
}

int VCalendar::ReadProp(TodoProperty * pProp, SString & rVal, SString & rAttrib)
{
	int    ok = -1;
	SString temp_buf;
	SString val;
	SString attrs;
	TodoProperty prop;
	if(P_Stream && P_Stream->IsValid() && Export == 0 && P_Stream->ReadLine(temp_buf) > 0) {
		SString attrs;
		SString str_mime64_enc;
		SString temp_buf2;
		SString str_prop;
		ok = 1;
		temp_buf.TrimRightChr('\n');
		prop = (TodoProperty)Properties.GetIdxBySub(temp_buf, ';');
		if(prop == -1) {
			int    mime64_enc = 0;
			size_t pos = 0;
			if(temp_buf.SearchChar(':', &pos) > 0 && pos > 0 && temp_buf.C(pos - 1) != '\\') {
				temp_buf.Divide(':', temp_buf2, val);
				PrevTempBuf = temp_buf;
			}
			else {
				PrevTempBuf.Divide(':', temp_buf2, val);
				val = temp_buf;
			}
			temp_buf2.Divide(';', str_prop, attrs);
			prop = (TodoProperty)Properties.GetIdxBySub(str_prop, ';');
			str_mime64_enc.GetSubFrom(PropAttrib, ';', prpatrEncMime64);
			if((mime64_enc = attrs.GetIdxBySub(str_mime64_enc, ';')) < 0) {
				str_mime64_enc.GetSubFrom(PropAttrib, ';', prpatrShortEncMime64);
				mime64_enc = attrs.GetIdxBySub(str_mime64_enc, ';');
			}
			if(mime64_enc >= 0) {
				temp_buf2.Z().DecodeMime64((void *)(const char *)val, val.Len(), 0);
				val = temp_buf2;
			}
			else
				val.Transf(CTRANSF_UTF8_TO_OUTER);
			val.Transf(CTRANSF_OUTER_TO_INNER);
			val.ReplaceStr("\n", "\xD\xA", 0);
			val.ReplaceStr("\\,", ",", 0);
			val.ReplaceStr("\\;", ";", 0);
			val.ReplaceStr("\\""", """", 0);
			temp_buf.ReplaceStr("\\\\", "\\", 0);
		}
	}
	ASSIGN_PTR(pProp, prop);
	rVal    = val;
	rAttrib = attrs;
	return ok;
}

int VCalendar::GetTodo(VCalendar::Todo * pData)
{
	int    ok = -1;
	if(pData && P_Stream && P_Stream->IsValid() && Export == 0) {
		int    read_todo = 0;
		int    end_todo = 0;
		SString val;
		SString attrs;
		TodoProperty prop;
		VCalendar::Todo todo_rec;
		pData->Init();
		PrevTempBuf.Z();
		while(!end_todo && ReadProp(&prop, val, attrs) > 0) {
			switch(prop) {
				case prpBeginTodo: read_todo = 1; break;
				case prpEndTodo:
					end_todo = 1;
					if(read_todo == 1)
						ok = 1;
					break;
				case prpCreatedDtm: GetDtm(val, &todo_rec.CreatedDtm); break;
				case prpCompletedDtm: GetDtm(val, &todo_rec.CompletedDtm); break;
				case prpStartDtm: GetDtm(val, &todo_rec.StartDtm); break;
				case prpEndDtm: GetDtm(val, &todo_rec.EndDtm); break;
				case prpDueDtm: GetDtm(val, &todo_rec.DueDtm); break;
				case prpSequence: todo_rec.Sequence = (int16)val.ToLong(); break;
				case prpPriority: todo_rec.Priority = (int16)val.ToLong(); break;
				case prpCategory: todo_rec.Category.Cat(val); break;
				case prpSummary: todo_rec.Summary.Cat(val); break;
				case prpLocation: pData->Location.Cat(val); break;
				case prpDescr: todo_rec.Descr.Cat(val); break;
				case prpContact: todo_rec.Contact.Cat(val); break;
				case prpStatus:
					{
						int status = Status.GetIdxBySub(val, ';');
						todo_rec.Status = (status >= 0) ? (TodoStatus)status : stNeedsAction;
					}
					break;
				case prpClassification:
					{
						int classification = Classification.GetIdxBySub(val, ';');
						todo_rec.Classification = (classification >= 0) ? (TodoClass)classification : clPublic;
					}
					break;
				case prpOwner:
					{
						SString role_owner;
						role_owner.GetSubFrom(PropAttrib, ';', prpatrRoleOwner);
						if(attrs.GetIdxBySub(role_owner, ';') >= 0)
							todo_rec.Owner.Cat(val);
					}
					break;
			}
		}
		if(ok > 0)
			ASSIGN_PTR(pData, todo_rec);
	}
	return ok;
}

int VCalendar::GetDtm(const SString & rBuf, LDATETIME * pDtm)
{
	int    ok = -1;
	LDATETIME dtm = ZERODATETIME;
	SString str_dt;
	SString str_tm;
	rBuf.Divide('T', str_dt, str_tm);
	if(str_dt.Len() == 8) {
		SString buf;
		encodedate(str_dt.Sub(6, 2, buf).ToLong(), str_dt.Sub(4, 2, buf).ToLong(), str_dt.Sub(0, 4, buf).ToLong(), &dtm.d);
		ok = 1;
		if(str_tm.Len() == 6)
			dtm.t = encodetime(str_tm.Sub(0, 2, buf).ToLong(), str_tm.Sub(2, 2, buf).ToLong(), str_tm.Sub(4, 2, buf).ToLong(), 0);
	}
	ASSIGN_PTR(pDtm, dtm);
	return ok;
}
//
// @ModuleDef(PPViewPrjTask)
//
IMPLEMENT_PPFILT_FACTORY(PrjTask); PrjTaskFilt::PrjTaskFilt() : PPBaseFilt(PPFILT_PRJTASK, 0, 1),  // @v12.7.11 version 0-->1
	PPExtStrContainer(), P_TagF(0)
{
	SetFlatChunk(offsetof(PrjTaskFilt, ReserveStart),
		offsetof(PrjTaskFilt, Reserve)-offsetof(PrjTaskFilt, ReserveStart)+sizeof(Reserve));
	SetBranchSString(offsetof(PrjTaskFilt, ExtString)); // @v12.7.11 
	SetBranchObjIdListFilt(offsetof(PrjTaskFilt, ClientList)); // @v12.7.11 
	SetBranchObjIdListFilt(offsetof(PrjTaskFilt, EmployeeList)); // @v12.7.11 
	SetBranchObjIdListFilt(offsetof(PrjTaskFilt, CreatorList)); // @v12.7.11 
	SetBranchBaseFiltPtr(PPFILT_TAG, offsetof(PrjTaskFilt, P_TagF)); // @v12.7.11 
	Init(1, 0);
}

/*virtual*/int PrjTaskFilt::ReadPreviousVer(SBuffer & rBuf, int ver) // @v12.7.11 @construction
{
	int    ok = -1;
	if(ver == 0) {
		struct PrjTaskFilt_v0 : public PPBaseFilt {
		public:
			PrjTaskFilt_v0() : PPBaseFilt(PPFILT_PRJTASK, 0, 0)
			{
				SetFlatChunk(offsetof(PrjTaskFilt_v0, ReserveStart),
					offsetof(PrjTaskFilt_v0, Reserve)-offsetof(PrjTaskFilt_v0, ReserveStart)+sizeof(Reserve));
				Init(1, 0);
			}

			char   ReserveStart[32];   // @anchor
			PrjTaskFilt::EnumOrder Order;
			PrjTaskFilt::EnumTabType TabType;
			PrjTaskFilt::EnumTabParam TabParam;
			long   Kind;
			PPID   ProjectID;
			PPID   ClientID;
			PPID   EmployerID;
			PPID   TemplateID;
			PPID   CreatorID;
			PPID   CliCityID;
			PPID   LinkTaskID;
			int16  PriorList[10];
			int16  StatusList[10];
			DateRange Period;
			DateRange StartPeriod;
			DateRange EstFinishPeriod;
			DateRange FinishPeriod;
			long   Flags;
			LTIME  StartTmPeriodBeg;
			LTIME  StartTmPeriodEnd;
			SubstGrpDate Sgd;
			long   Reserve;
		};
		PrjTaskFilt_v0 fv0;
		THROW(fv0.Read(rBuf, 0));
		memzero(ReserveStart, sizeof(ReserveStart));
		memzero(&Reserve, sizeof(Reserve));
		memcpy(PriorList, fv0.PriorList, sizeof(PriorList));
		memcpy(StatusList, fv0.StatusList, sizeof(StatusList));
#define CPYFLD(f) f = fv0.f
			CPYFLD(Order);
			CPYFLD(TabType);
			CPYFLD(TabParam);
			CPYFLD(Kind);
			CPYFLD(ProjectID);
			CPYFLD(ClientID);
			CPYFLD(EmployerID);
			CPYFLD(TemplateID);
			CPYFLD(CreatorID);
			CPYFLD(CliCityID);
			CPYFLD(LinkTaskID);
			CPYFLD(Period);
			CPYFLD(StartPeriod);
			CPYFLD(EstFinishPeriod);
			CPYFLD(FinishPeriod);
			CPYFLD(Flags);
			CPYFLD(StartTmPeriodBeg);
			CPYFLD(StartTmPeriodEnd);
			CPYFLD(Sgd);
#undef CPYFLD
		ok = 1;
	}
	CATCHZOK
	return ok;
}

int PrjTaskFilt::Init(int fullyDestroy, long extraData)
{
	PPBaseFilt::Init(fullyDestroy, extraData);
	Kind = TODOKIND_TASK; // @v12.4.7
	ExcludeStatus(TODOSTTS_REJECTED);
	ExcludeStatus(TODOSTTS_COMPLETED);
	return 1;
}

int PrjTaskFilt::InclInList(int16 * pList, size_t listSize, int16 val)
{
	size_t first_zero_idx = MAXLONG;
	for(size_t i = 0; i < listSize; i++) {
		if(pList[i] == 0 && first_zero_idx == MAXLONG)
			first_zero_idx = i;
		if(pList[i] == val)
			return -1;
	}
	if(first_zero_idx != MAXLONG) {
		pList[first_zero_idx] = val;
		return 1;
	}
	else
		return 0;
}

int PrjTaskFilt::ExclFromList(int16 * pList, size_t listSize, int16 minVal, int16 maxVal, int16 val)
{
	bool   is_empty = true;
	size_t i;
	for(i = 0; is_empty && i < listSize; i++) {
		if(pList[i] != 0)
			is_empty = false;
	}
	if(is_empty) {
		int16 v = minVal;
		for(i = 0; v <= maxVal && i < listSize; i++)
			pList[i] = v++;
	}
	for(i = 0; i < listSize; i++) {
		if(pList[i] == val) {
			pList[i] = 0;
			return 1;
		}
	}
	return -1;
}

int PrjTaskFilt::GetList(const int16 * pList, size_t listSize, PPIDArray & rResultList) const
{
	rResultList.Z();
	bool   is_empty = true;
	size_t i;
	for(i = 0; is_empty && i < listSize; i++) {
		if(pList[i] != 0)
			is_empty = false;
	}
	if(is_empty)
		return -1;
	else {
		for(i = 0; i < listSize; i++) {
			if(pList[i])
				rResultList.addUnique(pList[i]);
		}
		return 1;
	}
}

void PrjTaskFilt::ClearSet_Status() { memzero(StatusList, sizeof(StatusList)); }
void PrjTaskFilt::ClearSet_Prior() { memzero(PriorList, sizeof(PriorList)); }

int PrjTaskFilt::IncludeStatus(long status)
{
	if(!PrjTaskCore::IsValidStatus(status))
		return 0;
	return InclInList(StatusList, SIZEOFARRAY(StatusList), (int16)status);
}

int PrjTaskFilt::ExcludeStatus(long status)
{
	if(!PrjTaskCore::IsValidStatus(status))
		return 0;
	return ExclFromList(StatusList, SIZEOFARRAY(StatusList), 1, 5, (int16)status);
}

int PrjTaskFilt::IncludePrior(long prior)
{
	if(!PrjTaskCore::IsValidPrior(prior))
		return 0;
	return InclInList(PriorList, SIZEOFARRAY(PriorList), (int16)prior);
}

int PrjTaskFilt::ExcludePrior(long prior)
{
	if(!PrjTaskCore::IsValidPrior(prior))
		return 0;
	return ExclFromList(PriorList, SIZEOFARRAY(PriorList), 1, 5, (int16)prior);
}

int PrjTaskFilt::GetStatusList(PPIDArray & rList) const
{
	return GetList(StatusList, SIZEOFARRAY(StatusList), rList);
}

SString & PrjTaskFilt::GetStatusListText(SString & rDest) const
{
	rDest.Z();
	PPIDArray id_list;
	GetStatusList(id_list);
	SString temp_buf;
	for(uint i = 0; i < id_list.getCount(); i++) {
		rDest.CatDivIfNotEmpty(';', 2).Cat(PPObjPrjTask::GetStatusText(id_list.get(i), temp_buf));
	}
	return rDest;
}

SString & PrjTaskFilt::GetPriorListText(SString & rDest) const
{
	rDest.Z();
	PPIDArray id_list;
	GetPriorList(id_list);
	SString temp_buf;
	for(uint i = 0; i < id_list.getCount(); i++) {
		rDest.CatDivIfNotEmpty(';', 2).Cat(PPObjPrjTask::GetPriorText(id_list.get(i), temp_buf));
	}
	return rDest;
}

int PrjTaskFilt::GetPriorList(PPIDArray & rList) const { return GetList(PriorList, SIZEOFARRAY(PriorList), rList); }
//
//
//
PPViewPrjTask::PPViewPrjTask() : PPView(&TodoObj, &Filt, PPVIEW_PRJTASK, implChangeFilt, 0), P_TempOrd(0), P_TempTbl(0), Grid(this), P_DsList(0)
{
}

PPViewPrjTask::~PPViewPrjTask()
{
	UpdateTimeBrowser(1);
	delete P_TempOrd;
	delete P_TempTbl;
	delete P_DsList; // @v12.6.1
}

int PPViewPrjTask::UpdateTempTable(const PPIDArray * pIdList, int use_ta)
{
	int    ok = -1;
	if(P_TempOrd && pIdList) {
		PPTransaction tra(ppDbDependTransaction, use_ta);
		THROW(tra);
		for(uint i = 0; i < pIdList->getCount(); i++) {
			PPID   id = pIdList->get(i);
			PrjTaskTbl::Rec rec;
			TempOrderTbl::Rec ord_rec;
			if(TodoObj.Search(id, &rec) > 0 && CheckRecForFilt(&rec)) {
				ok = 1;
				MakeTempEntry(rec, ord_rec);
				if(SearchByID(P_TempOrd, 0, id, &ord_rec) > 0) {
					UpdateByID(P_TempOrd, 0, id, &ord_rec, 0);
				}
				else {
					AddByID(P_TempOrd, &id, &ord_rec, 0);
				}
				AddItemToTimeGrid(&rec, 0);
			}
			else if(SearchByID(P_TempOrd, 0, id, &ord_rec) > 0) {
				deleteFrom(P_TempOrd, 0, P_TempOrd->ID == id);
				AddItemToTimeGrid(&rec, 1);
				ok = 1;
			}
		}
		THROW(tra.Commit());
	}
	CATCHZOK
	return ok;
}

int PPViewPrjTask::CheckRecForFilt(const PrjTaskTbl::Rec * pRec)
{
	if(pRec == 0)
		return 0;
	if(Filt.Kind && pRec->Kind != Filt.Kind)
		return 0;
	if(Filt.ProjectID && pRec->ProjectID != Filt.ProjectID)
		return 0;
	if(ClientList.IsExists() && !ClientList.CheckID(pRec->ClientID))
		return 0;
	if(CreatorList.IsExists() && !CreatorList.CheckID(pRec->CreatorID))
		return 0;
	if(EmployeeList.IsExists() && !EmployeeList.CheckID(pRec->EmployeeID))
		return 0;
	if(!Filt.Period.CheckDate(pRec->Dt))
		return 0;
	if(!Filt.StartPeriod.CheckDate(pRec->StartDt))
		return 0;
	if(!Filt.EstFinishPeriod.CheckDate(pRec->EstFinishDt))
		return 0;
	if(!Filt.FinishPeriod.CheckDate(pRec->FinishDt))
		return 0;
	if(Filt.Flags & PrjTaskFilt::fUnbindedOnly && pRec->ProjectID)
		return 0;

	PPIDArray f_list;
	if(Filt.GetStatusList(f_list) > 0 && !f_list.lsearch(pRec->Status))
		return 0;
	if(Filt.GetPriorList(f_list) > 0 && !f_list.lsearch(pRec->Priority))
		return 0;
	if(Filt.CliCityID) {
		if(pRec->ClientID) {
			PPID   addr_id = 0;
			PPID   city_id = 0;
			PPObjPerson psn_obj;
			if(psn_obj.GetAddrID(pRec->ClientID, pRec->DlvrAddrID, PSNGETADDRO_DLVRADDR, &addr_id) > 0) {
				psn_obj.GetCityByAddr(addr_id, &city_id, 0);
				if(city_id != Filt.CliCityID)
					return 0;
			}
			else
				return 0;
		}
		else
			return 0;
	}
	return 1;
}

TempOrderTbl::Rec & PPViewPrjTask::MakeTempEntry(const PrjTaskTbl::Rec & rRec, TempOrderTbl::Rec & rTempRec)
{
	SString ord_buf;
	switch(Filt.Order) {
		case PrjTaskFilt::ordByDt: ord_buf.Cat(rRec.Dt, DATF_YMD|DATF_CENTURY); break;
		case PrjTaskFilt::ordByStartDt: ord_buf.Cat(rRec.StartDt, DATF_YMD|DATF_CENTURY); break;
		case PrjTaskFilt::ordByEstFinishDt: ord_buf.Cat(rRec.EstFinishDt, DATF_YMD|DATF_CENTURY); break;
		case PrjTaskFilt::ordByFinishDt: ord_buf.Cat(rRec.FinishDt, DATF_YMD|DATF_CENTURY); break;
		case PrjTaskFilt::ordByCreator: GetPersonName(rRec.CreatorID, ord_buf); break;
		case PrjTaskFilt::ordByEmployer: GetPersonName(rRec.EmployeeID, ord_buf); break;
		case PrjTaskFilt::ordByClient: GetPersonName(rRec.ClientID, ord_buf); break;
		case PrjTaskFilt::ordByCode: ord_buf.Cat(rRec.Code); break;
		default: ord_buf.Cat(rRec.Dt, DATF_YMD|DATF_CENTURY); break;
	}
	rTempRec.Clear();
	rTempRec.ID = rRec.ID;
	ord_buf.CopyTo(rTempRec.Name, sizeof(rTempRec.Name));
	return rTempRec;
}

PP_CREATE_TEMP_FILE_PROC(CreateTempFile, TempPrjTask);

class CrosstabProcessor {
public:
	CrosstabProcessor(TempPrjTaskTbl * pTbl, PrjTaskFilt * pFilt);
	int    ProcessRec(PrjTaskTbl::Rec * pRec);
	int    Start();
	int    Finish();
private:
	int    SearchRec(PPID tabID, void * pAddInfo, TempPrjTaskTbl::Rec * pRec);
	int    AddRec(PPID tabID, double tabParam, double addParam, PrjTaskTbl::Rec * pRec);

	PPProjectConfig PrjCfg;
	PrjTaskFilt Filt;
	TempPrjTaskTbl * P_TempTbl;
};

CrosstabProcessor::CrosstabProcessor(TempPrjTaskTbl * pTbl, PrjTaskFilt * pFilt) : P_TempTbl(pTbl)
{
	if(!RVALUEPTR(Filt, pFilt))
		Filt.Init(1, 0);
}

int CrosstabProcessor::Start()
{
	int    ok = 1;
	MEMSZERO(PrjCfg);
	if(Filt.TabType == PrjTaskFilt::crstDateHour || Filt.TabType == PrjTaskFilt::crstEmployerHour) {
		PPObjProject::ReadConfig(&PrjCfg);
		if(Filt.TabType == PrjTaskFilt::crstDateHour) {
			LDATE  dt = Filt.StartPeriod.low;
			DateIter dt_iter;
			for(dt_iter.Init(&Filt.StartPeriod); !dt_iter.IsEnd(); dt_iter.Advance((dt = plusdate(dt, 1)), 0)) {
				PrjTaskTbl::Rec rec;
				rec.StartDt = dt;
				for(int h = PrjCfg.WorkHoursBeg; h <= PrjCfg.WorkHoursEnd; h++) {
					THROW(AddRec(h, 0, 0, &rec));
				}
			}
		}
	}
	CATCHZOK
	return ok;
}

int CrosstabProcessor::Finish()
{
	int    ok = 1;
	TempPrjTaskTbl * p_tbl = 0;
	if(Filt.TabParam == PrjTaskFilt::ctpComplTaskRatio) {
		const  long tab_type = Filt.TabType;
		IterCounter counter;
		TempPrjTaskTbl::Key0 k, k_;
		THROW(CheckTblPtr(p_tbl = new TempPrjTaskTbl(P_TempTbl->GetName())));
		BExtQuery q(p_tbl, 0);
		q.select(p_tbl->StartDt, p_tbl->ClientID, p_tbl->EmployeeID, p_tbl->TabParam, 0L);
		MEMSZERO(k);
		k_ = k;
		counter.Init(q.countIterations(0, &k_, spGt));
		for(q.initIteration(false, &k, spGt); q.nextIteration() > 0;) {
			union {
				LDATE  dt;
				PPID   id;
			} add_i;
			if(tab_type == PrjTaskFilt::crstDateHour)
				add_i.dt = p_tbl->data.StartDt;
			else if(oneof2(tab_type, PrjTaskFilt::crstClientDate, PrjTaskFilt::crstClientEmployer))
				add_i.id = p_tbl->data.ClientID;
			else if(oneof2(tab_type, PrjTaskFilt::crstEmployerDate, PrjTaskFilt::crstEmployerHour))
				add_i.id = p_tbl->data.EmployeeID;
			counter.Increment();
			SearchRec(p_tbl->data.TabID, &add_i, 0);
			const  double task_count = P_TempTbl->data.TaskCount;
			P_TempTbl->data.TabParam /= NZOR(task_count, 1);
			P_TempTbl->updateRec();
			PPWaitPercent(counter);
		}
	}
	CATCHZOK
	ZDELETE(p_tbl);
	return ok;
}

int CrosstabProcessor::ProcessRec(PrjTaskTbl::Rec * pRec)
{
	int    ok = 1;
	if(pRec) {
		long   tab_param = Filt.TabParam;
		PPID   tab_id = 0;
		double tab_param_val = 0.0;
		int    start_hr = PrjCfg.WorkHoursBeg;
		int    end_hr   = PrjCfg.WorkHoursEnd ? PrjCfg.WorkHoursEnd : 23;
		if(Filt.Sgd != sgdNone && oneof2(Filt.TabType, PrjTaskFilt::crstClientDate, PrjTaskFilt::crstEmployerDate))
			ShrinkSubstDate(Filt.Sgd, pRec->StartDt, &pRec->StartDt);
		switch(Filt.TabType) {
			case PrjTaskFilt::crstDateHour:
			case PrjTaskFilt::crstEmployerHour:
				for(int h = start_hr; h <= end_hr; h++) {
					tab_id = h;
					if(oneof2(tab_param, PrjTaskFilt::ctpUnComplTask, PrjTaskFilt::ctpComplTaskRatio)) {
						/*
						if(pRec->FinishDt != ZERODATE && pRec->FinishDt < pRec->StartDt)
							tab_param_val = 0;
						else if(pRec->FinishDt == ZERODATE)
							tab_param_val = 1;
						else
						*/
							tab_param_val = (/*pRec->FinishDt != pRec->StartDt || !pRec->FinishTm.hour() ||
								pRec->StartTm.hour() > h*/pRec->StartTm.hour() == h) ? 1 : 0;
						if(tab_param == PrjTaskFilt::ctpComplTaskRatio)
							tab_param_val = tab_param_val == 1 ? 0 : 1;
					}
					else if(tab_param == PrjTaskFilt::ctpWrofBillPrct) {
					}
					else if(tab_param == PrjTaskFilt::ctpTaskCount)
						tab_param_val = (pRec->StartTm.hour() <= h) ? 1 : 0;
					THROW(AddRec(tab_id, tab_param_val, 1, pRec));
				}
				break;
			case PrjTaskFilt::crstClientDate:
			case PrjTaskFilt::crstEmployerDate:
				tab_id = pRec->StartDt.v;
				if(tab_param == PrjTaskFilt::ctpUnComplTask || tab_param == PrjTaskFilt::ctpComplTaskRatio) {
					tab_param_val = ((pRec->FinishDt == ZERODATE || pRec->FinishDt > pRec->StartDt)) ? 1 : 0;
					if(tab_param == PrjTaskFilt::ctpComplTaskRatio)
						tab_param_val = (tab_param_val == 1) ? 0 : 1;
				}
				else if(tab_param == PrjTaskFilt::ctpWrofBillPrct) {
				}
				else if(tab_param == PrjTaskFilt::ctpTaskCount)
					tab_param_val = 1;
				THROW(AddRec(tab_id, tab_param_val, 1, pRec));
				break;
			case PrjTaskFilt::crstClientEmployer:
				tab_id = pRec->EmployeeID;
				if(oneof2(tab_param, PrjTaskFilt::ctpUnComplTask, PrjTaskFilt::ctpComplTaskRatio)) {
					tab_param_val = BIN(Filt.StartPeriod.CheckDate(pRec->StartDt) && (!pRec->FinishDt || !Filt.StartPeriod.CheckDate(pRec->FinishDt)));
					if(tab_param == PrjTaskFilt::ctpComplTaskRatio)
						tab_param_val = (tab_param_val == 1) ? 0 : 1;
				}
				else if(tab_param == PrjTaskFilt::ctpWrofBillPrct) {
				}
				else if(tab_param == PrjTaskFilt::ctpTaskCount)
					tab_param_val = 1;
				THROW(AddRec(tab_id, tab_param_val, 1, pRec));
				break;
			default:
				ok = PPSetErrorInvParam();
				break;
		}
	}
	else
		ok = -1;
	CATCHZOK
	return ok;
}

int CrosstabProcessor::AddRec(PPID tabID, double tabParam, double addParam, PrjTaskTbl::Rec * pRec)
{
	int    ok = -1;
	if(pRec) {
		long   tab_type = Filt.TabType;
		SString buf;
		TempPrjTaskTbl::Rec temp_rec;
		temp_rec.TabID       = tabID;
		temp_rec.EmployeeID  = pRec->EmployeeID;
		temp_rec.ClientID    = pRec->ClientID;
		temp_rec.StartDt     = pRec->StartDt;
		if(tab_type != PrjTaskFilt::crstDateHour) {
            GetPersonName(pRec->EmployeeID, buf);
			buf.CopyTo(temp_rec.EmployeeName, sizeof(temp_rec.EmployeeName));
			GetPersonName(pRec->ClientID, buf);
			buf.CopyTo(temp_rec.ClientName, sizeof(temp_rec.ClientName));
		}
		else
			buf.Cat(pRec->StartDt).CopyTo(temp_rec.ClientName, sizeof(temp_rec.ClientName));
		{
			int found = 0;
			union {
				LDATE dt;
				PPID id;
			} add_i;
			if(tab_type == PrjTaskFilt::crstDateHour)
				add_i.dt = temp_rec.StartDt;
			else if(tab_type == PrjTaskFilt::crstClientDate || tab_type == PrjTaskFilt::crstClientEmployer)
				add_i.id = temp_rec.ClientID;
			else if(tab_type == PrjTaskFilt::crstEmployerDate || tab_type == PrjTaskFilt::crstEmployerHour)
				add_i.id = temp_rec.EmployeeID;
			if((found = SearchRec(tabID, (void *)&add_i, 0)) > 0) {
				switch(Filt.TabParam) {
					case PrjTaskFilt::ctpComplTaskRatio:
					case PrjTaskFilt::ctpUnComplTask:
					case PrjTaskFilt::ctpTaskCount:    P_TempTbl->data.TabParam += tabParam; break;
					case PrjTaskFilt::ctpWrofBillPrct: break;
				}
				P_TempTbl->data.TaskCount += addParam;
				THROW_DB(P_TempTbl->updateRec());
			}
			else {
				temp_rec.TabParam = tabParam;
				temp_rec.TaskCount = addParam;
				THROW_DB(P_TempTbl->insertRecBuf(&temp_rec));
			}
		}
		ok = 1;
	}
	CATCHZOK
	return ok;
}

int CrosstabProcessor::SearchRec(PPID tabID, void * pAddInfo, TempPrjTaskTbl::Rec * pRec)
{
	int    ok = -1;
	int    idx = 0;
	long   tab_type = Filt.TabType;
	union {
		TempPrjTaskTbl::Key0 k0;
		TempPrjTaskTbl::Key1 k1;
		TempPrjTaskTbl::Key2 k2;
	} k;
	if(tab_type == PrjTaskFilt::crstDateHour) {
		k.k0.TabID     = tabID;
		k.k0.StartDt   = *static_cast<const LDATE *>(pAddInfo);
		idx = 0;
	}
	else if(oneof2(tab_type, PrjTaskFilt::crstClientDate, PrjTaskFilt::crstClientEmployer)) {
		k.k1.TabID     = tabID;
		k.k1.ClientID  = *static_cast<const PPID *>(pAddInfo);
		idx = 1;
	}
	else if(oneof2(tab_type, PrjTaskFilt::crstEmployerDate, PrjTaskFilt::crstEmployerHour)) {
		k.k2.TabID      = tabID;
		k.k2.EmployeeID = *static_cast<const PPID *>(pAddInfo);
		idx = 2;
	}
	return SearchByKey(P_TempTbl, idx, &k, pRec);
}

int PPViewPrjTask::GetItem(PPID id, PrjTaskViewItem * pItem)
{
	int    ok = -1;
	PrjTaskTbl::Rec rec;
	if(id && TodoObj.Search(id, &rec) > 0) {
		ASSIGN_PTR(pItem, rec);
		ok = 1;
	}
	return ok;
}

int PPViewPrjTask::AddItemToTimeGrid(const PrjTaskViewItem * pItem, int rmv)
{
	const  long row_id = (Filt.Order == PrjTaskFilt::ordByClient) ? pItem->ClientID : pItem->EmployeeID;
	if(rmv)
		Grid.RemoveChunk(row_id, pItem->ID);
	else {
		STimeChunk chunk;
		chunk.Start.Set(NZOR(pItem->StartDt, pItem->Dt), NZOR(pItem->StartTm, pItem->Tm));
		chunk.Finish.Set(NZOR(pItem->FinishDt, pItem->EstFinishDt), NZOR(pItem->FinishTm, pItem->EstFinishTm));
		if(!chunk.Finish.d)
			chunk.Finish.SetFar();
		else if(cmp(chunk.Finish, chunk.Start) < 0) {
			(chunk.Finish = chunk.Start).addsec(60 * 60);
		}
		if(Grid.SetChunk(row_id, pItem->ID, MakeLong(pItem->Priority, pItem->Status), &chunk) == 2) {
			SString name_buf;
			if(row_id <= 0)
				name_buf = "ALL";
			else
				GetPersonName(row_id, name_buf);
			Grid.SetRowText(row_id, name_buf, 1);
		}
	}
	return 1;
}

void PPViewPrjTask::GetTabTitle(PPID tabID, SString & rBuf)
{
	if(P_TempTbl) {
		TempPrjTaskTbl::Key0 k0;
		MEMSZERO(k0);
		k0.TabID = tabID;
		if(P_TempTbl->search(0, &k0, spGe) > 0 && k0.TabID == tabID) {
			rBuf.Z();
			if(oneof2(Filt.TabType, PrjTaskFilt::crstDateHour, PrjTaskFilt::crstEmployerHour))
				rBuf.Printf("%02ld:00", P_TempTbl->data.TabID);
			else if(oneof2(Filt.TabType, PrjTaskFilt::crstClientDate, PrjTaskFilt::crstEmployerDate)) {
				LDATE dt = ZERODATE;
				dt.v = P_TempTbl->data.TabID;
				if(Filt.Sgd == sgdNone)
					rBuf.Cat(dt);
				else
					FormatSubstDate(Filt.Sgd, dt, rBuf);
			}
			else if(Filt.TabType == PrjTaskFilt::crstClientEmployer)
				rBuf.CopyFrom(P_TempTbl->data.EmployeeName);
		}
		else
			rBuf.Z();
	}
}

PPViewPrjTask::InternalViewItem::InternalViewItem()
{
	THISZERO();
}

PPViewPrjTask::InternalViewItem::InternalViewItem(const PrjTaskTbl::Rec & rS)
{
	THISZERO();
#define CPYFLD(f) f = rS.f
	CPYFLD(ID);
	CPYFLD(ProjectID);
	CPYFLD(Kind);
	CPYFLD(CreatorID);
	CPYFLD(GroupID);
	CPYFLD(EmployeeID);
	CPYFLD(ClientID);
	CPYFLD(TemplateID);
	CPYFLD(Priority);
	CPYFLD(Status);
	CPYFLD(DrPrd);
	CPYFLD(DrKind);
	CPYFLD(DrDetail);
	CPYFLD(Flags);
	CPYFLD(DlvrAddrID);
	CPYFLD(LinkTaskID);
	CPYFLD(Amount);
	CPYFLD(OpenCount);
	CPYFLD(BillArID);
	CPYFLD(LinkBillID);
#undef CPYFLD
	STRNSCPY(Code, rS.Code);
	Dtm.Set(rS.Dt, rS.Tm);
	StartDtm.Set(rS.StartDt, rS.StartTm);
	EstFinishDtm.Set(rS.EstFinishDt, rS.EstFinishTm);
	FinishDtm.Set(rS.FinishDt, rS.FinishTm);
}

PPViewPrjTask::InternalViewItem & PPViewPrjTask::InternalViewItem::Z()
{
	THISZERO();
	return *this;
}

bool PPViewPrjTask::IsInMemView() const { return LOGIC(Filt.Flags & PrjTaskFilt::fInMemView); }

int PPViewPrjTask::RemooveInternalEntry(PPID id, TSArray <InternalViewItem> & rList)
{
	int    ok = -1;
	uint   pos = 0;
	if(rList.lsearch(&id, &pos, CMPF_LONG)) {
		rList.atFree(pos);
		ok = 1;
	}
	return ok;
}

int PPViewPrjTask::MakeInternalEntry(const PrjTaskTbl::Rec & rRec, bool forceAppend, TSArray <InternalViewItem> & rList)
{
	int    ok = 1;
	SString temp_buf;
	InternalViewItem new_item(rRec);
	TodoObj.GetItemDescr(rRec.ID, temp_buf);
	StrPool.AddS(temp_buf, &new_item.DescrP);
	TodoObj.GetItemMemo(rRec.ID, temp_buf);
	StrPool.AddS(temp_buf, &new_item.MemoP);
	{
		uint   pos = 0;
		if(!forceAppend && rList.lsearch(&rRec.ID, &pos, CMPF_LONG)) {
			rList.at(pos) = new_item;
		}
		else {
			rList.insert(&new_item);
		}
	}
	return ok;
}

int PPViewPrjTask::Init_(const PPBaseFilt * pFilt)
{
	int    ok = 1;
	int    use_ta = 1;
	SString temp_buf;
	TempOrderTbl * p_ord = 0;
	BExtInsert * p_bei = 0;
	CrosstabProcessor * p_ct_prcssr = 0;
	PrjTaskTbl::Rec rec;
	Grid.freeAll();
	THROW(Helper_InitBaseFilt(pFilt));
	Filt.Period.Actualize();
	Filt.StartPeriod.Actualize();
	Filt.EstFinishPeriod.Actualize();
	Filt.FinishPeriod.Actualize();
	TodoObj.LinkTaskID__ = Filt.LinkTaskID;
	if(!(Filt.Flags & PrjTaskFilt::fNotShowPPWaitOnInit)) {
		PPWaitStart();
	}
	BExtQuery::ZDelete(&P_IterQuery);
	UndefPriorList  = !(Filt.GetPriorList(PriorList) > 0);
	UndefStatusList = !(Filt.GetStatusList(StatusList) > 0);
	CreatorList.Set(0);
	EmployeeList.Set(0);
	ClientList.Set(0);
	StrPool.ClearS();
	if(Filt.ClientList.GetCount() || Filt.CreatorList.GetCount() || Filt.EmployeeList.GetCount()) {
		PPObjPersonRelType prt_obj;
		PPIDArray grp_prt_list;
		if(prt_obj.GetGroupingList(&grp_prt_list) > 0) {
			PPIDArray empl_list;
			PPIDArray creator_list;
			PPIDArray client_list;
			for(uint i = 0; i < grp_prt_list.getCount(); i++) {
				if(/*Filt.CreatorID*/Filt.CreatorList.GetCount()) {
					for(uint pi = 0; pi < Filt.CreatorList.GetCount(); pi++) {
						const PPID local_psn_id = Filt.CreatorList.Get(pi);
						if(local_psn_id) {
							creator_list.add(local_psn_id);
							PsnObj.GetRelPersonList(local_psn_id, grp_prt_list.get(i), 1, &creator_list);
						}
					}
				}
				if(/*Filt.EmployerID*/Filt.EmployeeList.GetCount()) {
					for(uint pi = 0; pi < Filt.EmployeeList.GetCount(); pi++) {
						const PPID local_psn_id = Filt.EmployeeList.Get(pi);
						if(local_psn_id) {
							empl_list.add(local_psn_id);
							PsnObj.GetRelPersonList(local_psn_id, grp_prt_list.get(i), 1, &empl_list);
						}
					}
				}
				if(/*Filt.ClientID*/Filt.ClientList.GetCount()) {
					for(uint pi = 0; pi < Filt.ClientList.GetCount(); pi++) {
						const PPID local_psn_id = Filt.ClientList.Get(pi);
						if(local_psn_id) {
							client_list.add(local_psn_id);
							PsnObj.GetRelPersonList(local_psn_id,   grp_prt_list.get(i), 1, &client_list);
						}
					}
				}
			}
			creator_list.sortAndUndup();
			if(creator_list.getCount())
				CreatorList.Set(&creator_list);
			empl_list.sortAndUndup();
			if(empl_list.getCount())
				EmployeeList.Set(&empl_list);
			client_list.sortAndUndup();
			if(client_list.getCount())
				ClientList.Set(&client_list);
		}
		else {
			CreatorList = Filt.CreatorList;
			EmployeeList = Filt.EmployeeList;
			ClientList = Filt.ClientList;
		}
		if(!CreatorList.IsExists())
			CreatorList.Add(Filt.CreatorID);
		if(!EmployeeList.IsExists())
			EmployeeList.Add(Filt.EmployerID);
		if(!ClientList.IsExists())
			ClientList.Add(Filt.ClientID);
	}
	ZDELETE(P_DsList);
	if(IsInMemView()) { // @v12.6.1
		assert(P_DsList == 0); // До цикла for(InitIteration(); NextIteration(&rec) > 0; ) {} P_DsList должен быть нулевым ибо может использоваться там
		TSArray <InternalViewItem> temp_list;
		for(InitIteration(); NextIteration(&rec) > 0; PPWaitPercent(GetCounter())) {
			MakeInternalEntry(rec, true/*forceAppend*/, temp_list);
		}
		temp_list.sort(PTR_CMPFUNC(PPViewPrjTask_InternalViewItem_ByFilt), this);
		P_DsList = new TSArray <InternalViewItem>(temp_list);
	}
	else {
		{
			PrjTaskFilt ct_filt = Filt;
			ZDELETE(P_TempOrd);
			ZDELETE(P_TempTbl);
			Filt.TabType = PrjTaskFilt::crstNone; // @todo Кросстабуляцию доделать!
			if(Filt.TabType != PrjTaskFilt::crstNone) {
				THROW(P_TempTbl = CreateTempFile());
				THROW_MEM(p_ct_prcssr = new CrosstabProcessor(P_TempTbl, &ct_filt));
			}
			else if(!(Filt.Flags & PrjTaskFilt::fNoTempTable)) {
				THROW(p_ord = CreateTempOrderFile());
				THROW_MEM(p_bei = new BExtInsert(p_ord));
			}
			if(p_ct_prcssr || p_ord) {
				TempOrderTbl::Rec ord_rec;
				PPTransaction tra(ppDbDependTransaction, use_ta);
				THROW(tra);
				if(p_ct_prcssr) {
					THROW(p_ct_prcssr->Start());
				}
				for(InitIteration(); NextIteration(&rec) > 0; PPWaitPercent(GetCounter())) {
					if(p_ct_prcssr) {
						THROW(p_ct_prcssr->ProcessRec(&rec));
					}
					else {
						THROW_DB(p_bei->insert(&MakeTempEntry(rec, ord_rec)));
					}
					THROW(AddItemToTimeGrid(&rec, 0));
				}
				if(p_ct_prcssr) {
					THROW(p_ct_prcssr->Finish());
				}
				else {
					THROW_DB(p_bei->flash());
				}
				THROW(tra.Commit());
			}
			ZDELETE(p_bei);
			delete p_ct_prcssr;
			Filt.TabType = ct_filt.TabType;
			P_TempOrd = p_ord;
		}
		{
			class PrjTaskCrosstab : public Crosstab {
			public:
				explicit PrjTaskCrosstab(PPViewPrjTask * pV) : Crosstab(), P_V(pV)
				{
				}
				virtual BrowserWindow * CreateBrowser(uint brwId, int dataOwner)
				{
					PPViewBrowser * p_brw = new PPViewBrowser(brwId, CreateBrowserQuery(), P_V, dataOwner);
					SetupBrowserCtColumns(p_brw);
					return p_brw;
				}
			protected:
				virtual void GetTabTitle(const void * pVal, TYPEID typ, SString & rBuf) const
				{
					if(pVal && /*typ == MKSTYPE(S_INT, 4) &&*/ P_V)
						P_V->GetTabTitle(*static_cast<const long *>(pVal), rBuf);
				}
				PPViewPrjTask * P_V;
			};
			ZDELETE(P_Ct);
			if(Filt.TabType && P_TempTbl) {
				DBFieldList total_list;
				THROW_MEM(P_Ct = new PrjTaskCrosstab(this));
				P_Ct->SetTable(P_TempTbl, P_TempTbl->TabID);
				if(Filt.TabType == PrjTaskFilt::crstDateHour) {
					P_Ct->AddIdxField(P_TempTbl->StartDt);
					P_Ct->AddInheritedFixField(P_TempTbl->ClientName);
				}
				else if(oneof2(Filt.TabType, PrjTaskFilt::crstClientDate, PrjTaskFilt::crstClientEmployer)) {
					P_Ct->AddIdxField(P_TempTbl->ClientID);
					P_Ct->AddInheritedFixField(P_TempTbl->ClientName);
				}
				else if(oneof2(Filt.TabType, PrjTaskFilt::crstEmployerDate, PrjTaskFilt::crstEmployerHour)) {
					P_Ct->AddIdxField(P_TempTbl->EmployeeID);
					P_Ct->AddInheritedFixField(P_TempTbl->EmployeeName);
				}
				P_Ct->AddAggrField(P_TempTbl->TabParam);
				total_list.Add(P_TempTbl->TabParam);
				P_Ct->AddTotalRow(total_list, 0, PPGetWord(PPWORD_TOTAL, 0, temp_buf));
				P_Ct->AddTotalColumn(P_TempTbl->TabParam, 0, PPGetWord(PPWORD_TOTAL, 0, temp_buf));
				THROW(P_Ct->Create(use_ta));
			}
		}
	}
	CATCH
		ZDELETE(P_Ct);
		ZDELETE(p_bei);
		ZDELETE(p_ord);
		ZDELETE(P_TempTbl);
		ok = 0;
	ENDCATCH
	PPWaitStop();
	return ok;
}

class PrjTaskFiltDialog : public TDialog {
	DECL_DIALOG_DATA(PrjTaskFilt);
public:
	enum {
		ctlgroupCreator   = 1,
		ctlgroupEmployer  = 2,
		ctlgroupClient    = 3,
	};
	PrjTaskFiltDialog() : TDialog(DLG_TODOFILT)
	{
		SetupCalPeriod(CTLCAL_TODOFILT_PERIOD, CTL_TODOFILT_PERIOD);
		SetupCalPeriod(CTLCAL_TODOFILT_START, CTL_TODOFILT_START);
		SetupCalPeriod(CTLCAL_TODOFILT_ESTFINISH, CTL_TODOFILT_ESTFINISH);
		SetupCalPeriod(CTLCAL_TODOFILT_FINISH, CTL_TODOFILT_FINISH);
		addGroup(ctlgroupCreator, new PersonListCtrlGroup(CTLSEL_TODOFILT_CREATOR, 0, cmCreatorList, 0));
		addGroup(ctlgroupEmployer, new PersonListCtrlGroup(CTLSEL_TODOFILT_EMPLOYER, 0, cmEmployerList, 0));
		addGroup(ctlgroupClient, new PersonListCtrlGroup(CTLSEL_TODOFILT_CLIENT, 0, cmClientList, 0));
	}
	DECL_DIALOG_SETDTS()
	{
		RVALUEPTR(Data, pData);
		AddClusterAssoc(CTL_TODOFILT_KIND, 0, TODOKIND_TASK);
		AddClusterAssoc(CTL_TODOFILT_KIND, 1, TODOKIND_TEMPLATE);
		AddClusterAssoc(CTL_TODOFILT_KIND, 2, 0); // @v12.4.7
		AddClusterAssoc(CTL_TODOFILT_FLAGS, 0, PrjTaskFilt::fUnbindedOnly);
		AddClusterAssoc(CTL_TODOFILT_FLAGS, 1, PrjTaskFilt::fUnviewedOnly);
		AddClusterAssoc(CTL_TODOFILT_FLAGS, 2, PrjTaskFilt::fUnviewedEmployerOnly);
		SetClusterData(CTL_TODOFILT_FLAGS, Data.Flags);
		SetPeriodInput(this, CTL_TODOFILT_PERIOD, Data.Period);
		SetPeriodInput(this, CTL_TODOFILT_START,  Data.StartPeriod);
		SetPeriodInput(this, CTL_TODOFILT_ESTFINISH, Data.EstFinishPeriod);
		SetPeriodInput(this, CTL_TODOFILT_FINISH,  Data.FinishPeriod);
		SetupPPObjCombo(this,  CTLSEL_TODOFILT_TEMPLATE, PPOBJ_PRJTASK, Data.TemplateID, 0, reinterpret_cast<void *>(TODOKIND_TEMPLATE));
		{
			if(Data.CreatorList.IsEmpty() && Data.CreatorID)
				Data.CreatorList.Add(Data.CreatorID);
			PersonListCtrlGroup::Rec _grp_rec(PPPRK_EMPL, Data.CreatorList.GetP());
			setGroupData(ctlgroupCreator, &_grp_rec);
			//SetupPersonCombo(this, CTLSEL_TODOFILT_CREATOR,  Data.CreatorID, 0, PPPRK_EMPL, 0);
		}
		{
			if(Data.EmployeeList.IsEmpty() && Data.EmployerID)
				Data.EmployeeList.Add(Data.EmployerID);
			PersonListCtrlGroup::Rec _grp_rec(PPPRK_EMPL, Data.EmployeeList.GetP());
			setGroupData(ctlgroupEmployer, &_grp_rec);
			//SetupPersonCombo(this, CTLSEL_TODOFILT_EMPLOYER, Data.EmployerID, 0, PPPRK_EMPL, 0);
		}
		{
			if(Data.ClientList.IsEmpty() && Data.ClientID)
				Data.ClientList.Add(Data.ClientID);
			PersonListCtrlGroup::Rec _grp_rec(PPPRK_CLIENT, Data.ClientList.GetP());
			setGroupData(ctlgroupClient, &_grp_rec);
			//SetupPersonCombo(this, CTLSEL_TODOFILT_CLIENT,   Data.ClientID, 0, PPPRK_CLIENT, 0);
		}
		SetupPPObjCombo(this, CTLSEL_TODOFILT_CITY,      PPOBJ_WORLD,   Data.CliCityID, OLW_WORDSELECTOR, PPObjWorld::MakeExtraParam(WORLDOBJ_CITY, 0, 0));
		SetupPPObjCombo(this, CTLSEL_TODOFILT_PRJ,       PPOBJ_PROJECT, Data.ProjectID, OLW_CANINSERT, 0);
		SetupStringCombo(this, CTLSEL_TODOFILT_ORDER,    PPTXT_TODOORDER,     Data.Order);
		SetupStringCombo(this, CTLSEL_TODOFILT_CROSSTAB, PPTXT_TODOCROSSTAB,  Data.TabType);
		SetupStringCombo(this, CTLSEL_TODOFILT_CTPAR,    PPTXT_TODOCTPARAMS,  Data.TabParam);
		SetupSubstDateCombo(this, CTLSEL_TODOFILT_SUBST, Data.Sgd);

		ushort v = 0;
		PPIDArray list;
		if(Data.GetPriorList(list) < 0)
			v = 0x001f;
		else {
			for(long i = 1; i <= 5; i++)
				if(list.lsearch(i))
					v |= (1 << (i-1));
		}
		setCtrlData(CTL_TODOFILT_PRIOR, &v);
		v = 0;
		if(Data.GetStatusList(list) < 0)
			v = 0x001f;
		else {
			for(long i = 1; i <= 5; i++)
				if(list.lsearch(i))
					v |= (1 << (i-1));
		}
		setCtrlData(CTL_TODOFILT_STATUS, &v);
		SetupCtrls();
		return 1;
	}
	DECL_DIALOG_GETDTS()
	{
		int    ok = 1;
		uint   sel = 0;
		GetClusterData(CTL_TODOFILT_KIND, &Data.Kind);
		GetClusterData(CTL_TODOFILT_FLAGS, &Data.Flags);
		THROW(GetPeriodInput(this, sel = CTL_TODOFILT_PERIOD, &Data.Period));
		THROW(GetPeriodInput(this, sel = CTL_TODOFILT_START,  &Data.StartPeriod));
		THROW(GetPeriodInput(this, sel = CTL_TODOFILT_ESTFINISH, &Data.EstFinishPeriod));
		THROW(GetPeriodInput(this, sel = CTL_TODOFILT_FINISH,    &Data.FinishPeriod));
		getCtrlData(CTLSEL_TODOFILT_TEMPLATE, &Data.TemplateID);
		{
			//getCtrlData(CTLSEL_TODOFILT_CREATOR,  &Data.CreatorID);
			PersonListCtrlGroup::Rec _grp_rec;
			getGroupData(ctlgroupCreator, &_grp_rec);
			Data.CreatorList.Set(&_grp_rec.List);
			Data.CreatorID = Data.CreatorList.GetSingle(); 
		}
		{
			//getCtrlData(CTLSEL_TODOFILT_EMPLOYER, &Data.EmployerID);
			PersonListCtrlGroup::Rec _grp_rec;
			getGroupData(ctlgroupEmployer, &_grp_rec);
			Data.EmployeeList.Set(&_grp_rec.List);
			Data.EmployerID = Data.EmployeeList.GetSingle();
		}
		{
			//getCtrlData(CTLSEL_TODOFILT_CLIENT,   &Data.ClientID);
			PersonListCtrlGroup::Rec _grp_rec;
			getGroupData(ctlgroupClient, &_grp_rec);
			Data.ClientList.Set(&_grp_rec.List);
			Data.ClientID = Data.ClientList.GetSingle();
		}
		getCtrlData(CTLSEL_TODOFILT_CITY,     &Data.CliCityID);
		getCtrlData(CTLSEL_TODOFILT_PRJ,      &Data.ProjectID);
		getCtrlData(CTLSEL_TODOFILT_ORDER,    &Data.Order);
		getCtrlData(CTLSEL_TODOFILT_CROSSTAB, &Data.TabType);
		if(Data.StartPeriod.IsZero() && Data.TabType != PrjTaskFilt::crstNone) {
			const LDATE oper_date = getcurdate_();
			if(oneof2(Data.TabType, PrjTaskFilt::crstDateHour, PrjTaskFilt::crstEmployerHour))
				Data.StartPeriod.low = Data.StartPeriod.upp = oper_date;
			else {
				LDATE odt = oper_date;
				encodedate(1, odt.month(), odt.year(), &Data.StartPeriod.low);
				encodedate(dayspermonth(odt.month(), odt.year()), odt.month(), odt.year(), &Data.StartPeriod.upp);
			}
		}
		getCtrlData(CTLSEL_TODOFILT_SUBST,          &Data.Sgd);
		getCtrlData(sel = CTLSEL_TODOFILT_CTPAR,    &Data.TabParam);
		{
			const ushort v = getCtrlUInt16(CTL_TODOFILT_PRIOR);
			Data.ClearSet_Prior(); // @v12.4.7
			for(int i = 1; i <= 5; i++) {
				if(v & (1 << (i-1)))
					Data.IncludePrior(i);
				/* @v12.4.7 else
					Data.ExcludePrior(i);*/
			}
		}
		{
			const ushort v = getCtrlUInt16(CTL_TODOFILT_STATUS);
			Data.ClearSet_Status(); // @v12.4.7
			for(int i = 1; i <= 5; i++) {
				if(v & (1 << (i-1)))
					Data.IncludeStatus(i);
				/* @v12.4.7 else
					Data.ExcludeStatus(i);*/
			}
		}
		ASSIGN_PTR(pData, Data);
		CATCHZOKPPERRBYDLG
		return ok;
	}
private:
	DECL_HANDLE_EVENT;
	void   SetupCtrls();
};

IMPL_HANDLE_EVENT(PrjTaskFiltDialog)
{
	TDialog::handleEvent(event);
	if(event.isCbSelected(CTLSEL_TODOFILT_CROSSTAB)) {
		getCtrlData(CTLSEL_TODOFILT_CROSSTAB, &Data.TabType);
		SetupCtrls();
	}
	else if(event.isClusterClk(CTL_TODOFILT_KIND)) {
		GetClusterData(CTL_TODOFILT_KIND, &Data.Kind);
		SetupCtrls();
	}
	else
		return;
	clearEvent(event);
}

void PrjTaskFiltDialog::SetupCtrls()
{
	Data.Order = (Data.TabType != PrjTaskFilt::crstNone) ? PrjTaskFilt::ordByDefault : Data.Order;
	Data.Kind = (Data.TabType != PrjTaskFilt::crstNone) ? TODOKIND_TASK : Data.Kind;
	setCtrlData(CTLSEL_TODOFILT_ORDER, &Data.Order);
	disableCtrls(Data.TabType != PrjTaskFilt::crstNone, CTL_TODOFILT_KIND, CTLSEL_TODOFILT_ORDER, 0L);
	SetClusterData(CTL_TODOFILT_KIND, Data.Kind);
	if(Data.TabType == PrjTaskFilt::crstNone)
		Data.TabParam = PrjTaskFilt::ctpNone;
	else
		Data.TabParam = (Data.TabParam == PrjTaskFilt::ctpNone) ? PrjTaskFilt::ctpUnComplTask : Data.TabParam;
	setCtrlData(CTLSEL_TODOFILT_CTPAR, &Data.TabParam);
	disableCtrl(CTLSEL_TODOFILT_CTPAR, Data.TabType == PrjTaskFilt::crstNone);
	if(Data.Kind == TODOKIND_TEMPLATE)
		SetupPPObjCombo(this, CTLSEL_TODOFILT_TEMPLATE, PPOBJ_PRJTASK, 0, 0, reinterpret_cast<void *>(TODOKIND_TEMPLATE));
	disableCtrls(Data.Kind == TODOKIND_TEMPLATE, CTL_TODOFILT_TEMPLATE, CTLSEL_TODOFILT_TEMPLATE, 0L);
	disableCtrl(CTLSEL_TODOFILT_SUBST, !oneof2(Data.TabType, PrjTaskFilt::crstClientDate, PrjTaskFilt::crstEmployerDate));
	if(Data.TabType != PrjTaskFilt::crstClientDate && Data.TabType != PrjTaskFilt::crstEmployerDate)
		setCtrlLong(CTLSEL_TODOFILT_SUBST, 0);
}

int PPViewPrjTask::EditBaseFilt(PPBaseFilt * pBaseFilt)
{
	if(!Filt.IsA(pBaseFilt))
		return 0;
	DIALOG_PROC_BODY(PrjTaskFiltDialog, static_cast<PrjTaskFilt *>(pBaseFilt));
}

int PPViewPrjTask::CheckIDForFilt(PPID id, const PrjTaskTbl::Rec * pRec)
{
	int    ok = 1;
	PrjTaskTbl::Rec _rec;
	if(pRec || TodoObj.Search(id, &_rec) > 0) {
		SETIFZ(pRec, &_rec);
		if(!CheckFiltID(Filt.Kind, pRec->Kind))
			ok = 0;
		else if(Filt.Flags & PrjTaskFilt::fUnbindedOnly && pRec->ProjectID)
			ok = 0;
		else if(!CheckFiltID(Filt.ProjectID, pRec->ProjectID))
			ok = 0;
		else if(!CheckFiltID(Filt.TemplateID, pRec->TemplateID))
			ok = 0;
		else if(!CheckFiltID(Filt.LinkTaskID, pRec->LinkTaskID))
			ok = 0;
		else if(!UndefPriorList && !PriorList.lsearch(pRec->Priority))
			ok = 0;
		else if(!UndefStatusList && (!StatusList.lsearch(pRec->Status)))
			ok = 0;
		else if(Filt.Flags & PrjTaskFilt::fUnviewedOnly && pRec->OpenCount > 0)
			ok = 0;
		else if(Filt.Flags & PrjTaskFilt::fUnviewedEmployerOnly && pRec->Flags & TODOF_OPENEDBYEMPL)
			ok = 0;
		else if(!Filt.Period.CheckDate(pRec->Dt))
			ok = 0;
		else if(!Filt.StartPeriod.CheckDate(pRec->StartDt))
			ok = 0;
		else if(!Filt.EstFinishPeriod.CheckDate(pRec->EstFinishDt))
			ok = 0;
		else if(!Filt.FinishPeriod.CheckDate(pRec->FinishDt))
			ok = 0;
		else if(CreatorList.IsExists() && !CreatorList.CheckID(pRec->CreatorID))
			ok = 0;
		else if(EmployeeList.IsExists() && !EmployeeList.CheckID(pRec->EmployeeID))
			ok = 0;
		else if(ClientList.IsExists() && !ClientList.CheckID(pRec->ClientID))
			ok = 0;
		else {
			const int tm_period_valid = BIN((Filt.StartTmPeriodBeg || Filt.StartTmPeriodEnd) && Filt.StartTmPeriodEnd >= Filt.StartTmPeriodBeg);
			if(tm_period_valid && (pRec->StartTm < Filt.StartTmPeriodBeg || pRec->StartTm > Filt.StartTmPeriodEnd))
				ok = 0;
			else if(Filt.CliCityID) {
				ok = 1;
				PPID   addr_id = 0, city_id = 0;
				if(pRec->ClientID && PsnObj.GetAddrID(pRec->ClientID, pRec->DlvrAddrID, PSNGETADDRO_DLVRADDR, &addr_id) > 0) {
					PsnObj.GetCityByAddr(addr_id, &city_id, 0);
					if(city_id != Filt.CliCityID)
						ok = 0;
				}
				else
					ok = 0;
			}
			else
				ok = 1;
		}
	}
	else
		ok = 0;
	return ok;
}

int PPViewPrjTask::InitIteration()
{
	int    ok = 1;
	int    idx = 0;
	BExtQuery::ZDelete(&P_IterQuery);
	if(Filt.TabType == PrjTaskFilt::crstNone) {
		if(P_TempOrd) {
			TempOrderTbl::Key1 k, k_;
			MEMSZERO(k);
			P_IterQuery = new BExtQuery(P_TempOrd, 1, 128);
			P_IterQuery->select(P_TempOrd->ID, P_TempOrd->Name, 0L);
			k_ = k;
			Counter.Init(P_IterQuery->countIterations(0, &k_, spGe));
			P_IterQuery->initIteration(false, &k, spGe);
		}
		else {
			const  long single_cli_id = ClientList.GetSingle();
			const  long single_emp_id = EmployeeList.GetSingle();
			const  long single_crt_id = CreatorList.GetSingle();
			DBQ  * dbq = 0;
			PrjTaskTbl * t = TodoObj.P_Tbl;
			union {
				PrjTaskTbl::Key1 k1;
				PrjTaskTbl::Key2 k2;
				PrjTaskTbl::Key3 k3;
				PrjTaskTbl::Key4 k4;
				PrjTaskTbl::Key5 k5;
				PrjTaskTbl::Key6 k6;
			} k, k_;
			MEMSZERO(k);
			if(Filt.LinkTaskID) {
				idx = 6;
				k.k6.LinkTaskID = Filt.LinkTaskID;
			}
			else if(Filt.ProjectID) {
				idx = 2;
				k.k2.ProjectID = Filt.ProjectID;
				k.k2.Dt = Filt.Period.low;
			}
			else if(single_cli_id) {
				idx = 5;
				k.k5.ClientID = single_cli_id;
				k.k5.Dt = Filt.Period.low;
			}
			else if(single_emp_id) {
				idx = 4;
				k.k4.EmployeeID = single_emp_id;
				k.k4.Dt = Filt.Period.low;
			}
			else if(Filt.TemplateID) {
				idx = 3;
				k.k3.TemplateID = Filt.TemplateID;
				k.k3.Dt = Filt.Period.low;
			}
			else {
				idx = 1;
				k.k1.Dt = Filt.Period.low;
			}
			P_IterQuery = new BExtQuery(t, idx/*, 128*/);
			dbq = ppcheckfiltid(dbq, t->ProjectID,  Filt.ProjectID);
			dbq = ppcheckfiltid(dbq, t->ClientID,   single_cli_id);
			dbq = ppcheckfiltid(dbq, t->EmployeeID, single_emp_id);
			dbq = ppcheckfiltid(dbq, t->TemplateID, Filt.TemplateID);
			dbq = ppcheckfiltid(dbq, t->CreatorID,  single_crt_id);
			dbq = ppcheckfiltid(dbq, t->LinkTaskID, Filt.LinkTaskID);
			dbq = ppcheckfiltid(dbq, t->Kind, Filt.Kind);
			dbq = &(*dbq && daterange(t->Dt, &Filt.Period));
			dbq = &(*dbq && daterange(t->StartDt, &Filt.StartPeriod));
			dbq = &(*dbq && daterange(t->EstFinishDt, &Filt.EstFinishPeriod));
			dbq = &(*dbq && daterange(t->FinishDt, &Filt.FinishPeriod));
			if(Filt.Flags & PrjTaskFilt::fUnbindedOnly)
				dbq = &(*dbq && t->ProjectID == 0L);
			//
			// Поля Priority, Status, ClientID, DlvrAddrID участвуют в выборке по тому, что
			// функция NextIteration использует их для дополнительной фильтрации
			//
			P_IterQuery->select(t->ID, t->Priority, t->Status, t->ClientID, t->DlvrAddrID, t->CreatorID, t->EmployeeID, t->Flags, t->OpenCount, 0L).where(*dbq);
			k_ = k;
			Counter.Init(P_IterQuery->countIterations(0, &k_, spGe));
			P_IterQuery->initIteration(false, &k, spGe);
		}
	}
	else {
		union {
			TempPrjTaskTbl::Key0 k0;
			TempPrjTaskTbl::Key1 k1;
			TempPrjTaskTbl::Key2 k2;
		} k, k_;
		MEMSZERO(k);
		if(Filt.TabType == PrjTaskFilt::crstDateHour)
			idx = 0;
		else if(oneof2(Filt.TabType, PrjTaskFilt::crstClientDate, PrjTaskFilt::crstClientEmployer))
			idx = 1;
		else if(Filt.TabType == PrjTaskFilt::crstEmployerDate)
			idx = 2;
		P_IterQuery = new BExtQuery(P_TempTbl, idx);
		P_IterQuery->selectAll();
		k_ = k;
		Counter.Init(P_IterQuery->countIterations(0, &k_, spGe));
		P_IterQuery->initIteration(false, &k, spGe);
	}
	return ok;
}

int PPViewPrjTask::NextInnerIteration(PrjTaskViewItem * pItem)
{
	int    ok = 1;
	if(Item.ID) {
		if(Filt.TabType == PrjTaskFilt::crstNone) {
			if(!UndefPriorList && !PriorList.lsearch(Item.Priority))
				ok = -1;
			if(ok > 0 && (!UndefStatusList) && (!StatusList.lsearch(Item.Status)))
				ok = -1;
			if(ok > 0 && (Filt.Flags & PrjTaskFilt::fUnviewedOnly) && Item.OpenCount > 0)
				ok = -1;
			if(ok > 0 && (Filt.Flags & PrjTaskFilt::fUnviewedEmployerOnly) && (Item.Flags & TODOF_OPENEDBYEMPL))
				ok = -1;
			if(ok > 0 && Filt.CliCityID) {
				PPID   addr_id = 0, city_id = 0;
				if(Item.ClientID && PsnObj.GetAddrID(Item.ClientID, Item.DlvrAddrID, PSNGETADDRO_DLVRADDR, &addr_id) > 0) {
					PsnObj.GetCityByAddr(addr_id, &city_id, 0);
					if(city_id != Filt.CliCityID)
						ok = -1;
				}
				else
					ok = -1;
			}
		}
	}
	else
		ok = -1;
	if(ok > 0)
		ASSIGN_PTR(pItem, Item);
	return ok;
}

int PPViewPrjTask::NextOuterIteration()
{
	int    ok = -1;
	PrjTaskTbl::Rec rec;
	if(P_TempOrd) {
		if(P_IterQuery->nextIteration() > 0) {
			Counter.Increment();
			ok = TodoObj.Search(P_TempOrd->data.ID, &rec);
		}
	}
	else {
		ok = P_IterQuery->nextIteration();
		if(ok > 0) {
			Counter.Increment();
			if(Filt.TabType == PrjTaskFilt::crstNone) {
				ok = TodoObj.Search(TodoObj.P_Tbl->data.ID, &rec);
			}
			else {
				const TempPrjTaskTbl::Rec & r_src_rec = P_TempTbl->data;
				rec.ID = r_src_rec.TabID;
				rec.Dt.v       = (ulong)r_src_rec.TabParam;
				rec.EmployeeID = r_src_rec.EmployeeID;
				rec.ClientID   = r_src_rec.ClientID;
				rec.StartDt    = r_src_rec.StartDt;
			}
		}
	}
	if(ok > 0) {
		Item = rec;
	}
	return ok;
}

int FASTCALL PPViewPrjTask::NextIteration(PrjTaskViewItem * pItem)
{
	int    ok = -1;
	const  int tm_period_valid = BIN((Filt.StartTmPeriodBeg || Filt.StartTmPeriodEnd) && Filt.StartTmPeriodEnd >= Filt.StartTmPeriodBeg);
	MEMSZERO(Item);
	do {
		if(NextInnerIteration(pItem) > 0) {
			if(CreatorList.GetCount() && !CreatorList.CheckID(Item.CreatorID))
				continue;
			else if(EmployeeList.GetCount() && !EmployeeList.CheckID(Item.EmployeeID))
				continue;
			else if(ClientList.GetCount() && !ClientList.CheckID(Item.ClientID))
				continue;
			else if(tm_period_valid && (Item.StartTm < Filt.StartTmPeriodBeg || Item.StartTm > Filt.StartTmPeriodEnd))
				continue;
			else
				ok = 1;
		}
	} while(ok < 0 && NextOuterIteration() > 0);
	return ok;
}

int PPViewPrjTask::Transmit(PPID /*id*/, int kind)
{
	int    ok = -1;
	if(kind == 0) {
		ObjTransmitParam param;
		if(ObjTransmDialog(DLG_OBJTRANSM, &param) > 0) {
			PrjTaskViewItem item;
			const  PPIDArray & rary = param.DestDBDivList.Get();
			PPObjIDArray objid_ary;
			PPWaitStart();
			for(InitIteration(); NextIteration(&item) > 0; PPWaitPercent(GetCounter()))
				objid_ary.Add(PPOBJ_PRJTASK, item.ID);
			THROW(PPObjectTransmit::Transmit(&rary, &objid_ary, &param));
			ok = 1;
		}
	}
	else if(kind == 1) {  // @reserve for transmit charry
	}
	else if(kind == 2) {
		SString path;
		VCalendar vcal;
		PrjTaskViewItem item_;
		VCalendar::Todo vrec;
		//PPGetFilePath(PPPATH_OUT, PPFILNAM_VCALTODO, path);
		PPGetFilePath(PPPATH_OUT, PPFILNAM_ICALTODO, path);
		PPWaitStart();
#if 0 // {
		THROW(vcal.Open(path, 1));
		for(InitIteration(); NextIteration(&item_) > 0; PPWaitPercent(GetCounter())) {
			PPPrjTaskPacket pack;
			if(TodoObj.GetPacket(item_.ID, &pack) > 0) {
				vrec.Init();
				vrec.CreatedDtm.Set(pack.Rec.Dt, pack.Rec.Tm);
				vrec.StartDtm.Set(pack.Rec.StartDt, pack.Rec.StartTm);
				vrec.CompletedDtm.Set(pack.Rec.FinishDt, pack.Rec.FinishTm);
				vrec.DueDtm.Set(pack.Rec.EstFinishDt, pack.Rec.EstFinishTm);
				vrec.Sequence = (int16)pack.Rec.OpenCount;
				vrec.Priority = pack.Rec.Priority;
				switch(pack.Rec.Status) {
					case TODOSTTS_NEW: vrec.Status = VCalendar::stAccepted; break;
					case TODOSTTS_REJECTED: vrec.Status = VCalendar::stDeclined; break;
					case TODOSTTS_INPROGRESS: vrec.Status = VCalendar::stConfirmed; break;
					case TODOSTTS_ONHOLD: vrec.Status = VCalendar::stNeedsAction; break;
					case TODOSTTS_COMPLETED: vrec.Status = VCalendar::stCompleted; break;
				}
				PPGetWord(PPWORD_MISCELLANEOUS, 0, vrec.Category);
				vrec.Classification = VCalendar::clPublic;
				GetObjectName(PPOBJ_PERSON, pack.Rec.EmployerID, vrec.Owner);
				if(pack.Rec.ClientID) {
					GetObjectName(PPOBJ_PERSON, pack.Rec.ClientID, vrec.Contact);
				}
				PPGetWord(PPWORD_WORK, 0, vrec.Location);
				vrec.Summary = pack.SDescr;
				vrec.Descr = pack.SDescr;
				THROW(vcal.PutTodo(&vrec));
			}
			PPWaitPercent(GetCounter());
		}
		vcal.Close();
		//SCopyFile(path, ical_path, 0, 0, 0);
#else
		SString out_buf;
		SString temp_buf;
		SString product_name;
		PPVersionInfo ver_info = DS.GetVersionInfo();
		ver_info.GetTextAttrib(PPVersionInfo::taiProductName, product_name);
		temp_buf.Z().CatChar('-').Cat("//").Cat("Petroglif").Cat("//").Cat(product_name).Cat("//").Cat("EN");
		VCalendar::WriteComponentProlog(VCalendar::tokVCALENDAR, temp_buf, &ver_info.GetVersion(), out_buf);
		for(InitIteration(); NextIteration(&item_) > 0; PPWaitPercent(GetCounter())) {
			PPPrjTaskPacket pack;
			if(TodoObj.GetPacket(item_.ID, &pack) > 0) {
				VCalendar::WriteComponentProlog(VCalendar::tokVTODO, 0, 0, out_buf);
				TodoObj.WritePacketWithPredefinedFormat(&pack, piefICalendar, out_buf, 0);
				VCalendar::WriteComponentEpilog(VCalendar::tokVTODO, out_buf);
			}
			PPWaitPercent(GetCounter());
		}
		VCalendar::WriteComponentEpilog(VCalendar::tokVCALENDAR, out_buf);
		{
			// Функции записи класса VCalendar расставляют переводы строк в \xD\xA формате.
			// Стало быть файл для записи открываем в бинарном режиме, дабы не коверкать переводы строк.
			SFile f_out(path, SFile::mWrite|SFile::mBinary);
			THROW_SL(f_out.IsValid());
			f_out.WriteLine(out_buf);
		}
#endif 0 // {
	}
	CATCHZOKPPERR
	PPWaitStop();
	return ok;
}

PrjTaskTotal::PrjTaskTotal() : Count(0), CreatorCount(0), ExecutorCount(0), ClientCount(0), EstExecutionTime(0), RealExecutionTime(0)
{
}

PrjTaskTotal & PrjTaskTotal::Z()
{
	Count = 0;
	CreatorCount = 0;
	ExecutorCount = 0;
	ClientCount = 0;
	EstExecutionTime = 0;
	RealExecutionTime = 0;
	CountByStatus.clear();
	return *this;
}

int PPViewPrjTask::CalcTotal(PrjTaskTotal & rTotal) // @v12.8.0
{
	rTotal.Z();
	int    ok = 1;
	PrjTaskViewItem item;
	PPIDArray creator_list;
	PPIDArray executor_list;
	PPIDArray client_list;
	PPWaitStart();
	for(InitIteration(); NextIteration(&item) > 0;) {
		rTotal.Count++;
		creator_list.addnz(item.CreatorID);
		executor_list.addnz(item.EmployeeID);
		client_list.addnz(item.ClientID);
		const  long et = PPObjPrjTask::GetEstExecutionTime(item);
		const  long rt = PPObjPrjTask::GetRealExecutionTime(item);
		if(et > 0) {
			rTotal.EstExecutionTime += et;
		}
		if(rt > 0) {
			rTotal.RealExecutionTime += rt;
		}
		if(item.Status) {
			rTotal.CountByStatus.IncrementValueByKey(item.Status);
		}
	}
	creator_list.sortAndUndup();
	executor_list.sortAndUndup();
	client_list.sortAndUndup();
	rTotal.CreatorCount = creator_list.getCount();
	rTotal.ExecutorCount = executor_list.getCount();
	rTotal.ClientCount = client_list.getCount();
	PPWaitStop();
	return ok;
}

void PPViewPrjTask::ViewTotal()
{
	TDialog * dlg = new TDialog(DLG_TODOTOTAL);
	if(CheckDialogPtrErr(&dlg)) {
		SString temp_buf;
		PrjTaskTotal total;
		CalcTotal(total);
		dlg->setCtrlLong(CTL_TODOTOTAL_COUNT, total.Count);
		dlg->setCtrlLong(CTL_TODOTOTAL_CRTCOUNT, total.CreatorCount);
		dlg->setCtrlLong(CTL_TODOTOTAL_EXECOUNT, total.ExecutorCount);
		dlg->setCtrlLong(CTL_TODOTOTAL_CLICOUNT, total.ClientCount);
		{
			long   hr = total.EstExecutionTime/3600;
			long   mn = (total.EstExecutionTime%3600)/60;
			long   sc = (total.EstExecutionTime%3600)%60;
			temp_buf.Z().CatLongZ(hr, 2).Colon().CatLongZ(mn, 2).Colon().CatLongZ(sc, 2);
			dlg->setCtrlString(CTL_TODOTOTAL_ESTEXECTIME, temp_buf);
		}
		{
			long   hr = total.RealExecutionTime/3600;
			long   mn = (total.RealExecutionTime%3600)/60;
			long   sc = (total.RealExecutionTime%3600)%60;
			temp_buf.Z().CatLongZ(hr, 2).Colon().CatLongZ(mn, 2).Colon().CatLongZ(sc, 2);
			dlg->setCtrlString(CTL_TODOTOTAL_REALEXECTIME, temp_buf);
		}
		ExecViewAndDestroy(dlg);
	}
}

int PPViewPrjTask::Detail(const void * pHdr, PPViewBrowser * pBrw)
{
	PrjTaskTbl::Rec rec;
	PPID   templ_id = pHdr ? *static_cast<const PPID *>(pHdr) : 0;
	if(TodoObj.Search(templ_id, &rec) > 0 && rec.Kind == TODOKIND_TEMPLATE) {
		PrjTaskFilt filt;
		filt.TemplateID = templ_id;
		ViewPrjTask(&filt);
	}
	return -1;
}

int PPViewPrjTask::ViewCrosstabDetail(PPID tabID, const DBFieldList * pFldList)
{
	int    ok = -1;
	if(P_TempTbl && pFldList) {
		PPID tab_id = tabID;
		union {
			LDATE dt;
			PPID  id;
		} k;
		MEMSZERO(k);
		if(Filt.TabType == PrjTaskFilt::crstDateHour)
			pFldList->GetValue(0, &k.dt, 0);
		else
			pFldList->GetValue(0, &k.id, 0);
		PrjTaskFilt filt = Filt;
		if(Filt.TabType == PrjTaskFilt::crstDateHour) {
			filt.StartPeriod.low = filt.StartPeriod.upp = k.dt;
			if(tab_id) {
				filt.StartTmPeriodBeg = encodetime(tab_id, 0, 0, 0);
				filt.StartTmPeriodEnd = encodetime((tab_id == 24) ? 0 : tab_id, 59, 59, 999);
			}
		}
		else if(Filt.TabType == PrjTaskFilt::crstClientDate || Filt.TabType == PrjTaskFilt::crstEmployerDate) {
			if(Filt.TabType == PrjTaskFilt::crstClientDate)
				filt.ClientID = k.id;
			else
				filt.EmployerID = k.id;
			if(tab_id) {
				LDATE dt = ZERODATE;
				dt.v = tab_id;
				if(Filt.Sgd != sgdNone) {
					ExpandSubstDate(Filt.Sgd, dt, &filt.StartPeriod);
					filt.Sgd = sgdNone;
				}
				else
					filt.StartPeriod.low = filt.StartPeriod.upp = dt;
			}
		}
		else if(Filt.TabType == PrjTaskFilt::crstClientEmployer) {
			filt.ClientID   = k.id;
			if(tab_id)
				filt.EmployerID = tab_id;
		}
		else if(Filt.TabType == PrjTaskFilt::crstEmployerHour) {
			filt.EmployerID = k.id;
			if(tab_id) {
				filt.StartTmPeriodBeg = encodetime(tab_id, 0, 0, 0);
				filt.StartTmPeriodEnd = encodetime((tab_id == 24) ? 0 : tab_id, 59, 59, 999);
			}
		}
		filt.TabType = PrjTaskFilt::crstNone;
		THROW(ok = ViewPrjTask(&filt));
	}
	CATCHZOKPPERR
	return ok;
}

int PPViewPrjTask::CreateByTemplate()
{
	int    ok = -1, r = 0;
	PPIDArray id_list;
	DateRange period;
	period.Z();
	if(Filt.Kind == TODOKIND_TEMPLATE) {
		PrjTaskViewItem item;
		if(DateRangeDialog(0, 0, period) > 0) {
			PPTransaction tra(1);
			THROW(tra);
			for(InitIteration(); NextIteration(&item) > 0;) {
				THROW(r = TodoObj.CreateByTemplate(item.ID, &period, &id_list, 0));
				if(r > 0) {
					UpdateTempTable(&id_list, 0);
					ok = 1;
				}
			}
			THROW(tra.Commit());
		}
	}
	else if(Filt.TemplateID) {
		if(DateRangeDialog(0, 0, period) > 0) {
			PPTransaction tra(1);
			THROW(tra);
			THROW(r = TodoObj.CreateByTemplate(Filt.TemplateID, &period, &id_list, 0));
			if(r > 0) {
				UpdateTempTable(&id_list, 0);
				ok = 1;
			}
			THROW(tra.Commit());
		}
	}
	if(ok > 0)
		UpdateTimeBrowser(0);
	CATCHZOKPPERR
	return ok;
}

void * PPViewPrjTask::GetEditExtraParam()
{
	PPID   extra_param = 0;
	if(Filt.ProjectID)
		extra_param = Filt.ProjectID;
	else if(EmployeeList.GetSingle())
		extra_param = EmployeeList.GetSingle() + PRJTASKBIAS_EMPLOYER;
	else if(ClientList.GetSingle())
		extra_param = ClientList.GetSingle() + PRJTASKBIAS_CLIENT;
	if(Filt.Kind == TODOKIND_TEMPLATE)
		extra_param += PRJTASKBIAS_TEMPLATE;
	return reinterpret_cast<void *>(extra_param);
}

int PPViewPrjTask::Print(const void *)
{
	return Helper_Print(Filt.TabType == PrjTaskFilt::crstNone ? REPORT_PRJTASKVIEW : REPORT_PRJTASKVIEWCT, Filt.Order);
}

int PPViewPrjTask::Export()
{
	return -1;
}

int PPViewPrjTask::_GetDataForBrowser(SBrowserDataProcBlock * pBlk) // @v12.6.1
{
	int    ok = 1;
	assert(pBlk->P_SrcData && pBlk->P_DestData); // Функция вызывается только из одной локации и эти members != 0 равно как и pBlk != 0
	SString temp_buf;
	const InternalViewItem * p_item = static_cast<const InternalViewItem *>(pBlk->P_SrcData);
	/*
	"@id",                    0, long,   0, 4,        BCO_USERPROC
	"@code",                  1, zstring(24), 0, 8,        BCO_USERPROC
	"@date",                  2, date, DATF_DMY, 8, BCO_USERPROC
	"@prjtask_startdt",       3, date, DATF_DMY, 8, BCO_USERPROC
	"@prjtask_estfinishdt_s", 4, date, DATF_DMY, 8, BCO_USERPROC
	"@prjtask_finishdt",      5, date, DATF_DMY, 8, BCO_USERPROC
	"@prjtask_priority",      6, zstring(48),   0,  6, BCO_USERPROC
	"@status",                7, zstring(48),   0,  6, BCO_USERPROC
	"@client",                8, zstring(128),  0, 30, BCO_USERPROC
	"@prjtask_employer",      9, zstring(128),  0, 30, BCO_USERPROC
	"@description",          10, zstring(1024), 0, 60, BCO_USERPROC
	*/ 
	switch(pBlk->ColumnN) {
		case 0: // ID
			pBlk->Set(p_item->ID);
			break;
		case 1: // Code
			pBlk->Set(p_item->Code);
			break;
		case 2: // date
			pBlk->Set(p_item->Dtm.d);
			break;
		case 3: // start_date
			pBlk->Set(p_item->StartDtm.d);
			break;
		case 4: // est_finish_date
			pBlk->Set(p_item->EstFinishDtm.d);
			break;
		case 5: // finish_date
			pBlk->Set(p_item->FinishDtm.d);
			break;
		case 6: // priority
			PPGetSubStrById(PPTXT_TODO_PRIOR, p_item->Priority, temp_buf);
			pBlk->Set(temp_buf);
			break;
		case 7: // status
			PPGetSubStrById(PPTXT_TODO_STATUS, p_item->Status, temp_buf);
			pBlk->Set(temp_buf);
			break;
		case 8: // client
			GetPersonName(p_item->ClientID, temp_buf);
			pBlk->Set(temp_buf);
			break;
		case 9: // employer
			GetPersonName(p_item->EmployeeID, temp_buf);
			pBlk->Set(temp_buf);
			break;
		case 10: // description
			StrPool.GetS(p_item->DescrP, temp_buf);
			pBlk->Set(temp_buf);
			break;
		default:
			ok = 0;
			break;
	}
	return ok;
}

/*virtual*/int PPViewPrjTask::OnExecBrowser(PPViewBrowser * pBrw) // @v12.6.1
{
	int    ok = -1;
	return ok;
}

/*virtual*/SArray * PPViewPrjTask::CreateBrowserArray(uint * pBrwId, SString * pSubTitle) // @v12.6.1
{
	TSArray <InternalViewItem> * p_array = 0;
	uint   brw_id = BROWSER_PRJTASK_INMEM;
	if(P_DsList)
		p_array = new TSArray <InternalViewItem>(*P_DsList);
	else
		p_array = new TSArray <InternalViewItem>();
	MakeSubTitle(pSubTitle);
	ASSIGN_PTR(pBrwId, brw_id);
	return p_array;
}

void PPViewPrjTask::MakeSubTitle(SString * pSubTitle)
{
	if(pSubTitle) {
		PPObjProject prj_obj;
		SString name_buf;
		pSubTitle->Z();
		if(Filt.ProjectID)
			prj_obj.GetFullName(Filt.ProjectID, *pSubTitle);
		if(Filt.TemplateID) {
			pSubTitle->CatDivIfNotEmpty('-', 1);
			CatObjectName(PPOBJ_PRJTASK, Filt.TemplateID, *pSubTitle);
		}
		if(Filt.EmployerID) {
			GetPersonName(Filt.EmployerID, name_buf);
			pSubTitle->CatDivIfNotEmpty('-', 1).Cat(name_buf);
		}
		if(Filt.ClientID) {
			GetPersonName(Filt.ClientID, name_buf);
			pSubTitle->CatDivIfNotEmpty('-', 1).Cat(name_buf);
		}
		if(Filt.LinkTaskID) {
			SString link_task_name;
			GetObjectName(PPOBJ_PRJTASK, Filt.LinkTaskID, link_task_name);
			if(!link_task_name.NotEmptyS())
				link_task_name.CatChar('#').Cat(Filt.LinkTaskID);
			PPLoadString("connectedto", *pSubTitle);
			pSubTitle->Space().Cat(link_task_name);
		}
	}
}

DBQuery * PPViewPrjTask::CreateBrowserQuery(uint * pBrwId, SString * pSubTitle)
{
	static DbqStringSubst prior_subst(5);  // @global @threadsafe
	static DbqStringSubst status_subst(5); // @global @threadsafe
	DBQuery * q  = 0;
	PrjTaskTbl * t = 0;
	TempOrderTbl * p_ord = 0;
	uint   brw_id = 0;
	if(P_Ct == 0) {
		PPIDArray prior_list;
		PPIDArray status_list;
		DBQ  * dbq = 0;
		DBE  * dbe_prior = 0;
		DBE  * dbe_status = 0;
		DBE    dbe_psn_cli;
		DBE    dbe_psn_emp;
		DBE    dbe_descr;
		brw_id = (Filt.Kind == TODOKIND_TEMPLATE) ? BROWSER_PRJTASKTEMPL : BROWSER_PRJTASK;
		THROW(CheckTblPtr(p_ord = new TempOrderTbl(P_TempOrd->GetName())));
		THROW(CheckTblPtr(t = new PrjTaskTbl));
		PPDbqFuncPool::InitObjNameFunc(dbe_psn_cli, PPDbqFuncPool::IdObjNamePerson, t->ClientID);
		PPDbqFuncPool::InitObjNameFunc(dbe_psn_emp, PPDbqFuncPool::IdObjNamePerson, t->EmployeeID);
		{
			dbe_descr.init();
			dbe_descr.push(dbconst(PPOBJ_PRJTASK));
			dbe_descr.push(t->ID);
			dbe_descr.push(dbconst(static_cast<long>(PPTRPROP_DESCR)));
			dbe_descr.push(static_cast<DBFunc>(PPDbqFuncPool::IdUnxText));
		}
		dbe_prior  = & enumtoa(t->Priority, 5, prior_subst.Get(PPTXT_TODO_PRIOR));
		dbe_status = & enumtoa(t->Status,   5, status_subst.Get(PPTXT_TODO_STATUS));
		dbq = &(*dbq && t->ID == p_ord->ID);
		q = &Select_(
			t->ID,          // #0
			t->Code,        // #1
			t->Dt,          // #2
			t->StartDt,     // #3
			t->EstFinishDt, // #4
			t->FinishDt,    // #5
			0L);
		q->addField(*dbe_prior);  // #6
		q->addField(*dbe_status); // #7
		q->addField(dbe_psn_cli); // #8
		q->addField(dbe_psn_emp); // #9
		q->addField(dbe_descr);   // #10
		q->from(p_ord, t, 0L).where(*dbq);
		delete dbe_prior;
		delete dbe_status;
		q->orderBy(p_ord->Name, 0L);
		THROW(CheckQueryPtr(q));
	}
	else {
		if(Filt.TabType == PrjTaskFilt::crstDateHour)
			brw_id = BROWSER_PRJTASK_DATEHOURCT;
		else if(Filt.TabType == PrjTaskFilt::crstClientDate)
			brw_id = BROWSER_PRJTASK_CLIENTDATECT;
		else if(Filt.TabType == PrjTaskFilt::crstEmployerDate)
			brw_id = BROWSER_PRJTASK_EMPLOYERDATECT;
		else
			brw_id = BROWSER_PRJTASK_CLIENTEMPLOYERCT;
		q = PPView::CrosstabDbQueryStub;
	}
	MakeSubTitle(pSubTitle);
	CATCH
		if(q)
			ZDELETE(q);
		else {
			delete p_ord;
			delete t;
		}
	ENDCATCH
	ASSIGN_PTR(pBrwId, brw_id);
	return q;
}

#define CHNGTASKS_DELALL  1
#define CHNGTASKS_STATUS  2

int PPViewPrjTask::ChangeTasks(PPIDArray * pAry)
{
	int    ok = -1;
	long   flags = CHNGTASKS_DELALL;
	PPIDArray list;
	TDialog * p_dlg = 0;
	THROW(TodoObj.CheckRights(PRJTASKRT_MULTCHANGE));
	THROW(CheckDialogPtr(&(p_dlg = new TDialog(DLG_CHNGTASKS))));
	p_dlg->AddClusterAssocDef(CTL_CHNGTASKS_FLAGS,  0, CHNGTASKS_DELALL);
	p_dlg->AddClusterAssoc(CTL_CHNGTASKS_FLAGS,  1, CHNGTASKS_STATUS);
	p_dlg->SetClusterData(CTL_CHNGTASKS_FLAGS, flags);
	if(ExecView(p_dlg) == cmOK) {
		p_dlg->GetClusterData(CTL_CHNGTASKS_FLAGS, &flags);
		ok = 1;
	}
	if(ok > 0) {
		PrjTaskViewItem item;
		PPTransaction tra(1);
		THROW(tra);
		PPWaitStart();
		for(InitIteration(); NextIteration(&item) > 0;) {
			list.add(item.ID);
			if(flags == CHNGTASKS_STATUS) {
				PPPrjTaskPacket pack;
				THROW(TodoObj.GetPacket(item.ID, &pack) > 0);
				pack.Rec.Status = TODOSTTS_COMPLETED;
				THROW(TodoObj.PutPacket(&item.ID, &pack, 0));
			}
			PPWaitPercent(Counter);
		}
		if(list.getCount() && flags == CHNGTASKS_DELALL) {
			DBQ * dbq = 0;
			for(uint i = 0; i < list.getCount(); i++) {
				THROW(deleteFrom(TodoObj.P_Tbl, 0, (TodoObj.P_Tbl->ID == list.at(i))));
			}
		}
		THROW(tra.Commit());
		ASSIGN_PTR(pAry, list);
	}
	CATCHZOKPPERR
	delete p_dlg;
	PPWaitStop();
	return ok;
}

/*static*/IMPL_CMPMEMBFUNC(PPViewPrjTask, PPViewPrjTask_InternalViewItem_ByFilt, i1, i2)
{
	int   si = 0;
	const PPViewPrjTask::InternalViewItem * p1 = static_cast<const PPViewPrjTask::InternalViewItem *>(i1);
	const PPViewPrjTask::InternalViewItem * p2 = static_cast<const PPViewPrjTask::InternalViewItem *>(i2);
	if(pExtraData) {
		PPViewPrjTask * p_view = static_cast<PPViewPrjTask *>(pExtraData);
		const PrjTaskFilt & r_filt = p_view->Filt;
		switch(r_filt.Order) {
			case PrjTaskFilt::ordByDt: si = CMPSIGN(p1->Dtm, p2->Dtm); break;
			case PrjTaskFilt::ordByStartDt: si = CMPSIGN(p1->StartDtm, p2->StartDtm); break;
			case PrjTaskFilt::ordByEstFinishDt: si = CMPSIGN(p1->EstFinishDtm, p2->EstFinishDtm); break;
			case PrjTaskFilt::ordByFinishDt: si = CMPSIGN(p1->FinishDtm, p2->FinishDtm); break;
			case PrjTaskFilt::ordByCreator: 
				{
					SString & r_nm1 = SLS.AcquireRvlStr();
					SString & r_nm2 = SLS.AcquireRvlStr();
					GetPersonName(p1->CreatorID, r_nm1); 
					GetPersonName(p2->CreatorID, r_nm2);
					si = r_nm1.CmpNC(r_nm2);
				}
				break;
			case PrjTaskFilt::ordByEmployer: 
				{
					SString & r_nm1 = SLS.AcquireRvlStr();
					SString & r_nm2 = SLS.AcquireRvlStr();
					GetPersonName(p1->EmployeeID, r_nm1); 
					GetPersonName(p2->EmployeeID, r_nm2);
					si = r_nm1.CmpNC(r_nm2);
				}
				break;
			case PrjTaskFilt::ordByClient: 
				{
					SString & r_nm1 = SLS.AcquireRvlStr();
					SString & r_nm2 = SLS.AcquireRvlStr();
					GetPersonName(p1->ClientID, r_nm1); 
					GetPersonName(p2->ClientID, r_nm2);
					si = r_nm1.CmpNC(r_nm2);
				}
				break;
			case PrjTaskFilt::ordByCode: 
				si = stricmp866(p1->Code, p2->Code);
				break;
			default:
				si = CMPSIGN(p1->Dtm, p2->Dtm); 
				break;
		}
	}
	return si;
}

int PPViewPrjTask::ProcessCommand(uint ppvCmd, const void * pHdr, PPViewBrowser * pBrw)
{
	int    ok = 0;
	if(ppvCmd == PPVCMD_QUERYDATASOURCETYPE) {
		ok = IsInMemView() ? PPView::datasourcetypeArray : PPView::datasourcetypeDBQuery;
	}
	else {
		PPIDArray id_list;
		PPID   id = (pHdr) ? *static_cast<const PPID *>(pHdr) : 0;
		PPID   temp_id;
		/*
		if(ppvCmd == PPVCMD_PRINT || Filt.TabType == PrjTaskFilt::crstNone) {
			if(ppvCmd != PPVCMD_ADDITEM)
				ok = PPView::ProcessCommand(ppvCmd, pHdr, pBrw);
			else
				ok = -2;
		}
		else if(ppvCmd == PPVCMD_EDITITEM)
			ok = -2;
		*/
		if(ppvCmd == PPVCMD_EDITITEM && P_Ct)
			ok = -2;
		else
			ok = PPView::ProcessCommand(ppvCmd, pHdr, pBrw);
		if(ok == -2) {
			switch(ppvCmd) {
				/*
				case PPVCMD_ADDITEM:
					ok = (TodoObj.Edit(&(temp_id = 0), GetEditExtraParam()) == cmOK) ? 1 : -1;
					if(ok > 0)
						id_list.add(temp_id);
					break;
				*/
				case PPVCMD_ADDBYSAMPLE:
					ok = TodoObj.AddBySample(&(temp_id = 0), id);
					if(ok > 0)
						id_list.add(temp_id);
					break;
				case PPVCMD_BUILD:
					ok = CreateByTemplate();
					break;
				case PPVCMD_CHANGEFILT:
					{
						STimeChunkBrowser * p_brw = PPFindLastTimeChunkBrowser();
						ok = ChangeFilt(0, pBrw);
						if(p_brw)
							if(ok == 2) {
								PPCloseBrowser(p_brw);
								TimeChunkBrowser();
								::SetFocus(pBrw->H());
							}
							else if(ok > 0)
								p_brw->UpdateData();
					}
					break;
				case PPVCMD_EDITITEM:
					if(P_Ct) {
						uint   tab_idx = pBrw ? pBrw->GetCurColumn() : 0;
						PPID   tab_id = 0;
						DBFieldList fld_list; // realy const, do not modify
						int    r = (tab_idx > 0) ? P_Ct->GetTab(tab_idx - 1, &tab_id) : 1;
						if(r > 0 && P_Ct->GetIdxFields(id, &fld_list) > 0)
							ViewCrosstabDetail(tab_id, &fld_list);
					}
					break;
				case PPVCMD_EDITBILLPOOL:
					ViewBillsByPool(PPASS_TODOBILLPOOL, id);
					break;
				case PPVCMD_TRANSMIT:
					ok = -1;
					Transmit(0, 0);
					break;
				case PPVCMD_EXPORTVCAL:
					ok = -1;
					Transmit(0, 2);
					break;
				case PPVCMD_LINKTASKS:
					if(id) {
						PPIDArray task_list;
						PPViewPrjTask * p_v = new PPViewPrjTask;
						PrjTaskFilt  lt_flt;
						lt_flt.Kind = TODOKIND_TASK;
						lt_flt.LinkTaskID = id;
						PPWaitStart();
						TodoObj.GetLinkTasks(id, &task_list);
						if(p_v->Init_(&lt_flt) && p_v->Browse(false)) {
							TodoObj.GetLinkTasks(id, &id_list);
							{ // @v12.8.8
								uint  i = task_list.getCount();
								if(i) do {
									const  PPID iter_id = task_list.get(--i);
									if(id_list.freeByKey(iter_id, 0) > 0)
										task_list.atFree(i);
								} while(i);
							}
							/* @v12.8.8 for(int i = (int)task_list.getCount()-1; i >= 0; i--)
								if(id_list.freeByKey(task_list.at(i), 0) > 0)
									task_list.atFree(i);*/
							id_list.add(&task_list);
							ok = id_list.getCount() ? 1 : -1;
						}
						else
							PPError();
						delete p_v;
					}
					break;
				case PPVCMD_DELETEALL:
					ok = ChangeTasks(&id_list);
					break;
				case PPVCMD_EDITLINKTASK:
					{
						PrjTaskTbl::Rec  pt_rec;
						if(id && TodoObj.Search(id, &pt_rec) > 0 && pt_rec.LinkTaskID) {
							ok = (TodoObj.Edit(&pt_rec.LinkTaskID, 0) == cmOK) ? 1 : -1;
							if(ok > 0)
								id_list.add(pt_rec.LinkTaskID);
						}
					}
					break;
				case PPVCMD_TIMEGRAPH:
					ok = -1;
					TimeChunkBrowser();
					break;
				case PPVCMD_MOUSEHOVER:
					{
						if(Filt.TabType == PrjTaskFilt::crstNone) {
							BrowserDef * p_def = pBrw->getDef();
							int    col = p_def ? (p_def->getCount()-1) : -1;
							long   h = 0;
							if(pBrw->ItemByMousePos(&h, 0) && col > 0 && h == col) {
								PPPrjTaskPacket pt_pack;
								ok = -1;
								if(id && TodoObj.GetPacket(id, &pt_pack) > 0 && (pt_pack.SDescr.Len() || pt_pack.SMemo.Len())) {
									SString buf;
									(buf = pt_pack.SDescr).ReplaceChar('\n', ' ').ReplaceChar('\r', ' ');
									if(pt_pack.SMemo.Len()) {
										SString word;
										SString memo;
										PPLoadStringS("memo", word).Colon().CR();
										(memo = pt_pack.SMemo).ReplaceChar('\n', ' ').ReplaceChar('\r', ' ');
										buf.CR().CR().Cat(word).Cat(memo);
									}
									PPTooltipMessage(buf, pBrw->H(), 10000, 0, SMessageWindow::fStdOnMouseOptions);
								}
							}
						}
					}
					break;
			}
		}
		if(ok > 0) {
			if(oneof7(ppvCmd, PPVCMD_ADDITEM, PPVCMD_EDITITEM, PPVCMD_DELETEITEM, PPVCMD_ADDBYSAMPLE, PPVCMD_LINKTASKS, PPVCMD_DELETEALL, PPVCMD_EDITLINKTASK)) {
				if(IsInMemView()) {
					AryBrowserDef * p_def = pBrw ? static_cast<AryBrowserDef *>(pBrw->getDef()) : 0;
					if(p_def) {
						PPID   last_id = 0;
						LongArray local_id_list;
						const  int gluor = GetLastUpdatedObjects(0, local_id_list);
						id_list.add(&local_id_list);
						if(id_list.getCount()) {
							id_list.sortAndUndup();
							PrjTaskTbl::Rec rec;
							bool   do_sort = false;
							for(uint i = 0; i < id_list.getCount(); i++) {
								last_id = id_list.get(i);
								if(TodoObj.Search(last_id, &rec) > 0) {
									if(ppvCmd == PPVCMD_ADDITEM) {
										MakeInternalEntry(rec, true/*forceAppend*/, *P_DsList);
										do_sort = true;
									}
									else if(ppvCmd == PPVCMD_EDITITEM) {
										MakeInternalEntry(rec, false/*forceAppend*/, *P_DsList);
										do_sort = true;
									}
								}
								else {
									RemooveInternalEntry(last_id, *P_DsList);
								}
								TodoObj.Dirty(last_id);
							}
							if(do_sort) {
								P_DsList->sort2(PTR_CMPFUNC(PPViewPrjTask_InternalViewItem_ByFilt), this);
							}
						}
						if(last_id) {
							{
								SArray * p_array = P_DsList ? new SArray(*P_DsList) : new SArray(sizeof(InternalViewItem));
								p_def->setArray(p_array, 0, 1);
							}
							if(ppvCmd != PPVCMD_DELETEITEM)
								pBrw->search2(&last_id, CMPF_LONG, srchFirst, 0, nullptr);
						}
					}
				}
				else {
					if(!oneof4(ppvCmd, PPVCMD_ADDBYSAMPLE, PPVCMD_ADDITEM, PPVCMD_LINKTASKS, PPVCMD_EDITLINKTASK))
						id_list.add(id);
					LongArray local_id_list;
					const  int gluor = GetLastUpdatedObjects(0, local_id_list);
					id_list.add(&local_id_list);
					if(id_list.getCount()) {
						id_list.sortAndUndup();
						if(UpdateTempTable(&id_list, 1) > 0) {
							UpdateTimeBrowser(0);
							if(ppvCmd != PPVCMD_DELETEITEM) {
								const  PPID last_id = id_list.getLast();
								pBrw->search2(&last_id, CMPF_LONG, srchFirst, 0, nullptr);
							}
						}
					}
				}
			}
		}
	}
	return ok;
}

int PPViewPrjTask::HandleNotifyEvent(int kind, const PPNotifyEvent * pEv, PPViewBrowser * pBrw, void * extraProcPtr)
{
	int    ok = -1, update = 0;
	if(pEv) {
		PPIDArray id_list;
		if(pEv->IsFinish() && kind == PPAdviseBlock::evTodoChanged && UpdateTaskList.getCount())
			update = 1;
		else if(kind == PPAdviseBlock::evTodoChanged)
			UpdateTaskList.addUnique(pEv->ObjID);
		ok = 1;
	}
	if(ok > 0 && update && pBrw) {
		if(UpdateTempTable(&UpdateTaskList, 1) > 0) {
			pBrw->Refresh();
			UpdateTimeBrowser(0);
		}
		UpdateTaskList.freeAll();
	}
	return ok;
}

void PPViewPrjTask::PreprocessBrowser(PPViewBrowser * pBrw)
{
	if(pBrw) {
		// @v12.6.1 {
		pBrw->SetDefUserProc([](SBrowserDataProcBlock * pBlk) -> int
			{
				return (pBlk && pBlk->ExtraPtr) ? static_cast<PPViewPrjTask *>(pBlk->ExtraPtr)->_GetDataForBrowser(pBlk) : 0;				
			}, this);
		// } @v12.6.1 
		CALLPTRMEMB(pBrw, Advise(PPAdviseBlock::evTodoChanged, 0, PPOBJ_PRJTASK, 0));
	}
}
//
//
//
int ViewPrjTask(const PrjTaskFilt * pFilt) { return PPView::Execute(PPVIEW_PRJTASK, pFilt, PPView::exefModeless, 0); }

int ViewPrjTask_ByStatus()
{
	PrjTaskFilt filt;
	PPObjPerson::GetCurUserPerson(&filt.EmployerID, 0);
	filt.Flags = PrjTaskFilt::fUnviewedEmployerOnly;
	filt.Kind  = TODOKIND_TASK;
	for(uint i = 0; i < 5; i++) {
		filt.PriorList[i]  = i + 1;
		if(i != 1 && i != 4)
			filt.StatusList[i] = i + 1;
	}
	static_cast<PPApp *>(APPL)->LastCmd = cmPrjTask;
	return ViewPrjTask(&filt);
}

int ViewPrjTask_ByReminder()
{
	int    ok = -1;
	PPProjectConfig cfg;
	if(PPObjProject::ReadConfig(&cfg) > 0 && cfg.Flags & PRJCFGF_INCOMPLETETASKREMIND) {
		PrjTaskFilt filt;
		const  LDATE now_dt = getcurdate_();
		filt.StartPeriod.Set(now_dt, plusdate(now_dt, abs(cfg.RemindPrd.low)));
		if(cfg.RemindPrd.low != cfg.RemindPrd.upp) {
			filt.StartPeriod.low = plusdate(now_dt, -abs(cfg.RemindPrd.upp));
		}
		PPObjPerson::GetCurUserPerson(&filt.EmployerID, 0);
		filt.Kind  = TODOKIND_TASK;
		for(uint i = 0; i < 5; i++) {
			filt.PriorList[i] = i + 1;
			if(i != 1 && i != 4)
				filt.StatusList[i] = i + 1;
		}
		static_cast<PPApp *>(APPL)->LastCmd = cmPrjTask;
		ok = ViewPrjTask(&filt);
	}
	return ok;
}
//
//
//
PPViewPrjTask::PrjTaskTimeChunkGrid::PrjTaskTimeChunkGrid(PPViewPrjTask * pV) : STimeChunkGrid(), P_View(pV)
{
}

PPViewPrjTask::PrjTaskTimeChunkGrid::~PrjTaskTimeChunkGrid()
{
}

int PPViewPrjTask::PrjTaskTimeChunkGrid::GetText(int item, long id, SString & rBuf)
{
	int    ok = -1;
	if(item == iTitle) {
		rBuf = "TEST";
		ok = 1;
	}
	else if(item == iRow) {
		if(id < 0)
			ok = 1;
		else
			ok = STimeChunkGrid::GetText(item, id, rBuf);
	}
	else if(item == iChunk)
		ok = P_View->GetTimeGridItemText(id, rBuf);
	return ok;
}

int PPViewPrjTask::GetTimeGridItemText(PPID taskID, SString & rBuf)
{
	int    ok = -1;
	PPPrjTaskPacket pack;
	if(TodoObj.GetPacket(taskID, &pack) > 0) {
		if(pack.SDescr.NotEmptyS()) {
			rBuf = pack.SDescr;
			ok = 1;
		}
		else {
			if(Filt.Order == PrjTaskFilt::ordByClient) {
				if(pack.Rec.EmployeeID) {
					GetPersonName(pack.Rec.EmployeeID, rBuf);
					ok = 1;
				}
			}
			else {
				if(pack.Rec.ClientID) {
					GetPersonName(pack.Rec.ClientID, rBuf);
					ok = 1;
				}
			}
			if(ok < 0) {
				if(pack.SMemo.NotEmptyS()) {
					rBuf = pack.SMemo;
					ok = 1;
				}
			}
		}
	}
	return ok;
}

SString & PPViewPrjTask::GetItemDescr(PPID id, SString & rBuf) { return TodoObj.GetItemDescr(id, rBuf); }
SString & PPViewPrjTask::GetItemMemo(PPID id, SString & rBuf) { return TodoObj.GetItemMemo(id, rBuf); }

int PPViewPrjTask::EditTimeGridItem(PPID * pID, PPID rowID, const LDATETIME & rDtm)
{
	int    ok = -1;
	PPIDArray id_list;
	THROW(TodoObj.CheckRightsModByID(pID));
	if(*pID) {
		//
		// Редактировать элемент
		//
		if(TodoObj.Edit(pID, 0) == cmOK) {
			id_list.add(*pID);
			UpdateTempTable(&id_list, 1);
			ok = 1;
		}
	}
	else if(rDtm.d) {
		//
		// Создать элемент
		//
		PPPrjTaskPacket pack;
		PPID   cli_id = (Filt.Order == PrjTaskFilt::ordByClient) ? rowID : 0;
		PPID   emp_id = (Filt.Order == PrjTaskFilt::ordByClient) ? 0 : rowID;
		THROW(TodoObj.InitPacket_(pack, TODOKIND_TASK, Filt.ProjectID, cli_id, emp_id, 1));
		pack.Rec.StartDt = rDtm.d;
		pack.Rec.StartTm = rDtm.t;
		while(ok < 0 && TodoObj.EditDialog(&pack) > 0)
			if(TodoObj.PutPacket(pID, &pack, 1)) {
				id_list.add(*pID);
				UpdateTempTable(&id_list, 1);
				ok = 1;
			}
			else
				PPError();
	}
	CATCHZOKPPERR
	return ok;
}

int PPViewPrjTask::PrjTaskTimeChunkGrid::Edit(int item, long rowID, const LDATETIME & rTm, long * pID)
{
	int    ok = -1;
	if(item == iChunk)
		ok = P_View->EditTimeGridItem(pID, rowID, rTm);
	return -1;
}

int PPViewPrjTask::PrjTaskTimeChunkGrid::MoveChunk(int mode, long id, long rowId, const STimeChunk & rNewChunk)
{
	return -1;
}

int PPViewPrjTask::UpdateTimeBrowser(int destroy)
{
	return PPView::UpdateTimeBrowser(&Grid, 0, destroy);
}

int PPViewPrjTask::TimeChunkBrowser()
{
	UpdateTimeBrowser(1);
	PPTimeChunkBrowser * p_brw = new PPTimeChunkBrowser;
	STimeChunkBrowser::Param p;
	InitSTimeChunkBrowserParam("PPViewPrjTask", &p);
	p.Quant = 3600;
	p.PixQuant = 5;
	p.PixRow = 12;
	p.PixRowMargin = 4;
	p.HdrLevelHeight = 20;
	//p.DefBounds.Set(Filt.Period.Start.d, plusdate(Filt.Period.Finish.d, 30));
	if(Filt.EmployerID)
		p.ViewType = STimeChunkBrowser::Param::vHourDay;
	p_brw->SetBmpId(STimeChunkBrowser::bmpModeGantt, BM_TIMEGRAPH_GANTT);
	p_brw->SetBmpId(STimeChunkBrowser::bmpModeHourDay, BM_TIMEGRAPH_HOURDAY);
	p_brw->SetBmpId(STimeChunkBrowser::bmpBack, BM_BACK);
	p_brw->SetParam(&p);
	p_brw->SetData(&Grid, 0);
	p_brw->SetResID(static_cast<PPApp *>(APPL)->LastCmd);
	InsertView(p_brw);
	return 1;
}
//
// Implementation of PPALDD_PrjTask
//
PPALDD_CONSTRUCTOR(PrjTask)
{
	if(Valid) {
		AssignHeadData(&H, sizeof(H));
		Extra[0].Ptr = new PPObjPrjTask;
	}
}

PPALDD_DESTRUCTOR(PrjTask)
{
	Destroy();
	delete static_cast<PPObjPrjTask *>(Extra[0].Ptr);
}

int PPALDD_PrjTask::InitData(PPFilt & rFilt, long rsrv)
{
	int    ok = -1;
	if(rFilt.ID == H.ID)
		ok = DlRtm::InitData(rFilt, rsrv);
	else {
		MEMSZERO(H);
		H.ID = rFilt.ID;
		PPPrjTaskPacket pack;
		if(rFilt.ID && static_cast<PPObjPrjTask *>(Extra[0].Ptr)->GetPacket(rFilt.ID, &pack) > 0) {
			H.ID  = pack.Rec.ID;
			H.Kind        = pack.Rec.Kind;
			H.ProjectID   = pack.Rec.ProjectID;
			H.CreatorID   = pack.Rec.CreatorID;
			H.GroupID     = pack.Rec.GroupID;
			H.EmployerID  = pack.Rec.EmployeeID;
			H.ClientID    = pack.Rec.ClientID;
			H.DlvrAddrID  = pack.Rec.DlvrAddrID;
			H.BillArID    = pack.Rec.BillArID;
			H.TemplateID  = pack.Rec.TemplateID;
			H.LinkTaskID  = pack.Rec.LinkTaskID;
			H.Dt  = pack.Rec.Dt;
			H.Tm  = pack.Rec.Tm;
			H.StartDt     = pack.Rec.StartDt;
			H.StartTm     = pack.Rec.StartTm;
			H.EstFinishDt = pack.Rec.EstFinishDt;
			H.EstFinishTm = pack.Rec.EstFinishTm;
			H.FinishDt    = pack.Rec.FinishDt;
			H.FinishTm    = pack.Rec.FinishTm;
			H.Priority    = pack.Rec.Priority;
			H.Status      = pack.Rec.Status;
			H.Amount      = pack.Rec.Amount;
			H.DrPrd       = pack.Rec.DrPrd;
			H.DrKind      = pack.Rec.DrKind;
			H.DrDetail    = pack.Rec.DrDetail;
			H.Flags       = pack.Rec.Flags;

			SString temp_buf;
			STRNSCPY(H.PriorText, PPObjPrjTask::GetPriorText(pack.Rec.Priority, temp_buf));
			STRNSCPY(H.StatusText, PPObjPrjTask::GetStatusText(pack.Rec.Status, temp_buf));

			STRNSCPY(H.Code,  pack.Rec.Code);
			STRNSCPY(H.Descr, pack.SDescr);
			STRNSCPY(H.Memo,  pack.SMemo);
			ok = 1;
		}
		if(!DlRtm::InitData(rFilt, rsrv))
			ok = 0;
	}
	return ok;
}
//
// Implementation of PPALDD_PrjTaskView
//
PPALDD_CONSTRUCTOR(PrjTaskView)
{
	if(Valid) {
		AssignHeadData(&H, sizeof(H));
		AssignDefIterData(&I, sizeof(I));
	}
}

PPALDD_DESTRUCTOR(PrjTaskView) { Destroy(); }

int PPALDD_PrjTaskView::InitData(PPFilt & rFilt, long rsrv)
{
	INIT_PPVIEW_ALDD_DATA_U(PrjTask, rsrv);
	H.FltKind       = p_filt->Kind;
	H.FltProjectID  = p_filt->ProjectID;
	H.FltClientID   = p_filt->ClientID;
	H.FltEmployerID = p_filt->EmployerID;
	H.FltTemplateID = p_filt->TemplateID;
	H.FltCreatorID  = p_filt->CreatorID;

	H.FltPeriod_beg = p_filt->Period.low;
	H.FltPeriod_end = p_filt->Period.upp;
	H.FltStart_beg  = p_filt->StartPeriod.low;
	H.FltStart_end  = p_filt->StartPeriod.upp;
	H.FltEstFn_beg  = p_filt->EstFinishPeriod.low;
	H.FltEstFn_end  = p_filt->EstFinishPeriod.upp;
	H.FltFn_beg     = p_filt->FinishPeriod.low;
	H.FltFn_end     = p_filt->FinishPeriod.upp;
	H.FltFlags      = p_filt->Flags;

	SString temp_buf;
	STRNSCPY(H.FltPriorList, p_filt->GetPriorListText(temp_buf));
	STRNSCPY(H.FltStatusList, p_filt->GetStatusListText(temp_buf));

	return DlRtm::InitData(rFilt, rsrv);
}

int PPALDD_PrjTaskView::InitIteration(PPIterID iterId, int sortId, long rsrv)
{
	INIT_PPVIEW_ALDD_ITER(PrjTask);
}

int PPALDD_PrjTaskView::NextIteration(PPIterID iterId)
{
	START_PPVIEW_ALDD_ITER(PrjTask);
	I.TodoID  = item.ID;
	I.TemplID = item.TemplateID;
	I.LinkID  = item.LinkTaskID;
	FINISH_PPVIEW_ALDD_ITER();
}

void PPALDD_PrjTaskView::Destroy() { DESTROY_PPVIEW_ALDD(PrjTask); }
//
// Implementation of PPALDD_PrjTaskViewCt
//
PPALDD_CONSTRUCTOR(PrjTaskViewCt)
{
	if(Valid) {
		AssignHeadData(&H, sizeof(H));
		AssignDefIterData(&I, sizeof(I));
	}
}

PPALDD_DESTRUCTOR(PrjTaskViewCt) { Destroy(); }

int PPALDD_PrjTaskViewCt::InitData(PPFilt & rFilt, long rsrv)
{
	INIT_PPVIEW_ALDD_DATA_U(PrjTask, rsrv);
	H.FltKind       = p_filt->Kind;
	H.FltProjectID  = p_filt->ProjectID;
	H.FltClientID   = p_filt->ClientID;
	H.FltEmployerID = p_filt->EmployerID;
	H.FltTemplateID = p_filt->TemplateID;
	H.FltCreatorID  = p_filt->CreatorID;

	H.FltPeriod_beg = p_filt->Period.low;
	H.FltPeriod_end = p_filt->Period.upp;
	H.FltStart_beg  = p_filt->StartPeriod.low;
	H.FltStart_end  = p_filt->StartPeriod.upp;
	H.FltEstFn_beg  = p_filt->EstFinishPeriod.low;
	H.FltEstFn_end  = p_filt->EstFinishPeriod.upp;
	H.FltFn_beg     = p_filt->FinishPeriod.low;
	H.FltFn_end     = p_filt->FinishPeriod.upp;
	H.FltFlags      = p_filt->Flags;

	SString temp_buf, idx_fld, tab_fld;
	STRNSCPY(H.FltPriorList, p_filt->GetPriorListText(temp_buf));
	STRNSCPY(H.FltStatusList, p_filt->GetStatusListText(temp_buf));
	if(p_filt->TabType == PrjTaskFilt::crstDateHour) {
		PPLoadString("date", idx_fld);
		idx_fld.Transf(CTRANSF_INNER_TO_OUTER);
		PPGetWord(PPWORD_HOUR, 1, tab_fld);
	}
	else if(oneof2(p_filt->TabType, PrjTaskFilt::crstClientDate, PrjTaskFilt::crstEmployerDate)) {
		PPLoadString(((p_filt->TabType == PrjTaskFilt::crstEmployerDate) ? "executor" : "client"), idx_fld);
		idx_fld.Transf(CTRANSF_INNER_TO_OUTER);
		PPLoadString("date", tab_fld);
		tab_fld.Transf(CTRANSF_INNER_TO_OUTER);
	}
	else if(p_filt->TabType == PrjTaskFilt::crstClientEmployer) {
		PPLoadString("client", idx_fld);
		idx_fld.Transf(CTRANSF_INNER_TO_OUTER);
		PPLoadString("executor", tab_fld);
		tab_fld.Transf(CTRANSF_INNER_TO_OUTER);
	}
	idx_fld.Transf(CTRANSF_OUTER_TO_INNER).CopyTo(H.IdxFld, sizeof(H.IdxFld));
	tab_fld.Transf(CTRANSF_OUTER_TO_INNER).CopyTo(H.TabFld, sizeof(H.TabFld));
	return DlRtm::InitData(rFilt, rsrv);
}

int PPALDD_PrjTaskViewCt::InitIteration(PPIterID iterId, int sortId, long rsrv)
{
	INIT_PPVIEW_ALDD_ITER(PrjTask);
}

int PPALDD_PrjTaskViewCt::NextIteration(PPIterID iterId)
{
	START_PPVIEW_ALDD_ITER(PrjTask);
	const PrjTaskFilt * p_filt = static_cast<const PrjTaskFilt *>(p_v->GetBaseFilt());
	SString idx_name, tab_name;
	if(p_filt->TabType == PrjTaskFilt::crstDateHour) {
		idx_name.Cat(item.StartDt);
		tab_name.Printf("%02ld:00", item.ID);
	}
	else if(oneof2(p_filt->TabType, PrjTaskFilt::crstClientDate, PrjTaskFilt::crstEmployerDate)) {
		LDATE dt = ZERODATE;
		GetPersonName((p_filt->TabType == PrjTaskFilt::crstEmployerDate) ? item.EmployeeID : item.ClientID, idx_name);
		dt.v = item.ID;
		tab_name.Cat(dt);
	}
	else if(p_filt->TabType == PrjTaskFilt::crstClientEmployer) {
		GetPersonName(item.ClientID, idx_name);
		GetPersonName(item.ID, tab_name);
	}
	idx_name.CopyTo(I.IdxName, sizeof(I.IdxName));
	tab_name.CopyTo(I.TabName, sizeof(I.TabName));
	I.Value = item.Dt.v;
	FINISH_PPVIEW_ALDD_ITER();
}

void PPALDD_PrjTaskViewCt::Destroy() { DESTROY_PPVIEW_ALDD(PrjTask); }
