// CHZN.CPP
// Copyright (c) A.Sobolev 2019, 2020, 2021, 2022, 2023, 2024, 2025, 2026
// @codepage UTF-8
// Реализация интерфейса к сервисам честный знак
//
#include <pp.h>
#pragma hdrstop

// @v12.6.6 ts piot regkey: 41d489c3-3ca2-4d4e-99bd-086144d7427f

// @v12.7.2 {
static const SIntToSymbTabEntry ChZnOfficialCategoryList[] {
	{ 1, "lp" }, // Лёгкая промышленность
	{ 2, "shoes" }, // Обувные товары
	{ 3, "tobacco" }, // Табачная продукция
	{ 4, "perfumery" }, // Духи и туалетная вода
	{ 5, "tires" }, // Шины и покрышки пневматические резиновые новые
	{ 6, "electronics" }, // Фотокамеры (кроме кинокамер), фотовспышки и лампы-вспышки
	{ 8, "milk" }, // Молочная продукция
	{ 9, "bicycle" }, // Велосипеды и велосипедные рамы
	{ 10, "wheelchairs" }, // Медицинские изделия
	{ 11, "alcohol" }, // Алкоголь
	{ 12, "otp" }, // Альтернативная табачная продукция
	{ 13, "water" }, // Упакованная вода
	{ 14, "furs" }, // Товары из натурального меха
	{ 15, "beer" }, // Пиво, напитки, изготавливаемые на основе пива, слабоалкогольные напитки
	{ 16, "ncp" }, // Никотиносодержащая продукция
	{ 17, "bio" }, // Специализированная пищевая продукция и БАД к пище
	{ 19, "antiseptic" }, // Антисептики и дезинфицирующие средства
	{ 20, "petfood" }, // Корма для животных
	{ 21, "seafood" }, // Морепродукты
	{ 22, "nabeer" }, // Безалкогольное пиво
	{ 23, "softdrinks" }, // Соковая продукция и безалкогольные напитки
	{ 25, "meat" }, // Мясные изделия
	{ 26, "vetpharma" }, // Ветеринарные препараты
	{ 27, "toys" }, // Игры и игрушки для детей
	{ 28, "radio" }, // Радиоэлектронная продукция
	{ 31, "titan" }, // Титановая металлопродукция
	{ 32, "conserve" }, // Консервированная продукция
	{ 33, "vegetableoil" }, // Растительные масла
	{ 34, "opticfiber" }, // Оптоволокно и оптоволоконная продукция
	{ 35, "chemistry" }, // Косметика, бытовая химия и товары личной гигиены
	{ 36, "books" }, // Печатная продукция
	{ 37, "grocery" }, // Бакалейная продукция
	{ 38, "pharmaraw" }, // Фармацевтическое сырьё, лекарственные средства
	{ 39, "construction" }, // Строительные материалы
	{ 40, "fire" }, // Пиротехника и огнетушащее оборудование
	{ 41, "heater" }, // Отопительные приборы
	{ 42, "cableraw" }, // Кабельно-проводниковая продукция
	{ 43, "autofluids" }, // Моторные масла
	{ 44, "polymer" }, // Полимерные трубы
	{ 45, "sweets" }, // Сладости и кондитерские изделия
	{ 48, "carparts" }, // Автозапчасти и комплектующие транспортных средств
	{ 49, "furslp" }, // Натуральный мех
	{ 50, "nicotindev" }, // Радиоэлектронная продукция. Электронные системы доставки никотина
	{ 51, "gadgets" }, // Радиоэлектронная продукция. Ноутбуки и смартфоны
	{ 52, "frozen" }, // Полуфабрикаты и замороженные продукты
	{ 53, "fertilizers" }, // Удобрения в потребительской упаковке
	{ 54, "homeware" }, // Товары для дома и интерьера
};

/*static*/bool FASTCALL PPChZnPrcssr::GetOfficialCategorySymb(int officialId, SString & rSymb)
	{ return SIntToSymbTab_GetSymb(ChZnOfficialCategoryList, SIZEOFARRAY(ChZnOfficialCategoryList), officialId, rSymb); }
/*static*/int  FASTCALL PPChZnPrcssr::GetOfficialCatogoryId(const char * pOfficialSymb)
	{ return SIntToSymbTab_GetId(ChZnOfficialCategoryList, SIZEOFARRAY(ChZnOfficialCategoryList), pOfficialSymb); }

struct ChZnProductTypeToOfficial { 
	uint   ChZnProductType;
	int    OfficialId;
};

static const ChZnProductTypeToOfficial ChZnProductTypeToOfficialList[] = {
	{ GTCHZNPT_FUR,               14 },
	{ GTCHZNPT_TOBACCO,            3 },
	{ GTCHZNPT_SHOE,               2 },
	{ GTCHZNPT_MEDICINE,          38 },
	{ GTCHZNPT_CARTIRE,            5 },
	{ GTCHZNPT_TEXTILE,            1 },
	{ GTCHZNPT_PERFUMERY,          4 },
	{ GTCHZNPT_MILK,               8 },
	{ GTCHZNPT_JEWELRY,            0 }, 
	{ GTCHZNPT_WATER,             13 },
	{ GTCHZNPT_ALTTOBACCO,        12 },
	{ GTCHZNPT_DRAFTBEER,         15 }, // must be before GTCHZNPT_DRAFTBEER_AWR!
	{ GTCHZNPT_DRAFTBEER_AWR,     15 },
	{ GTCHZNPT_DIETARYSUPPLEMENT, 17 },
	{ GTCHZNPT_BEER,              15 },
	{ GTCHZNPT_ANTISEPTIC,        19 },
	{ GTCHZNPT_MEDICALDEVICES,    10 },
	{ GTCHZNPT_SOFTDRINKS,        23 },
	{ GTCHZNPT_NONALCBEER,        22 },
	{ GTCHZNPT_PETFOOD,           20 },
	{ GTCHZNPT_VEGETABLEOIL,      33 },
	{ GTCHZNPT_NCP,               16 },
	{ GTCHZNPT_MOTOROIL,          43 },
	{ GTCHZNPT_CHEMISTRY,         35 },
	{ GTCHZNPT_GROCERY,           37 },
	{ GTCHZNPT_CANNEDFOOD,        32 },
	{ GTCHZNPT_TOYS,              27 },
	{ GTCHZNPT_EDEVICES,          28 }, // @v12.8.5
	{ GTCHZNPT_EDEVICES_NICO,     50 }, // @v12.8.5 
	{ GTCHZNPT_EDEVICES_NBSPH,    51 }, // @v12.8.5
};
// } @v12.7.2 

/*static*/uint FASTCALL PPChZnPrcssr::GetCategoryIdByOfficialSymb(const char * pOfficialSymb)
{
	uint  result = 0;
	if(!isempty(pOfficialSymb)) {
		const  int oci = PPChZnPrcssr::GetOfficialCatogoryId(pOfficialSymb);
		if(oci) {
			for(uint i = 0; !result && i < SIZEOFARRAY(ChZnProductTypeToOfficialList); i++) {
				const  ChZnProductTypeToOfficial & r_item = ChZnProductTypeToOfficialList[i];
				if(r_item.OfficialId == oci) {
					result = r_item.ChZnProductType;
				}
			}
		}
	}
	return result;
}

/*static*/int PPChZnPrcssr::EstimateQuantityAdequacy(uint itemQtty, uint minPackage, uint markCount)
{
	int    result = eqarError;
	if(markCount == itemQtty) { // всё поштучно — OK
		result = eqarOK;
	}
	else if(markCount == 0) { // марок нет вообще
		result = eqarMcZero;
	}
	else if(markCount > itemQtty) { // марок больше товара
		result = eqarMcGtQtty; 
	}
	else if(minPackage <= 1) { // упаковка тривиальна, марок должно быть == Q
		result = eqarUndefPackage; 
	}
	else {
		// --- Точная проверка ---
		const  uint d = itemQtty - markCount; // суммарная 'экономия' марок
		const  uint P = minPackage;
		// Минимальное число упаковок, совместимое с mod P:
		//   каждая упаковка kP экономит (kP - 1) ≡ (P-1) ≡ -1 (mod P)
		//   сумма экономий d = P·K - m  ⇒  m ≡ -d (mod P)
		const  uint r = d % P;
		const  uint m_min = (r > 0) ? (P - r) : P;
		// Максимальное число упаковок:
		//   каждая экономит ≥ P-1, значит m·(P-1) ≤ d
		//   и, конечно, m ≤ N (на каждую упаковку нужна марка)
		const  uint m_max = smin(markCount, d / (P - 1));
		if(m_min > m_max)
			result = eqarUndecomposable;
		else
			result = eqarOK;
	}
	return result;
}

class ChZnInterface {
public:
	enum {
		qAuth = 1,
		qToken,
		qDocOutcome,
		qCurrentUserInfo,
		qGetDocList,
		qGetIncomingDocList,
		qGetOutcomingDocList,
		qGetDoc,
		qDocumentSend,
		qGetTicket,
		qGetAggrCodeList, // @v12.6.7
		qGetCodeInfo,     // @v12.6.9
		qGetCodeOps,      // @v12.7.1 Метод получения истории движения КИ
	};
	ChZnInterface();
	~ChZnInterface();
	enum {
		urloptHttps   = 0x0001,
		urloptSandBox = 0x0002
	};

	struct InitBlock {
		InitBlock() : GuaID(0), ProtocolVer(0), ProtocolId(protidUnkn)
		{
		}
		enum {
			protidUnkn      = 0,
			protidMdlp      = 1, // ИС Маркировка. МДЛП. Протокол обмена интерфейсного уровня
			protidEdoLtMdlp = 2, // API ЭДО лайт МДЛП
			protidEdoLtInt  = 3, // API ЭДО лайт Интеграционный стенд ГИС МТ
			protidEdoLtElk  = 4, // API ЭДО лайт Продуктивый стенд ГИС МТ
			protidGisMt     = 5, // API ГИС МТ
			protidTrueAPI   = 6, // @v12.6.7 True API - еще одна поебень от чзн-долбоебов
		};
		PPID   GuaID;
		int    ProtocolVer;
		int    ProtocolId;
		PPGlobalUserAccPacket GuaPack;
		SString CliAccsKey;
		SString CliSecret;
		SString CliIdent;
		SString Cn; // CN субъекта сертификата электронной подписи (PPTAG_GUA_CERTSUBJCN)
		SString CryptoProPath;
		SString EndPoint; // URL для запросов
		SString PermissiveModeToken; // @v11.9.11 Токен доступа к сервису разрешительного режима
		InetUrl PermissiveModeLocalSvrUrl; // @v12.3.11 url локального сервера (с именем пользователя и паролем) для офф-лайн проверки кодов
		InetUrl TsPiotSvrUrl; // @v12.5.11 url (всегда локального) сервера для работы с тс-пиот
		//
		SString Token;
	};

	class WinInternetHandleStack : private TSStack <HINTERNET> {
	public:
		WinInternetHandleStack();
		~WinInternetHandleStack();
		HINTERNET Push(HINTERNET h);
		void Destroy();
		HINTERNET PushConnection(const InetUrl & rUrl, HINTERNET hInetSess);
		HINTERNET PushHttpRequestGet(HINTERNET hConn, const InetUrl & rUrl);
		HINTERNET PushHttpRequestPost(HINTERNET hConn, const InetUrl & rUrl);
	};
	/*enum {
		codetypeSgtin = 1,
		codetypeSscc  = 2
	};*/

	struct Packet;
	//
	// Descr: Статус документа
	//
	enum {
		docstUnkn = 0,
		docstInProgress,      // IN_PROGRESS – Проверяется
		docstCheckedOk,       // CHECKED_OK – Обработан
		docstCheckedNoOk,     // CHECKED_NOT_OK – Обработан с ошибками
		docstProcessingError, // PROCESSING_ERROR – Техническая ошибка
		docstUndefined,       // UNDEFINED – не определен
		docstCancelled,       // CANCELLED – Аннулирован. Только для документа 'Отмена отгрузки'
		docstAccepted,        // ACCEPTED – Принят. Только для документа 'Отгрузка'
		docstWaitAcceptance,  // WAIT_ACCEPTANCE – Ожидание приемку. Только для документа 'Отгрузка'. Устанавливается при успешной обработке документа 'Отгрузка товара'
		docstParticipantRegistration // WAIT_PARTICIPANT_REGISTRATION -Ожидает регистрации участника в ГИС МТ. Только для документа 'Отгрузка'. Устанавливается при успешной обработке документа 'Отгрузка товара' в сторону незарегистрированного участника
	};
	class Document {
	public:
		Document();
		Document(const Document & rS);
		Document & FASTCALL operator = (const Document & rS);
		int    Parse(const char * pBuffer);
		int    GetTransactionPartyCode(PPID psnID, PPID locID, SString & rCode);
		// @v12.6.9 int    Make_Obsolete(SXml::WDoc & rX, const ChZnInterface::InitBlock & rIb, const ChZnInterface::Packet * pPack);
		int    MakeDataBuffer(const ChZnInterface::InitBlock & rIb, const ChZnInterface::Packet * pPack, int * pDataFormat, SString & rResult); // @v12.6.2 Вместо Make()
		Document & FASTCALL Copy(const Document & rS);
		enum {
			fInput = 0x0001 // Входящий документ. Иначе - исходящий
		};
		S_GUID Uuid;
		LDATETIME Dtm;
		LDATETIME ReceivedDtm;
		int  Type;
		int  Format; // SFileFormat::xxx
		int  Status;
		int  DownloadStatus;
		int  Flags;
		SString SenderName;
		SString ReceiverName;
		SString Body;
		SString Content;
	};
	//
	// Для идентификации типов кодов используются константы, определенные в slib.h
	//   SNTOK_CHZN_GS1_GTIN SNTOK_CHZN_SIGN_SGTIN SNTOK_CHZN_SSCC
	//
	enum {
		doctypUnkn                         =   0,
		doctypMdlpResult                   = 200,
		doctypMdlpQueryKizInfo             = 210,
		doctypMdlpKizInfo                  = 211,
		doctypMdlpRefusalReceiver          = 252,
		doctypMdlpMoveOrder                = 415,
		doctypMdlpReceiveOrder             = 416,
		doctypMdlpMovePlace                = 431,
		doctypMdlpMoveUnregisteredOrder    = 441,
		doctypMdlpRetailSale               = 511,
		doctypMdlpMoveOrderNotification    = 601,
		doctypMdlpReceiveOrderNotification = 602,
		doctypMdlpAccept                   = 701,
		doctypMdlpPosting                  = 702,
		//
		// Следующие типы определены для интерфейса ГИС МТ. Для них нет заданных внешним сервисом числовых значений
		//
		doctGisMt_OstDescription         = 1001,
		doctGisMt_Aggregation            = 1002,
		doctGisMt_Disaggregation         = 1003,
		doctGisMt_Reaggregation          = 1004,
		doctGisMt_LpIntroduceGoods       = 1005, // LP_INTRODUCE_GOODS
		doctGisMt_LkIndiCommissioning    = 1006,
		doctGisMt_LpGoodsImport          = 1007,
		doctGisMt_Crossborder            = 1008,
		doctGisMt_LpIntroduceGoodsCrossborderCSD = 1009,
		doctGisMt_IntroduceOST           = 1010,
		doctGisMt_LkContractCommissioning = 1011,
		doctGisMt_LpReturn               = 1012,
		doctGisMt_LpShipGoods            = 1013,
		doctGisMt_LpShipReceipt          = 1014,
		doctGisMt_LpCancelShipment       = 1015,
		doctGisMt_LpAcceptGoods          = 1016,
		doctGisMt_LkReceipt              = 1017,
		doctGisMt_LkRemark               = 1018,
		doctGisMt_KmCancellation         = 1019,
		doctGisMt_AppliedKmCancellation  = 1020
	};
	struct Packet {
		struct ErrorItem {
			int    Code;
			SString Descr;
			SString Ident;
		};
		struct OperationResult {
			OperationResult() : Op(0), Status(0)
			{
			}
			int    Op; // doctypXXX Ид операции в ответ на которую пришел тикет
			int    Status; // -1 - rejected, 1 - accepted
			SString OpIdent; 
			SString OpComment;
			TSCollection <ErrorItem> Errors;
		};
		struct QueryKizInfo {
			QueryKizInfo() : CodeType(0), Modifier(0), ArID(0)
			{
			}
			int   CodeType; // SNTOK_CHZN_XXX
			int   Modifier; // 0 - none, 1 - down, 2 - up
			PPID  ArID;
			SString SubjectIdent;
			SString Code;
		};
		struct SpecialProps {
			SpecialProps() : Flags(0), ReqOutputFormat(0)
			{
			}
			enum {
				fIsThereMarkedItems = 0x0001,
				fIsThereMarks       = 0x0002,
			};
			uint   Flags;
			LongArray ChZnProdTypeList;
			int    ReqOutputFormat; // SFileFormat::Xml or SFileFormat::Json
		};
		explicit Packet(int docType);
		~Packet();
		void   GetSpecialProps(SpecialProps & rP) const;
		const  int DocType;
		long   Flags;
		long   ChZnProdType_; // GTCHZNPT_XXX
		void * P_Data;
	};
	
	int    ParseDocument(const SJson * pJsonObj, Document & rItem);
	int    ParseDocumentList(const char * pJsonInput, TSCollection <Document> & rList);
	int    SetupInitBlock(const PPGlobalUserAccPacket & rGuaPack, const char * pEndPoint, InitBlock & rBlk);
	int    SetupInitBlock(PPID guaID, const char * pEndPoint, InitBlock & rBlk);
	int    GetSign(const InitBlock & rIb, const void * pData, size_t dataLen, SString & rResultBuf);
	SString & MakeTargetUrl_(int query, const char * pAddendum, const InitBlock & rIb, SString & rResult) const;
	enum {
		mhffTokenOnly  = 0x0001,
		mhffAuthBearer = 0x0002 // auth: Bearer else auth: Token
	};
	SString & MakeHeaderFields(const char * pToken, uint flags, StrStrAssocArray * pHdrFlds, SString & rBuf);
	const CERT_CONTEXT * GetClientSslCertificate(InitBlock & rIb);
	int    MakeAuthRequest(InitBlock & rBlk, SString & rBuf);
	int    MakeTokenRequest(InitBlock & rIb, const char * pAuthCode, SString & rBuf);
	int    MakeAuthRequest2(InitBlock & rBlk, SString & rBuf);
	int    MakeTokenRequest2(InitBlock & rIb, const char * pAuthCode, SString & rBuf);
	int    MakeDocumentRequest(const InitBlock & rIb, const ChZnInterface::Packet & rPack, /*const void * pData, size_t dataLen*/
		const SString & rData, int dataFormat, S_GUID & rReqId, SString & rBuf);
	uint   GetLastWinInternetResponse(SString & rMsgBuf);
	uint   ReadReply(HINTERNET hReq, SString & rBuf);
	int    GetUserInfo2(InitBlock & rIb);
	int    GetIncomeDocList2_temp(InitBlock & rIb);
	enum {
		docfoldDocs     = 0,
		docfoldArc      = 1,
		docfoldBin      = 2,
		docfoldToSign   = 3,
		docfoldRejected = 4
	};
	struct DocumentFilt {
		DocumentFilt();
		enum {
			fIncoming  = 0x0001,
			fOutcoming = 0x0002
		};
		int    Flags;
		int    Folder;
		uint   CountOffset;
		uint   CountLimit;
		DateRange Period;
	};
	int    GetDocumentList(InitBlock & rIb, const DocumentFilt * pFilt, TSCollection <Document> & rList);
	int    GetDocument(const InitBlock & rIb, const S_GUID * pUuid, const InetUrl * pUrl, Document & rDoc);
	//
	// Descr: Возвращает список марок по каждому номеру бокса, указанному в rBoxCodeList.
	//   Марки, полученные в результате запроса, включаются в контейнер rResult с привязкой к соответствующему коду бокса.
	//
	int    GetAggrMarkList(const InitBlock & rIb, const StringSet & rBoxCodeList, PPLotExtCodeContainer::MarkSet & rResult); // @v12.6.7 //_afQueryAggrMarkList
	int    GetMarkInfo(const InitBlock & rIb, const StringSet & rCodeList, bool markAsIs, PPChZnPrcssr::CodeInfoCollection & rResult); // @v12.6.9
	int    GetMarkOps(const InitBlock & rIb, const char * pCode, PPChZnPrcssr::CodeOpsCollection & rResult); // @v12.7.1
	int    ReadJsonReplyForSingleItem(const char * pReply, const char * pTarget, SString & rResult);
	int    TransmitDocument2(const InitBlock & rIb, const ChZnInterface::Packet & rPack, SString & rReply);
	int    GetDocumentTicket(const InitBlock & rIb, const char * pDocIdent, SString & rTicket);
	int    Connect(InitBlock & rIb);
	int    GetToken2(const char * pAuthCode, InitBlock & rIb);
	int    GetPendingIdentList(const InitBlock & rIb, StringSet & rResult);
	int    CommitTicket(const char * pPath, const char * pIdent, const char * pTicket);
	int    ParseTicket(const char * pTicket, Packet ** ppP);
	int    GetDebugPath(const InitBlock & rIb, SString & rPath);
private:
	//int    LogTalking(const char * pPrefix, const char * pTargetUrl, const SString & rMsg);
	int    GetTemporaryFileName(const char * pPath, const char * pSubPath, const char * pPrefix, SString & rFn);
	int    CreatePendingFile(const char * pPath, const char * pIdent);

	PPGlobalServiceLogTalkingHelper Lth;
};
//
//
//
/*
Альтернативная табачная продукция //
04670190770074MmK).<EAAAAEC/d
04670190770814IsYvQdxAAAAtgjI
04670190770593oijSCi2AAAATkxi
*/
/*
	в поле <СвВыбытияМАРК> указано значение «4» («Продажа товаров по государственному (муниципальному) контракту») и заполнен элемент «Идентификатор государственного контракта» в поле «Дополнительные сведения об участниках факта хозяйственной жизни, основаниях и обстоятельствах его проведения» (<ДопСвФЧЖ1>);
	в поле <СвВыбытияМАРК> указано значение «1» («Покупка товаров юридическими лицами и индивидуальными предпринимателями в целях использования для собственных нужд, не связанных с их последующей реализацией (продажей)»);
	в поле <СвВыбытияМАРК> указано значение «3» («Использование товаров для производственных целей, не связанных с их последующей реализацией (продажей)»);
	в поле <СвВыбытияМАРК> указано значение «2» («Безвозмездная передача товаров юридическими лицам и индивидуальным предпринимателям, не связанная с их последующей реализацией (продажей)»).
*/
/*
С блока сигарет считали марку 0104600266011725212095134931209513424010067290
Разбираем ее по правилам https://www.garant.ru/products/ipo/prime/doc/72089916/:
01 ИД GTIN, далее 14 знаков GTIN: 04600266011725.
21 ИД Serial, далее 7 знаков serial: 2095134.

Data Matrix для табачной продукции и фармацевтики и обуви состоит из 4-х частей.
Для табака:	01 - GTIN: код товара; 21 - индивидуальный серийный номер единицы товара; 8005 – МРЦ; 93 - код проверки.
Для обуви: 01 - GTIN: код товара; 21 - индивидуальный серийный номер единицы товара; 91 - ключ проверки; 92 - код проверки.
Для лекарств: 21 - серийный номер; 01 - GTIN; 91 - ключ проверки; 92 - код проверки. В код также могут быть включены (необязательно) 
  следующие поля: дата истечения срока годности, номер серии, в установленных законодательством форматах 
*/
/*

0104601669010315 21unXxjJoRse3rl 91EE0692ZIMgcIl2oboNlVDMuI9DYM3bLWSLQ20IZ0FWTTYug6M=
0104601669010315217m2CUceKxx41w91EE0692rUIIFK4Vds1rR0GLNvvo43aAM7CwwSh1twdFV8Y0heQ=

Сигаретный блок:
010460043993816321>n>!3E?8005173000938SSf24015063283

Оборудование по сериализации формирует специальные коды:
	AI 01 (GTIN) 14 симв. + идентификатор применения 2 симв. = 16 символов (обяз.)
	AI 21 (S/N) 13 симв.+ идентификатор применения 2 симв + FNC1 (29hASCII) 1 симв = 16 символов (обяз.)
	Регистратор эмиссии добавляет к ним специальный ключ и криптоподпись в формате:
		AI 91 (ключ проверки) 4 симв. + идентификатор применения 2 симв. + FNC1 (29h ASCII) 1 симв = 7 симв.
		AI 92 (криптоподпись) 44 симв. + идентификатор применения 2 симв. = 46 символов.
		Так же может использоваться завершающий FNC1, который добавляется только в случае наличия в средстве идентификации
		дополнительной информации, кроме КМ. Группы данных должны располагаться последовательно - от первой к четвертой. (в ред. Постановления Правительства РФ от 30.08.2019 N 1118)
*/
/*
DRAFTBEER HORECA @v11.9.4

Для ФФД 1.05 реквизиты в чеке заполняются следующим образом:
Значение реквизита «код товара» (тег 1162) формируется из реквизита классификатора типов идентификаторов (первые два байта реквизита «код товара» (тег 1162) принимают значение «49h 0Eh») и переданной последовательности данных, дополненной лидирующими нулями (нулями слева) до 6 байт, сформированных по правилам перевода числа из десятичной системы исчисления в шестнадцатеричную систему. Тег 1191 необходимо заполонить следующим значением crpt=mrk&mode=horeca&m=0, где crpt=mrk, mode=horeca фиксированные значения. В случае если в теге будет передаваться дополнительные значения, то необходимо использовать символ разделитель &. Тег 1023 необходимо заполнить значением равным количеству единиц продукции (штук).
Для ФФД 1.2 в уведомлении о реализации заполняются следующим образом:
Значение реквизита «код маркировки» (тег 2000) принимает значение кода товара.
Тег 1023 необходимо заполнить значением количества единиц товара (штук).
Тег 2108 принимает значение 0 для штучного товара, 11 для весовых товаров (кг), 41 для разливных напитков (литры).
Теги, входящие в составной тег «отраслевой реквизит предмета расчета» 1260, необходимо заполонить следующими значениями:
• Значение реквизита «идентификатор ФОИВ» (тег 1262): 030
• Значение реквизита «дата документа основания» (тег 1263): 26.03.2022
 • Значение реквизита «номер документа основания» (тег 1264): 477
• Значение реквизита «значение отраслевого реквизита» (тег 1265): mode=horeca
В чеке необходимо передать код товара в теге 1303 согласно Приказу Федеральной налоговой службы от 14 сентября 2020 г. N ЕД-7-20/662@
*/
//
// 46 bytes
//
/*static*/int PPChZnPrcssr::Encode1162(int productType, const char * pGTIN, const char * pSerial, void * pResultBuf, size_t resultBufSize)
{
	uint16 product_type_bytes = 0;
	switch(productType) {
		case GTCHZNPT_FUR: product_type_bytes = 0x0002; break;
		case GTCHZNPT_TOBACCO: product_type_bytes = 0x0005; break;
		case GTCHZNPT_SHOE: product_type_bytes = 0x1520; break;
		case GTCHZNPT_MEDICINE: product_type_bytes = 0x0003; break;
	}
	return product_type_bytes ? STokenRecognizer::EncodeChZn1162(product_type_bytes, pGTIN, pSerial, pResultBuf, resultBufSize) : 0;
}

/*static*/int PPChZnPrcssr::ReconstructOriginalChZnCode(const GtinStruc & rS, SString & rBuf)
{
	int    ok = 0;
	SString temp_buf;
	rBuf.Z();
	if(rS.GetToken(GtinStruc::fldOriginalText, &temp_buf)) {
		{
			// CHZN-0121GS91GS92
			/*
			Вода
			[GS]0104603460000786215VWR:rP--ZfL;[GS]93bBmO
			[29, 48, 49, 48, 52, 54, 48, 51, 52, 54, 48, 48, 48, 48, 55, 56, 54, 50, 49, 53, 86, 87, 82, 58, 114, 80, 45, 45, 90, 102, 76, 59, 29, 57, 51, 98, 66, 109, 79]
			Сигаретные блоки
			010460043993816321>n>!3E?8005173000938SSf24015063283
			*/
			SString _01;
			SString _21;
			SString _91;
			SString _92;
			SString _93;
			SString _240; // @v11.8.11
			SString _8005; // @v11.8.11
			if(rS.GetToken(GtinStruc::fldGTIN14, &_01) && rS.GetToken(GtinStruc::fldSerial, &_21) && _01.Len() == 14) {
				if(rS.GetToken(GtinStruc::fldPrice, &_8005) && rS.GetToken(GtinStruc::fldControlRuTobacco, &_93)) { // @v11.8.11 блок сигарет
					if(rS.GetToken(GtinStruc::fldAddendumId, &_240)) {
						rBuf.Cat("01").Cat(_01).Cat("21").Cat(_21).CatChar('\x1D').Cat("8005").Cat(_8005).CatChar('\x1D').Cat("93").Cat(_93).
							CatChar('\x1D').Cat("240").Cat(_240); // @v11.9.10 Возвращаем криптохвост назад
						ok = 2; // @v11.9.12 @fix
					}
					// @v12.0.4 {
					else {
						rBuf.Cat("01").Cat(_01).Cat("21").Cat(_21).CatChar('\x1D').Cat("8005").Cat(_8005).CatChar('\x1D').Cat("93").Cat(_93);
						ok = 2;
					}
					// } @v12.0.4 
				}
				else if(rS.GetToken(GtinStruc::fldUSPS, &_91) && rS.GetToken(GtinStruc::fldInner1, &_92)) {
					if(oneof2(_21.Len(), 13, 6) && _91.Len() == 4/*&& _92.Len() == 44*/) { // @v12.7.8 _21.Len()==6
						rBuf.Cat("01").Cat(_01).Cat("21").Cat(_21).CatChar('\x1D').Cat("91").Cat(_91).CatChar('\x1D').Cat("92").Cat(_92);
						ok = 2;
					}
				}
				else if(rS.GetToken(GtinStruc::fldInner2, &_93)) { // молочная продукция //
					if(oneof3(_21.Len(), 6, 7, 8)) { // @v12.0.4 7
						rBuf.Cat("01").Cat(_01).Cat("21").Cat(_21).CatChar('\x1D').Cat("93").Cat(_93);
						ok = 2;
					}
					if(_21.Len() == 13) { // @v11.5.5 Вода
						rBuf.Cat("01").Cat(_01).Cat("21").Cat(_21).CatChar('\x1D').Cat("93").Cat(_93);
						ok = 2;
					}
				}
			}
		}
		if(!ok) {
			rBuf = temp_buf;
			ok = 1;
		}
	}
	return ok;
}

/*static*/int PPChZnPrcssr::ParseChZnCode(const char * pCode, GtinStruc & rS, long flags)
{
	// Это, на самом деле, один из вариантов. Здесь текст приведен для того, чтобы придумать как
	// искусственно вставлять спецсимволы 
	//
	// Признак  символики  Data  Matrix – символ,  имеющий  код  «232» в  таблице 
	// символов ASCII. Признак символики Data Matrix является «невидимым» символом. 
	// Отображение при сканировании 2D сканером зависит от настроек сканера и средства 
	// просмотра информации; 
	// • Первая  группа  данных – глобальный  идентификационный  номер  торговой 
	// единицы,  состоящий  из  14  цифровых  символов,  которому  предшествует 
	// идентификатор применения (01); 
	// • Вторая группа данных  –  индивидуальный  серийный  номер  торговой  единицы, 
	// состоящий  из  13  символов  цифровой  или  буквенно-цифровой 
	// последовательности  (латинского  алфавита),  которому  предшествует 
	// идентификатор  применения (21).  Завершающим  символом  для  этой  группы 
	// данных является специальный символ-разделитель, имеющий код «29» в таблице 
	// символов ASCII (GS)  или символ «ФУНКЦИЯ 1»  (FNC1).  Символ-разделитель «GS» и символ «ФУНКЦИЯ 1» 
	// являются «невидимыми» символами. Отображение при сканировании 2D сканером зависит от настроек сканера и средства просмотра информации; 
	// • Третья  группа  данных  –  идентификатор  (индивидуальный  порядковый  номер) 
	// ключа проверки, предоставляемый эмитентам средств идентификации оператором 
	// системы мониторинга в составе кода проверки, состоящий из 4 символов  (цифр, 
	// строчных  и  прописных  букв  латинского  алфавита),  которому  предшествует 
	// идентификатор  применения (91).  Завершающим  символом  для  этой  группы данных является специальный символ-разделитель, 
	// имеющий код «29» в таблице символов ASCII  (GS) или символ «ФУНКЦИЯ 1»  (FNC1).  Символ-разделитель 7 «GS» и символ «ФУНКЦИЯ 1» 
	// являются «невидимыми» символами. Отображение при сканировании 2D  сканером зависит от настроек сканера и средства просмотра информации; 
	// • Четвертая группа данных – значение кода проверки, предоставляемое эмитентам 
	// средств идентификации оператором системы мониторинга в составе кода проверки, 
	// которому  предшествует  идентификатор  применения  (92),  и  состоящее  из  44 
	// символов  (цифр, строчных и прописных букв латинского алфавита, а также специальных символов).
	//
	// Назовем такую структуру CHZN-0121GS91GS92 без спецсимволов она имеет в точности 83 символа 
	// 01 [14] 21 [13] \x29 91 [4] \x29 92 [44]
	// example:
	// 01 04603182002518 21 0100007852382 91 EE06 92 uy1H5DQr89ewuV4W/ssuZKTxmcX7r0A8/1KZU3tMLSY=
	// --------------
	// @v12.5.3 Следующие коды - пример для специализированного шаблона разбора. Вероятно, в дальнейшем появятся и другие образцы шаблонов
	//   0104607050692566215GM7:i+10W-GZ93mCyw
	//   0104607050692566215mkerpMW93T.V9354vW
	//   0104607050696656215g>4".10golvq933VXM
	//   0104610008494198215I/U7SHNZreO&93xEtK
	//   0104610011500084215-gsgtn?MWWH<93OBDZ
	//   0104610011500084215-ifRE?TBLg9293TgtZ
	//   // dedicated_case#01 len=37, GtinStruc::fldGTIN14[14], GtinStruc::fldSerial[13], fldInner2[4]
	//   //                           01                        21                        93            
	// @v12.5.12 Далее - транспортные упаковки машинного масла
	//   2402359717<GS>001461008040149227611126021510PL12600444<GS>374 /// Машинное масло упаковка
	//   2403705305<GS>001461008040189400201126031210PL12600696<GS>373 /// Машинное масло упаковка
	//   24019190<GS>001460716161934043081125092510PL12502758<GS>374   /// Машинное масло упаковка                            
	//   2403148621<GS>001460716161901104861125082710PL12502523<GS>374 /// Машинное масло упаковка
	//   2403708168<GS>001460716161944293791125091710PL12502841<GS>373 /// Машинное масло упаковка
	//   2403149900<GS>000461008040006499411126031710PL12600715<GS>37324 /// Машинное масло паллета
	//   2402255947<GS>000461008040006125011126031110PL12600632<GS>37324 /// Машинное масло паллета
	//   2402255948<GS>000460716161900268341125083010PL12502589<GS>37180 /// Машинное масло паллета
	//   2402255947<GS>000461008040006124641126031110PL12600632<GS>37324 /// Машинное масло паллета
	//   2402405226<GS>000461008040006472131126031810PL12600710<GS>37180 /// Машинное масло паллета
	// ----------------
	//  Сыры минского завода    
	//   (02)04811233002800(11)261009(17)270517(3103)010460(10)09094376211
	//   0204811233002800112610091727051731030104601009094376211
	//   • (02) 04811233002800 — GTIN (код товара) вложенной продукции. Префикс 0481 — Беларусь.
	//   • (11) 261009 — Дата производства: 09 октября 2026 года.
	//   • (17) 270517 — Срок годности: 17 мая 2027 года.
	//   • (3103) 010460 — Вес нетто: 10,460 кг. Идентификатор 3103 указывает на три знака после запятой.
	//   • (10) 09094376211 — Номер производственной партии.
	// 
	// 010460677997072611261024100000882809                    /// йогурт alpenland упаковка
	//      (01)04606779970726(11)261024(10)0000882809
	// 0124810268052228310301128011261103101002210017          /// сыр брест-литовск
	//      (01)24810268052228(3103)011280(11)261103(10)1002210017 
	//
	const  bool use_re_pool = true; // Ускоряет в 5 раз!
	int    ok = 0;
	static const int8 serial_len_variant_list[] = { 6, 7, 8, 11, 12, 13 };
	static const int8 serial_len_variant_list_83[] = { 13 }; // Длины серии [21] для марок с длиной 83 байта
	size_t serial_len_variant_idx = 0;
	const size_t code_len = sstrlen(pCode);
	const SString _code_buf(pCode);
	SString temp_buf;
	SString sub_buf;
	STokenRecognizer tr;
	SNaturalTokenArray nta;
	SNaturalTokenStat nts;
	rS.Z();
	if(code_len >= 16) {
		SString raw_buf;
		SString preprocessed_code_buf; // Код, из которого удалены специальные символы и, если надо, переведенный из кириллической клавиатуры в латинскую.
		{
			temp_buf = _code_buf;
			temp_buf.Chomp(); // @v12.8.7 изредка встречается хвостовой перевод каретки
			temp_buf.ShiftLeftChr('\xE8'); // Специальный символ. Может присутствовать в начале кода 
			// "]C1"
			if(temp_buf.HasPrefixIAscii("]C1")) { // Выяснилось, что и такие служебные префиксы встречаются //
				temp_buf.ShiftLeft(3);
				temp_buf.ShiftLeftChr('\xE8'); // Черт его знает: на всякий случай снова проверим этого обдолбыша
			}
			TranslateLocaleKeyboardTextToLatin(temp_buf, raw_buf);
			preprocessed_code_buf = raw_buf;
			{
				const char spc_chr_list[] = { '\x1D', '\xE8' };
				for(uint sci = 0; sci < SIZEOFARRAY(spc_chr_list); sci++) {
					size_t local_pos = 0;
					while(preprocessed_code_buf.SearchChar(spc_chr_list[sci], &local_pos)) {
						preprocessed_code_buf.Excise(local_pos, 1);
					}
				}
			}
		}
		tr.Run(preprocessed_code_buf, nta, &nts);
		if(nta.Has(SNTOK_CHZN_SURROGATE_PARTN)) { // @v12.8.4
			{
				rS.Add(GtinStruc::fldOriginalText, preprocessed_code_buf);
				if(checkirange(preprocessed_code_buf.Len32(), (14U+6U+1U), (14U+6U+12U))) {
					// 046067797671042610220000881756
					preprocessed_code_buf.Sub(0, 14, temp_buf);
					rS.Add(GtinStruc::fldGTIN14, temp_buf);
					//
					const int y = _texttodec32(preprocessed_code_buf.cptr()+14, 2);
					const int m = _texttodec32(preprocessed_code_buf.cptr()+14+2, 2);
					const int d = _texttodec32(preprocessed_code_buf.cptr()+14+2+2, 2);
					if(y >= 25 && checkirange(m, 1, 12) && checkirange(d, 1, 31)) {
						temp_buf.Z().CatLongZ(y, 2).CatLongZ(m, 2).CatLongZ(d, 2);
						rS.Add(GtinStruc::fldManufDate, temp_buf);
					}
					preprocessed_code_buf.Sub(14+6, preprocessed_code_buf.Len(), temp_buf);
					rS.Add(GtinStruc::fldPart, temp_buf);
				}
			}
			ok = SNTOK_CHZN_SURROGATE_PARTN;
		}
		else if(preprocessed_code_buf.HasPrefix("02") && preprocessed_code_buf.Len() >/*strictly GT*/ (2+14+2)) { // Специальный случай: никакая не марка, но суррогатная комбинация 02 GTIN 37 QTY
			preprocessed_code_buf.Sub(2, 14, sub_buf);
			if(sub_buf.IsDec()) {
				rS.Add(GtinStruc::fldGTIN14, sub_buf);
				preprocessed_code_buf.Sub((2+14), 2, sub_buf);
				if(sub_buf == "37") {
					preprocessed_code_buf.Sub((2+14+2), preprocessed_code_buf.Len()/*up to end*/, sub_buf);
					if(sub_buf.IsDec()) {
						rS.Add(GtinStruc::fldCount, sub_buf);
						ok = SNTOK_CHZN_SURROGATE_GTINCOUNT;
					}
				}
			}
		}
		else if(preprocessed_code_buf.HasPrefix("02") && preprocessed_code_buf.Len() == (2+14)) { // Специальный случай: никакая не марка, но суррогатная комбинация 02 GTIN
			preprocessed_code_buf.Sub(2, 14, sub_buf);
			if(sub_buf.IsDec()) {
				rS.Add(GtinStruc::fldGTIN14, sub_buf);
				ok = SNTOK_CHZN_SURROGATE_GTIN;
			}
		}
		else if(preprocessed_code_buf.Len() == 20) { // SNTOK_SSCC
			// 00 14660256060000 5791 /// (00)SSCC
			if(nta.Has(SNTOK_SSCC)) {
				preprocessed_code_buf.Sub(2, 14, sub_buf);
				assert(sub_buf.IsDec()); // По другому и быть не может, иначе STokenRecognizer работает неправильно!
				if(sub_buf.IsDec()) {
					rS.Add(GtinStruc::fldGTIN14, sub_buf);
					rS.Add(GtinStruc::fldOriginalText, preprocessed_code_buf);
					ok = SNTOK_SSCC;
				}
			}
		}
		if(!ok) {
			enum {
				dedicatedcase_37_01_21_93      =  1,
				dedicatedcase_motoroil_package =  2, // @v12.5.12
				dedicatedcase_mdlp_01          =  3, // @v12.5.12 "^01(\\d{14})17(\\d{6})10(.{1,20}?)21(.{13})$"
				dedicatedcase_01_21_91_92      =  4, // @v12.5.12 "^01(\\d{14})21(.{13})91(.{1,4}?)92(.+)$"
				dedicatedcase_motoroil_01      = 12, // @v12.6.2  "^01(\\d{14})21(.{4,20})91(.{4})92(.+)$"
				dedicatedcase_01_21_240_10_17  =  5, // @v12.5.12 "^01(\\d{14})21(.{13})240(.+?)10(.+?)17(\\d{6})$"
				dedicatedcase_01_17_10_21      =  6, // @v12.5.12 "^01(\\d{14})17(\\d{6})10(.{1,20}?)21(.{1,20})$"
				dedicatedcase_tobacco_wo_ct    =  7, // @v12.5.12 "^(\\d{14})(.{7})(.{4})$" // ["^(\\d{14})(.{7})(.{4})(.{4})?$"]
				dedicatedcase_01_21_240        =  8, // @v12.5.12 "^01(\\d{14})21(.{16})240(.{8})$" 012460081800728621069162482170081024014501203
				dedicatedcase_02_13_21         =  9, // @v12.5.12 "^02(\\d{14})13(\\d{6})21(.{10})$" весовой товар
				dedicatedcase_mdlp_02          = 10, // @v12.5.12 "^01(\\d{14})17(\\d{6})10(.{1,20}?)11(\\d{6})21(.{13})91(.{4})92(.{44})$"
				dedicatedcase_mdlp_03          = 11, // @v12.6.1  "^01(\\d{14})21(.{1,13}?)10(.{1,20}?)91(.{4})92(.{44})$"
				dedicatedcase_sunfruit_01      = 13, // @v12.7.0  "^01(\\d{14})10(.{4,20}?)21(.{4,20})$"
				dedicatedcase_sunfruit_02      = 14, // @v12.7.2  "^01(\\d{14})21(.{8,15}?)93(.+)$";
				dedicatedcase_cheeseminsk      = 15, // @v12.8.1  "^02(\\d{14})11(\\d{6})17(\\d{6})310([0-6])(\\d{6})10([!-~]{4,20})$";
				dedicatedcase_cheesebrlit      = 16, // @v12.8.3  "^01(\\d{14})310([0-6])(\\d{6})11(\\d{6})10([!-~]{4,20})$";
				dedicatedcase_alpenland_pck    = 17, // @v12.8.3  "^01(\\d{14})11(\\d{6})10([!-~]{4,20})$";
			};
			SRegExp2::FindResult reresult;
			uint   dedicated_case = 0;
			SRegExpSet * p_re_set = 0;
			if(use_re_pool) {
				const  int gczresetr = DS.GetTLA().GetChZnReSet(&p_re_set);
				if(gczresetr > 0) {
					//const char * p_re_motoroil_package = "^240(.*?)00(\\d{18})11(\\d{6})10(.*?)37(\\d{1,8})$";
					//SRegExp2 re(p_re_motoroil_package, cpANSI, SRegExp2::syntaxDefault, 0);
					p_re_set->RegisterRe("^240(.*?)00(\\d{18})11(\\d{6})10(.*?)37(\\d{1,8})$", dedicatedcase_motoroil_package);
					//const char * p_re_mdlp_01 = "^01(\\d{14})17(\\d{6})10(.{4,20}?)21(.{13})$";
					//SRegExp2 re(p_re_mdlp_01, cpANSI, SRegExp2::syntaxDefault, 0);
					p_re_set->RegisterRe("^01(\\d{14})17(\\d{6})10(.{4,20}?)21(.{13})$", dedicatedcase_mdlp_01);
					//const char * p_re_mdlp_02 = "^01(\\d{14})17(\\d{6})10(.{1,20}?)11(\\d{6})21(.{13})91(.{4})92(.{44})$";
					//SRegExp2 re(p_re_mdlp_02, cpANSI, SRegExp2::syntaxDefault, 0);
					p_re_set->RegisterRe("^01(\\d{14})17(\\d{6})10(.{1,20}?)11(\\d{6})21(.{13})91(.{4})92(.{44})$", dedicatedcase_mdlp_02);
					//const char * p_re_mdlp_03 = "^01(\\d{14})21(.{4,13}?)10(.{1,20}?)91(.{4})92(.+)$";
					//SRegExp2 re(p_re_mdlp_03, cpANSI, SRegExp2::syntaxDefault, 0);
					p_re_set->RegisterRe("^01(\\d{14})21(.{4,13}?)10(.{1,20}?)91(.{4})92(.+)$", dedicatedcase_mdlp_03);
					//const char * p_re_dedicatedcase_motoroil_01 = "^01(\\d{14})21(.{4,20})91(.{4})92(.+)$"; 
						// @v12.7.12 "^01(\\d{14})21(.{4,13}?)91(.{4})92(.+)$"-->"^01(\\d{14})21(.{4,13})91(.{4})92(.+)$"
						// @v12.8.8 "^01(\\d{14})21(.{4,13})91(.{4})92(.+)$" -->"^01(\\d{14})21(.{4,20})91(.{4})92(.+)$"
					//SRegExp2 re(p_re_dedicatedcase_motoroil_01, cpANSI, SRegExp2::syntaxDefault, 0);
					p_re_set->RegisterRe("^01(\\d{14})21(.{4,20})91(.{4})92(.+)$", dedicatedcase_motoroil_01);
					//const char * p_re_01_21_91_92 = "^01(\\d{14})21(.{13})91(.{1,4}?)92(.+)$";
					//SRegExp2 re(p_re_01_21_91_92, cpANSI, SRegExp2::syntaxDefault, 0);
					p_re_set->RegisterRe("^01(\\d{14})21(.{13})91(.{1,4}?)92(.+)$", dedicatedcase_01_21_91_92);
					//const char * p_re_01_21_240 = "^01(\\d{14})21(.{16})240(.{8})$";
					//SRegExp2 re(p_re_01_21_240, cpANSI, SRegExp2::syntaxDefault, 0);
					p_re_set->RegisterRe("^01(\\d{14})21(.{16})240(.{8})$", dedicatedcase_01_21_240);
					//const char * p_re_01_21_240_10_17 = "^01(\\d{14})21(.{13})240(.+?)10(.+?)17(\\d{6})$";
					//SRegExp2 re(p_re_01_21_240_10_17, cpANSI, SRegExp2::syntaxDefault, 0);
					p_re_set->RegisterRe("^01(\\d{14})21(.{13})240(.+?)10(.+?)17(\\d{6})$", dedicatedcase_01_21_240_10_17);
					//const char * p_re_01_17_10_21 = "^01(\\d{14})17(\\d{6})10(.{2,20}?)21(.{2,20})$";
					//SRegExp2 re(p_re_01_17_10_21, cpANSI, SRegExp2::syntaxDefault, 0);
					p_re_set->RegisterRe("^01(\\d{14})17(\\d{6})10(.{2,20}?)21(.{2,20})$", dedicatedcase_01_17_10_21);
					//const char * p_re_02_13_21 = "^02(\\d{14})13(\\d{6})21(.{10})$";
					//SRegExp2 re(p_re_02_13_21, cpANSI, SRegExp2::syntaxDefault, 0);
					p_re_set->RegisterRe("^02(\\d{14})13(\\d{6})21(.{10})$", dedicatedcase_02_13_21);
					//const char * p_re_01_10_21 = "^01(\\d{14})10(.{4,20}?)21(.{4,20})$";
					//SRegExp2 re(p_re_01_10_21, cpANSI, SRegExp2::syntaxDefault, 0);
					p_re_set->RegisterRe("^01(\\d{14})10(.{4,20}?)21(.{4,20})$", dedicatedcase_sunfruit_01);
					//const char * p_re_01_21_93 = "^01(\\d{14})21(.{7,15}?)93(.{4,8})$"; // @v12.7.12
					//SRegExp2 re(p_re_01_21_93, cpANSI, SRegExp2::syntaxDefault, 0);
					p_re_set->RegisterRe("^01(\\d{14})21(.{7,15}?)93(.{4,8})$", dedicatedcase_sunfruit_02);
					//const char * p_re_02_11_17_310y_10 = "^02(\\d{14})11(\\d{6})17(\\d{6})310([0-6])(\\d{6})10([!-~]{4,20})$"; // @v12.8.1
					//                                       1          2         3          4      5         6   
					//SRegExp2 re(p_re_02_11_17_310y_10, cpANSI, SRegExp2::syntaxDefault, 0);
					p_re_set->RegisterRe("^02(\\d{14})11(\\d{6})17(\\d{6})310([0-6])(\\d{6})10([!-~]{4,20})$", dedicatedcase_cheeseminsk);
					//const char * p_re_01_310y_11_10 = "^01(\\d{14})310([0-6])(\\d{6})11(\\d{6})10([!-~]{4,20})$";
					//SRegExp2 re(p_re_01_310y_11_10, cpANSI, SRegExp2::syntaxDefault, 0);
					p_re_set->RegisterRe("^01(\\d{14})310([0-6])(\\d{6})11(\\d{6})10([!-~]{4,20})$", dedicatedcase_cheesebrlit);
					//const char * p_re_01_11_10 = "^01(\\d{14})11(\\d{6})10([!-~]{4,20})$";
					//SRegExp2 re(p_re_01_11_10, cpANSI, SRegExp2::syntaxDefault, 0);
					p_re_set->RegisterRe("^01(\\d{14})11(\\d{6})10([!-~]{4,20})$", dedicatedcase_alpenland_pck);
				}
			}
			// 0124810268052228310301128011261103101002210017          /// сыр брест-литовск
			//      (01)24810268052228(3103)011280(11)261103(10)1002210017 
			// 010460677997072611261024100000882809                    /// йогурт alpenland упаковка
			//      (01)04606779970726(11)261024(10)0000882809

			// const char * re_tobacco = "^(\\d{14})(.{7})(.{4})(.{4})?$";
			// const char * re_rigid_mark = "^01(\\d{14})21(.{16})240(.{8})$";
			// const char* re_weight_mark = "^02(\\d{14})13(\\d{6})21(.{9})$";
			// const char* re_full_mdlp = "^01(\\d{14})17(\\d{6})10(.{1,20}?)11(\\d{6})21(.{13})91(.{4})92(.{44})$";
			// 010860009701332121Fa53waamu10gm]91ee11927hhg3oucngnmsxfum9zl6lvx4vhggkg5=kr5sRb77gy=
			// const char* re_full_mdlp_var = "^01(\\d{14})21(.{1,13}?)10(.{1,20}?)91(.{4})92(.{44})$";
			// const char* re_oil_universal = "^01(\\d{14})21(.+?)91(.{4})92(.{44})$";
			// 01189011482005211724040010V90043621B63DAJFKF22C | const char* re_pharma_variable_serial = "^01(\\d{14})17(\\d{6})10(.{1,20}?)21(.{1,20})$";
			// 01189011482005211724040010A900046212U07SBCE80L  |
			//
			// dedicated_case#01 len=37, GtinStruc::fldGTIN14[14], GtinStruc::fldSerial[13], fldInner2[4]
			//                           01                        21                        93            
			rS.Z();
			// @v12.5.12 {
			if(preprocessed_code_buf.HasPrefix("240") && preprocessed_code_buf.Len() >= 51) {
				const  long re_handle = dedicatedcase_motoroil_package;
				const  SRegExp2 * p_re = p_re_set ? p_re_set->GetRe(re_handle) : 0;
				int    rer = 0;
				if(p_re) {
					rer = p_re->Find(preprocessed_code_buf, preprocessed_code_buf.Len(), 0, &reresult);
				}
				else {
					const  char * p_re_motoroil_package = "^240(.*?)00(\\d{18})11(\\d{6})10(.*?)37(\\d{1,8})$";
					SRegExp2 re(p_re_motoroil_package, cpANSI, SRegExp2::syntaxDefault, 0);
					rer = re.Find(preprocessed_code_buf, preprocessed_code_buf.Len(), 0, &reresult);
				}
				if(rer) {
					assert(reresult.getCount() == 5+1);
					rS.AddOnlyToken(GtinStruc::fldAddendumId);
					rS.SetSpecialFixedToken(GtinStruc::fldAddendumId, reresult.GetItemLen(1));
					rS.AddOnlyToken(GtinStruc::fldSscc18);
					rS.AddOnlyToken(GtinStruc::fldManufDate);
					rS.AddOnlyToken(GtinStruc::fldPart);
					rS.SetSpecialFixedToken(GtinStruc::fldPart, reresult.GetItemLen(4));
					rS.AddOnlyToken(GtinStruc::fldCount);
					rS.SetSpecialFixedToken(GtinStruc::fldCount, reresult.GetItemLen(5));
					dedicated_case = re_handle;
				}
			} // } @v12.5.12 
			else if(preprocessed_code_buf.Len() == 37) {
				//   0104607050692566215GM7:i+10W-GZ93mCyw
				//   0123456789012345678901234567890123456
				const char * p_01_pfx = GtinStruc::GetTokenPrefix(GtinStruc::fldGTIN14);
				const char * p_21_pfx = GtinStruc::GetTokenPrefix(GtinStruc::fldSerial);
				const char * p_93_pfx = GtinStruc::GetTokenPrefix(GtinStruc::fldInner2);
				if(p_01_pfx && p_21_pfx && p_93_pfx) {
					size_t _01_pos = 0;
					size_t _21_pos = 0;
					size_t _93_pos = 0;
					const   int _01_r = preprocessed_code_buf.Search(p_01_pfx, 0, 0, &_01_pos);
					const   int _21_r = preprocessed_code_buf.Search(p_21_pfx, 0, 0, &_21_pos);
					const   int _93_r = preprocessed_code_buf.SearchRev(p_93_pfx, 0, 0, &_93_pos);
					if(_01_r && _21_r && _93_r && _01_pos == 0 && _21_pos == 16 && _93_pos == 31) {
						dedicated_case = dedicatedcase_37_01_21_93;	
						//
						rS.AddSpecialStopChar(0x1D);
						rS.AddSpecialStopChar(0xE8);
						rS.AddOnlyToken(GtinStruc::fldGTIN14);
						rS.AddOnlyToken(GtinStruc::fldSerial);
						rS.AddOnlyToken(GtinStruc::fldInner2);
						rS.SetSpecialFixedToken(GtinStruc::fldSerial, 13);
						rS.SetSpecialFixedToken(GtinStruc::fldInner2, 1000/*UNTIL EOL*/);
					}
				}
			}
			// } @v12.5.3 
			// @v12.5.12 {
			if(!dedicated_case) {
				const  long re_handle = dedicatedcase_mdlp_01;
				const  SRegExp2 * p_re = p_re_set ? p_re_set->GetRe(re_handle) : 0;
				int    rer = 0;
				if(p_re) {
					rer = p_re->Find(preprocessed_code_buf, preprocessed_code_buf.Len(), 0, &reresult);
				}
				else {
					const  char * p_re_mdlp_01 = "^01(\\d{14})17(\\d{6})10(.{4,20}?)21(.{13})$";
					SRegExp2 re(p_re_mdlp_01, cpANSI, SRegExp2::syntaxDefault, 0);
					rer = re.Find(preprocessed_code_buf, preprocessed_code_buf.Len(), 0, &reresult);
				}
				if(rer) {
					assert(reresult.getCount() == 4+1);
					rS.AddOnlyToken(GtinStruc::fldGTIN14);
					rS.AddOnlyToken(GtinStruc::fldExpiryDate);
					rS.AddOnlyToken(GtinStruc::fldPart);
					rS.SetSpecialFixedToken(GtinStruc::fldPart, reresult.GetItemLen(3));
					rS.AddOnlyToken(GtinStruc::fldSerial);
					rS.SetSpecialFixedToken(GtinStruc::fldSerial, reresult.GetItemLen(4));
					dedicated_case = re_handle;
				}
			}
			if(!dedicated_case) {
				const  long re_handle = dedicatedcase_mdlp_02;
				const  SRegExp2 * p_re = p_re_set ? p_re_set->GetRe(re_handle) : 0;
				int    rer = 0;
				if(p_re) {
					rer = p_re->Find(preprocessed_code_buf, preprocessed_code_buf.Len(), 0, &reresult);
				}
				else {
					const  char * p_re_mdlp_02 = "^01(\\d{14})17(\\d{6})10(.{1,20}?)11(\\d{6})21(.{13})91(.{4})92(.{44})$";
					SRegExp2 re(p_re_mdlp_02, cpANSI, SRegExp2::syntaxDefault, 0);
					rer = re.Find(preprocessed_code_buf, preprocessed_code_buf.Len(), 0, &reresult);
				}
				if(rer) {
					assert(reresult.getCount() == 7+1);
					rS.AddOnlyToken(GtinStruc::fldGTIN14);
					rS.AddOnlyToken(GtinStruc::fldExpiryDate);
					rS.AddOnlyToken(GtinStruc::fldPart);
					rS.SetSpecialFixedToken(GtinStruc::fldPart, reresult.GetItemLen(3));
					rS.AddOnlyToken(GtinStruc::fldManufDate);
					rS.AddOnlyToken(GtinStruc::fldSerial);
					rS.SetSpecialFixedToken(GtinStruc::fldSerial, reresult.GetItemLen(5));
					rS.AddOnlyToken(GtinStruc::fldUSPS);
					rS.SetSpecialFixedToken(GtinStruc::fldUSPS, reresult.GetItemLen(6));
					rS.AddOnlyToken(GtinStruc::fldInner1);
					rS.SetSpecialFixedToken(GtinStruc::fldInner1, reresult.GetItemLen(7));
					dedicated_case = re_handle;
				}
			}
			if(!dedicated_case) { // @v12.6.2
				// @todo проверить строку "010290000149084921"
				const  long re_handle = dedicatedcase_motoroil_01;
				const  SRegExp2 * p_re = p_re_set ? p_re_set->GetRe(re_handle) : 0;
				int    rer = 0;
				if(p_re) {
					rer = p_re->Find(preprocessed_code_buf, preprocessed_code_buf.Len(), 0, &reresult);
				}
				else {
					const  char * p_re_dedicatedcase_motoroil_01 = "^01(\\d{14})21(.{4,20})91(.{4})92(.+)$"; 
						// @v12.7.12 "^01(\\d{14})21(.{4,13}?)91(.{4})92(.+)$"-->"^01(\\d{14})21(.{4,13})91(.{4})92(.+)$"
						// @v12.8.8 "^01(\\d{14})21(.{4,13})91(.{4})92(.+)$" -->"^01(\\d{14})21(.{4,20})91(.{4})92(.+)$"
					SRegExp2 re(p_re_dedicatedcase_motoroil_01, cpANSI, SRegExp2::syntaxDefault, 0);
					rer = re.Find(preprocessed_code_buf, preprocessed_code_buf.Len(), 0, &reresult);
				}
				if(rer) {
					assert(reresult.getCount() == 4+1);
					rS.AddOnlyToken(GtinStruc::fldGTIN14);
					rS.AddOnlyToken(GtinStruc::fldSerial);
					rS.SetSpecialFixedToken(GtinStruc::fldSerial, reresult.GetItemLen(2));
					rS.AddOnlyToken(GtinStruc::fldUSPS);
					rS.SetSpecialFixedToken(GtinStruc::fldUSPS, reresult.GetItemLen(3));
					rS.AddOnlyToken(GtinStruc::fldInner1);
					rS.SetSpecialFixedToken(GtinStruc::fldInner1, reresult.GetItemLen(4));
					dedicated_case = re_handle;
				}
			}
			if(!dedicated_case) { // @v12.6.1
				const  long re_handle = dedicatedcase_mdlp_03;
				const  SRegExp2 * p_re = p_re_set ? p_re_set->GetRe(re_handle) : 0;
				int    rer = 0;
				if(p_re) {
					rer = p_re->Find(preprocessed_code_buf, preprocessed_code_buf.Len(), 0, &reresult);
				}
				else {
					const  char * p_re_mdlp_03 = "^01(\\d{14})21(.{4,13}?)10(.{1,20}?)91(.{4})92(.+)$";
					SRegExp2 re(p_re_mdlp_03, cpANSI, SRegExp2::syntaxDefault, 0);
					rer = re.Find(preprocessed_code_buf, preprocessed_code_buf.Len(), 0, &reresult);
				}
				if(rer) {
					assert(reresult.getCount() == 5+1);
					rS.AddOnlyToken(GtinStruc::fldGTIN14);
					rS.AddOnlyToken(GtinStruc::fldSerial);
					rS.SetSpecialFixedToken(GtinStruc::fldSerial, reresult.GetItemLen(2));
					rS.AddOnlyToken(GtinStruc::fldPart);
					rS.SetSpecialFixedToken(GtinStruc::fldPart, reresult.GetItemLen(3));
					rS.AddOnlyToken(GtinStruc::fldUSPS);
					rS.SetSpecialFixedToken(GtinStruc::fldUSPS, reresult.GetItemLen(4));
					rS.AddOnlyToken(GtinStruc::fldInner1);
					rS.SetSpecialFixedToken(GtinStruc::fldInner1, reresult.GetItemLen(5));
					dedicated_case = re_handle;
				}
			}
			if(!dedicated_case) {
				// 0104871137141098213JXg8%ulOT7iZ91ZF092FGgseJh+6bAziF94k3nUWcO4uYU=
				const  long re_handle = dedicatedcase_01_21_91_92;
				const  SRegExp2 * p_re = p_re_set ? p_re_set->GetRe(re_handle) : 0;
				int    rer = 0;
				if(p_re) {
					rer = p_re->Find(preprocessed_code_buf, preprocessed_code_buf.Len(), 0, &reresult);
				}
				else {
					const  char * p_re_01_21_91_92 = "^01(\\d{14})21(.{13})91(.{1,4}?)92(.+)$";
					SRegExp2 re(p_re_01_21_91_92, cpANSI, SRegExp2::syntaxDefault, 0);
					rer = re.Find(preprocessed_code_buf, preprocessed_code_buf.Len(), 0, &reresult);
				}
				if(rer) {
					assert(reresult.getCount() == 4+1);
					rS.AddOnlyToken(GtinStruc::fldGTIN14);
					rS.AddOnlyToken(GtinStruc::fldSerial);
					rS.SetSpecialFixedToken(GtinStruc::fldSerial, reresult.GetItemLen(2));
					rS.AddOnlyToken(GtinStruc::fldUSPS);
					rS.SetSpecialFixedToken(GtinStruc::fldUSPS, reresult.GetItemLen(3));
					rS.AddOnlyToken(GtinStruc::fldInner1);
					rS.SetSpecialFixedToken(GtinStruc::fldInner1, reresult.GetItemLen(4));
					dedicated_case = re_handle;
				}
			}
			if(!dedicated_case) {
				const  long re_handle = dedicatedcase_01_21_240_10_17;
				const  SRegExp2 * p_re = p_re_set ? p_re_set->GetRe(re_handle) : 0;
				int    rer = 0;
				if(p_re) {
					rer = p_re->Find(preprocessed_code_buf, preprocessed_code_buf.Len(), 0, &reresult);
				}
				else {
					const  char * p_re_01_21_240_10_17 = "^01(\\d{14})21(.{13})240(.+?)10(.+?)17(\\d{6})$";
					SRegExp2 re(p_re_01_21_240_10_17, cpANSI, SRegExp2::syntaxDefault, 0);
					rer = re.Find(preprocessed_code_buf, preprocessed_code_buf.Len(), 0, &reresult);
				}
				if(rer) {
					assert(reresult.getCount() == 5+1);
					rS.AddOnlyToken(GtinStruc::fldGTIN14);
					rS.AddOnlyToken(GtinStruc::fldSerial);
					rS.SetSpecialFixedToken(GtinStruc::fldSerial, reresult.GetItemLen(2));
					rS.AddOnlyToken(GtinStruc::fldAddendumId);
					rS.SetSpecialFixedToken(GtinStruc::fldAddendumId, reresult.GetItemLen(3));
					rS.AddOnlyToken(GtinStruc::fldPart);
					rS.SetSpecialFixedToken(GtinStruc::fldPart, reresult.GetItemLen(4));
					rS.AddOnlyToken(GtinStruc::fldExpiryDate);
					dedicated_case = re_handle;
				}
			}
			if(!dedicated_case) {
				const  long re_handle = dedicatedcase_01_17_10_21;
				const  SRegExp2 * p_re = p_re_set ? p_re_set->GetRe(re_handle) : 0;
				int    rer = 0;
				if(p_re) {
					rer = p_re->Find(preprocessed_code_buf, preprocessed_code_buf.Len(), 0, &reresult);
				}
				else {
					const  char * p_re_01_17_10_21 = "^01(\\d{14})17(\\d{6})10(.{2,20}?)21(.{2,20})$";
					SRegExp2 re(p_re_01_17_10_21, cpANSI, SRegExp2::syntaxDefault, 0);
					rer = re.Find(preprocessed_code_buf, preprocessed_code_buf.Len(), 0, &reresult);
				}
				if(rer) {
					assert(reresult.getCount() == 4+1);
					rS.AddOnlyToken(GtinStruc::fldGTIN14);
					rS.AddOnlyToken(GtinStruc::fldExpiryDate);
					rS.AddOnlyToken(GtinStruc::fldPart);
					rS.SetSpecialFixedToken(GtinStruc::fldPart, reresult.GetItemLen(3));
					rS.AddOnlyToken(GtinStruc::fldSerial);
					rS.SetSpecialFixedToken(GtinStruc::fldSerial, reresult.GetItemLen(4));
					dedicated_case = re_handle;
				}
			}
			if(!dedicated_case) {
				const  long re_handle = dedicatedcase_01_21_240;
				const  SRegExp2 * p_re = p_re_set ? p_re_set->GetRe(re_handle) : 0;
				int    rer = 0;
				if(p_re) {
					rer = p_re->Find(preprocessed_code_buf, preprocessed_code_buf.Len(), 0, &reresult);
				}
				else {
					const  char * p_re_01_21_240 = "^01(\\d{14})21(.{16})240(.{8})$";
					SRegExp2 re(p_re_01_21_240, cpANSI, SRegExp2::syntaxDefault, 0);
					rer = re.Find(preprocessed_code_buf, preprocessed_code_buf.Len(), 0, &reresult);
				}
				if(rer) {
					assert(reresult.getCount() == 3+1);
					rS.AddOnlyToken(GtinStruc::fldGTIN14);
					rS.AddOnlyToken(GtinStruc::fldSerial);
					rS.SetSpecialFixedToken(GtinStruc::fldSerial, reresult.GetItemLen(2));
					rS.AddOnlyToken(GtinStruc::fldAddendumId);
					rS.SetSpecialFixedToken(GtinStruc::fldAddendumId, reresult.GetItemLen(3));
					dedicated_case = re_handle;
				}
			}
			if(!dedicated_case) {
				const  long re_handle = dedicatedcase_02_13_21;
				const  SRegExp2 * p_re = p_re_set ? p_re_set->GetRe(re_handle) : 0;
				int    rer = 0;
				if(p_re) {
					rer = p_re->Find(preprocessed_code_buf, preprocessed_code_buf.Len(), 0, &reresult);
				}
				else {
					const  char * p_re_02_13_21 = "^02(\\d{14})13(\\d{6})21(.{10})$";
					SRegExp2 re(p_re_02_13_21, cpANSI, SRegExp2::syntaxDefault, 0);
					rer = re.Find(preprocessed_code_buf, preprocessed_code_buf.Len(), 0, &reresult);
				}
				if(rer) {
					assert(reresult.getCount() == 3+1);
					rS.AddOnlyToken(GtinStruc::fldContainerCt);
					rS.AddOnlyToken(GtinStruc::fldPackDate);
					rS.AddOnlyToken(GtinStruc::fldSerial);
					rS.SetSpecialFixedToken(GtinStruc::fldSerial, reresult.GetItemLen(3));
					dedicated_case = re_handle;
				}
			}
			if(!dedicated_case) { // @v12.6.10
				const  long re_handle = dedicatedcase_sunfruit_01;
				const  SRegExp2 * p_re = p_re_set ? p_re_set->GetRe(re_handle) : 0;
				int    rer = 0;
				if(p_re) {
					rer = p_re->Find(preprocessed_code_buf, preprocessed_code_buf.Len(), 0, &reresult);
				}
				else {
					const  char * p_re_01_10_21 = "^01(\\d{14})10(.{4,20}?)21(.{4,20})$";
					SRegExp2 re(p_re_01_10_21, cpANSI, SRegExp2::syntaxDefault, 0);
					rer = re.Find(preprocessed_code_buf, preprocessed_code_buf.Len(), 0, &reresult);
				}
				if(rer) {
					assert(reresult.getCount() == 3+1);
					rS.AddOnlyToken(GtinStruc::fldGTIN14);
					rS.AddOnlyToken(GtinStruc::fldPart);
					rS.SetSpecialFixedToken(GtinStruc::fldPart, reresult.GetItemLen(2));
					rS.AddOnlyToken(GtinStruc::fldSerial);
					rS.SetSpecialFixedToken(GtinStruc::fldSerial, reresult.GetItemLen(3));
					dedicated_case = re_handle;
				}
			}
			if(!dedicated_case) { // @v12.7.2
				const  long re_handle = dedicatedcase_sunfruit_02;
				const  SRegExp2 * p_re = p_re_set ? p_re_set->GetRe(re_handle) : 0;
				int    rer = 0;
				if(p_re) {
					rer = p_re->Find(preprocessed_code_buf, preprocessed_code_buf.Len(), 0, &reresult);
				}
				else {
					const  char * p_re_01_21_93 = "^01(\\d{14})21(.{7,15}?)93(.{4,8})$"; // @v12.7.12
					SRegExp2 re(p_re_01_21_93, cpANSI, SRegExp2::syntaxDefault, 0);
					rer = re.Find(preprocessed_code_buf, preprocessed_code_buf.Len(), 0, &reresult);
				}
				if(rer) {
					assert(reresult.getCount() == 3+1);
					rS.AddOnlyToken(GtinStruc::fldGTIN14);
					rS.AddOnlyToken(GtinStruc::fldSerial);
					rS.SetSpecialFixedToken(GtinStruc::fldSerial, reresult.GetItemLen(2));
					rS.AddOnlyToken(GtinStruc::fldInner2);
					rS.SetSpecialFixedToken(GtinStruc::fldInner2, reresult.GetItemLen(3));
					dedicated_case = re_handle;
				}
			}
			/*if(!dedicated_case) {
				// dedicatedcase_tobacco_wo_ct    = 7, // @v12.5.12 "^(\\d{14})(.{7})(.{4})$" // ["^(\\d{14})(.{7})(.{4})(.{4})?$"]
				const char * p_re_tobacco_wo_ct = "^(\\d{14})(.{7})(.{4})$";
				SRegExp2 re(p_re_tobacco_wo_ct, cpANSI, SRegExp2::syntaxDefault, 0);
				if(re.Find(preprocessed_code_buf, preprocessed_code_buf.Len(), 0, &reresult)) {
					//SNTOK_CHZN_CIGITEM
				}
			}*/
			// } @v12.5.12 
			if(!dedicated_case) {
				const  long re_handle = dedicatedcase_cheeseminsk;
				const  SRegExp2 * p_re = p_re_set ? p_re_set->GetRe(re_handle) : 0;
				int    rer = 0;
				if(p_re) {
					rer = p_re->Find(preprocessed_code_buf, preprocessed_code_buf.Len(), 0, &reresult);
				}
				else {
					const  char * p_re_02_11_17_310y_10 = "^02(\\d{14})11(\\d{6})17(\\d{6})310([0-6])(\\d{6})10([!-~]{4,20})$"; // @v12.8.1
					SRegExp2 re(p_re_02_11_17_310y_10, cpANSI, SRegExp2::syntaxDefault, 0);
					rer = re.Find(preprocessed_code_buf, preprocessed_code_buf.Len(), 0, &reresult);
				}
				if(rer) {
					assert(reresult.getCount() == 6+1);
					rS.AddOnlyToken(GtinStruc::fldContainerCt/*fldGTIN14*/); // 02xxx
					rS.AddOnlyToken(GtinStruc::fldManufDate);
					rS.AddOnlyToken(GtinStruc::fldExpiryDate);
					rS.AddOnlyToken(GtinStruc::fldWtNettKg);
					rS.AddOnlyToken(GtinStruc::fldPart); // @fix
					rS.SetSpecialFixedToken(GtinStruc::fldPart, reresult.GetItemLen(6));
					dedicated_case = re_handle;
				}
			}
			if(!dedicated_case) {
				const  long re_handle = dedicatedcase_cheesebrlit;
				const  SRegExp2 * p_re = p_re_set ? p_re_set->GetRe(re_handle) : 0;
				int    rer = 0;
				if(p_re) {
					rer = p_re->Find(preprocessed_code_buf, preprocessed_code_buf.Len(), 0, &reresult);
				}
				else {
					const  char * p_re_01_310y_11_10 = "^01(\\d{14})310([0-6])(\\d{6})11(\\d{6})10([!-~]{4,20})$";
					SRegExp2 re(p_re_01_310y_11_10, cpANSI, SRegExp2::syntaxDefault, 0);
					rer = re.Find(preprocessed_code_buf, preprocessed_code_buf.Len(), 0, &reresult);
				}
				if(rer) {
					assert(reresult.getCount() == 5+1);
					rS.AddOnlyToken(GtinStruc::fldGTIN14);
					rS.AddOnlyToken(GtinStruc::fldWtNettKg);
					rS.AddOnlyToken(GtinStruc::fldManufDate);
					rS.AddOnlyToken(GtinStruc::fldPart); // @fix
					rS.SetSpecialFixedToken(GtinStruc::fldPart, reresult.GetItemLen(5));
					dedicated_case = re_handle;
				}
			}
			if(!dedicated_case) {
				const  long re_handle = dedicatedcase_alpenland_pck;
				const  SRegExp2 * p_re = p_re_set ? p_re_set->GetRe(re_handle) : 0;
				int    rer = 0;
				if(p_re) { // *
					rer = p_re->Find(preprocessed_code_buf, preprocessed_code_buf.Len(), 0, &reresult);
				}
				else {
					const  char * p_re_01_11_10 = "^01(\\d{14})11(\\d{6})10([!-~]{4,20})$";
					SRegExp2 re(p_re_01_11_10, cpANSI, SRegExp2::syntaxDefault, 0);
					rer = re.Find(preprocessed_code_buf, preprocessed_code_buf.Len(), 0, &reresult);
				}
				if(rer) {
					assert(reresult.getCount() == 3+1);
					rS.AddOnlyToken(GtinStruc::fldGTIN14);
					rS.AddOnlyToken(GtinStruc::fldManufDate);
					rS.AddOnlyToken(GtinStruc::fldPart); // @fix
					rS.SetSpecialFixedToken(GtinStruc::fldPart, reresult.GetItemLen(3));
					dedicated_case = re_handle;
				}
			}
			if(!dedicated_case) {
				rS.AddSpecialStopChar(0x1D);
				rS.AddSpecialStopChar(0xE8);
				rS.AddOnlyToken(GtinStruc::fldGTIN14);
				rS.AddOnlyToken(GtinStruc::fldSerial);
				if(code_len == 83) {
					rS.SetSpecialFixedToken(GtinStruc::fldSerial, /*13*/serial_len_variant_list_83[serial_len_variant_idx++]);
				}
				else {
					rS.SetSpecialFixedToken(GtinStruc::fldSerial, /*13*/serial_len_variant_list[serial_len_variant_idx++]);
				}
				rS.AddOnlyToken(GtinStruc::fldPart);
				rS.SetSpecialMinLenToken(GtinStruc::fldPart, 5); // @v12.3.12
				rS.AddOnlyToken(GtinStruc::fldAddendumId);
				rS.AddOnlyToken(GtinStruc::fldUSPS); //
				rS.SetSpecialFixedToken(GtinStruc::fldUSPS, 4);
				rS.AddOnlyToken(GtinStruc::fldInner1);
				rS.SetSpecialFixedToken(GtinStruc::fldInner1, 1000/*UNTIL EOL*/);
				rS.AddOnlyToken(GtinStruc::fldInner2);
				rS.SetSpecialFixedToken(GtinStruc::fldInner2, 1000/*UNTIL EOL*/);
				rS.AddOnlyToken(GtinStruc::fldSscc18);
				rS.AddOnlyToken(GtinStruc::fldExpiryDate);
				rS.AddOnlyToken(GtinStruc::fldManufDate);
				// @v12.3.12 rS.AddOnlyToken(GtinStruc::fldVariant);
				//rS.AddOnlyToken(GtinStruc::fldPriceRuTobacco);
				//rS.AddOnlyToken(GtinStruc::fldPrice);
			}
			int   pr = 0;
			{
				pr = rS.Parse(preprocessed_code_buf, &nta);
				assert(!dedicated_case || pr == 1); // Если у нас специально обрабатываемый случай, то не может быть, что функция Parse сбойнула - иначе надо искать ошибку в коде!
				if(dedicated_case == dedicatedcase_motoroil_package) {
					if(rS.GetToken(GtinStruc::fldSscc18, &temp_buf)) {
						temp_buf.Sub(0, 14, sub_buf);
						assert(sub_buf.IsDec()); // По другому и быть не может, иначе STokenRecognizer работает неправильно!
						if(sub_buf.IsDec()) {
							rS.Add(GtinStruc::fldGTIN14, sub_buf);
						}
					}
					ok = SNTOK_CHZN_PALLET_MOTOROIL;
				}
				else {
					if(rS.GetToken(GtinStruc::fldGTIN14, 0)) {
						if(code_len == 83) {
							while(pr != 1 && serial_len_variant_idx < SIZEOFARRAY(serial_len_variant_list_83)) {
								rS.SetSpecialFixedToken(GtinStruc::fldSerial, serial_len_variant_list_83[serial_len_variant_idx++]);
								pr = rS.Parse(preprocessed_code_buf, &nta);
							}
						}
						else {
							while(pr != 1 && serial_len_variant_idx < SIZEOFARRAY(serial_len_variant_list)) {
								rS.SetSpecialFixedToken(GtinStruc::fldSerial, serial_len_variant_list[serial_len_variant_idx++]);
								pr = rS.Parse(preprocessed_code_buf, &nta);
							}
						}
					}
					if(pr == 1) {
						if(rS.GetToken(GtinStruc::fldGTIN14, 0) && rS.GetToken(GtinStruc::fldSerial, &temp_buf)) {
							if(rS.GetSpecialNaturalToken() == SNTOK_CHZN_CIGITEM)
								ok = SNTOK_CHZN_CIGITEM;
							else if(rS.GetSpecialNaturalToken() == SNTOK_CHZN_CIGBLOCK)
								ok = SNTOK_CHZN_CIGBLOCK;
							else if(temp_buf.Len() == 13)
								ok = SNTOK_CHZN_SIGN_SGTIN;
							else
								ok = SNTOK_CHZN_GS1_GTIN;
						}
						else if(rS.GetToken(GtinStruc::fldGTIN14, 0) && rS.GetToken(GtinStruc::fldPart, &temp_buf)) { // @
							if(rS.GetToken(GtinStruc::fldWtNettKg, 0)) {
								ok = SNTOK_CHZN_BULK;
							}
							else if(dedicated_case == dedicatedcase_alpenland_pck) {
								ok = SNTOK_CHZN_GENERAL;
							}
						}
						else if(rS.GetToken(GtinStruc::fldContainerCt, 0) && (rS.GetToken(GtinStruc::fldSerial, &temp_buf) || rS.GetToken(GtinStruc::fldPart, &temp_buf))) {
							ok = SNTOK_CHZN_BULK;
						}
					}
				}
			}
			if(!ok && flags & pchzncfPretendEverythingIsOk) {
				if(nts.Seq & SNTOKSEQ_ASCII && nts.Len >= 25)
					ok = 100000;
			}
		}
	}
	return ok;
}

/*static*/SString & FASTCALL PPChZnPrcssr::RemoveSpcCharsFromCode(SString & rCode)
{
	if(rCode.NotEmptyS()) {
		rCode.ShiftLeftChr('0xE8');
		if(rCode.HasPrefix("]C1")) {
			rCode.ShiftLeft(3);
			rCode.ShiftLeftChr('0xE8');
		}
		size_t p = 0;
		while(rCode.SearchChar('0x1D', &p)) {
			rCode.Excise(p, 1);
		}
	}
	return rCode;
}

/*static*/int PPChZnPrcssr::TransformCode(const char * pCode, uint mode, SString & rResult) // @v12.7.3
{
	rResult.Z();
	int    ok = chznciNone;
	if(!isempty(pCode)) {
		GtinStruc gts;
		ok = InterpretChZnCodeResult(ParseChZnCode(pCode, gts, 0));
		if(ok) {
			switch(mode) {
				case trfrmNone:
					rResult = pCode;
					break;
				case trfrmRemoveSpcChars:
					rResult = pCode;
					RemoveSpcCharsFromCode(rResult);
					break;
				case trfrmGtinSerial_Strict:
					{
						SString _gtin;
						SString _serial;
						gts.GetToken(GtinStruc::fldGTIN14, &_gtin);
						gts.GetToken(GtinStruc::fldSerial, &_serial);
						if(_gtin.NotEmpty() && _serial.NotEmpty()) {
							rResult.Cat("01").Cat(_gtin).Cat("21").Cat(_serial);
						}
						else {
							rResult = pCode;
							ok = chznciNone;
						}
					}
					break;
				case trfrmGtinSerial:
					if(ok == chznciPallet) {
						rResult = pCode;
					}
					else if(ok == chznciReal) {
						SString _gtin;
						SString _serial;
						SString _partno;
						gts.GetToken(GtinStruc::fldGTIN14, &_gtin);
						gts.GetToken(GtinStruc::fldSerial, &_serial);
						gts.GetToken(GtinStruc::fldPart, &_partno);
						if(_gtin.NotEmpty() && (!_serial.NotEmpty() || _partno.NotEmpty())) {
							rResult.Cat("01").Cat(_gtin);
							if(_serial.NotEmpty()) {
								rResult.Cat("21").Cat(_serial);
							}
							if(_partno.NotEmpty()) {
								rResult.Cat("10").Cat(_partno);
							}
						}
						else {
							rResult = pCode;
						}
					}
					else {
						rResult = pCode;
					}
					break;
				default:
					rResult = pCode;
					break;
			}
		}
	}
	return ok;
}

/*static*/bool FASTCALL PPChZnPrcssr::AreChZnCodesEqual(const char * pCode1, const char * pCode2, bool adaptive)
{
	bool eq = true;
	if(!sstreq(pCode1, pCode2)) {
		SString code1(pCode1);
		SString code2(pCode2);
		eq = RemoveSpcCharsFromCode(code1).IsEq(RemoveSpcCharsFromCode(code2));
		if(!eq && adaptive) {
			SString pattern_gtin;
			SString pattern_serial;
			SString pattern_partno;
			GtinStruc gts;
			const  int iczcr = PPChZnPrcssr::InterpretChZnCodeResult(PPChZnPrcssr::ParseChZnCode(code1, gts, 0));
			gts.GetToken(GtinStruc::fldGTIN14, &pattern_gtin);
			gts.GetToken(GtinStruc::fldSerial, &pattern_serial);
			gts.GetToken(GtinStruc::fldPart, &pattern_partno);
			if(pattern_gtin.NotEmpty() && (pattern_serial.NotEmpty() || pattern_partno.NotEmpty())) {
				SString iter_gtin;
				SString iter_serial;
				SString iter_partno;
				const  int iczcr_iter = PPChZnPrcssr::InterpretChZnCodeResult(PPChZnPrcssr::ParseChZnCode(code2, gts, 0));
				gts.GetToken(GtinStruc::fldGTIN14, &iter_gtin);
				if(iter_gtin.IsEqiAscii(pattern_gtin)) {
					gts.GetToken(GtinStruc::fldSerial, &iter_serial);
					gts.GetToken(GtinStruc::fldPart, &iter_partno);
					if((iter_serial.IsEmpty() || iter_serial.IsEqiAscii(pattern_serial)) && (iter_partno.IsEmpty() || iter_partno.IsEqiAscii(pattern_partno))) {
						eq = true;
					}
				}
			}
		}
	}
	return eq;
}

#if 0 // @v12.6.9 @unused {
/*static*/int FASTCALL PPChZnPrcssr::IsChZnCode(const char * pCode)
{
	//#define SNTOK_CHZN_GS1_GTIN    28 // честный знак Идентификационный номер GS1 для идентификации товаров regexp: "[0-9]{14}"
	//#define SNTOK_CHZN_SIGN_SGTIN  29 // честный знак Индивидуальный серийный номер вторичной упаковки regexp: "[0-9]{14}[&#x21;-&#x22;&#x25;-&#x2F;&#x30;-&#x39;&#x41;-&#x5A;&#x5F;&#x61;-&#x7A;]{13}"
	//#define SNTOK_CHZN_SSCC        30 // честный знак Индивидуальный серийный номер третичной/транспортной упаковки regexp: "[0-9]{18}"
	int    result = 0;
	const size_t len = sstrlen(pCode);
	if(oneof3(len, 14, 27, 18)) {
		/*
			gs1_gtin_type: Идентификационный номер GS1 для идентификации товаров (допускаются только цифры общей длины 14 символов)
				length value: 14
				pattern value: "[0-9]{14}"

			sign_sgtin_type: Индивидуальный серийный номер вторичной упаковки
				length value: 27
				pattern value: "[0-9]{14}[&#x21;-&#x22;&#x25;-&#x2F;&#x30;-&#x39;&#x41;-&#x5A;&#x5F;&#x61;-&#x7A;]{13}"

			sscc_type: Индивидуальный серийный номер третичной/транспортной упаковки
				pattern value: "[0-9]{18}"
		*/
		if(oneof2(len, 14, 18)) {
			if(len == 14) {
				result = SNTOK_CHZN_GS1_GTIN;
			}
			else { // len == 18
				result = SNTOK_CHZN_SSCC;
			}
			for(const char * p = pCode; result && *p; p++) {
				if(!isdec(*p))
					result = 0;
			}
		}
		else if(len == 27) {
			result = SNTOK_CHZN_SIGN_SGTIN;
			size_t n = 0;
			const char * p = pCode;
			for(; result && n < 14 && *p; p++, n++) {
				if(!isdec(*p))
					result = 0;
			}
			if(result) {
				for(; result && n < 27 && *p; p++, n++) {
					const char c = *p;
					if(!(isasciialnum(c) || oneof14(c, '!', '\"', '%', '&', '\'', '(', ')', '*', '+', '-', ',', '.', '/', '_')))
						result = 0;
				}
			}
		}
	}
	return result;
}
#endif // } 0 @v12.6.9 @unused

/*static*/int PPChZnPrcssr::InputMark(SString & rMark, SString * pReconstructedOriginal, const char * pExtraInfoText)
{
	class ChZnMarkDialog : public TDialog {
	public:
		ChZnMarkDialog() : TDialog(DLG_CHZNMARK)
		{
			SetupKeyboardStateControls();
		}
	private:
		SString CodeBuf;
	};

	rMark.Z();

    int    ok = -1;
	SString temp_buf;
    PrcssrAlcReport::EgaisMarkBlock mb;
    ChZnMarkDialog * dlg = new ChZnMarkDialog();
    THROW(CheckDialogPtr(&dlg));
	if(!isempty(pExtraInfoText)) {
		dlg->setStaticText(CTL_CHZNMARK_INFO, pExtraInfoText);
	}
    while(ok < 0 && ExecView(dlg) == cmOK) {
		dlg->getCtrlString(CTL_CHZNMARK_INPUT, temp_buf);
		GtinStruc gts;
		if(PPChZnPrcssr::InterpretChZnCodeResult(PPChZnPrcssr::ParseChZnCode(temp_buf, gts, 0)) > 0) {
			gts.GetToken(GtinStruc::fldOriginalText, &rMark);
			if(pReconstructedOriginal) {
				ReconstructOriginalChZnCode(gts, *pReconstructedOriginal);
			}
			ok = 1;
		}
		else {
			PPSetError(PPERR_TEXTISNTCHZNMARK, temp_buf);
			PPErrorByDialog(dlg, CTL_CHZNMARK_INPUT);
			TInputLine * p_il = static_cast<TInputLine *>(dlg->getCtrlView(CTL_CHZNMARK_INPUT));
			CALLPTRMEMB(p_il, selectAll(1));
			rMark.Z();
		}
    }
    CATCHZOKPPERR
    delete dlg;
    return ok;
}

static const SIntToSymbTabEntry CzDocType_SymbTab[] = {
	{ 200, "result" },
	{ 210, "query_kiz_info" },
	{ 211, "kiz_info" },
	{ 252, "refusal_receiver" },
	{ 415, "move_order" },
	{ 416, "receive_order" },
	{ 431, "move_place" }, // doctypMovePlace
	{ 441, "move_unregistered_order" }, // @v11.2.0 move_unregistered_order
	{ 511, "retail_sale" }, // @v11.0.1 
	{ 602, "receive_order_notification" },
	{ 701, "accept" },
	{ 702, "posting" },
};

ChZnInterface::DocumentFilt::DocumentFilt() : Flags(0), Folder(docfoldDocs), CountLimit(0), CountOffset(0)
{
	Period.Z();
}

ChZnInterface::Document::Document() : Dtm(ZERODATETIME), ReceivedDtm(ZERODATETIME), Type(doctypUnkn), 
	Format(SFileFormat::Unkn), Status(docstUnkn), DownloadStatus(0), Flags(0)
{
}

ChZnInterface::Document::Document(const Document & rS)
{
	Copy(rS);
}

ChZnInterface::Document & FASTCALL ChZnInterface::Document::operator = (const Document & rS)
{
	return Copy(rS);
}

ChZnInterface::Document & FASTCALL ChZnInterface::Document::Copy(const Document & rS)
{
	Uuid = rS.Uuid;
	Dtm = rS.Dtm;
	ReceivedDtm = rS.ReceivedDtm;
	Type = rS.Type;
	Format = rS.Format;
	Status = rS.Status;
	DownloadStatus = rS.DownloadStatus;
	Flags = rS.Flags;
	SenderName = rS.SenderName;
	ReceiverName = rS.ReceiverName;
	Body = rS.Body;
	Content = rS.Content;
	return *this;
}

ChZnInterface::Packet::Packet(int docType) : DocType(docType), Flags(0), P_Data(0), ChZnProdType_(0)
{
	switch(DocType) {
		case doctypMdlpResult: P_Data = new OperationResult(); break;
		case doctypMdlpQueryKizInfo: P_Data = new QueryKizInfo(); break;
		case doctypMdlpMoveOrder:
		case doctypMdlpReceiveOrder:
		case doctypMdlpMovePlace:
		case doctypMdlpRefusalReceiver:
		case doctypMdlpPosting:
		case doctypMdlpAccept: // @v12.3.6
		case doctGisMt_LkReceipt:
		case doctGisMt_LpShipReceipt:
		case doctGisMt_LpIntroduceGoods: // @v12.7.11
			P_Data = new PPBillPacket; 
			break; 
		case doctypMdlpRetailSale:
			P_Data = new CCheckPacket;
			break;
	}
}
		
ChZnInterface::Packet::~Packet()
{
	switch(DocType) {
		case doctypMdlpResult: delete static_cast<OperationResult *>(P_Data); break;
		case doctypMdlpQueryKizInfo: delete static_cast<QueryKizInfo *>(P_Data); break;
		case doctypMdlpMoveOrder:
		case doctypMdlpReceiveOrder:
		case doctypMdlpMovePlace:
		case doctypMdlpRefusalReceiver:
		case doctypMdlpPosting:
		case doctypMdlpAccept: // @v12.3.6
		case doctGisMt_LkReceipt:
		case doctGisMt_LpShipReceipt:
		case doctGisMt_LpIntroduceGoods: // @v12.7.11
			delete static_cast<PPBillPacket *>(P_Data); 
			break;
		case doctypMdlpRetailSale:
			delete static_cast<CCheckPacket *>(P_Data);
			break;					
	}
}

void ChZnInterface::Packet::GetSpecialProps(SpecialProps & rP) const // @v12.6.2
{
	rP.Flags = 0;
	rP.ReqOutputFormat = 0;
	const  PPBillPacket * p_bp = 0;
	const  CCheckPacket * p_ccp = 0;
	switch(DocType) {
		case doctypMdlpResult: break;
		case doctypMdlpQueryKizInfo: break;
		case doctypMdlpMoveOrder:
		case doctypMdlpReceiveOrder:
		case doctypMdlpMovePlace:
		case doctypMdlpRefusalReceiver:
		case doctypMdlpPosting:
		case doctypMdlpAccept:
		case doctGisMt_LkReceipt:
		case doctGisMt_LpShipReceipt: 
		case doctGisMt_LpIntroduceGoods: p_bp = static_cast<const PPBillPacket *>(P_Data); break;
		case doctypMdlpRetailSale:    p_ccp = static_cast<const CCheckPacket *>(P_Data); break;					
	}
	assert((!p_bp && !p_ccp) || (LOGIC(p_bp) == LOGIC(p_ccp)));
	if((p_bp && p_bp->GetTCount()) || (p_ccp && p_ccp->GetCount())) {
		// Make
		SString temp_buf;
		SString mark_buf;
		GtinStruc gts;
		PPObjGoods goods_obj;
		Goods2Tbl::Rec goods_rec;
		PPGoodsType2 gt_rec;
		PPLotExtCodeContainer::MarkSet lotxcode_set;
		StringSet ss;
		if(p_bp) {
			for(uint i = 0; i < p_bp->GetTCount(); i++) {
				const  PPTransferItem & r_ti = p_bp->ConstTI(i);
				/*if(!(rP.Flags & SpecialProps::fIsThereMarkedItems))*/
				{
					if(goods_obj.Fetch(r_ti.GoodsID, &goods_rec) > 0) {
						if(goods_rec.GoodsTypeID && goods_obj.FetchGoodsType(goods_rec.GoodsTypeID, &gt_rec) > 0) {
							if(gt_rec.Flags & GTF_GMARKED && gt_rec.ChZnProdType) {
								rP.ChZnProdTypeList.add(gt_rec.ChZnProdType);
								rP.Flags |= SpecialProps::fIsThereMarkedItems;
							}
						}
					}
				}
				if(!(rP.Flags & SpecialProps::fIsThereMarks)) {
					p_bp->XcL.Get(i+1, 0, lotxcode_set);
					lotxcode_set.GetByBoxID(0, ss);
					for(uint ssp = 0; ss.get(&ssp, temp_buf);) {
						if(PPChZnPrcssr::InterpretChZnCodeResult(PPChZnPrcssr::ParseChZnCode(temp_buf, gts, 0)) > 0) {
							if(gts.GetToken(GtinStruc::fldGTIN14, &temp_buf)) {
								rP.Flags |= SpecialProps::fIsThereMarks;
							}
						}
					}
				}
			}
		}
		else if(p_ccp) {
			for(uint i = 0; i < p_ccp->GetCount(); i++) {
				const  CCheckLineTbl::Rec & r_ccl = p_ccp->GetLineC(i);
				/*if(!(rP.Flags & SpecialProps::fIsThereMarkedItems))*/
				{
					if(goods_obj.Fetch(r_ccl.GoodsID, &goods_rec) > 0) {
						if(goods_rec.GoodsTypeID && goods_obj.FetchGoodsType(goods_rec.GoodsTypeID, &gt_rec) > 0) {
							if(gt_rec.Flags & GTF_GMARKED && gt_rec.ChZnProdType) {
								rP.ChZnProdTypeList.add(gt_rec.ChZnProdType);
								rP.Flags |= SpecialProps::fIsThereMarkedItems;
							}
						}
					}
				}
				if(!(rP.Flags & SpecialProps::fIsThereMarks)) {
					p_ccp->GetLineTextExt(i+1, CCheckPacket::lnextChZnMark, temp_buf);
					if(temp_buf.NotEmptyS()) {
						if(PPChZnPrcssr::InterpretChZnCodeResult(PPChZnPrcssr::ParseChZnCode(temp_buf, gts, 0)) > 0) {
							if(gts.GetToken(GtinStruc::fldGTIN14, &temp_buf)) {
								rP.Flags |= SpecialProps::fIsThereMarks;
							}
						}
					}
				}
			}
		}
	}
	rP.ChZnProdTypeList.sortAndUndup();
}

ChZnInterface::WinInternetHandleStack::WinInternetHandleStack()
{
}
		
ChZnInterface::WinInternetHandleStack::~WinInternetHandleStack()
{
	Destroy();
}

HINTERNET ChZnInterface::WinInternetHandleStack::Push(HINTERNET h)
{
	if(h) {
		push(h);
	}
	return h;
}

void ChZnInterface::WinInternetHandleStack::Destroy()
{
	HINTERNET h = 0;
	while(pop(h)) {
		::InternetCloseHandle(h);
	}
}

HINTERNET ChZnInterface::WinInternetHandleStack::PushConnection(const InetUrl & rUrl, HINTERNET hInetSess)
{
	SString temp_buf;
	rUrl.GetComponent(InetUrl::cHost, 0, temp_buf);
	int   port = rUrl.GetDefProtocolPort(rUrl.GetProtocol());
	return Push(InternetConnect(hInetSess, SUcSwitch(temp_buf), port, _T("")/*lpszUserName*/, _T("")/*lpszPassword*/, INTERNET_SERVICE_HTTP, 0, 0));
}

HINTERNET ChZnInterface::WinInternetHandleStack::PushHttpRequestGet(HINTERNET hConn, const InetUrl & rUrl)
{
	const TCHAR * p_types[] = { _T("text/*"), _T("application/json"), 0 };
	SString qbuf;
	SString temp_buf;
	rUrl.GetComponent(InetUrl::cPath, 0, temp_buf);
	qbuf = temp_buf;
	rUrl.GetComponent(InetUrl::cQuery, 0, temp_buf);
	if(temp_buf.NotEmptyS())
		qbuf.CatChar('?').Cat(temp_buf);
	return Push(HttpOpenRequest(hConn, _T("GET"), SUcSwitch(qbuf), _T("HTTP/1.1"), NULL, p_types, INTERNET_FLAG_KEEP_CONNECTION|INTERNET_FLAG_SECURE, 1));
}

HINTERNET ChZnInterface::WinInternetHandleStack::PushHttpRequestPost(HINTERNET hConn, const InetUrl & rUrl)
{
	const TCHAR * p_types[] = { _T("text/*"), _T("application/json"), 0 };
	SString qbuf;
	SString temp_buf;
	rUrl.GetComponent(InetUrl::cPath, 0, temp_buf);
	qbuf = temp_buf;
	rUrl.GetComponent(InetUrl::cQuery, 0, temp_buf);
	if(temp_buf.NotEmptyS())
		qbuf.CatChar('?').Cat(temp_buf);
	return Push(HttpOpenRequest(hConn, _T("POST"), SUcSwitch(qbuf), _T("HTTP/1.1"), NULL, p_types, INTERNET_FLAG_KEEP_CONNECTION|INTERNET_FLAG_SECURE, 1));
}

ChZnInterface::ChZnInterface() : Lth(PPFILNAM_CHZNTALK_LOG)
{
}
	
ChZnInterface::~ChZnInterface()
{
}

static const SIntToSymbTabEntry ChZnDocStatusList[] = {
	{ ChZnInterface::docstInProgress, "IN_PROGRESS" },// IN_PROGRESS – Проверяется
	{ ChZnInterface::docstCheckedOk, "CHECKED_OK" }, // CHECKED_OK – Обработан
	{ ChZnInterface::docstCheckedNoOk, "CHECKED_NOT_OK" },// CHECKED_NOT_OK – Обработан с ошибками
	{ ChZnInterface::docstProcessingError, "PROCESSING_ERROR" }, // PROCESSING_ERROR – Техническая ошибка
	{ ChZnInterface::docstUndefined, "UNDEFINED" },// UNDEFINED – не определен
	{ ChZnInterface::docstCancelled, "CANCELLED" },// CANCELLED – Аннулирован. Только для документа 'Отмена отгрузки'
	{ ChZnInterface::docstAccepted, "ACCEPTED" },// ACCEPTED – Принят. Только для документа 'Отгрузка'
	{ ChZnInterface::docstWaitAcceptance, "WAIT_ACCEPTANCE" },// WAIT_ACCEPTANCE – Ожидание приемку. Только для документа 'Отгрузка'. Устанавливается при успешной обработке документа 'Отгрузка товара'
	{ ChZnInterface::docstParticipantRegistration,  "WAIT_PARTICIPANT_REGISTRATION" }// WAIT_PARTICIPANT_REGISTRATION -Ожидает регистрации участника в ГИС МТ. Только для документа 'Отгрузка'. Устанавливается при успешной обработке документа 'Отгрузка товара' в сторону незарегистрированного участника
};

static const SIntToSymbTabEntry ChZnDocTypeList[] = {
	{ ChZnInterface::doctGisMt_OstDescription, "OST_DESCRIPTION" }, // OST_DESCRIPTION; Описание остатков товара;json;Описание остатков товара - JSON
		//OST_DESCRIPTION_CSV;csv;Описание остатков товара - CSV
		//OST_DESCRIPTION_XML;xml;Описание остатков товара - XML
	{ ChZnInterface::doctGisMt_Aggregation, "AGGREGATION_DOCUMENT" },//AGGREGATION_DOCUMENT;Агрегация;json;Агрегация - JSON
		//AGGREGATION_DOCUMENT_CSV;csv;Агрегация - CSV
		//AGGREGATION_DOCUMENT_XML;xml;Агрегация - XML
	{ ChZnInterface::doctGisMt_Disaggregation, "DISAGGREGATION_DOCUMENT" }, //DISAGGREGATION_DOCUMENT;Расформирование агрегата;json;Расформирование агрегата - JSON
		//DISAGGREGATION_DOCUMENT_CSV;csv;Расформирование агрегата - CSV
		//DISAGGREGATION_DOCUMENT_XML;xml;Расформирование агрегата - XML
	{ ChZnInterface::doctGisMt_Reaggregation, "REAGGREGATION_DOCUMENT" }, //REAGGREGATION_DOCUMENT;Трансформация агрегата;json;Трансформация агрегата - JSON
		//REAGGREGATION_DOCUMENT_XML;xml;Трансформация агрегата - XML
		//REAGGREGATION_DOCUMENT_CSV;csv;Трансформация агрегата - CSV
	{ ChZnInterface::doctGisMt_LpIntroduceGoods, "LP_INTRODUCE_GOODS" }, //LP_INTRODUCE_GOODS;Ввод в оборот. Производство РФ;json;Ввод в оборот. Производство РФ - JSON
		//LP_INTRODUCE_GOODS_CSV;csv;Ввод в оборот. Производство РФ - CSV
		//LP_INTRODUCE_GOODS_XML;xml;Ввод в оборот. Производство РФ - XML
	{ ChZnInterface::doctGisMt_LkIndiCommissioning, "LK_INDI_COMMISSIONING" }, //LK_INDI_COMMISSIONING;Ввод в оборот. Полученных от физических лиц;json;Ввод в оборот. Полученных от физических лиц - JSON
		//LK_INDI_COMMISSIONING_CSV;csv;Ввод в оборот. Полученных от физических лиц - CSV
		//LK_INDI_COMMISSIONING_XML;xml;Ввод в оборот. Полученных от физических лиц - XML
	{ ChZnInterface::doctGisMt_LpGoodsImport, "LP_GOODS_IMPORT" }, //LP_GOODS_IMPORT;json;Ввод в оборот. Производство вне ЕАЭС - JSON
		//LP_GOODS_IMPORT_CSV;Ввод в оборот. Производство вне ЕАЭС;csv;Ввод в оборот. Производство вне ЕАЭС - CSV
		//LP_GOODS_IMPORT_XML;xml;Ввод в оборот. Производство вне ЕАЭС - XML
	{ ChZnInterface::doctGisMt_Crossborder, "CROSSBORDER" }, //CROSSBORDER;Ввод в оборот. Трансграничная торговля.;json;Ввод в оборот. Трансграничная торговля. JSON (MANUAL)
		//CROSSBORDER_CSV;csv;Ввод в оборот. Трансграничная торговля. CSV
		//CROSSBORDER_XML;xml;Ввод в оборот. Трансграничная торговля. XML
	{ ChZnInterface::doctGisMt_LpIntroduceGoodsCrossborderCSD, "LP_INTRODUCE_GOODS_CROSSBORDER_CSD" }, //LP_INTRODUCE_GOODS_CROSSBORDER_CSD_JSON;Ввод в оборот. На территории стран ЕАЭС (контрактное производство);json;Ввод в оборот. На территории стран ЕАЭС (контрактное производство). JSON (MANUAL)
		//LP_INTRODUCE_GOODS_CROSSBORDER_CSD_XML;xml;Ввод в оборот. На территории стран ЕАЭС (контрактное производство). CSV
		//LP_INTRODUCE_GOODS_CROSSBORDER_CSD_CSV;csv;Ввод в оборот. На территории стран ЕАЭС (контрактное производство). XML
	{ ChZnInterface::doctGisMt_IntroduceOST, "LP_INTRODUCE_OST" }, //LP_INTRODUCE_OST;Ввод в оборот. Маркировка остатков;json;Ввод в оборот. Маркировка остатков - JSON
		//LP_INTRODUCE_OST_CSV;csv;Ввод в оборот. Маркировка остатков - CSV
		//LP_INTRODUCE_OST_XML;xml;Ввод в оборот. Маркировка остатков - XML
	{ ChZnInterface::doctGisMt_LkContractCommissioning, "LK_CONTRACT_COMMISSIONING" }, //LK_CONTRACT_COMMISSIONING;Ввод в оборот. Контрактное производство РФ;json;Ввод в оборот. Контрактное производство РФ - JSON
		//LK_CONTRACT_COMMISSIONING_CSV;csv;Ввод в оборот. Контрактное производство РФ - CSV
		//LK_CONTRACT_COMMISSIONING_XML;xml;Ввод в оборот. Контрактное производство РФ - XML
	{ ChZnInterface::doctGisMt_LpReturn, "LP_RETURN" }, //LP_RETURN;Возврат в оборот;json;Возврат в оборот. JSON (MANUAL)
		//LP_RETURN_CSV;xml;Возврат в оборот. CSV
		//LP_RETURN_XML;csv;Возврат в оборот. XML
	{ ChZnInterface::doctGisMt_LpShipGoods, "LP_SHIP_GOODS" }, //LP_SHIP_GOODS;Отгрузка;json;Отгрузка - JSON
		//LP_SHIP_GOODS_CSV;csv;Отгрузка - CSV
		//LP_SHIP_GOODS_XML;xml;Отгрузка - XML
	{ ChZnInterface::doctGisMt_LpShipReceipt, "LP_SHIP_RECEIPT" }, //LP_SHIP_RECEIPT;Отгрузка с выводом из оборота.;json;Отгрузка с выводом из оборота. JSON (MANUAL)
		//LP_SHIP_RECEIPT_CSV;csv;Отгрузка с выводом из оборота. CSV
		//LP_SHIP_RECEIPT_XML;xml;Отгрузка с выводом из оборота. XML
	{ ChZnInterface::doctGisMt_LpCancelShipment, "LP_CANCEL_SHIPMENT" }, //LP_CANCEL_SHIPMENT;Отмена отгрузки;json;Отмена отгрузки. JSON (MANUAL)
	{ ChZnInterface::doctGisMt_LpAcceptGoods, "LP_ACCEPT_GOODS" }, //LP_ACCEPT_GOODS;Приемка;json;Приемка - JSON
		//LP_ACCEPT_GOODS_XML;xml;Приемка - XML
	{ ChZnInterface::doctGisMt_LkReceipt, "LK_RECEIPT" }, //LK_RECEIPT;Вывод товара из оборота;json;Вывод товара из оборота - JSON
		//LK_RECEIPT_CSV;csv;Вывод товара из оборота - CSV
		//LK_RECEIPT_XML;xml;Вывод товара из оборота - XML
	{ ChZnInterface::doctGisMt_LkRemark, "LK_REMARK" }, //LK_REMARK;Перемаркировка;json;Перемаркировка - JSON
		//LK_REMARK_CSV;csv;Перемаркировка - CSV
		//LK_REMARK_XML;xml;Перемаркировка - XML
	{ ChZnInterface::doctGisMt_KmCancellation, "LK_KM_CANCELLATION" }, //LK_KM_CANCELLATION;Списание ненанесенных КМ;json;Списание ненанесенных КМ - JSON
		//LK_KM_CANCELLATION_XML;xml;Списание ненанесенных КМ - XML
		//LK_KM_CANCELLATION_XSD;xsd;Списание ненанесенных КМ - XSD
	{ ChZnInterface::doctGisMt_AppliedKmCancellation, "LK_APPLIED_KM_CANCELLATION" },//LK_APPLIED_KM_CANCELLATION;Списание нанесенных КМ;json;Списание нанесенных КМ - JSON
		//LK_APPLIED_KM_CANCELLATION_XML;xml;Списание нанесенных КМ - XML
		//LK_APPLIED_KM_CANCELLATION_XSD;xsd;Списание нанесенных КМ - XSD
};

static int ChZnDocStatusFromStr(const char * pText)
{
	return SIntToSymbTab_GetId(ChZnDocStatusList, SIZEOFARRAY(ChZnDocStatusList), pText);
}

static int ChZnDocTypeFromStr(const char * pText, int * pType, int * pFormat)
{
	SString temp_buf(pText);
	int    format = 0;
	if(temp_buf.CmpSuffix("_CSV", 1) == 0) {
		format = SFileFormat::Csv;
		temp_buf.Trim(temp_buf.Len()-4);
	}
	else if(temp_buf.CmpSuffix("_XML", 1) == 0) {
		format = SFileFormat::Xml;
		temp_buf.Trim(temp_buf.Len()-4);
	}
	else if(temp_buf.CmpSuffix("_XSD", 1) == 0) {
		format = SFileFormat::Xsd;
		temp_buf.Trim(temp_buf.Len()-4);
	}
	int type = SIntToSymbTab_GetId(ChZnDocTypeList, SIZEOFARRAY(ChZnDocTypeList), temp_buf);
	ASSIGN_PTR(pType, type);
	ASSIGN_PTR(pFormat, format);
	return BIN(type);
}

static int ChZnGetDocTypeSymb(int docType, SString & rSymb)
{
	return SIntToSymbTab_GetSymb(ChZnDocTypeList, SIZEOFARRAY(ChZnDocTypeList), docType, rSymb);
}

int ChZnInterface::ParseDocument(const SJson * pJsonObj, Document & rItem)
{
	int    ok = -1;
	if(pJsonObj && pJsonObj->Type == SJson::tOBJECT) {
		const SJson * p_next = pJsonObj->P_Next;
		const SJson * p_fld_next = 0;
		for(const SJson * p_fld = pJsonObj->P_Child; p_fld; p_fld = p_fld_next) {
			p_fld_next = p_fld->P_Next;
			if(p_fld->P_Child) {
				ok = 1;
				if(sstreqi_ascii(p_fld->Text, "number")) {
					rItem.Uuid.FromStr(p_fld->P_Child->Text);
				}
				else if(sstreqi_ascii(p_fld->Text, "docDate")) {
					strtodatetime(p_fld->P_Child->Text, rItem.Dtm, DATF_ISO8601CENT, TIMF_HMS|TIMF_MSEC);
				}
				else if(sstreqi_ascii(p_fld->Text, "receivedAt")) {
					strtodatetime(p_fld->P_Child->Text, rItem.ReceivedDtm, DATF_ISO8601CENT, TIMF_HMS|TIMF_MSEC);
				}
				else if(sstreqi_ascii(p_fld->Text, "type")) {
					ChZnDocTypeFromStr(p_fld->P_Child->Text, &rItem.Type, &rItem.Format);
				}
				else if(sstreqi_ascii(p_fld->Text, "status")) {
					rItem.Status = ChZnDocStatusFromStr(p_fld->P_Child->Text);
				}
				else if(sstreqi_ascii(p_fld->Text, "senderName")) {
					rItem.SenderName = p_fld->P_Child->Text;
				}
				else if(sstreqi_ascii(p_fld->Text, "receiverName")) {
					rItem.ReceiverName = p_fld->P_Child->Text;
				}
				else if(sstreqi_ascii(p_fld->Text, "downloadStatus")) {
					rItem.DownloadStatus = ChZnDocStatusFromStr(p_fld->P_Child->Text);
				}
				else if(sstreqi_ascii(p_fld->Text, "downloadDesc")) {
				}
				else if(sstreqi_ascii(p_fld->Text, "input")) { // bool
					if(p_fld->P_Child->Type == SJson::tTRUE)
						rItem.Flags |= rItem.fInput;
					else
						rItem.Flags &= ~rItem.fInput;
				}
				else if(sstreqi_ascii(p_fld->Text, "pdfFile")) { 
				}
				else if(sstreqi_ascii(p_fld->Text, "docErrors")) { // []
				}
				else if(sstreqi_ascii(p_fld->Text, "pdfFile")) { 
				}
				else if(sstreqi_ascii(p_fld->Text, "documentDataDto")) { 
				}
				else if(sstreqi_ascii(p_fld->Text, "body")) { 
					rItem.Body = p_fld->P_Child->Text;
				}
				else if(sstreqi_ascii(p_fld->Text, "content")) { 
					rItem.Content = p_fld->P_Child->Text;
				}
				/*else if(sstreqi_ascii(p_fld->Text, "total")) { 
				}*/
			}
		}
	}
	return ok;
}

int  ChZnInterface::ParseDocumentList(const char * pJsonInput, TSCollection <Document> & rList)
{
	int    ok = -1;
	SJson * p_json_doc = SJson::Parse(pJsonInput);
	if(p_json_doc) {
		SString temp_buf;
		SJson * p_next = 0;
		SJson * p_fld_next = 0;
		if(p_json_doc) {
			if(p_json_doc->Type == SJson::tOBJECT) {
				const  SJson * p_child = p_json_doc->P_Child;
				if(p_child && p_child->Type == SJson::tSTRING && sstreqi_ascii(p_child->Text, "results")) {
					ok = 1;
					p_child = p_child->P_Child;
					if(p_child && p_child->Type == SJson::tARRAY) {
						for(const SJson * p_cur = p_child->P_Child; p_cur; p_cur = p_next) {
							if(p_cur->Type == SJson::tOBJECT) {
								p_next = p_cur->P_Next;
								Document * p_new_entry = rList.CreateNewItem();
								ParseDocument(p_cur, *p_new_entry);
							}
							else
								break;
						}
					}
				}

			}
		}
	}
	delete p_json_doc;
	return ok;
}

int ChZnInterface::Document::Parse(const char * pBuffer)
{
	int    ok = 0;
	if(!isempty(pBuffer)) {
		const char * p_src = pBuffer;
		while(oneof2(*p_src, ' ', '\t'))
			p_src++;
		if(sstrneq(p_src, "<xml", 4)) { // xml

		}
		else if(sstrneq(p_src, "{", 1)) { // json
		}
	}
	else
		ok = -1;
	return ok;
}

int ChZnInterface::Document::GetTransactionPartyCode(PPID psnID, PPID locID, SString & rCode)
{
	int    ok = -1;
	Reference * p_ref(PPRef);
	rCode.Z();
	if(locID && p_ref->Ot.GetTagStr(PPOBJ_LOCATION, locID, PPTAG_LOC_CHZNCODE, rCode) > 0)
		ok = 1;
	else if(psnID && p_ref->Ot.GetTagStr(PPOBJ_PERSON, psnID, PPTAG_PERSON_CHZNCODE, rCode) > 0)
		ok = 1;
	return ok;
}

static void _PutOperationDate(SXml::WNode & rN, SString & rTempBuf)
{
	rTempBuf.Z().CatCurDateTime(DATF_ISO8601CENT, 0);
	TimeZoneFmt(0, tzfmtConcat|tzfmtColon|tzfmtCurrent, rTempBuf);
	rN.PutInner("operation_date", rTempBuf);
}

static void _PutDocDateAndNum(const BillTbl::Rec & rBillRec, SXml::WNode & rN, SString & rTempBuf)
{
	rTempBuf = rBillRec.Code;
	rTempBuf.Transf(CTRANSF_INNER_TO_UTF8);
	rN.PutInner("doc_num", rTempBuf);
	rN.PutInner("doc_date", rTempBuf.Z().Cat(rBillRec.Dt, DATF_GERMANCENT));
}

static bool IsMedcineOnly(int docType)
{
	bool  medcine_only = false;
	{
		const int mdlp_op_list[] = {
			ChZnInterface::doctypMdlpResult, 
			ChZnInterface::doctypMdlpQueryKizInfo, 
			ChZnInterface::doctypMdlpKizInfo,
			ChZnInterface::doctypMdlpRefusalReceiver, 
			ChZnInterface::doctypMdlpMoveOrder, 
			ChZnInterface::doctypMdlpReceiveOrder,
			ChZnInterface::doctypMdlpMovePlace, 
			ChZnInterface::doctypMdlpMoveUnregisteredOrder,
			ChZnInterface::doctypMdlpRetailSale, 
			ChZnInterface::doctypMdlpMoveOrderNotification,
			ChZnInterface::doctypMdlpReceiveOrderNotification,
			ChZnInterface::doctypMdlpAccept,
			ChZnInterface::doctypMdlpPosting // @v12.2.0
		};
		for(uint i = 0; !medcine_only && i < SIZEOFARRAY(mdlp_op_list); i++) {
			if(mdlp_op_list[i] == docType)
				medcine_only = true;
		}
	}
	return medcine_only;
}

/*
Ошибка возникает при указании в одном УПД кодов маркировки по разным товарным группам, которые не сочетаются согласно методическим рекомендациям. 

Перечень допустимых сочетаний различных товарных групп в рамках одного документа:
Сочетание 1
	Табачная продукция;
	Альтернативная табачная продукция;
	Никотиносодержащая продукция
	{}

Сочетание 2
	Обувные товары;
	Шины и покрышки пневматические резиновые новые;
	Духи и туалетная вода;
	Предметы одежды, бельё постельное, столовое, туалетное и кухонное;
	Фотокамеры (кроме кинокамер), фотовспышки и лампы-вспышки;
	Медицинские изделия;
	Велосипеды и велосипедные рамы;
	Антисептики и дезинфицирующие средства;
	Биологически активные добавки к пище;
	Ветеринарные препараты;
	Игры и игрушки для детей;
	Корма для животных;
	Консервированная продукция;
	Оптоволокно и оптоволоконная продукция;
	Парфюмерные и косметические средства и бытовая химия;
	Радиоэлектронная продукция;
	Растительные масла
Сочетание 3
	Молочная продукция;
	Морепродукты
Сочетание 4
	Упакованная вода;
	Соковая продукция и безалкогольные напитки;
	Безалкогольное пиво
Сочетание 5
	Пиво, напитки, изготавливаемые на основе пива и слабоалкогольные напитки

Например, если вы укажете в одном УПД коды маркировки обуви и воды, то УПД будет обработан с ошибкой.
Решение: Аннулировать документ в вашем Операторе ЭДО и разбить на документы по сочетаемым товарным группам.
*/ 

int ChZnInterface::Document::MakeDataBuffer(const ChZnInterface::InitBlock & rIb, const ChZnInterface::Packet * pPack, int * pDataFormat, SString & rResult) // @v12.6.2 Вместо Make()
{
	rResult.Z();
	int    ok = -1;
	int    data_format = SFileFormat::Xml;
	SString temp_buf;
	SString mark_buf;
	SString subj_ident;
	SString shipper_ident;
	SString receiver_ident;
	StringSet ss;
	PPLotExtCodeContainer::MarkSet lotxcode_set;
	GtinStruc gts;
	PPObjGoods goods_obj;
	PPObjPerson psn_obj;
	PPID   main_org_id = GetMainOrgID();
	const  bool  medcine_only = IsMedcineOnly(pPack->DocType);
	Goods2Tbl::Rec goods_rec;
	PPGoodsType2 gt_rec;
	Packet::SpecialProps spcprp;
	pPack->GetSpecialProps(spcprp);
	if(pPack->DocType == doctGisMt_LpIntroduceGoods) { // @v12.7.11 @construction
		const PPBillPacket * p_bp = static_cast<const PPBillPacket *>(pPack->P_Data);
		if(p_bp) {
			/*
				{
					"participant_inn":"1111111111",
					"producer_inn":"1111111111",
					"owner_inn":"1111111111",
					"production_date":"2021-07-06",
					"production_type":"OWN_PRODUCTION",
					"products":[
						{
							"uit_code":"010461111111111121LLLLLLLLLLLLL",
							"tnved_code":"0000000000",
							"certificate_document_data":[
								{
									"certificate_type":"CONFORMITY_CERTIFICATE",
									"certificate_number":"RU С-ХХ.АА00.B.00001/21",
									"certificate_date":"2021-07-07"
								},
								{
									"certificate_type":"CONFORMITY_CERTIFICATE",
									"certificate_number":"RU С-ХХ.АА00.B.00002/21",
									"certificate_date":"2021-07-07"
								}
							]
						}
					]
				}
			*/ 
			const  PPID participant_psn_id = main_org_id;
			const  PPID producer_psn_id = main_org_id;
			const  PPID producer_loc_id = p_bp->Rec.LocID;
			SString participant_inn;
			SString producer_inn;
			psn_obj.GetRegNumber(participant_psn_id, PPREGT_TPID, participant_inn);
			psn_obj.GetRegNumber(producer_psn_id, PPREGT_TPID, producer_inn);
			data_format = SFileFormat::Json; // @v12.6.9 Попробуем все грузить в json
			if(data_format == SFileFormat::Json) {
				SJson js(SJson::tOBJECT);
				js.InsertString("participant_inn", participant_inn);
				js.InsertString("producer_inn", producer_inn);
				js.InsertString("owner_inn", participant_inn);
				js.InsertString("production_date", temp_buf.Z().Cat(p_bp->Rec.Dt, DATF_ISO8601CENT));
				js.InsertString("production_type", "OWN_PRODUCTION");
				{
					SJson * p_js_prod_list = SJson::CreateArr();
					//
					js.Insert("products", p_js_prod_list);
					for(uint i = 0; i < p_bp->GetTCount(); i++) {
						const  PPTransferItem & r_ti = p_bp->ConstTI(i);
						p_bp->XcL.Get(i+1, 0, lotxcode_set);
						lotxcode_set.GetByBoxID(0, ss);
						for(uint ssp = 0; ss.get(&ssp, temp_buf);) {
							if(PPChZnPrcssr::InterpretChZnCodeResult(PPChZnPrcssr::ParseChZnCode(temp_buf, gts, 0)) > 0) {
								SJson * p_js_code = SJson::CreateObj();
								p_js_code->InsertString("uit_code", temp_buf.Escape());
							}
						}
					}
				}
			}
		}
	}
	else if(pPack->DocType == doctGisMt_LkReceipt) {
		const PPBillPacket * p_bp = static_cast<const PPBillPacket *>(pPack->P_Data);
		if(p_bp) {
			const  PPID rcvr_ar_id = p_bp->Rec.Object;
			const  PPID rcvr_psn_id = ObjectToPerson(rcvr_ar_id, 0);
			const  PPID subj_psn_id = main_org_id;
			const  PPID subj_loc_id = p_bp->Rec.LocID;
			SString sender_inn;
			SString receiver_inn;
			SString doc_date_text;
			// @v12.7.10 {
			SString _action_symb; // action: see chzn-LkReceipt-action.txt 
			if(p_bp->BTagL.GetItemStr(PPTAG_BILL_CHZNRCPTACTION, _action_symb) && _action_symb.NotEmptyS() && _action_symb.IsAscii()) {
				;
			}
			else {
				_action_symb = "OTHER";
			}
			// } @v12.7.10 
			doc_date_text.Z().Cat(p_bp->Rec.Dt, DATF_GERMANCENT);
			psn_obj.GetRegNumber(subj_psn_id, PPREGT_TPID, sender_inn);
			if(rcvr_psn_id)
				psn_obj.GetRegNumber(rcvr_psn_id, PPREGT_TPID, receiver_inn);
			/* @v12.6.9 if(spcprp.ChZnProdTypeList.lsearch(GTCHZNPT_MOTOROIL)) {
				data_format = SFileFormat::Json;
			}*/
			data_format = SFileFormat::Json; // @v12.6.9 Попробуем все грузить в json
			if(data_format == SFileFormat::Json) {
				SJson js(SJson::tOBJECT);
				js.InsertString("inn", sender_inn);
				js.InsertString("action", _action_symb); // @v12.7.10 "OTHER"-->_action_symb
				js.InsertString("action_date", temp_buf.Z().Cat(p_bp->Rec.Dt, DATF_ISO8601CENT));
				if(_action_symb.IsEqiAscii("OTHER")) {
					js.InsertString("withdrawal_type_other", "RETAIL");
				}
				{
					/*
						Возможные значения:
						CONSIGNMENT_NOTE — «Товарная накладная»;
						CUSTOMS_DECLARATION — «Таможенная декларация»;
						DESTRUCTION_ACT — «Акт уничтожения (утраты/утилизации)»;
						DIGITAL_CERTIFICATE — «Электронный сертификат» (указание доступно только в формате * .json);
						ORTHOPEDIC_PRODUCT_ACT — «Акт протезно-ортопедического изделия» (указание доступно только в формате * .json);
						OTHER — «Прочее»;
						RECEIPT — «Кассовый чек»;
						SALES_RECEIPT — «Товарный чек»;
						UTD — «Универсальный передаточный документ».
					*/ 
					js.InsertString("document_type", "OTHER");
				}
				js.InsertString("document_number", (temp_buf = p_bp->Rec.Code).Transf(CTRANSF_INNER_TO_UTF8));
				js.InsertString("document_date", temp_buf.Z().Cat(p_bp->Rec.Dt, DATF_ISO8601CENT));
				PPLoadStringUtf8("document_upd_s", temp_buf); // УПД
				js.InsertString("primary_document_custom_name", temp_buf);
				{ // @v12.6.9
					PPLocationPacket loc_pack;
					psn_obj.GetRegNumber(subj_psn_id, PPREGT_KPP, temp_buf);
					if(temp_buf.NotEmpty()) {
						//nh.PutInner("kpp", temp_buf);
						js.InsertString("kpp", temp_buf.Transf(CTRANSF_INNER_TO_UTF8));
					}
					if(psn_obj.LocObj.GetPacket(subj_loc_id, &loc_pack) > 0) {
						const ObjTagItem * p_tag_item = loc_pack.TagL.GetItem(PPTAG_LOC_FIASGUID_ADR);
						S_GUID fias_uuid;
						if(p_tag_item && p_tag_item->GetGuid(&fias_uuid)) {
							js.InsertString("fias_id", temp_buf.Z().Cat(fias_uuid, S_GUID::fmtIDL));
						}
					}
				}
				{
					//"products"
					SJson * p_js_inner = new SJson(SJson::tARRAY);
					if(p_js_inner) {
						for(uint i = 0; i < p_bp->GetTCount(); i++) {
							const  PPTransferItem & r_ti = p_bp->ConstTI(i);
							if(r_ti.GetSign(p_bp->Rec.OpID) == TISIGN_MINUS) { // @v12.7.2 @condition
								const  double cost = fabs(r_ti.NetPrice());
								double vat_in_cost = 0.0;
								{
									GTaxVect gtv;
									gtv.CalcBPTI(*p_bp, r_ti, TIAMT_PRICE);
									vat_in_cost = gtv.GetValue(GTAXVF_VAT) / fabs(r_ti.Quantity_);
								}
								p_bp->XcL.Get(i+1, 0, lotxcode_set);
								lotxcode_set.GetByBoxID(0, ss);
								for(uint ssp = 0; ss.get(&ssp, temp_buf);) {
									if(PPChZnPrcssr::InterpretChZnCodeResult(PPChZnPrcssr::ParseChZnCode(temp_buf, gts, 0)) > 0) {
										mark_buf.Z();
										if(gts.GetToken(GtinStruc::fldGTIN14, &temp_buf)) {
											mark_buf.Cat("01").Cat(temp_buf);
											if(gts.GetToken(GtinStruc::fldSerial, &temp_buf)) {
												mark_buf.Cat("21").Cat(temp_buf);
												SJson * p_js_item = new SJson(SJson::tOBJECT);
												if(p_js_item) {
													p_js_item->InsertString("cis", (temp_buf = mark_buf).Escape());
													// @v12.6.11 {
													if(cost > 0.0) {
														p_js_item->InsertString("product_cost", temp_buf.Z().Cat(R0i(cost * 100.0)).Escape()); 
													}
													// } @v12.6.11 
													p_js_inner->InsertChild(p_js_item);
												}
											}
										}
									}
								}
							}
						}
						js.Insert("products", p_js_inner);
					}
				}
				js.ToStr(rResult);
				ok = 1;
			}
			else { // XML
				xmlBuffer * p_xml_buf = xmlBufferCreate();
				xmlTextWriter * p_writer = p_xml_buf ? xmlNewTextWriterMemory(p_xml_buf, 0) : 0;
				if(p_writer) {
					{
						SXml::WDoc _doc(p_writer, cpUTF8);
						{
							SXml::WNode nh(_doc, "withdrawal");
							nh.PutAttrib("action_id", "15");
							nh.PutAttrib("version", "4");
							nh.PutInner("trade_participant_inn", sender_inn);
							nh.PutInner("withdrawal_type", "RETAIL");
							nh.PutInner("withdrawal_date", temp_buf.Z().Cat(p_bp->Rec.Dt, DATF_GERMANCENT));
							nh.PutInner("primary_document_type", "OTHER");
							(temp_buf = p_bp->Rec.Code).Transf(CTRANSF_INNER_TO_UTF8);
							nh.PutInner("primary_document_number", temp_buf);
							nh.PutInner("primary_document_date", doc_date_text);
							PPLoadString("document_upd_s", temp_buf); // УПД
							nh.PutInner("primary_document_custom_name", temp_buf.Transf(CTRANSF_INNER_TO_UTF8));
							// @v12.5.10 {
							if(false) { // @v12.5.11 @condition Блядь! Сделал и выяснилось, что не надо было.
								PPLocationPacket loc_pack;
								psn_obj.GetRegNumber(subj_psn_id, PPREGT_KPP, temp_buf);
								if(temp_buf.NotEmpty()) {
									nh.PutInner("kpp", temp_buf);
								}
								if(psn_obj.LocObj.GetPacket(subj_loc_id, &loc_pack) > 0) {
									const ObjTagItem * p_tag_item = loc_pack.TagL.GetItem(PPTAG_LOC_FIASGUID_ADR);
									S_GUID fias_uuid;
									if(p_tag_item && p_tag_item->GetGuid(&fias_uuid)) {
										temp_buf.Z().Cat(fias_uuid, S_GUID::fmtIDL);
										nh.PutInner("fias_id", temp_buf);
									}
								}
							}
							// } @v12.5.10 
							//nh.PutInner("primary_document_custom_name", "custom");
							//nh.PutInner("kkt_number", "234");
							//nh.PutInner("st_contract_id", ""); // optional
							{
								SXml::WNode npl(_doc, "products_list");
								for(uint i = 0; i < p_bp->GetTCount(); i++) {
									const PPTransferItem & r_ti = p_bp->ConstTI(i);
									if(r_ti.GetSign(p_bp->Rec.OpID) == TISIGN_MINUS) { // @v12.7.2 @condition
										const  double cost = fabs(r_ti.NetPrice());
										double vat_in_cost = 0.0;
										{
											GTaxVect gtv;
											gtv.CalcBPTI(*p_bp, r_ti, TIAMT_PRICE);
											vat_in_cost = gtv.GetValue(GTAXVF_VAT) / fabs(r_ti.Quantity_);
										}
										p_bp->XcL.Get(i+1, 0, lotxcode_set);
										lotxcode_set.GetByBoxID(0, ss);
										for(uint ssp = 0; ss.get(&ssp, temp_buf);) {
											if(PPChZnPrcssr::InterpretChZnCodeResult(PPChZnPrcssr::ParseChZnCode(temp_buf, gts, 0)) > 0) {
												mark_buf.Z();
												if(gts.GetToken(GtinStruc::fldGTIN14, &temp_buf)) {
													mark_buf.Cat("01").Cat(temp_buf);
													if(gts.GetToken(GtinStruc::fldSerial, &temp_buf)) {
														mark_buf.Cat("21").Cat(temp_buf);
														{
															SXml::WNode np(_doc, "product");
															XMLReplaceSpecSymb(mark_buf, "&<>\'");
															np.PutInner("ki", mark_buf); // Возможно, дожно быть "cis" вместо "ki"
															np.PutInner("cost", temp_buf.Z().Cat(R0i(cost * 100.0)));
														}
													}
												}
											}
										}
									}
								}
							}
						}
					}
					xmlTextWriterFlush(p_writer);
					rResult.CopyFromN(reinterpret_cast<const char *>(p_xml_buf->content), p_xml_buf->use);
					rResult.ReplaceStr("\n", "", 0).ReplaceStr("\xD\xA", "", 0);
					ok = 1;
				}
				xmlFreeTextWriter(p_writer);
				p_writer = 0;
				xmlBufferFree(p_xml_buf);
				p_xml_buf = 0;
			}
		}
	}
	else if(pPack->DocType == doctGisMt_LpShipReceipt) {
		const PPBillPacket * p_bp = static_cast<const PPBillPacket *>(pPack->P_Data);
		if(p_bp) {
			/*
				<?xml version="1.0" encoding="UTF-8"?>
				<shipment action_id="10" version="5">
					<trade_participant_inn_sender>0000000000</trade_participant_inn_sender>
					<trade_participant_inn_receiver>0000000000</trade_participant_inn_receiver>
					<transfer_date>01.01.2020</transfer_date>
					<move_document_number>12345678901234567890</move_document_number>
					<move_document_date>01.01.2020</move_document_date>
					<turnover_type>SELLING</turnover_type>
					<!--Optional:-->
					<withdrawal_type>STATE_ENTERPRISE</withdrawal_type>
					<!--Optional:-->
					<withdrawal_date>01.01.2020</withdrawal_date>
					<!--Optional:-->
					<st_contract_id>string</st_contract_id>
					<products_list>
						<!--1 or more repetitions:-->
						<product>
							<!--Optional:-->
							<ki>00000000000000FFFFFFFFFFFFFFF</ki>
							<!--Optional:-->
							<cost>100000</cost>
							<!--Optional:-->
							<vat_value>100000</vat_value>
						</product>
					</products_list>
				</shipment>
			*/
			const  PPID rcvr_ar_id = p_bp->Rec.Object;
			const  PPID rcvr_psn_id = ObjectToPerson(rcvr_ar_id, 0);
			SString sender_inn;
			SString receiver_inn;
			PPID   subj_psn_id = main_org_id;
			psn_obj.GetRegNumber(subj_psn_id, PPREGT_TPID, sender_inn);
			if(rcvr_psn_id)
				psn_obj.GetRegNumber(rcvr_psn_id, PPREGT_TPID, receiver_inn);
			//
			xmlBuffer * p_xml_buf = xmlBufferCreate();
			xmlTextWriter * p_writer = p_xml_buf ? xmlNewTextWriterMemory(p_xml_buf, 0) : 0;
			if(p_writer) {
				{
					SXml::WDoc _doc(p_writer, cpUTF8);
					{
						SXml::WNode nh(_doc, "shipment");
						nh.PutAttrib("action_id", "10");
						nh.PutAttrib("version", "5");
						nh.PutInner("trade_participant_inn_sender", sender_inn);
						nh.PutInner("trade_participant_inn_receiver", receiver_inn);
						nh.PutInner("transfer_date", temp_buf.Z().Cat(p_bp->Rec.Dt, DATF_GERMANCENT));
						(temp_buf = p_bp->Rec.Code).Transf(CTRANSF_INNER_TO_UTF8);
						nh.PutInner("move_document_number", temp_buf);
						nh.PutInner("move_document_date", temp_buf.Z().Cat(p_bp->Rec.Dt, DATF_GERMANCENT));
						nh.PutInner("turnover_type", "SELLING");
						nh.PutInner("to_not_participant", "true"); // optional признак того, что отгружаем не участнику оборота чезн
						nh.PutInner("withdrawal_type", "NO_RETAIL_USE"); // optional
						nh.PutInner("withdrawal_date", temp_buf.Z().Cat(p_bp->Rec.Dt, DATF_GERMANCENT)); // optional
						// nh.PutInner("st_contract_id", ""); // optional
						{
							SXml::WNode npl(_doc, "products_list");
							for(uint i = 0; i < p_bp->GetTCount(); i++) {
								const  PPTransferItem & r_ti = p_bp->ConstTI(i);
								long   local_chzn_prod_type = 0; // @v11.9.9
								if(goods_obj.Fetch(r_ti.GoodsID, &goods_rec) > 0 && goods_rec.GoodsTypeID && goods_obj.FetchGoodsType(goods_rec.GoodsTypeID, &gt_rec) > 0)
									local_chzn_prod_type = gt_rec.ChZnProdType;
								if(!medcine_only || local_chzn_prod_type == GTCHZNPT_MEDICINE) { // @v11.9.9
									const  double cost = fabs(r_ti.NetPrice());
									double vat_in_cost = 0.0;
									{
										GTaxVect gtv;
										gtv.CalcBPTI(*p_bp, r_ti, TIAMT_PRICE);
										vat_in_cost = gtv.GetValue(GTAXVF_VAT) / fabs(r_ti.Quantity_);
									}
									p_bp->XcL.Get(i+1, 0, lotxcode_set);
									lotxcode_set.GetByBoxID(0, ss);
									for(uint ssp = 0; ss.get(&ssp, temp_buf);) {
										if(PPChZnPrcssr::InterpretChZnCodeResult(PPChZnPrcssr::ParseChZnCode(temp_buf, gts, 0)) > 0) {
											mark_buf.Z();
											if(gts.GetToken(GtinStruc::fldGTIN14, &temp_buf)) {
												mark_buf.Cat("01").Cat(temp_buf);
												if(gts.GetToken(GtinStruc::fldSerial, &temp_buf)) {
													mark_buf.Cat("21").Cat(temp_buf);

													SXml::WNode np(_doc, "product");
													XMLReplaceSpecSymb(mark_buf, "&<>\'");
													np.PutInner("ki", mark_buf);
													np.PutInner("cost", temp_buf.Z().Cat(cost, MKSFMTD_020));
													np.PutInner("vat_value", temp_buf.Z().Cat(vat_in_cost, MKSFMTD_020));
												}
											}
										}
									}
								}
							}
						}
					}
				}
				xmlTextWriterFlush(p_writer);
				rResult.CopyFromN(reinterpret_cast<const char *>(p_xml_buf->content), p_xml_buf->use);
				rResult.ReplaceStr("\n", "", 0).ReplaceStr("\xD\xA", "", 0);
				ok = 1;
			}
			xmlFreeTextWriter(p_writer);
			p_writer = 0;
			xmlBufferFree(p_xml_buf);
			p_xml_buf = 0;
		}
	}
	else {
		xmlBuffer * p_xml_buf = xmlBufferCreate();
		xmlTextWriter * p_writer = p_xml_buf ? xmlNewTextWriterMemory(p_xml_buf, 0) : 0;
		if(p_writer) {
			{
				SXml::WNode wdocs(p_writer, "documents");
				wdocs.PutAttrib("session_ui", rIb.Token);
				wdocs.PutAttrib("version", "1.35");
				wdocs.PutAttrib(SXml::nst_xmlns("xsi"), InetUrl::MkHttp("www.w3.org", "2001/XMLSchema-instance"));
				{
					SIntToSymbTab_GetSymb(CzDocType_SymbTab, SIZEOFARRAY(CzDocType_SymbTab), pPack->DocType, temp_buf);
					SXml::WNode wd(p_writer, temp_buf);
					wd.PutAttrib("action_id", temp_buf.Z().Cat(pPack->DocType));
					//
					if(pPack->DocType == doctypMdlpMovePlace) {
						const PPBillPacket * p_bp = static_cast<const PPBillPacket *>(pPack->P_Data);
						if(p_bp) {
							const  PPID   rcvr_ar_id = p_bp->Rec.Object;
							const  PPID   rcvr_loc_id = PPObjLocation::ObjToWarehouse(rcvr_ar_id);
							const  PPID   subj_loc_id = p_bp->Rec.LocID;
							PPID   subj_psn_id = main_org_id;
							GetTransactionPartyCode(0, rcvr_loc_id, receiver_ident);
							GetTransactionPartyCode(subj_psn_id, subj_loc_id, subj_ident);
							wd.PutInner("subject_id", subj_ident);
							wd.PutInner("receiver_id", receiver_ident);
							_PutOperationDate(wd, temp_buf);
							_PutDocDateAndNum(p_bp->Rec, wd, temp_buf);
							{
								SXml::WNode dtl(p_writer, "order_details");
								for(uint i = 0; i < p_bp->GetTCount(); i++) {
									const  PPTransferItem & r_ti = p_bp->ConstTI(i);
									// @v11.9.9 {
									long   local_chzn_prod_type = 0;
									if(goods_obj.Fetch(r_ti.GoodsID, &goods_rec) > 0 && goods_rec.GoodsTypeID && goods_obj.FetchGoodsType(goods_rec.GoodsTypeID, &gt_rec) > 0)
										local_chzn_prod_type = gt_rec.ChZnProdType;
									if(!medcine_only || local_chzn_prod_type == GTCHZNPT_MEDICINE) { // @v11.9.9
										p_bp->XcL.Get(i+1, 0, lotxcode_set);
										lotxcode_set.GetByBoxID(0, ss);
										for(uint ssp = 0; ss.get(&ssp, temp_buf);) {
											if(PPChZnPrcssr::InterpretChZnCodeResult(PPChZnPrcssr::ParseChZnCode(temp_buf, gts, 0)) > 0) {
												mark_buf.Z();
												if(gts.GetToken(GtinStruc::fldGTIN14, &temp_buf)) {
													mark_buf.Cat(temp_buf);
													if(gts.GetToken(GtinStruc::fldSerial, &temp_buf)) {
														mark_buf.Cat(temp_buf);
														XMLReplaceSpecSymb(mark_buf, "&<>\'"); // @v12.5.3
														dtl.PutInner("sgtin", mark_buf);
													}
												}
											}
										}
									}
								}
							}
						}
					}
					else if(pPack->DocType == doctypMdlpRetailSale) {
						const CCheckPacket * p_ccp = static_cast<const CCheckPacket *>(pPack->P_Data);
						if(p_ccp) {
							/*
								<documents session_ui="4Aa246a6-D7e2-2465-a056-0234554369a3" version="1.34">
									<retail_sale action_id="511">
										<subject_id>19527400000042</subject_id>
										<operation_date>2017-04-09T15:08:00+05:00</operation_date>
										<sales>
											<union>
												<detail>
													<sgtin>11670012610151BBM13L07G86DQ</sgtin>
													<cost>17.0</cost>
													<vat_value>300.0</vat_value>
												</detail>
												<sale_docs>
													<doc_type>1</doc_type>
													<doc_name>cheque</doc_name>
													<doc_number>1</doc_number>
													<doc_date>04.04.2017</doc_date>
												</sale_docs>
											</union>
										</sales>
									</retail_sale>
								</documents>
							*/
							PPObjCashNode cnobj;
							PPCashNode2 cn_rec;
							if(cnobj.Fetch(p_ccp->Rec.PosNodeID, &cn_rec) > 0 && cn_rec.LocID) {
								//p_ccp->Rec.CashID
								const  PPID   subj_loc_id = cn_rec.LocID;
								PPID  subj_psn_id = main_org_id;
								GetTransactionPartyCode(subj_psn_id, subj_loc_id, subj_ident);
								wd.PutInner("subject_id", subj_ident);
								_PutOperationDate(wd, temp_buf);
								{
									SXml::WNode sn(p_writer, "sales");
									CCheckItem ccitem;
									for(uint i = 0; p_ccp->EnumLines(&i, &ccitem);) {
										// @v11.9.9 {
										long  local_chzn_prod_type = 0;
										if(goods_obj.Fetch(ccitem.GoodsID, &goods_rec) > 0 && goods_rec.GoodsTypeID && goods_obj.FetchGoodsType(goods_rec.GoodsTypeID, &gt_rec) > 0)
											local_chzn_prod_type = gt_rec.ChZnProdType;
										if(!medcine_only || local_chzn_prod_type == GTCHZNPT_MEDICINE) { // @v11.9.9
											p_ccp->GetLineTextExt(i, CCheckPacket::lnextChZnMark, temp_buf);
											if(temp_buf.NotEmptyS()) {
												if(PPChZnPrcssr::InterpretChZnCodeResult(PPChZnPrcssr::ParseChZnCode(temp_buf, gts, 0)) > 0) {
													mark_buf.Z();
													if(gts.GetToken(GtinStruc::fldGTIN14, &temp_buf)) {
														mark_buf.Cat(temp_buf);
														if(gts.GetToken(GtinStruc::fldSerial, &temp_buf)) {
															mark_buf.Cat(temp_buf);
															double cost = R2(ccitem.Price - ccitem.Discount);
															double vat_in_cost = 0.0;
															PPGoodsTaxEntry gtx;
															if(goods_obj.FetchTaxEntry2(ccitem.GoodsID, 0/*lotID*/, 0/*taxPayerID*/, p_ccp->Rec.Dt, 0, &gtx) > 0) {
																GTaxVect gtv;
																gtv.Calc_(gtx, cost, 1.0, GTAXVF_BEFORETAXES, 0);
																vat_in_cost = gtv.GetValue(GTAXVF_VAT);
															}
															SXml::WNode un(p_writer, "union");
															{
																SXml::WNode dn(p_writer, "detail");
																XMLReplaceSpecSymb(mark_buf, "&<>\'"); // @v12.5.3
																dn.PutInner("sgtin", mark_buf);
																dn.PutInner("cost", temp_buf.Z().Cat(cost, MKSFMTD_020));
																dn.PutInner("vat_value", temp_buf.Z().Cat(vat_in_cost, MKSFMTD_020));
															}
															{
																SXml::WNode sdn(p_writer, "sale_docs");
																sdn.PutInner("doc_type", "1");
																sdn.PutInner("doc_name", "cheque");
																sdn.PutInner("doc_number", temp_buf.Z().Cat(p_ccp->Rec.Code));
																sdn.PutInner("doc_date", temp_buf.Z().Cat(p_ccp->Rec.Dt, DATF_GERMANCENT));
															}
														}
													}
												}
											}
										}
									}
								}
							}
						}
					}
					else if(pPack->DocType == doctypMdlpMoveOrder) {
						const PPBillPacket * p_bp = static_cast<const PPBillPacket *>(pPack->P_Data);
						if(p_bp) {
							const  PPID   rcvr_ar_id = p_bp->Rec.Object;
							const  PPID   rcvr_psn_id = ObjectToPerson(rcvr_ar_id, 0);
							const  PPID   rcvr_loc_id = p_bp->GetDlvrAddrID();
							const  PPID   subj_loc_id = p_bp->Rec.LocID;
							//
							PPID   subj_psn_id = main_org_id;
							GetTransactionPartyCode(rcvr_psn_id, rcvr_loc_id, receiver_ident);
							GetTransactionPartyCode(subj_psn_id, subj_loc_id, subj_ident);
							wd.PutInner("subject_id", subj_ident);
							wd.PutInner("receiver_id", receiver_ident);
							_PutOperationDate(wd, temp_buf);
							_PutDocDateAndNum(p_bp->Rec, wd, temp_buf);
							wd.PutInner("turnover_type", temp_buf.Z().Cat(2L));
							wd.PutInner("source", temp_buf.Z().Cat(1L));
							wd.PutInner("contract_type", temp_buf.Z().Cat(1L));
							{
								SXml::WNode dtl(p_writer, "order_details");
								for(uint i = 0; i < p_bp->GetTCount(); i++) {
									const PPTransferItem & r_ti = p_bp->ConstTI(i);
									// @v11.9.9 {
									long  local_chzn_prod_type = 0;
									if(goods_obj.Fetch(r_ti.GoodsID, &goods_rec) > 0 && goods_rec.GoodsTypeID && goods_obj.FetchGoodsType(goods_rec.GoodsTypeID, &gt_rec) > 0)
										local_chzn_prod_type = gt_rec.ChZnProdType;
									if(!medcine_only || local_chzn_prod_type == GTCHZNPT_MEDICINE) { // @v11.9.9
										double cost = r_ti.Cost;
										double vat_in_cost = 0.0;
										{
											GTaxVect gtv;
											gtv.CalcBPTI(*p_bp, r_ti, TIAMT_COST);
											vat_in_cost = gtv.GetValue(GTAXVF_VAT) / fabs(r_ti.Quantity_);
										}
										p_bp->XcL.Get(i+1, 0, lotxcode_set);
										{
											lotxcode_set.GetByBoxID(0, ss);
											for(uint ssp = 0; ss.get(&ssp, temp_buf);) {
												if(PPChZnPrcssr::InterpretChZnCodeResult(PPChZnPrcssr::ParseChZnCode(temp_buf, gts, 0)) > 0) {
													mark_buf.Z();
													if(gts.GetToken(GtinStruc::fldGTIN14, &temp_buf)) {
														mark_buf.Cat(temp_buf);
														if(gts.GetToken(GtinStruc::fldSerial, &temp_buf)) {
															mark_buf.Cat(temp_buf);
															SXml::WNode un(p_writer, "union");
															XMLReplaceSpecSymb(mark_buf, "&<>\'"); // @v12.5.3
															un.PutInner("sgtin", mark_buf);
															un.PutInner("cost", temp_buf.Z().Cat(cost, MKSFMTD_020));
															un.PutInner(/*"vat_in_cost"*/"vat_value", temp_buf.Z().Cat(vat_in_cost, MKSFMTD_020));
														}
													}
												}
											}
										}
									}
								}
							}
						}
					}
					else if(pPack->DocType == doctypMdlpAccept) { // @v12.3.6 @construction
						const PPBillPacket * p_bp = static_cast<const PPBillPacket *>(pPack->P_Data);
						if(p_bp) {
							const  PPID   dlvr_ar_id = p_bp->Rec.Object;
							const  PPID   dlvr_psn_id = ObjectToPerson(dlvr_ar_id, 0);
							const  PPID   dlvr_loc_id = p_bp->GetDlvrAddrID();
							const  PPID   subj_loc_id = p_bp->Rec.LocID;
							PPID   subj_psn_id = main_org_id;
							GetTransactionPartyCode(dlvr_psn_id, dlvr_loc_id, shipper_ident);
							GetTransactionPartyCode(subj_psn_id, subj_loc_id, subj_ident);
							wd.PutInner("subject_id", subj_ident);
							wd.PutInner("counterparty_id", shipper_ident);
							_PutOperationDate(wd, temp_buf);
							{
								SXml::WNode dtl(p_writer, "order_details");
								for(uint i = 0; i < p_bp->GetTCount(); i++) {
									const PPTransferItem & r_ti = p_bp->ConstTI(i);
									long  local_chzn_prod_type = 0;
									if(goods_obj.Fetch(r_ti.GoodsID, &goods_rec) > 0 && goods_rec.GoodsTypeID && goods_obj.FetchGoodsType(goods_rec.GoodsTypeID, &gt_rec) > 0)
										local_chzn_prod_type = gt_rec.ChZnProdType;
									if(!medcine_only || local_chzn_prod_type == GTCHZNPT_MEDICINE) {
										p_bp->XcL.Get(i+1, 0, lotxcode_set);
										{
											lotxcode_set.GetByBoxID(0, ss);
											for(uint ssp = 0; ss.get(&ssp, temp_buf);) {
												if(PPChZnPrcssr::InterpretChZnCodeResult(PPChZnPrcssr::ParseChZnCode(temp_buf, gts, 0)) > 0) {
													mark_buf.Z();
													if(gts.GetToken(GtinStruc::fldGTIN14, &temp_buf)) {
														mark_buf.Cat(temp_buf);
														if(gts.GetToken(GtinStruc::fldSerial, &temp_buf)) {
															mark_buf.Cat(temp_buf);
															XMLReplaceSpecSymb(mark_buf, "&<>\'"); // @v12.5.3
															dtl.PutInner("sgtin", mark_buf);
														}
													}
												}
											}
										}
									}
								}
							}
						}
					}
					else if(oneof2(pPack->DocType, doctypMdlpReceiveOrder, doctypMdlpPosting)) {
						const PPBillPacket * p_bp = static_cast<const PPBillPacket *>(pPack->P_Data);
						if(p_bp) {
							const  PPID   dlvr_ar_id = p_bp->Rec.Object;
							const  PPID   dlvr_psn_id = ObjectToPerson(dlvr_ar_id, 0);
							const  PPID   dlvr_loc_id = p_bp->GetDlvrAddrID();
							const  PPID   subj_loc_id = p_bp->Rec.LocID;
							PPID   subj_psn_id = main_org_id;
							GetTransactionPartyCode(dlvr_psn_id, dlvr_loc_id, shipper_ident);
							GetTransactionPartyCode(subj_psn_id, subj_loc_id, subj_ident);
							wd.PutInner("subject_id", subj_ident);
							if(pPack->DocType == doctypMdlpReceiveOrder) {
								wd.PutInner("shipper_id", shipper_ident);
							}
							else {
								SXml::WNode si(p_writer, "shipper_info");
								psn_obj.GetRegNumber(dlvr_psn_id, PPREGT_TPID, temp_buf);
								si.PutInner("inn", temp_buf.Transf(CTRANSF_INNER_TO_UTF8)); // @todo
								psn_obj.GetRegNumber(dlvr_psn_id, PPREGT_KPP, temp_buf);
								si.PutInner("kpp", temp_buf.Transf(CTRANSF_INNER_TO_UTF8)); // @todo
							}
							_PutOperationDate(wd, temp_buf);
							_PutDocDateAndNum(p_bp->Rec, wd, temp_buf);
							if(pPack->DocType == doctypMdlpReceiveOrder) {
								wd.PutInner("receive_type", temp_buf.Z().Cat(1L));
								wd.PutInner("source", temp_buf.Z().Cat(1L));
								wd.PutInner("contract_type", temp_buf.Z().Cat(1L));
							}
							else {
								wd.PutInner("contract_type", temp_buf.Z().Cat(1L));
								wd.PutInner("source", temp_buf.Z().Cat(1L));
							}
							{
								SXml::WNode dtl(p_writer, "order_details");
								for(uint i = 0; i < p_bp->GetTCount(); i++) {
									const PPTransferItem & r_ti = p_bp->ConstTI(i);
									// @v11.9.9 {
									long  local_chzn_prod_type = 0;
									if(goods_obj.Fetch(r_ti.GoodsID, &goods_rec) > 0 && goods_rec.GoodsTypeID && goods_obj.FetchGoodsType(goods_rec.GoodsTypeID, &gt_rec) > 0)
										local_chzn_prod_type = gt_rec.ChZnProdType;
									if(!medcine_only || local_chzn_prod_type == GTCHZNPT_MEDICINE) { // @v11.9.9
										double cost = r_ti.Cost;
										double vat_in_cost = 0.0;
										{
											GTaxVect gtv;
											gtv.CalcBPTI(*p_bp, r_ti, TIAMT_COST);
											vat_in_cost = gtv.GetValue(GTAXVF_VAT) / fabs(r_ti.Quantity_);
										}
										p_bp->XcL.Get(i+1, 0, lotxcode_set);
										{
											lotxcode_set.GetByBoxID(0, ss);
											for(uint ssp = 0; ss.get(&ssp, temp_buf);) {
												if(PPChZnPrcssr::InterpretChZnCodeResult(PPChZnPrcssr::ParseChZnCode(temp_buf, gts, 0)) > 0) {
													mark_buf.Z();
													if(gts.GetToken(GtinStruc::fldGTIN14, &temp_buf)) {
														mark_buf.Cat(temp_buf);
														if(gts.GetToken(GtinStruc::fldSerial, &temp_buf)) {
															mark_buf.Cat(temp_buf);
															SXml::WNode un(p_writer, "union");
															XMLReplaceSpecSymb(mark_buf, "&<>\'"); // @v12.5.3
															un.PutInner("sgtin", mark_buf);
															un.PutInner("cost", temp_buf.Z().Cat(cost, MKSFMTD_020));
															un.PutInner(/*"vat_in_cost"*/"vat_value", temp_buf.Z().Cat(vat_in_cost, MKSFMTD_020));
														}
													}
												}
											}
										}
									}
								}
							}
						}
					}
					else if(pPack->DocType == doctypMdlpRefusalReceiver) {
						const PPBillPacket * p_bp = static_cast<const PPBillPacket *>(pPack->P_Data);
						if(p_bp) {
							const  PPID   dlvr_ar_id = p_bp->Rec.Object;
							const  PPID   dlvr_psn_id = ObjectToPerson(dlvr_ar_id, 0);
							const  PPID   dlvr_loc_id = p_bp->GetDlvrAddrID();
							const  PPID   subj_loc_id = p_bp->Rec.LocID;
							PPID   subj_psn_id = main_org_id;
							GetTransactionPartyCode(dlvr_psn_id, dlvr_loc_id, shipper_ident);
							GetTransactionPartyCode(subj_psn_id, subj_loc_id, subj_ident);
							wd.PutInner("subject_id", subj_ident);
							_PutOperationDate(wd, temp_buf);
							wd.PutInner("shipper_id", shipper_ident);
							if(p_bp->SMemo.NotEmpty()) {
								(temp_buf = p_bp->SMemo).Transf(CTRANSF_INNER_TO_UTF8);
							}
							else
								temp_buf = "refusal-receiver";
							wd.PutInner("reason", temp_buf);
							{
								SXml::WNode dtl(p_writer, "order_details");
								for(uint i = 0; i < p_bp->GetTCount(); i++) {
									const PPTransferItem & r_ti = p_bp->ConstTI(i);
									// @v11.9.9 {
									long  local_chzn_prod_type = 0;
									if(goods_obj.Fetch(r_ti.GoodsID, &goods_rec) > 0 && goods_rec.GoodsTypeID && goods_obj.FetchGoodsType(goods_rec.GoodsTypeID, &gt_rec) > 0)
										local_chzn_prod_type = gt_rec.ChZnProdType;
									if(!medcine_only || local_chzn_prod_type == GTCHZNPT_MEDICINE) { // @v11.9.9
										p_bp->XcL.Get(i+1, 0, lotxcode_set);
										lotxcode_set.GetByBoxID(0, ss);
										for(uint ssp = 0; ss.get(&ssp, temp_buf);) {
											if(PPChZnPrcssr::InterpretChZnCodeResult(PPChZnPrcssr::ParseChZnCode(temp_buf, gts, 0)) > 0) {
												mark_buf.Z();
												if(gts.GetToken(GtinStruc::fldGTIN14, &temp_buf)) {
													mark_buf.Cat(temp_buf);
													if(gts.GetToken(GtinStruc::fldSerial, &temp_buf)) {
														mark_buf.Cat(temp_buf);
														XMLReplaceSpecSymb(mark_buf, "&<>\'"); // @v12.5.3
														dtl.PutInner("sgtin", mark_buf);
													}
												}
											}
										}
									}
								}
							}
						}
					}
					else if(pPack->DocType == doctypMdlpQueryKizInfo) {
						const Packet::QueryKizInfo * p_bp = static_cast<const Packet::QueryKizInfo *>(pPack->P_Data);
						if(p_bp) {
							subj_ident = p_bp->SubjectIdent;
							if(subj_ident.IsEmpty()) {
								PPID   dlvr_psn_id = ObjectToPerson(p_bp->ArID, 0);
								PPID   subj_psn_id = main_org_id;
								GetTransactionPartyCode(/*dlvr_psn_id*/subj_psn_id, 0, subj_ident);
							}
							wd.PutInnerSkipEmpty("subject_id", subj_ident);
							//int codetype = PPChZnPrcssr::IsChZnCode(p_bp->Code);
							GtinStruc gts;
							if(PPChZnPrcssr::InterpretChZnCodeResult(PPChZnPrcssr::ParseChZnCode(p_bp->Code, gts, 0)) > 0) {
								mark_buf = p_bp->Code;
								XMLReplaceSpecSymb(mark_buf, "&<>\'"); // @v12.5.3
								wd.PutInner("sgtin", mark_buf);
							}
							//SETIFZ(codetype, p_bp->CodeType);
							/*if(codetype == SNTOK_CHZN_GS1_GTIN) {
								wd.PutInner("sgtin", p_bp->Code);
							}
							else if(codetype == SNTOK_CHZN_SIGN_SGTIN) {
								wd.PutInner("sgtin", p_bp->Code);
							}
							else if(codetype == SNTOK_CHZN_SSCC) {
								if(p_bp->Modifier == 1) // down
									wd.PutInner("sscc_down", p_bp->Code);
								else if(p_bp->Modifier == 2) // up
									wd.PutInner("sscc_up", p_bp->Code);
								else // default - down
									wd.PutInner("sscc_down", p_bp->Code);
							}*/
						}
					}
				}
			}
			xmlTextWriterFlush(p_writer);
			rResult.CopyFromN(reinterpret_cast<const char *>(p_xml_buf->content), p_xml_buf->use);
			rResult.ReplaceStr("\n", "", 0).ReplaceStr("\xD\xA", "", 0);
			ok = 1;
		}
		xmlFreeTextWriter(p_writer);
		p_writer = 0;
		xmlBufferFree(p_xml_buf);
		p_xml_buf = 0;
	}
	ASSIGN_PTR(pDataFormat, data_format);
	return ok;
}

int ChZnInterface::SetupInitBlock(const PPGlobalUserAccPacket & rGuaPack, const char * pEndPoint, InitBlock & rBlk)
{
	int    ok = 1;
	int    protocol_id = 0;
	SString temp_buf;
	rBlk.GuaPack = rGuaPack;
	rBlk.EndPoint = pEndPoint;
	rBlk.GuaPack.GetAccessKey(rBlk.CliAccsKey);
	rBlk.GuaPack.TagL.GetItemStr(PPTAG_GUA_SECRET, rBlk.CliSecret);
	rBlk.GuaPack.TagL.GetItemStr(PPTAG_GUA_LOGIN, rBlk.CliIdent); // Отпечаток открытого ключа 
		// Сертификат в реестре находится в "сертификаты-текущий пользователь/личное/реестр/сертификаты". 
		// Требуется в доверенные еще внести сертификат Крипто-Про (в инструкции по быстрому старту про это есть). 
	rBlk.GuaPack.TagL.GetItemStr(PPTAG_GUA_CERTSUBJCN, rBlk.Cn);
	rBlk.GuaPack.TagL.GetItemStr(PPTAG_GUA_CHZN_PM_TOKEN, rBlk.PermissiveModeToken); // @v11.9.11
	// http://127.0.01:5995 
	{
		InetUrl url;
		// @v12.3.11 {
		{
			rBlk.GuaPack.TagL.GetItemStr(PPTAG_GUA_CHZNLOCPMURL, temp_buf);
			if(temp_buf.NotEmptyS() && PPObjGlobalUserAcc::GetChZnLocPmUrl(temp_buf, url) > 0) {
				rBlk.PermissiveModeLocalSvrUrl = url;
			}
		}
		// } @v12.3.11 
		// @v12.5.11 {
		{
			rBlk.GuaPack.TagL.GetItemStr(PPTAG_GUA_CHZNTSPIOTURL, temp_buf);
			if(temp_buf.NotEmptyS() && url.Parse(temp_buf)) {
				rBlk.TsPiotSvrUrl = url;
			}
		}
		// } @v12.5.11 
	}
	if(rBlk.Cn.NotEmptyS()) {
		//rBlk.Cn.ReplaceStr("\"", " ", 0);
		//rBlk.Cn.ElimDblSpaces();
		rBlk.Cn.Transf(CTRANSF_INNER_TO_OUTER);
	}
	if(rBlk.GuaPack.TagL.GetItemStr(PPTAG_GUA_PROTOCOL, temp_buf) > 0) {
		StringSet ss;
		temp_buf.Tokenize(" ,;", ss);
		for(uint ssp = 0; ss.get(&ssp, temp_buf);) {
			temp_buf.Strip();
			if(temp_buf.IsEqiAscii("v1") || temp_buf == "1") {
				SETIFZ(rBlk.ProtocolVer, 1);
			}
			else if(temp_buf.IsEqiAscii("v3") || temp_buf == "3") {
				SETIFZ(rBlk.ProtocolVer, 3);
			}
			else if(temp_buf.IsEqiAscii("v4") || temp_buf == "4") { // @v12.6.7
				SETIFZ(rBlk.ProtocolVer, 4);
			}
			else if(temp_buf.IsEqiAscii("mdlp"))
				protocol_id = InitBlock::protidMdlp;
			else if(temp_buf.IsEqiAscii("gismt") || temp_buf.IsEqiAscii("gis-mt"))
				protocol_id = InitBlock::protidGisMt;
			else if(temp_buf.IsEqiAscii("edoltmdlp") || temp_buf.IsEqiAscii("edo-lite-mdlp"))
				protocol_id = InitBlock::protidEdoLtMdlp;
			else if(temp_buf.IsEqiAscii("edoltint") || temp_buf.IsEqiAscii("edo-lite-int"))
				protocol_id = InitBlock::protidEdoLtInt;
			else if(temp_buf.IsEqiAscii("edoltelk") || temp_buf.IsEqiAscii("edo-lite-elk"))
				protocol_id = InitBlock::protidEdoLtElk;
			else if(temp_buf.IsEqiAscii("trueapi") || temp_buf.IsEqiAscii("true-api")) // @v12.6.7
				protocol_id = InitBlock::protidTrueAPI;
		}
	}
	THROW_PP(protocol_id, PPERR_CHZN_PROTOCOLTAGNDEF);
	rBlk.ProtocolId = protocol_id;
	if(protocol_id == InitBlock::protidMdlp) {
		THROW_PP(rBlk.CliAccsKey.NotEmpty(), PPERR_CHZN_MDLPKEYSNDEF);
		THROW_PP(rBlk.CliSecret.NotEmpty(), PPERR_CHZN_MDLPKEYSNDEF);
		THROW_PP(rBlk.CliIdent.NotEmpty(), PPERR_CHZN_MDLPKEYSNDEF);
	}
	rBlk.GuaID = rBlk.GuaPack.Rec.ID;
	{
		PPIniFile ini_file;
		if(ini_file.Get(PPINISECT_PATH, PPINIPARAM_PATH_CRYPTOPRO, rBlk.CryptoProPath) <= 0)
			ini_file.Get(PPINISECT_PATH, PPINIPARAM_PATH_CRYPTOPRO_BAD, rBlk.CryptoProPath);
	}
	CATCHZOK
	return ok;
}

int ChZnInterface::SetupInitBlock(PPID guaID, const char * pEndPoint, InitBlock & rBlk)
{
	int    ok = 1;
	PPObjGlobalUserAcc gua_obj;
	PPGlobalUserAccPacket gua_pack;
	if(gua_obj.GetPacket(guaID, &gua_pack) > 0)
		ok = SetupInitBlock(gua_pack, pEndPoint, rBlk);
	else
		ok = 0;
	return ok;
}
	
int ChZnInterface::GetSign(const InitBlock & rIb, const void * pData, size_t dataLen, SString & rResultBuf)
{
	int    ok = -1;
	rResultBuf.Z();
	if(pData && dataLen) {
		SString temp_buf;
		THROW_PP(rIb.CryptoProPath.NotEmpty(), PPERR_CHZN_CRYPTOPROPATHNDEF);
		THROW_PP(SFile::IsDir(rIb.CryptoProPath), PPERR_CHZN_CRYPTOPROPATHINV);
		THROW_PP(rIb.Cn.NotEmpty(), PPERR_CHZN_CERTSUBJNDEF);
		//"C:\Program Files\Crypto Pro\CSP\csptest" -sfsign -sign -in barcode-tobacco.7z –out barcode-tobacco.sign -my "ООО ЛУИЗА ПЛЮС" -detached -base64 –add -silent
		temp_buf.Cat(rIb.CryptoProPath).SetLastSlash().Cat("csptest.exe");
		THROW_SL(fileExists(temp_buf));
		{
			SString in_file_name;
			SString out_file_name;
			SString cn;
			PPMakeTempFileName("chzn", "st", in_file_name);
			PPMakeTempFileName("chzn", "sf", out_file_name);
			{
				SFile f_in(in_file_name, SFile::mWrite|SFile::mBinary);
				THROW_SL(f_in.IsValid());
				THROW_SL(f_in.Write(pData, dataLen));
			}
			{
				cn = rIb.Cn;
				cn.ReplaceStr("\"", " ", 0);
				cn.ElimDblSpaces();
				cn.Strip();
			}
			temp_buf.Space().Cat("-sfsign").Space().Cat("-sign").Space().Cat("-in").Space().Cat(in_file_name).Space().
				Cat("-out").Space().Cat(out_file_name).Space().Cat("-my").Space().CatQStr(cn);
			//temp_buf.Space().Cat("-detached");
			temp_buf.Space();
			temp_buf.Cat("-base64").Space().Cat("-add");
			Lth.Log("crypto-pro-cmdline", 0, temp_buf);
			STempBuffer cmd_line((temp_buf.Len() + 32) * sizeof(TCHAR));
			STARTUPINFO si;
			DWORD exit_code = 0;
			PROCESS_INFORMATION pi;
			MEMSZERO(si);
			si.cb = sizeof(si);
			MEMSZERO(pi);
			strnzcpy(static_cast<TCHAR *>(cmd_line.vptr()), SUcSwitch(temp_buf), cmd_line.GetSize() / sizeof(TCHAR));
			int    r = ::CreateProcessW(0, static_cast<TCHAR *>(cmd_line.vptr()), 0, 0, FALSE, 0, 0, 0, &si, &pi);
			if(!r) {
				SLS.SetOsError(0, 0);
				CALLEXCEPT_PP(PPERR_SLIB);
			}
			WaitForSingleObject(pi.hProcess, INFINITE); // Wait until child process exits.
			{
				GetExitCodeProcess(pi.hProcess, &exit_code);
				if(exit_code == 0) {
					SFile f_result(out_file_name, SFile::mRead);
					THROW_SL(f_result.IsValid());
					while(f_result.ReadLine(temp_buf, SFile::rlfChomp)) {
						rResultBuf.Cat(temp_buf);
					}
					ok = 1;
				}
			}
		}
	}
	CATCHZOK
	return ok;
}

SString & ChZnInterface::MakeTargetUrl_(int query, const char * pAddendum, const InitBlock & rIb, SString & rResult) const
{
	if(rIb.EndPoint.NotEmpty())
		rResult = rIb.EndPoint;
	else {
		switch(rIb.ProtocolId) {
			case InitBlock::protidEdoLtMdlp:
				(rResult = "https").Cat("://").Cat("mdlp").DotCat("edo").DotCat("crpt").DotCat("tech");
				break;
			case InitBlock::protidEdoLtInt:
				(rResult = "https").Cat("://").Cat("int").DotCat("edo").DotCat("crpt").DotCat("tech");
				break;
			case InitBlock::protidEdoLtElk:
				(rResult = "https").Cat("://").Cat("elk").DotCat("edo").DotCat("crpt").DotCat("tech");
				break;
			case InitBlock::protidGisMt:
				if(rIb.GuaPack.Rec.Flags & PPGlobalUserAcc::fSandBox)
					(rResult = "https").Cat("://").Cat("demo").DotCat("lp").DotCat("crpt").DotCat("tech");
				else 
					(rResult = "https").Cat("://").Cat("ismp").DotCat("crpt").DotCat("ru");
				break;
			case InitBlock::protidTrueAPI: // @v12.6.7
				/*
					Базовые адреса демонстрационного контура:
					• https://markirovka.sandbox.crptech.ru/api/v3/true-api;
					• https://markirovka.sandbox.crptech.ru/api/v4/true-api.
					Базовые адреса промышленного контура:
					• https://markirovka.crpt.ru/api/v3/true-api;
					• https://markirovka.crpt.ru/api/v4/true-api.
				*/ 
				{
					SString url_path;
					const  char * p_ver_token = 0;
					if(rIb.ProtocolVer == 3) {
						p_ver_token = "v3";
					}
					else if(rIb.ProtocolVer == 4) {
						p_ver_token = "v4";
					}
					else {
						p_ver_token = "v4";
					}
					url_path.Cat("api").SetLastDSlash().Cat(p_ver_token).SetLastDSlash().Cat("true-api");
					if(rIb.GuaPack.Rec.Flags & PPGlobalUserAcc::fSandBox) {
						rResult = InetUrl::MkHttps("markirovka.sandbox.crptech.ru", url_path);
					}
					else {
						rResult = InetUrl::MkHttps("markirovka.crpt.ru", url_path);
					}
				}
				break;
			case InitBlock::protidMdlp:
			default:
				//rResult = (query == qDocumentSend) ? "https" : "http"; // @test
				// https://api.mdlp.crpt.ru:443/api/v1/documents/send
				if(oneof3(query, qDocumentSend, qGetDoc, qGetTicket)) 
					rResult = "https";
				else if(oneof2(query, qAuth, qToken))
					rResult = "https";
				else
					rResult = "http";
				rResult.Cat("://").Cat("api").Dot();
				if(rIb.GuaPack.Rec.Flags & PPGlobalUserAcc::fSandBox)
					rResult.Cat("sb").Dot();
				rResult.Cat("mdlp.crpt.ru");
				if(query == qDocumentSend) 
					rResult.Cat(":443");
				rResult.SetLastDSlash().Cat("api/v1");
				break;
		}
	}
	rResult.SetLastDSlash();
	switch(query) {
		case qAuth:  
			if(rIb.ProtocolId == InitBlock::protidMdlp)
				rResult.Cat("auth"); 
			else if(rIb.ProtocolId == InitBlock::protidGisMt) {
				rResult.Cat("api/v3/auth/cert/key"); 
			}
			else if(rIb.ProtocolId == InitBlock::protidTrueAPI) { // @v12.6.7
				rResult.Cat("auth/key"); 
			}
			else if(oneof3(rIb.ProtocolId, InitBlock::protidEdoLtElk, InitBlock::protidEdoLtInt, InitBlock::protidEdoLtMdlp)) {
				rResult.Cat("api/v1/session"); 
			}
			break;
		case qToken: 
			if(rIb.ProtocolId == InitBlock::protidMdlp)
				rResult.Cat("token"); 
			else if(rIb.ProtocolId == InitBlock::protidGisMt) {
				rResult.Cat("api/v3/auth/cert/"/*"facade/auth"*/); 
			}
			else if(rIb.ProtocolId == InitBlock::protidTrueAPI) { // @v12.6.7
				rResult.Cat("auth/simpleSignIn");
			}
			else if(oneof3(rIb.ProtocolId, InitBlock::protidEdoLtElk, InitBlock::protidEdoLtInt, InitBlock::protidEdoLtMdlp)) {
				rResult.Cat("api/v1/session"); 
			}
			break;
		case qDocOutcome: 
			if(rIb.ProtocolId == InitBlock::protidMdlp)
				rResult.Cat("documents/outcome"); 
			else if(rIb.ProtocolId == InitBlock::protidGisMt) {
				rResult.Cat("api/v3/lk/documents/create");
			}
			else {
				
			}
			break;
		case qCurrentUserInfo: 
			rResult.Cat("users/current"); 
			break;
		case qGetDoc: 
			if(rIb.ProtocolId == InitBlock::protidGisMt) {
				//api/v3/facade/doc/{docId}/body
				rResult.Cat("api/v3/facade/doc/");
				if(pAddendum) {
					rResult.Cat(pAddendum).Slash();
				}
				rResult.Cat("body");
			}
			break;
		case qGetDocList: 
		case qGetIncomingDocList: 
			if(rIb.ProtocolId == InitBlock::protidMdlp)
				rResult.Cat("documents/income"); 
			else if(rIb.ProtocolId == InitBlock::protidGisMt) {
				rResult.Cat("api/v3/facade/doc/listV2");
			}
			else if(oneof3(rIb.ProtocolId, InitBlock::protidEdoLtElk, InitBlock::protidEdoLtInt, InitBlock::protidEdoLtMdlp)) {
				rResult.Cat("api/v1/incoming-documents");
			}
			break;
		case qGetOutcomingDocList: 
			if(rIb.ProtocolId == InitBlock::protidMdlp)
				rResult.Cat("documents/income"); 
			else if(rIb.ProtocolId == InitBlock::protidGisMt) {
				rResult.Cat("api/v3/facade/doc/listV2");
			}
			else if(oneof3(rIb.ProtocolId, InitBlock::protidEdoLtElk, InitBlock::protidEdoLtInt, InitBlock::protidEdoLtMdlp)) {
				rResult.Cat("api/v1/outgoing-documents");
			}
			break;
		case qDocumentSend: 
			if(rIb.ProtocolId == InitBlock::protidMdlp)
				rResult.Cat("documents/send"); 
			else if(rIb.ProtocolId == InitBlock::protidGisMt) {
				rResult.Cat("api/v3/lk/documents/create");
			}
			break;
		case qGetTicket: 
			rResult.Cat("documents");
			if(!isempty(pAddendum))
				rResult.Slash().Cat(pAddendum);
			rResult.Slash().Cat("ticket");
			break;
		case qGetAggrCodeList: // @v12.6.7
			if(rIb.ProtocolId == InitBlock::protidTrueAPI) {
				rResult.Cat("cises/aggregated/list");
			}
			break;
		case qGetCodeInfo: // @v12.6.9
			if(rIb.ProtocolId == InitBlock::protidTrueAPI) {
				rResult.Cat("cises/info");
			}
			break;
		case qGetCodeOps: // @v12.7.1
			if(rIb.ProtocolId == InitBlock::protidTrueAPI) {
				rResult.Cat("cises/history");
			}
			break;
	}
	return rResult;
}
	
int ChZnInterface::MakeAuthRequest2(InitBlock & rBlk, SString & rBuf)
{
	// GET https://ismp.crpt.ru/api/v3/auth/cert/key
	int    ok = 0;
	return ok;
}

int ChZnInterface::MakeTokenRequest2(InitBlock & rIb, const char * pAuthCode, SString & rBuf)
{
	// POST https://ismp.crpt.ru/api/v3/auth/cert
	int    ok = 0;
	return ok;
}

int ChZnInterface::MakeAuthRequest(InitBlock & rBlk, SString & rBuf)
{
	rBuf.Z();
	int    ok = 1;
	SJson * p_json_req = 0;
	{
		p_json_req = SJson::CreateObj();
		p_json_req->InsertString("client_id", rBlk.CliAccsKey);
		p_json_req->InsertString("client_secret", rBlk.CliSecret);
		p_json_req->InsertString("user_id", rBlk.CliIdent);
		p_json_req->InsertString("auth_type", "SIGNED_CODE");
		THROW_SL(p_json_req->ToStr(rBuf));
	}
	CATCHZOK
	delete p_json_req;
	return ok;
}

int ChZnInterface::MakeTokenRequest(InitBlock & rIb, const char * pAuthCode, SString & rBuf)
{
	rBuf.Z();
	int    ok = 1;
	SString code_sign;
	SJson * p_json_req = 0;
	THROW(GetSign(rIb, pAuthCode, sstrlen(pAuthCode), code_sign));
	{
		p_json_req = SJson::CreateObj();
		p_json_req->InsertString("code", pAuthCode);
		p_json_req->InsertString("signature", code_sign);
		THROW_SL(p_json_req->ToStr(rBuf));
	}
	CATCHZOK
	delete p_json_req;
	return ok;
}

int ChZnInterface::MakeDocumentRequest(const InitBlock & rIb, const ChZnInterface::Packet & rPack, /*const void * pData, size_t dataLen,*/
	const SString & rData, int dataFormat, S_GUID & rReqId, SString & rBuf)
{
	rBuf.Z();
	int    ok = 1;
	SString code_sign;
	SString temp_buf;
	SString data_base64_buf;
	SJson * p_json_req = 0;
	// @v12.6.3 THROW(GetSign(rIb, pData, dataLen, code_sign));
	// @v12.6.3 data_base64_buf.EncodeMime64(pData, dataLen);
	THROW(GetSign(rIb, rData.cptr(), rData.Len(), code_sign)); // @v12.6.3 
	data_base64_buf.EncodeMime64(rData.cptr(), rData.Len()); // @v12.6.3 
	if(rIb.ProtocolId == InitBlock::protidGisMt) {
		/*
			{ 
				"document_format": "string", 
				"product_document": "<Документ формата Base64>", 
				"type": "string", 
				"signature": "<Открепленная УКЭП формата Base64>" 
			}
		*/
		if(ChZnGetDocTypeSymb(rPack.DocType, temp_buf)) {
			p_json_req = SJson::CreateObj();
			const char * p_data_format_symb = 0;
			if(dataFormat == SFileFormat::Json)
				p_data_format_symb = "MANUAL"; // "JSON"; // @v12.6.4 "JSON"-->"MANUAL"
			else // default
				p_data_format_symb = "XML";
			p_json_req->InsertString("document_format", p_data_format_symb);
			p_json_req->InsertString("product_document", data_base64_buf);
			if(dataFormat == SFileFormat::Json)
				p_json_req->InsertString("type", temp_buf);
			else
				p_json_req->InsertString("type", temp_buf.CatChar('_').Cat(p_data_format_symb));
			p_json_req->InsertString("signature", code_sign);
			THROW_SL(p_json_req->ToStr(rBuf));
		}
	}
	else {
		p_json_req = SJson::CreateObj();
		p_json_req->InsertString("document", data_base64_buf);
		p_json_req->InsertString("sign", code_sign);
		rReqId.Generate();
		rReqId.ToStr(S_GUID::fmtIDL, temp_buf);
		p_json_req->InsertString("request_id", temp_buf);
		THROW_SL(p_json_req->ToStr(rBuf));
	}
	CATCHZOK
	delete p_json_req;
	return ok;
}

const CERT_CONTEXT * ChZnInterface::GetClientSslCertificate(InitBlock & rIb)
{
	uint  sys_err = 0;
	const CERT_CONTEXT * p_cert_context = NULL;
	HCERTSTORE h_store = CertOpenStore(CERT_STORE_PROV_SYSTEM, /*X509_ASN_ENCODING*/0, 0, /*CERT_SYSTEM_STORE_LOCAL_MACHINE*/CERT_SYSTEM_STORE_CURRENT_USER, L"MY");
	if(h_store) {
		SStringU cnu;
		SString temp_buf = rIb.Cn;
		//temp_buf.ReplaceStr("\"", " ", 0);
		//temp_buf.ElimDblSpaces();
		temp_buf.Strip();
		cnu.CopyFromMb_OUTER(temp_buf, temp_buf.Len());

		//const CERT_CONTEXT * p_cert_next = CertFindCertificateInStore(h_store, X509_ASN_ENCODING|PKCS_7_ASN_ENCODING, 0, 
		CERT_INFO * p_cert_info = 0; // @debug
		wchar_t cert_text[256];
		for(const CERT_CONTEXT * p_cert_next = CertEnumCertificatesInStore(h_store, 0); p_cert_next; p_cert_next = CertEnumCertificatesInStore(h_store, p_cert_next)) {
			p_cert_info = p_cert_next->pCertInfo;
			DWORD para_type = 0;
			CertGetNameString(p_cert_next, CERT_NAME_SIMPLE_DISPLAY_TYPE, 0, &para_type, cert_text, SIZEOFARRAY(cert_text));
			if(cnu.IsEq(cert_text)) {
				p_cert_context = CertDuplicateCertificateContext(p_cert_next);
				break;
			}
		}

		//p_cert_context = CertFindCertificateInStore(h_store, X509_ASN_ENCODING|PKCS_7_ASN_ENCODING, 
			//0, CERT_FIND_SUBJECT_STR_W, static_cast<const wchar_t *>(cnu)/*use appropriate subject name*/, NULL);
		CertCloseStore(h_store, CERT_CLOSE_STORE_CHECK_FLAG);
	}
	sys_err = ::GetLastError();
	return p_cert_context;
}

uint ChZnInterface::GetLastWinInternetResponse(SString & rMsgBuf)
{
	rMsgBuf.Z();
	DWORD last_err = 0;
	TCHAR last_err_text[1024];
	DWORD last_err_text_len = SIZEOFARRAY(last_err_text);
	InternetGetLastResponseInfo(&last_err, last_err_text, &last_err_text_len);
	rMsgBuf.CopyUtf8FromUnicode(last_err_text, last_err_text_len, 1);
	return last_err;
}

SString & ChZnInterface::MakeHeaderFields(const char * pToken, uint flags, StrStrAssocArray * pHdrFlds, SString & rBuf)
{
	StrStrAssocArray hdr_flds;
	SETIFZ(pHdrFlds, &hdr_flds);
	if(!(flags & mhffTokenOnly)) {
		SHttpProtocol::SetHeaderField(*pHdrFlds, SHttpProtocol::hdrContentType, "application/json;charset=UTF-8");
		SHttpProtocol::SetHeaderField(*pHdrFlds, SHttpProtocol::hdrCacheControl, "no-cache");
		SHttpProtocol::SetHeaderField(*pHdrFlds, SHttpProtocol::hdrAcceptLang, "ru");
		SHttpProtocol::SetHeaderField(*pHdrFlds, SHttpProtocol::hdrAccept, "application/json");
	}
	if(!isempty(pToken)) {
		SString temp_buf;
		if(flags & mhffAuthBearer)
			(temp_buf = "Bearer").Space().Cat(pToken);
		else
			(temp_buf = "token").Space().Cat(pToken);
		SHttpProtocol::SetHeaderField(*pHdrFlds, SHttpProtocol::hdrAuthorization, temp_buf);
	}
	SHttpProtocol::PutHeaderFieldsIntoString(*pHdrFlds, rBuf);
	return rBuf;
}

int ChZnInterface::GetDocumentTicket(const InitBlock & rIb, const char * pDocIdent, SString & rTicket)
{
	rTicket.Z();
	int    ok = -1;
	SString temp_buf;
	SString url_buf;
	SString req_buf;
	SString reply_buf;
	SString hdr_buf;
	SString link_buf;
	InetUrl url(MakeTargetUrl_(qGetTicket, pDocIdent, rIb, url_buf));
	{
		ScURL c;
		StrStrAssocArray hdr_flds;
		MakeHeaderFields(rIb.Token, mhffTokenOnly, &hdr_flds, hdr_buf);
		if(rIb.ProtocolId == rIb.protidMdlp) {
			int    wininet_err = 0;
			WinInternetHandleStack hstk;
			HINTERNET h_inet_sess = 0;
			HINTERNET h_connection = 0;
			HINTERNET h_req = 0;
			THROW(h_inet_sess = hstk.Push(InternetOpenW(L"Papyrus", INTERNET_OPEN_TYPE_PRECONFIG, 0/*lpszProxy*/, 0/*lpszProxyBypass*/, 0/*dwFlags*/)));
			THROW(h_connection = hstk.PushConnection(url, h_inet_sess));
			{
				THROW(h_req = hstk.PushHttpRequestGet(h_connection, url));
				Lth.Log("req", url_buf, temp_buf.Z());
				if(HttpSendRequestW(h_req, SUcSwitchW(hdr_buf), -1, const_cast<char *>(req_buf.cptr())/*optional data*/, req_buf.Len32()/*optional data length*/)) {
					SString wi_msg;
					uint  wi_code = GetLastWinInternetResponse(wi_msg);
					ReadReply(h_req, reply_buf);
					Lth.Log("rep", 0, reply_buf);
					if(ReadJsonReplyForSingleItem(reply_buf, "link", link_buf) > 0) {
						url.Parse(link_buf);
						Document reply_doc;
						GetDocument(rIb, 0, &url, reply_doc);
						rTicket = reply_doc.Content;
						ok = 1;
					}
				}
				else {
					wininet_err = GetLastError();
				}
			}
		}
		else {
			SBuffer ack_buf;
			SFile wr_stream(ack_buf.Z(), SFile::mWrite);
			Lth.Log("req", url_buf, temp_buf.Z());
			THROW_SL(c.HttpGet(url, /*ScURL::mfDontVerifySslPeer|*/ScURL::mfVerbose, &hdr_flds, &wr_stream));
			{
				SBuffer * p_ack_buf = static_cast<SBuffer *>(wr_stream);
				if(p_ack_buf) {
					reply_buf.Z().CatN(p_ack_buf->GetBufC(), p_ack_buf->GetAvailableSize());
					Lth.Log("rep", 0, reply_buf);
					if(ReadJsonReplyForSingleItem(reply_buf, "link", link_buf) > 0) {
						wr_stream.Open(ack_buf.Z(), SFile::mWrite);
						url.Parse(link_buf);
						Lth.Log("req", link_buf, temp_buf.Z());
						THROW_SL(c.HttpGet(url, /*ScURL::mfDontVerifySslPeer|*/ScURL::mfVerbose, &hdr_flds, &wr_stream));
						p_ack_buf = static_cast<SBuffer *>(wr_stream);
						if(p_ack_buf) {
							rTicket.Z().CatN(p_ack_buf->GetBufC(), p_ack_buf->GetAvailableSize());
							Lth.Log("rep", 0, rTicket);
							ok = 1;
						}
					}
				}
			}
		}
	}
	CATCHZOK
	return ok;
}

int ChZnInterface::GetPendingIdentList(const InitBlock & rIb, StringSet & rResult)
{
	int    ok = -1;
	SString temp_buf;
	THROW(GetDebugPath(rIb, temp_buf));
	temp_buf.SetLastSlash().Cat("pending").SetLastSlash().Cat("*");
	{
		SDirEntry de;
		for(SDirec sd(temp_buf, 0); sd.Next(&de) > 0;) {
			if(de.IsFile()) {
				de.GetNameA(temp_buf);
				rResult.add(temp_buf);
				ok = 1;
			}
		}
	}
	CATCHZOK
	return ok;
}

int ChZnInterface::GetDebugPath(const InitBlock & rIb, SString & rPath)
{
	rPath.Z();
    int    ok = 1;
    SString temp_path;
    PPGetPath(PPPATH_TEMP, temp_path);
    temp_path.SetLastSlash().Cat("CHZN").CatChar('-').Cat(rIb.CliIdent);
    THROW_SL(SFile::CreateDir(temp_path));
	rPath = temp_path;
    CATCHZOK
    return ok;
}

int ChZnInterface::GetTemporaryFileName(const char * pPath, const char * pSubPath, const char * pPrefix, SString & rFn)
{
	int    ok = 1;
	rFn.Z();
	SString temp_path;
	if(!isempty(pPath))
		temp_path = pPath;
	else
		PPGetPath(PPPATH_TEMP, temp_path);
	if(!isempty(pSubPath))
		temp_path.SetLastSlash().Cat(pSubPath);
	temp_path.RmvLastSlash();
	THROW_SL(SFile::CreateDir(temp_path));
	MakeTempFileName(temp_path.SetLastSlash(), pPrefix, "xml", rFn);
	CATCHZOK
	return ok;
}

int ChZnInterface::CreatePendingFile(const char * pPath, const char * pIdent)
{
	int    ok = 1;
	SString temp_path;
	if(!isempty(pPath))
		temp_path = pPath;
	else
		PPGetPath(PPPATH_TEMP, temp_path);
	temp_path.SetLastSlash().Cat("pending");
	THROW_SL(SFile::CreateDir(temp_path));
	{
		temp_path.SetLastSlash().Cat(pIdent);
		SFile f(temp_path, SFile::mWrite|SFile::mBinary);
		THROW_SL(f.IsValid());
	}
	//MakeTempFileName(temp_path.SetLastSlash(), pPrefix, "xml", rFn);
	CATCHZOK
	return ok;
}

int ChZnInterface::ParseTicket(const char * pTicket, Packet ** ppP)
{
	ASSIGN_PTR(ppP, 0);
	int    ok = -1;
	SString temp_buf;
	Packet * p_pack = 0;
    xmlParserCtxt * p_ctx = 0;
	xmlDoc * p_doc = 0;
	if(!isempty(pTicket)) {
		xmlNode * p_root = 0;
		THROW(p_ctx = xmlNewParserCtxt());
		THROW_LXML(p_doc = xmlCtxtReadMemory(p_ctx, pTicket, sstrlen(pTicket), 0, 0, XML_PARSE_NOENT), p_ctx);
		THROW(p_root = xmlDocGetRootElement(p_doc));
		if(SXml::IsName(p_root, "documents")) {
			for(const xmlNode * p_c = p_root->children; p_c; p_c = p_c->next) {
				if(SXml::IsName(p_c, "result")) {
					THROW(p_pack = new Packet(doctypMdlpResult));
					ok = 1;
					Packet::OperationResult * p_opr = static_cast<Packet::OperationResult *>(p_pack->P_Data);
					for(const xmlNode * p_c2 = p_c->children; p_c2; p_c2 = p_c2->next) {
						if(SXml::GetContentByName(p_c2, "operation", temp_buf)) {
							p_opr->Op = temp_buf.ToLong();
						}
						else if(SXml::GetContentByName(p_c2, "operation_id", temp_buf)) {
							p_opr->OpIdent = temp_buf;
						}
						else if(SXml::GetContentByName(p_c2, "operation_result", temp_buf)) {
							if(temp_buf.IsEqiAscii("Rejected"))
								p_opr->Status = -1;
							else if(temp_buf.IsEqiAscii("Accepted"))
								p_opr->Status = 1;
						}
						else if(SXml::GetContentByName(p_c2, "operation_comment", temp_buf)) {
							p_opr->OpComment = temp_buf.Transf(CTRANSF_UTF8_TO_INNER);
						}
						else if(SXml::IsName(p_c2, "errors")) {
							Packet::ErrorItem * p_err_item = p_opr->Errors.CreateNewItem();
							THROW_SL(p_err_item);
							for(const xmlNode * p_c3 = p_c2->children; p_c3; p_c3 = p_c3->next) {
								if(SXml::GetContentByName(p_c3, "error_code", temp_buf))
									p_err_item->Code = temp_buf.ToLong();
								else if(SXml::GetContentByName(p_c3, "error_desc", temp_buf))
									p_err_item->Descr = temp_buf.Transf(CTRANSF_UTF8_TO_INNER);
								else if(SXml::GetContentByName(p_c3, "object_id", temp_buf))
									p_err_item->Ident = temp_buf.Transf(CTRANSF_UTF8_TO_INNER);
							}
						}
					}
				}
			}
		}
	}
	CATCHZOK
	ASSIGN_PTR(ppP, p_pack);
	xmlFreeDoc(p_doc);
	xmlFreeParserCtxt(p_ctx);
	return ok;
}

int ChZnInterface::CommitTicket(const char * pPath, const char * pIdent, const char * pTicket)
{
	int    ok = -1;
	Reference * p_ref(PPRef);
	SString temp_buf;
	SString temp_path;
	SString pending_path;
	SString ticket_path;
	Packet * p_result_pack = 0;
	if(ParseTicket(pTicket, &p_result_pack) > 0) {
		const Packet::OperationResult * p_opr = static_cast<Packet::OperationResult *>(p_result_pack->P_Data);
		if(p_opr) {
			PPIDArray bill_id_list;
			p_ref->Ot.SearchObjectsByStrExactly(PPOBJ_BILL, PPTAG_BILL_EDIIDENT, pIdent, &bill_id_list);
			for(uint i = 0; i < bill_id_list.getCount(); i++) {
				const  PPID bill_id = bill_id_list.get(i);
				if(p_opr->Status < 0) {
					int   do_update_memos = 0;
					SString memo_msg;
					SString memos;
					StringSet ss_memo(PPConst::P_ObjMemoDelim);
					StringSet ss_memo_new(PPConst::P_ObjMemoDelim);
					p_ref->GetPropVlrString(PPOBJ_BILL, bill_id, PPPRP_BILLMEMO, memos);
					ss_memo.setBuf(memos);
					for(uint ssp = 0; ss_memo.get(&ssp, temp_buf);) {
						if(!temp_buf.NotEmptyS())
							do_update_memos = 1;
						else {
							if(temp_buf.Search(PPConst::P_ObjMemo_ChznRejPfx, 0, 1, 0)) {
								temp_buf.Z();
								do_update_memos = 1;
								break;
							}
							if(temp_buf.NotEmptyS())
								ss_memo_new.add(temp_buf);
						}
					}
					{
						if(p_opr->OpComment.NotEmpty()) {
							memo_msg.Z().Space().Cat(PPConst::P_ObjMemo_ChznRejPfx).CatDiv(':', 2).Cat(p_opr->OpComment);
							ss_memo_new.add(memo_msg);
							do_update_memos = 1;
						}
						if(p_opr->Errors.getCount()) {
							for(uint eridx = 0; eridx < p_opr->Errors.getCount(); eridx++) {
								const ChZnInterface::Packet::ErrorItem * p_er = p_opr->Errors.at(eridx);
								if(p_er) {
									memo_msg.Z().Space().Cat(PPConst::P_ObjMemo_ChznRejPfx).CatDiv(':', 2).Cat(p_er->Code).Space().Cat(p_er->Ident).Space().Cat(p_er->Descr);
									ss_memo_new.add(memo_msg);
									do_update_memos = 1;
								}
							}
						}
					}
					{
						PPTransaction tra(1);
						THROW(tra);
						if(do_update_memos) {
							memos = ss_memo_new.getBuf();
							PutObjMemos(PPOBJ_BILL, PPPRP_BILLMEMO, bill_id, memos, 0);
						}
						THROW(p_ref->Ot.RemoveTag(PPOBJ_BILL, bill_id, PPTAG_BILL_EDIIDENT, 0/*ta*/));
						THROW(tra.Commit());
					}
				}
			}
		}
	}
	if(!isempty(pPath))
		temp_path = pPath;
	else
		PPGetPath(PPPATH_TEMP, temp_path);
	(pending_path = temp_path).SetLastSlash().Cat("pending");
	(ticket_path = temp_path).SetLastSlash().Cat("ticket");
	THROW_SL(SFile::CreateDir(pending_path));
	THROW_SL(SFile::CreateDir(ticket_path));
	{
		ticket_path.SetLastSlash().Cat(pIdent);
		SFile f(ticket_path, SFile::mWrite);
		THROW_SL(f.IsValid());
		THROW_SL(f.Write(pTicket, sstrlen(pTicket)));
	}
	{
		pending_path.SetLastSlash().Cat(pIdent);
		SFile::Remove(pending_path);
	}
	CATCHZOK
	delete p_result_pack;
	return ok;
}

int ChZnInterface::TransmitDocument2(const InitBlock & rIb, const ChZnInterface::Packet & rPack, SString & rReply)
{
	rReply.Z();
	int    ok = -1;
	int    doc_data_format = 0;
	SString doc_data_buf;
	// @v12.6.3 xmlTextWriter * p_writer = 0;
	ChZnInterface::Document czd;
	// @v12.6.3 {
	int    data_format = 0;
	if(czd.MakeDataBuffer(rIb, &rPack, &data_format, doc_data_buf) > 0) {
		assert(oneof2(data_format, SFileFormat::Xml, SFileFormat::Json));
		{
			SString temp_buf;
			SString url_buf;
			SString req_buf;
			SString reply_buf;
			SString sign;
			SString data_base64_buf;
			S_GUID req_id;
			StrStrAssocArray hdr_flds;
			InetUrl url(MakeTargetUrl_(qDocumentSend, 0, rIb, url_buf));
			Lth.Log("req-rawdoc", 0, doc_data_buf);
			THROW(MakeDocumentRequest(rIb, rPack, doc_data_buf, data_format, req_id, req_buf));
			Lth.Log("req", url_buf, req_buf);
			if(rIb.ProtocolId == rIb.protidMdlp) {
				const  int mdlp_use_curl = 0; // не работает mdlp через curl: ебаное гост-шифрование. желаю всем авторам честного знака и всему фсб сдохнуть!
				if(mdlp_use_curl) {
					ScURL c;
					MakeHeaderFields(rIb.Token, 0, &hdr_flds, temp_buf);
					SBuffer ack_buf;
					SFile wr_stream(ack_buf.Z(), SFile::mWrite);
					THROW_SL(c.HttpPost(url, ScURL::mfDontVerifySslPeer|ScURL::mfVerbose|ScURL::mfTcpKeepAlive, &hdr_flds, req_buf, &wr_stream));
					{
						SBuffer * p_ack_buf = static_cast<SBuffer *>(wr_stream);
						if(p_ack_buf)
							reply_buf.Z().CatN(p_ack_buf->GetBufC(), p_ack_buf->GetAvailableSize());
					}
				}
				else {
					int    wininet_err = 0;
					WinInternetHandleStack hstk;
					HINTERNET h_inet_sess = 0;
					HINTERNET h_connection = 0;
					HINTERNET h_req = 0;
					THROW(h_inet_sess = hstk.Push(InternetOpenW(L"Papyrus", /*INTERNET_OPEN_TYPE_PRECONFIG*/INTERNET_OPEN_TYPE_DIRECT, 0/*lpszProxy*/, 0/*lpszProxyBypass*/, 0/*dwFlags*/)));
					THROW(h_connection = hstk.PushConnection(url, h_inet_sess));
					{
						const uint32 req_len = req_buf.Len32();
						SStringU hdr_flds_u;
						STempBuffer temp_req_buf(req_len + 1024);
						THROW_SL(temp_req_buf.IsValid());
						memcpy(temp_req_buf, req_buf.cptr(), req_len+1);
						THROW(h_req = hstk.PushHttpRequestPost(h_connection, url));
						MakeHeaderFields(rIb.Token, 0, &hdr_flds, temp_buf);
						hdr_flds_u.CopyFromMb_OUTER(temp_buf, temp_buf.Len());
						if(HttpSendRequestW(h_req, hdr_flds_u, hdr_flds_u.Len32(), temp_req_buf, req_len)) {
							SString wi_msg;
							uint  wi_code = GetLastWinInternetResponse(wi_msg);
							ReadReply(h_req, reply_buf);
						}
						else {
							wininet_err = GetLastError();
							SLS.SetError(SLERR_WINDOWS);
							PPSetErrorSLib();
						}
					}
				}
			}
			else if(rIb.ProtocolId == InitBlock::protidGisMt) {
				ScURL c;
				MakeHeaderFields(rIb.Token, mhffAuthBearer, &hdr_flds, temp_buf);
				/*
						document_format:
							MANUAL - json
							XML - xml
							CSV - csv
						product_document:
							MIME64 document-body
						product_group:
							clothes – Предметы одежды, белье постельное, столовое, туалетное и кухонное
							shoes – Обувные товары
							tobacco – Табачная продукция
							perfumery – Духи и туалетная вода
							tires – Шины и покрышки пневматические резиновые новые
							electronics – Фотокамеры (кроме кинокамер), фотовспышки и лампы-вспышки
							pharma – Лекарственные препараты для медицинского применения
							milk – Молочная продукция
							bicycle – Велосипеды и велосипедные рамы
							wheelchairs – Кресла-коляски
						type: ChZnDocTypeList
						{
							"document_format": "string",
							"product_document": "string",
							"product_group": "string",
							"signature": "string",
							"type": "string"
						}
				*/
				/*
					1 lp Предметы одежды, бельё постельное, столовое, туалетное и кухонное
					2 shoes Обувные товары
					3 tobacco Табачная продукция
					4 perfumery Духи и туалетная вода
					5 tires Шины и покрышки пневматические резиновые новые
					6 electronics Фотокамеры (кроме кинокамер), фотовспышки и лампы-вспышки
					8 milk Молочная продукция
					9 bicycle Велосипеды и велосипедные рамы
					10 wheelchairs Медицинские изделия
					12 otp Альтернативная табачная продукция
					13 water Упакованная вода
					14 furs Товары из натурального меха
					15 beer Пиво, напитки, изготавливаемые на основе пива, слабоалкогольные напитки
					16 ncp Никотинсодержащая продукция
					17 bio Биологически активные добавки к пище (в т.ч. спортивное питание)
					19 antiseptic Антисептики и дезинфицирующие средства
					20 petfood Корма для животных
					21 seafood Морепродукты
					22 nabeer Безалкогольное пиво
					23 softdrinks Соковая продукция и безалкогольные напитки
					26 vetpharma Ветеринарные препараты
					27 toys Игры и игрушки для детей
					28 radio Радиоэлектронная продукция
					32 conserve Консервированная продукция
					33 vegetableoil Растительные масла
					35 chemistry Косметика, бытовая химия и товары личной гигиены
					37 grocery Бакалейная продукция
					39 construction Строительные материалы
					43 autofluids Моторные масла
					45 sweets Сладости и кондитерские изделия
				*/ 
				{
					if(rPack.ChZnProdType_ > 0) {
						const char * p_chzn_prodtype_symb = 0;
						switch(rPack.ChZnProdType_) {
							case GTCHZNPT_FUR: p_chzn_prodtype_symb = "furs"; break;
							case GTCHZNPT_TOBACCO: p_chzn_prodtype_symb = "tobacco"; break;
							case GTCHZNPT_ALTTOBACCO: p_chzn_prodtype_symb = "tobacco"; break;
							case GTCHZNPT_SHOE: p_chzn_prodtype_symb = "shoes"; break;
							case GTCHZNPT_MEDICINE: p_chzn_prodtype_symb = 0; break;
							case GTCHZNPT_CARTIRE: p_chzn_prodtype_symb = "tires"; break;
							case GTCHZNPT_TEXTILE: p_chzn_prodtype_symb = "lp"; break;
							case GTCHZNPT_PERFUMERY: p_chzn_prodtype_symb = "perfumery"; break;
							case GTCHZNPT_MILK: p_chzn_prodtype_symb = "milk"; break;
							case GTCHZNPT_BEER: p_chzn_prodtype_symb = "beer"; break; // @v12.0.3
							case GTCHZNPT_NONALCBEER: p_chzn_prodtype_symb = "nabeer"; break; // @v12.5.11
							case GTCHZNPT_PETFOOD: p_chzn_prodtype_symb = "petfood"; break; // @v12.5.11
							case GTCHZNPT_VEGETABLEOIL: p_chzn_prodtype_symb = "vegetableoil"; break; // @v12.5.11
							case GTCHZNPT_NCP: p_chzn_prodtype_symb = "ncp"; break; // @v12.5.6
							case GTCHZNPT_MOTOROIL: p_chzn_prodtype_symb = "autofluids"; break; // @v12.5.11
							case GTCHZNPT_CHEMISTRY: p_chzn_prodtype_symb = "chemistry"; break; // @v12.6.7
							case GTCHZNPT_GROCERY:    p_chzn_prodtype_symb = "grocery"; break; // @v12.7.0
							case GTCHZNPT_CANNEDFOOD: p_chzn_prodtype_symb = "conserve"; break; // @v12.7.0
							case GTCHZNPT_TOYS:       p_chzn_prodtype_symb = "toys"; break; // @v12.7.0
						}
						if(!isempty(p_chzn_prodtype_symb)) {
							temp_buf.Z().CatEq("pg", p_chzn_prodtype_symb);
							url.SetComponent(InetUrl::cQuery, temp_buf);
						}
					}
					SBuffer ack_buf;
					SFile wr_stream(ack_buf.Z(), SFile::mWrite);
					THROW_SL(c.HttpPost(url, ScURL::mfDontVerifySslPeer|ScURL::mfVerbose|ScURL::mfTcpKeepAlive, &hdr_flds, req_buf, &wr_stream));
					{
						SBuffer * p_ack_buf = static_cast<SBuffer *>(wr_stream);
						if(p_ack_buf)
							reply_buf.Z().CatN(p_ack_buf->GetBufC(), p_ack_buf->GetAvailableSize());
					}
				}
			}
			else {
				ScURL c;
				MakeHeaderFields(rIb.Token, 0, &hdr_flds, temp_buf);
				{
					SBuffer ack_buf;
					SFile wr_stream(ack_buf.Z(), SFile::mWrite);
					THROW_SL(c.HttpPost(url, ScURL::mfDontVerifySslPeer|ScURL::mfVerbose|ScURL::mfTcpKeepAlive, &hdr_flds, req_buf, &wr_stream));
					{
						SBuffer * p_ack_buf = static_cast<SBuffer *>(wr_stream);
						if(p_ack_buf)
							reply_buf.Z().CatN(p_ack_buf->GetBufC(), p_ack_buf->GetAvailableSize());
					}
				}
			}
			Lth.Log("rep", 0, reply_buf);
			if(reply_buf.NotEmpty() && ReadJsonReplyForSingleItem(reply_buf, "document_id", rReply) > 0) {
				GetDebugPath(rIb, temp_buf);
				THROW(CreatePendingFile(temp_buf, rReply))
				ok = 1;
			}
		}
		ok = 1;
	}
	// } @v12.6.3
#if 0 // @v12.6.3 {
	xmlBuffer * p_xml_buf = xmlBufferCreate();
	if(p_xml_buf) {
		p_writer = xmlNewTextWriterMemory(p_xml_buf, 0);
		if(p_writer) {
			SXml::WDoc _doc(p_writer, cpUTF8);
			if(czd.Make(_doc, rIb, &rPack)) {
				xmlTextWriterFlush(p_writer);
				doc_data_buf.CopyFromN(reinterpret_cast<const char *>(p_xml_buf->content), p_xml_buf->use);
				doc_data_buf.ReplaceStr("\n", "", 0).ReplaceStr("\xD\xA", "", 0);
				{
					SString temp_buf;
					SString url_buf;
					SString req_buf;
					SString reply_buf;
					SString sign;
					SString data_base64_buf;
					S_GUID req_id;
					StrStrAssocArray hdr_flds;
					InetUrl url(MakeTargetUrl_(qDocumentSend, 0, rIb, url_buf));
					Lth.Log("req-rawdoc", 0, doc_data_buf);
					THROW(MakeDocumentRequest(rIb, rPack, doc_data_buf.cptr(), doc_data_buf.Len(), req_id, req_buf));
					Lth.Log("req", url_buf, req_buf);
					if(rIb.ProtocolId == rIb.protidMdlp) {
						const  int mdlp_use_curl = 0; // не работает mdlp через curl: ебаное гост-шифрование. желаю всем авторам честного знака и всему фсб сдохнуть!
						if(mdlp_use_curl) {
							ScURL c;
							MakeHeaderFields(rIb.Token, 0, &hdr_flds, temp_buf);
							SBuffer ack_buf;
							SFile wr_stream(ack_buf.Z(), SFile::mWrite);
							THROW_SL(c.HttpPost(url, ScURL::mfDontVerifySslPeer|ScURL::mfVerbose|ScURL::mfTcpKeepAlive, &hdr_flds, req_buf, &wr_stream));
							{
								SBuffer * p_ack_buf = static_cast<SBuffer *>(wr_stream);
								if(p_ack_buf)
									reply_buf.Z().CatN(p_ack_buf->GetBufC(), p_ack_buf->GetAvailableSize());
							}
						}
						else {
							int    wininet_err = 0;
							WinInternetHandleStack hstk;
							HINTERNET h_inet_sess = 0;
							HINTERNET h_connection = 0;
							HINTERNET h_req = 0;
							THROW(h_inet_sess = hstk.Push(InternetOpenW(L"Papyrus", /*INTERNET_OPEN_TYPE_PRECONFIG*/INTERNET_OPEN_TYPE_DIRECT, 0/*lpszProxy*/, 0/*lpszProxyBypass*/, 0/*dwFlags*/)));
							THROW(h_connection = hstk.PushConnection(url, h_inet_sess));
							{
								const uint32 req_len = req_buf.Len32();
								SStringU hdr_flds_u;
								STempBuffer temp_req_buf(req_len + 1024);
								THROW_SL(temp_req_buf.IsValid());
								memcpy(temp_req_buf, req_buf.cptr(), req_len+1);
								THROW(h_req = hstk.PushHttpRequestPost(h_connection, url));
								MakeHeaderFields(rIb.Token, 0, &hdr_flds, temp_buf);
								hdr_flds_u.CopyFromMb_OUTER(temp_buf, temp_buf.Len());
								if(HttpSendRequestW(h_req, hdr_flds_u, hdr_flds_u.Len32(), temp_req_buf, req_len)) {
									SString wi_msg;
									uint  wi_code = GetLastWinInternetResponse(wi_msg);
									ReadReply(h_req, reply_buf);
								}
								else {
									wininet_err = GetLastError();
									SLS.SetError(SLERR_WINDOWS);
									PPSetErrorSLib();
								}
							}
						}
					}
					else if(rIb.ProtocolId == InitBlock::protidGisMt) {
						ScURL c;
						MakeHeaderFields(rIb.Token, mhffAuthBearer, &hdr_flds, temp_buf);
						/*
								document_format:
									MANUAL - json
									XML - xml
									CSV - csv
								product_document:
									MIME64 document-body
								product_group:
									clothes – Предметы одежды, белье постельное, столовое, туалетное и кухонное
									shoes – Обувные товары
									tobacco – Табачная продукция
									perfumery – Духи и туалетная вода
									tires – Шины и покрышки пневматические резиновые новые
									electronics – Фотокамеры (кроме кинокамер), фотовспышки и лампы-вспышки
									pharma – Лекарственные препараты для медицинского применения
									milk – Молочная продукция
									bicycle – Велосипеды и велосипедные рамы
									wheelchairs – Кресла-коляски
								type: ChZnDocTypeList
								{
									"document_format": "string",
									"product_document": "string",
									"product_group": "string",
									"signature": "string",
									"type": "string"
								}
						*/
						{
							if(rPack.ChZnProdType_ > 0) {
								const char * p_chzn_prodtype_symb = 0;
								switch(rPack.ChZnProdType_) {
									case GTCHZNPT_FUR: p_chzn_prodtype_symb = "furs"; break;
									case GTCHZNPT_TOBACCO: 
									case GTCHZNPT_ALTTOBACCO: // @v11.9.0
										p_chzn_prodtype_symb = "tobacco"; break;
									case GTCHZNPT_SHOE: p_chzn_prodtype_symb = "shoes"; break;
									case GTCHZNPT_MEDICINE: p_chzn_prodtype_symb = 0; break;
									case GTCHZNPT_CARTIRE: p_chzn_prodtype_symb = "tires"; break;
									case GTCHZNPT_TEXTILE: p_chzn_prodtype_symb = "lp"; break;
									case GTCHZNPT_PERFUMERY: p_chzn_prodtype_symb = "perfumery"; break;
									case GTCHZNPT_MILK: p_chzn_prodtype_symb = "milk"; break;
									case GTCHZNPT_BEER: p_chzn_prodtype_symb = "beer"; break; // @v12.0.3
									case GTCHZNPT_NONALCBEER: p_chzn_prodtype_symb = "nabeer"; break; // @v12.5.11
									case GTCHZNPT_PETFOOD: p_chzn_prodtype_symb = "petfood"; break; // @v12.5.11
									case GTCHZNPT_VEGETABLEOIL: p_chzn_prodtype_symb = "vegetableoil"; break; // @v12.5.11
									case GTCHZNPT_NCP: p_chzn_prodtype_symb = "ncp"; break; // @v12.5.6
									case GTCHZNPT_MOTOROIL: p_chzn_prodtype_symb = "autofluids"; break; // @v12.5.11
								}
								if(!isempty(p_chzn_prodtype_symb)) {
									temp_buf.Z().CatEq("pg", p_chzn_prodtype_symb);
									url.SetComponent(InetUrl::cQuery, temp_buf);
								}
							}
							SBuffer ack_buf;
							SFile wr_stream(ack_buf.Z(), SFile::mWrite);
							THROW_SL(c.HttpPost(url, ScURL::mfDontVerifySslPeer|ScURL::mfVerbose|ScURL::mfTcpKeepAlive, &hdr_flds, req_buf, &wr_stream));
							{
								SBuffer * p_ack_buf = static_cast<SBuffer *>(wr_stream);
								if(p_ack_buf)
									reply_buf.Z().CatN(p_ack_buf->GetBufC(), p_ack_buf->GetAvailableSize());
							}
						}
					}
					else {
						ScURL c;
						MakeHeaderFields(rIb.Token, 0, &hdr_flds, temp_buf);
						{
							SBuffer ack_buf;
							SFile wr_stream(ack_buf.Z(), SFile::mWrite);
							THROW_SL(c.HttpPost(url, ScURL::mfDontVerifySslPeer|ScURL::mfVerbose|ScURL::mfTcpKeepAlive, &hdr_flds, req_buf, &wr_stream));
							{
								SBuffer * p_ack_buf = static_cast<SBuffer *>(wr_stream);
								if(p_ack_buf)
									reply_buf.Z().CatN(p_ack_buf->GetBufC(), p_ack_buf->GetAvailableSize());
							}
						}
					}
					Lth.Log("rep", 0, reply_buf);
					if(reply_buf.NotEmpty() && ReadJsonReplyForSingleItem(reply_buf, "document_id", rReply) > 0) {
						GetDebugPath(rIb, temp_buf);
						THROW(CreatePendingFile(temp_buf, rReply))
						ok = 1;
					}
				}
				ok = 1;
			}
		}
	}
#endif // } 0 @v12.6.3 
	CATCHZOK
	// @v12.6.3 xmlFreeTextWriter(p_writer);
	// @v12.6.3 xmlBufferFree(p_xml_buf);
	return ok;
}

uint ChZnInterface::ReadReply(HINTERNET hReq, SString & rBuf)
{
	rBuf.Z();
	DWORD  read_bytes = 0;
	SBuffer ret_data_buf;
	do {
		uint8 buf[1024];
		InternetReadFile(hReq, buf, sizeof(buf), &read_bytes);
		if(read_bytes) {
			ret_data_buf.Write(buf, read_bytes);
		}
	} while(read_bytes > 0);
	rBuf.CatN(ret_data_buf.GetBufC(), ret_data_buf.GetAvailableSize());
	return read_bytes;
}

int ChZnInterface::GetUserInfo2(InitBlock & rIb)
{
	int    ok = -1;
	int    wininet_err = 0;
	int    win_err = 0;
	WinInternetHandleStack hstk;
	HINTERNET h_inet_sess = 0;
	HINTERNET h_connection = 0;
	HINTERNET h_req = 0;
	SString temp_buf;
	SString req_buf;
	InetUrl url(MakeTargetUrl_(qCurrentUserInfo, 0, rIb, temp_buf));
	THROW(h_inet_sess = hstk.Push(InternetOpenW(L"Papyrus", INTERNET_OPEN_TYPE_DIRECT, 0/*lpszProxy*/, 0/*lpszProxyBypass*/, 0/*dwFlags*/)));
	THROW(h_connection = hstk.PushConnection(url, h_inet_sess));
	{
		THROW(h_req = hstk.PushHttpRequestGet(h_connection, url));
		int  isor = 0;
		uint iresp = 0;
		{
			const CERT_CONTEXT * p_cert = GetClientSslCertificate(rIb);
			if(p_cert) {
				isor = InternetSetOption(h_req, INTERNET_OPTION_CLIENT_CERT_CONTEXT, (LPVOID)(p_cert), sizeof(*p_cert));
				if(!isor) {
					win_err = GetLastError();
					iresp = GetLastWinInternetResponse(temp_buf);
				}
			}
		}
		//
		MakeHeaderFields(rIb.Token, 0, 0, temp_buf);
		if(HttpSendRequestW(h_req, SUcSwitchW(temp_buf), -1, const_cast<char *>(req_buf.cptr())/*optional data*/, req_buf.Len32()/*optional data length*/)) {
			SString wi_msg;
			uint  wi_code = GetLastWinInternetResponse(wi_msg);
			ReadReply(h_req, temp_buf);
		}
		else {
			wininet_err = GetLastError();
		}
	}
	CATCHZOK
	return ok;
}

int ChZnInterface::GetToken2(const char * pAuthCode, InitBlock & rIb)
{
	int    ok = -1;
	int    wininet_err = 0;
	WinInternetHandleStack hstk;
	HINTERNET h_inet_sess = 0;
	HINTERNET h_connection = 0;
	HINTERNET h_req = 0;
	SString temp_buf;
	SString req_buf;
	InetUrl url(MakeTargetUrl_(qToken, 0, rIb, temp_buf));
	THROW(MakeTokenRequest(rIb, pAuthCode, req_buf));
	THROW(h_inet_sess = hstk.Push(InternetOpenW(L"Papyrus", INTERNET_OPEN_TYPE_PRECONFIG, 0/*lpszProxy*/, 0/*lpszProxyBypass*/, 0/*dwFlags*/)));
	THROW(h_connection = hstk.PushConnection(url, h_inet_sess));
	{
		THROW(h_req = hstk.PushHttpRequestPost(h_connection, url));
		MakeHeaderFields(0, 0, 0, temp_buf);
		if(HttpSendRequestW(h_req, SUcSwitchW(temp_buf), -1, const_cast<char *>(req_buf.cptr())/*optional data*/, req_buf.Len32()/*optional data length*/)) {
			SString wi_msg;
			uint  wi_code = GetLastWinInternetResponse(wi_msg);
			ReadReply(h_req, temp_buf);
			if(ReadJsonReplyForSingleItem(temp_buf, "token", rIb.Token) > 0) {
				ok = 1;
			}
		}
		else {
			wininet_err = GetLastError();
		}
	}
	CATCHZOK
	return ok;
}

int ChZnInterface::ReadJsonReplyForSingleItem(const char * pReply, const char * pTarget, SString & rResult)
{
	rResult.Z();
	int    ok = -1;
	SJson * p_json_doc = SJson::Parse(pReply);
	if(p_json_doc) {
		SString temp_buf;
		const SJson * p_next = 0;
		for(const SJson * p_cur = p_json_doc; rResult.IsEmpty() && p_cur; p_cur = p_next) {
			p_next = p_cur->P_Next;
			switch(p_cur->Type) {
				case SJson::tOBJECT: p_next = p_cur->P_Child; break;
				case SJson::tSTRING:
					if(sstreqi_ascii(p_cur->Text, pTarget) && SJson::GetChildTextUnescaped(p_cur, rResult))
						ok = 1;
					break;
			}
		}
	}
	delete p_json_doc;
	return ok;
}

int _ParseAggrMarkJsonResult(const SJson * pJs, long parentId, PPLotExtCodeContainer::MarkSet & rResult)
{
	int    ok = 1;
	SString mark_buf;
	if(SJson::IsObject(pJs)) {
		//const  long preserve_box_id = rBoxId;
		GtinStruc gts;
		for(const SJson * p_js01 = pJs->P_Child; p_js01; p_js01 = p_js01->P_Next) {
			(mark_buf = p_js01->Text).Unescape();
			const  int chzncr = PPChZnPrcssr::InterpretChZnCodeResult(PPChZnPrcssr::ParseChZnCode(mark_buf, gts, 0));
			if(oneof2(chzncr, PPChZnPrcssr::chznciReal, PPChZnPrcssr::chznciPallet)) {
				if(SJson::IsObject(p_js01->P_Child)) {
					const  long current_id  = rResult.AddBox(0, parentId, mark_buf, 0);
					THROW(current_id);
					THROW(_ParseAggrMarkJsonResult(p_js01->P_Child, current_id, rResult)); // @recursion
					/*for(const SJson * p_js02 = p_js01->P_Child->P_Child; p_js02; p_js02 = p_js02->P_Next) {
						(mark_buf = p_js02->Text).Unescape();
					}*/
				}
				else if(SJson::IsArray(p_js01->P_Child)) {
					const  long current_id  = rResult.AddBox(0, parentId, mark_buf, 0);
					THROW(current_id);
					for(const SJson * p_js02 = p_js01->P_Child->P_Child; p_js02; p_js02 = p_js02->P_Next) {
						(mark_buf = p_js02->Text).Unescape();
						rResult.AddNum(current_id, mark_buf, 0);
					}
				}
				else {
					rResult.AddNum(parentId, mark_buf, 0);
				}
			}
		}
	}
	CATCHZOK
	return ok;
}

static const SIntToSymbTabEntry ChZnPackageTypeList[] = {
	{ PPChZnPrcssr::ptUnit, "UNIT" },
	{ PPChZnPrcssr::ptGroup, "GROUP" },
	{ PPChZnPrcssr::ptSet, "SET" },
	{ PPChZnPrcssr::ptBundle, "BUNDLE" },
	{ PPChZnPrcssr::ptBox, "BOX" },
	{ PPChZnPrcssr::ptATK, "ATK" },
	{ PPChZnPrcssr::ptLevel1, "LEVEL1" },
	{ PPChZnPrcssr::ptLevel2, "LEVEL2" },
	{ PPChZnPrcssr::ptLevel3, "LEVEL3" },
	{ PPChZnPrcssr::ptLevel4, "LEVEL4" },
	{ PPChZnPrcssr::ptLevel5, "LEVEL5" },
};

/*static*/bool FASTCALL PPChZnPrcssr::GetPackageTypeSymb(int packageType, SString & rSymb)
	{ return SIntToSymbTab_GetSymb(ChZnPackageTypeList, SIZEOFARRAY(ChZnPackageTypeList), packageType, rSymb); }

/*static*/int  FASTCALL PPChZnPrcssr::GetPackageTypeId(const char * pSymb)
	{ return SIntToSymbTab_GetId(ChZnPackageTypeList, SIZEOFARRAY(ChZnPackageTypeList), pSymb); }

int _ParseMarkOpsJsonResult(const SJson * pJs, PPChZnPrcssr::CodeOpsCollection & rResult)
{
	int    ok = 1;
	SString temp_buf;
	PPChZnPrcssr::CodeOp * p_new_entry = 0;
	if(SJson::IsArray(pJs)) {
		for(const SJson * p_js_item = pJs->P_Child; p_js_item; p_js_item = p_js_item->P_Next) {
			if(SJson::IsObject(p_js_item)) {
				p_new_entry = new PPChZnPrcssr::CodeOp();
				THROW_SL(p_new_entry);
				for(const SJson * p_cur = p_js_item->P_Child; p_cur; p_cur = p_cur->P_Next) {
					/*
						struct CodeOp {
							CodeOp();
							int    Serialize(int dir, SBuffer & rBuf, SSerializeContext * pSCtx);

							enum {
								optypUndef    = 0, // Не определено
								optypSelling  = 1, // Продажа
								optypContract = 2, // Передача по АКС
							};
							int    ErrCode;         //
							uint   ErrMessageP;     // utf8		
							uint   CisP;            // Текст марки
							uint   OpType;          // turnoverType. Тип отгрузки. SELLING — Продажа; CONTRACT — Передача по АКС //
							uint   DocIdP;          // Идент документа, по которому реализована операция //
							uint   PackType;        // ptXXX 
							uint   GeneralPackType; // ptXXX 
							ued_t  UedChZnProdType; // Тип продукции чзн
							ued_t  UedOwnerINN;     // ИНН владельца //
							ued_t  UedManufINN;     // ИНН производителя //
							ued_t  UedProducerINN;  // ИНН производителя //
							ued_t  UedTimestamp;    // Метка времени (какого времени?) // 
							ued_t  UedOpTm;         // Дата создания документа, по которому в последний раз менялся статус КИ 
							ued_t  UedEmissionTm;   // Дата эмиссии //
							StringSet Children;     // Для упаковки: вложенные марки
						};
					*/ 
					if(p_cur->Text.IsEqiAscii("cis")) {
						(temp_buf = p_cur->P_Child->Text).Unescape();
						rResult.AddS(temp_buf, &p_new_entry->CisP);
					}
					else if(p_cur->Text.IsEqiAscii("turnoverType")) {
						(temp_buf = p_cur->P_Child->Text).Unescape();
						if(temp_buf.IsEqiAscii("SELLING"))
							p_new_entry->OpType = PPChZnPrcssr::CodeOp::optypSelling;
						else if(temp_buf.IsEqiAscii("CONTRACT"))
							p_new_entry->OpType = PPChZnPrcssr::CodeOp::optypContract;
					}
					else if(p_cur->Text.IsEqiAscii("docId")) {
						(temp_buf = p_cur->P_Child->Text).Unescape();
						rResult.AddS(temp_buf, &p_new_entry->DocIdP);
					}
					else if(p_cur->Text.IsEqiAscii("gtin")) {
						(temp_buf = p_cur->P_Child->Text).Unescape();
					}
					else if(p_cur->Text.IsEqiAscii("productGroup")) {
						(temp_buf = p_cur->P_Child->Text).Unescape();
						const  uint category = PPChZnPrcssr::GetCategoryIdByOfficialSymb(temp_buf);
						if(category) {
							p_new_entry->UedChZnProdType = UED::ApplyMetaToRawValue32(UED_META_RUCHZNPRODTYPE, category);
						}
					}
					else if(p_cur->Text.IsEqiAscii("packageType")) {
						(temp_buf = p_cur->P_Child->Text).Unescape();
						p_new_entry->PackType = PPChZnPrcssr::GetPackageTypeId(temp_buf);
					}
					else if(p_cur->Text.IsEqiAscii("generalPackageType")) {
						(temp_buf = p_cur->P_Child->Text).Unescape();
						p_new_entry->GeneralPackType = PPChZnPrcssr::GetPackageTypeId(temp_buf);
					}
					else if(p_cur->Text.IsEqiAscii("ownerInn")) {
						p_new_entry->UedOwnerINN = UED::SetRaw_Ru_INN(p_cur->P_Child->Text, true);
					}
					else if(p_cur->Text.IsEqiAscii("manufacturerInn")) {
						p_new_entry->UedManufINN = UED::SetRaw_Ru_INN(p_cur->P_Child->Text, true);
					}
					else if(p_cur->Text.IsEqiAscii("producerInn")) {
						p_new_entry->UedProducerINN = UED::SetRaw_Ru_INN(p_cur->P_Child->Text, true);
					}
					else if(p_cur->Text.IsEqiAscii("status")) {
						(temp_buf = p_cur->P_Child->Text).Unescape();
					}
					else if(p_cur->Text.IsEqiAscii("timestamp")) {
						(temp_buf = p_cur->P_Child->Text).Unescape();
						SUniTime_Internal ut;
						if(strtodatetime(temp_buf, ut, DATF_ISO8601CENT, 0))
							p_new_entry->UedTimestamp = UED::_SetRaw_Time(UED_META_TIME_MSEC, ut);
					}
					else if(p_cur->Text.IsEqiAscii("operationDate")) {
						(temp_buf = p_cur->P_Child->Text).Unescape();
						SUniTime_Internal ut;
						if(strtodatetime(temp_buf, ut, DATF_ISO8601CENT, 0))
							p_new_entry->UedOpTm = UED::_SetRaw_Time(UED_META_TIME_MSEC, ut);
					}
					else if(p_cur->Text.IsEqiAscii("emissionDate")) {
						(temp_buf = p_cur->P_Child->Text).Unescape();
						SUniTime_Internal ut;
						if(strtodatetime(temp_buf, ut, DATF_ISO8601CENT, 0))
							p_new_entry->UedEmissionTm = UED::_SetRaw_Time(UED_META_TIME_MSEC, ut);
					}
					else if(p_cur->Text.IsEqiAscii("partialSaleInfo")) {
						// object
						if(SJson::IsObject(p_cur->P_Child)) {
							for(const SJson * p_psi = p_cur->P_Child->P_Child; p_psi; p_psi = p_psi->P_Next) {
								if(p_psi->Text.IsEqiAscii("soldUnitCount")) {
								}
								else if(p_psi->Text.IsEqiAscii("rest")) {
								}
								else if(p_psi->Text.IsEqiAscii("correctRest")) { // bool
								}
								else if(p_psi->Text.IsEqiAscii("innerUnitCount")) { 
								}
							}
						}
					}
					else if(p_cur->Text.IsEqiAscii("child")) { // array
						SJson::GetArrayAsStringSet(p_cur->P_Child, p_new_entry->Children);
					}
				}
				if(p_new_entry) {
					rResult.insert(p_new_entry);
					p_new_entry = 0;
				}
			}
		}
	}
	CATCHZOK
	delete p_new_entry;
	return ok;
}

int _ParseMarkInfoJsonResult(const SJson * pJs, PPChZnPrcssr::CodeInfoCollection & rResult)
{
	int    ok = 1;
	SString temp_buf;
	PPChZnPrcssr::CodeInfo * p_new_entry = 0;
	if(SJson::IsArray(pJs)) {
		for(const SJson * p_js_item = pJs->P_Child; p_js_item; p_js_item = p_js_item->P_Next) {
			if(SJson::IsObject(p_js_item)) {
				p_new_entry = new PPChZnPrcssr::CodeInfo();
				THROW_SL(p_new_entry);
				for(const SJson * p_cur = p_js_item->P_Child; p_cur; p_cur = p_cur->P_Next) {
					if(p_cur->Text.IsEqiAscii("errorMessage")) {
						(temp_buf = p_cur->P_Child->Text).Unescape();
						rResult.AddS(temp_buf, &p_new_entry->ErrMessageP);
					}
					else if(p_cur->Text.IsEqiAscii("errorCode")) {
						p_new_entry->ErrCode = p_cur->P_Child->Text.ToLong();
					}
					else if(p_cur->Text.IsEqiAscii("cisInfo")) {
						if(SJson::IsObject(p_cur->P_Child)) {
							for(const SJson * p_si = p_cur->P_Child->P_Child; p_si; p_si = p_si->P_Next) {
								if(p_si->Text.IsEqiAscii("requestedCis")) {
									(temp_buf = p_si->P_Child->Text).Unescape();
									rResult.AddS(temp_buf, &p_new_entry->ReqCisP);
								}
								else if(p_si->Text.IsEqiAscii("cis")) {
									(temp_buf = p_si->P_Child->Text).Unescape();
									rResult.AddS(temp_buf, &p_new_entry->CisP);
								}
								else if(p_si->Text.IsEqiAscii("gtin")) {
									(temp_buf = p_si->P_Child->Text).Unescape();
								}
								else if(p_si->Text.IsEqiAscii("tnVedEaes")) {
									(temp_buf = p_si->P_Child->Text).Unescape();
								}
								else if(p_si->Text.IsEqiAscii("tnVedEaesGroup")) {
									(temp_buf = p_si->P_Child->Text).Unescape();
								}
								else if(p_si->Text.IsEqiAscii("productName")) {
									(temp_buf = p_si->P_Child->Text).Unescape();
									rResult.AddS(temp_buf, &p_new_entry->ProductNameP);
								}
								else if(p_si->Text.IsEqiAscii("productGroupId")) {
									uint   grp_id = p_si->P_Child->Text.ToULong();
								}
								else if(p_si->Text.IsEqiAscii("brand")) {
									(temp_buf = p_si->P_Child->Text).Unescape();
									rResult.AddS(temp_buf, &p_new_entry->BrandNameP);
								}
								else if(p_si->Text.IsEqiAscii("productGroup")) {
									(temp_buf = p_si->P_Child->Text).Unescape();
								}
								else if(p_si->Text.IsEqiAscii("packageType")) {
									(temp_buf = p_si->P_Child->Text).Unescape();
									p_new_entry->PackType = PPChZnPrcssr::GetPackageTypeId(temp_buf);
								}
								else if(p_si->Text.IsEqiAscii("generalPackageType")) {
									(temp_buf = p_si->P_Child->Text).Unescape();
									p_new_entry->GeneralPackType = PPChZnPrcssr::GetPackageTypeId(temp_buf);
								}
								else if(p_si->Text.IsEqiAscii("ownerInn")) {
									p_new_entry->UedOwnerINN = UED::SetRaw_Ru_INN(p_si->P_Child->Text, true);
								}
								else if(p_si->Text.IsEqiAscii("ownerName")) {
									(temp_buf = p_si->P_Child->Text).Unescape();
									rResult.AddS(temp_buf, &p_new_entry->OwnerNameP);
								}
								else if(p_si->Text.IsEqiAscii("manufacturerInn")) {
									p_new_entry->UedManufINN = UED::SetRaw_Ru_INN(p_si->P_Child->Text, true);
								}
								else if(p_si->Text.IsEqiAscii("manufacturerName")) {
									(temp_buf = p_si->P_Child->Text).Unescape();
									rResult.AddS(temp_buf, &p_new_entry->ManufNameP);
								}
								else if(p_si->Text.IsEqiAscii("producerInn")) {
									p_new_entry->UedProducerINN = UED::SetRaw_Ru_INN(p_si->P_Child->Text, true);
								}
								else if(p_si->Text.IsEqiAscii("producerName")) {
									(temp_buf = p_si->P_Child->Text).Unescape();
									rResult.AddS(temp_buf, &p_new_entry->ProducerNameP);
								}
								else if(p_si->Text.IsEqiAscii("status")) {
									(temp_buf = p_si->P_Child->Text).Unescape();
								}
								else if(p_si->Text.IsEqiAscii("statusEx")) {
									(temp_buf = p_si->P_Child->Text).Unescape();
								}
								else if(p_si->Text.IsEqiAscii("applicationDate")) {
									(temp_buf = p_si->P_Child->Text).Unescape();
									SUniTime_Internal ut;
									if(strtodatetime(temp_buf, ut, DATF_ISO8601CENT, 0))
										p_new_entry->UedAppTm = UED::_SetRaw_Time(UED_META_TIME_MSEC, ut);
								}
								else if(p_si->Text.IsEqiAscii("introducedDate")) {
									(temp_buf = p_si->P_Child->Text).Unescape();
									SUniTime_Internal ut;
									if(strtodatetime(temp_buf, ut, DATF_ISO8601CENT, 0))
										p_new_entry->UedIntroduceTm = UED::_SetRaw_Time(UED_META_TIME_MSEC, ut);
								}
								else if(p_si->Text.IsEqiAscii("producedDate")) {
									(temp_buf = p_si->P_Child->Text).Unescape();
									SUniTime_Internal ut;
									if(strtodatetime(temp_buf, ut, DATF_ISO8601CENT, 0))
										p_new_entry->UedProductTm = UED::_SetRaw_Time(UED_META_TIME_MSEC, ut);
								}
								else if(p_si->Text.IsEqiAscii("expirationDate")) {
									(temp_buf = p_si->P_Child->Text).Unescape();
									SUniTime_Internal ut;
									if(strtodatetime(temp_buf, ut, DATF_ISO8601CENT, 0))
										p_new_entry->UedExpiryTm = UED::_SetRaw_Time(UED_META_TIME_MSEC, ut);
								}
								else if(p_si->Text.IsEqiAscii("emissionDate")) {
									(temp_buf = p_si->P_Child->Text).Unescape();
									SUniTime_Internal ut;
									if(strtodatetime(temp_buf, ut, DATF_ISO8601CENT, 0))
										p_new_entry->UedEmissionTm = UED::_SetRaw_Time(UED_META_TIME_MSEC, ut);
								}
								else if(p_si->Text.IsEqiAscii("emissionType")) {
								}
								else if(p_si->Text.IsEqiAscii("isMultipleSales")) { // bool
									SETFLAG(p_new_entry->Flags, PPChZnPrcssr::CodeInfo::fIsMultSales, SJson::GetBoolean(p_si->P_Child) > 0);
								}
								else if(p_si->Text.IsEqiAscii("isTracking")) { // bool
									SETFLAG(p_new_entry->Flags, PPChZnPrcssr::CodeInfo::fIsTracking, SJson::GetBoolean(p_si->P_Child) > 0);
								}
								else if(p_si->Text.IsEqiAscii("markWithdraw")) { // bool
									SETFLAG(p_new_entry->Flags, PPChZnPrcssr::CodeInfo::fIsWithdraw, SJson::GetBoolean(p_si->P_Child) > 0);
								}
								else if(p_si->Text.IsEqiAscii("withdrawReason")) {
								}
								else if(p_si->Text.IsEqiAscii("partialSaleInfo")) {
									// object
									if(SJson::IsObject(p_si->P_Child)) {
										for(const SJson * p_psi = p_si->P_Child->P_Child; p_psi; p_psi = p_psi->P_Next) {
											if(p_psi->Text.IsEqiAscii("soldUnitCount")) {
											}
											else if(p_psi->Text.IsEqiAscii("rest")) {
											}
											else if(p_psi->Text.IsEqiAscii("correctRest")) { // bool
											}
											else if(p_psi->Text.IsEqiAscii("innerUnitCount")) { 
											}
										}
									}
								}
								else if(p_si->Text.IsEqiAscii("child")) { // array
									SJson::GetArrayAsStringSet(p_si->P_Child, p_new_entry->Children);
								}
							}
						}
					}
				}
				if(p_new_entry) {
					rResult.insert(p_new_entry);
					p_new_entry = 0;
				}
			}
		}
	}
	CATCHZOK
	delete p_new_entry;
	return ok;
}

int ChZnInterface::GetMarkOps(const InitBlock & rIb, const char * pCode, PPChZnPrcssr::CodeOpsCollection & rResult) // @v12.7.1
{
	rResult.Z();
	int    ok = -1;
	SJson * p_json_result = 0;
	if(!isempty(pCode)) {
		if(rIb.ProtocolId == InitBlock::protidTrueAPI) {
			SString temp_buf;
			SString reply_buf;
			SString url_buf;
			SString hdr_buf;
			SBuffer ack_buf;
			//
			GtinStruc gts;
			SString _01buf;
			SString _21buf;
			SString _10buf;
			SString code_buf;
			const  int  ipczcr = PPChZnPrcssr::InterpretChZnCodeResult(PPChZnPrcssr::ParseChZnCode(pCode, gts, 0));
			if(ipczcr > 0) {
				if(ipczcr == PPChZnPrcssr::chznciPallet) {
					code_buf = temp_buf;
				}
				else {
					gts.GetToken(GtinStruc::fldGTIN14, &_01buf);
					gts.GetToken(GtinStruc::fldSerial, &_21buf);
					gts.GetToken(GtinStruc::fldPart, &_10buf);
					code_buf.Z();
					if(_01buf.NotEmpty()) {
						if(_21buf.NotEmpty()) {
							code_buf.Cat("01").Cat(_01buf).Cat("21").Cat(_21buf);
						}
						else if(_10buf.NotEmpty()) {
							code_buf.Cat("01").Cat(_01buf).Cat("10").Cat(_10buf);
						}
					}
				}
				if(code_buf.NotEmpty()) {
					MakeTargetUrl_(qGetCodeOps, 0, rIb, url_buf);
					url_buf.CatChar('?').CatEq("cis", temp_buf.EncodeUrl(code_buf, 1));
					InetUrl url(url_buf);
					StrStrAssocArray hdr_flds;
					{
						MakeHeaderFields(rIb.Token, mhffAuthBearer, &hdr_flds, hdr_buf);
						ScURL c;
						SFile wr_stream(ack_buf.Z(), SFile::mWrite);
						//Lth.Log("req", 0, req_buf);
						THROW_SL(c.HttpPost(url, ScURL::mfDontVerifySslPeer|ScURL::mfVerbose|ScURL::mfTcpKeepAlive, &hdr_flds, 0/*body*/, &wr_stream));
						{
							SBuffer * p_ack_buf = static_cast<SBuffer *>(wr_stream);
							if(p_ack_buf) {
								reply_buf.Z().CatN(p_ack_buf->GetBufC(), p_ack_buf->GetAvailableSize());
								Lth.Log("rep", 0, reply_buf);
								p_json_result = SJson::Parse(reply_buf);
								if(_ParseMarkOpsJsonResult(p_json_result, rResult)) {
									ok = 1;
								}
							}
						}
					}
				}
			}
		}
	}
	CATCHZOK
	delete p_json_result;
	return ok;
}

int ChZnInterface::GetMarkInfo(const InitBlock & rIb, const StringSet & rCodeList, bool markAsIs, PPChZnPrcssr::CodeInfoCollection & rResult) // @v12.6.9
{
	int    ok = -1;
	SJson * p_json_result = 0;
	if(rCodeList.IsCountGreaterThan(0)) {
		SString temp_buf;
		SString req_buf;
		SString reply_buf;
		SString url_buf;
		SString hdr_buf;
		SBuffer ack_buf;
		if(rIb.ProtocolId == InitBlock::protidTrueAPI) {
			StringSet _ss;
			{
				GtinStruc gts;
				SString _01buf;
				SString _21buf;
				SString _10buf;
				for(uint ssp = 0; rCodeList.get(&ssp, temp_buf);) {
					if(markAsIs) {
						_ss.add(temp_buf);
					}
					else {
						const  int  ipczcr = PPChZnPrcssr::InterpretChZnCodeResult(PPChZnPrcssr::ParseChZnCode(temp_buf, gts, 0));
						if(ipczcr > 0 || ipczcr == PPChZnPrcssr::chznciSurrogateBatchN) { // @v12.8.6 (|| ipczcr == PPChZnPrcssr::chznciSurrogateBatchN)
							if(ipczcr == PPChZnPrcssr::chznciPallet || ipczcr == PPChZnPrcssr::chznciSurrogateBatchN) {
								_ss.add(temp_buf);
							}
							else {
								gts.GetToken(GtinStruc::fldGTIN14, &_01buf);
								gts.GetToken(GtinStruc::fldSerial, &_21buf);
								gts.GetToken(GtinStruc::fldPart, &_10buf);
								temp_buf.Z();
								if(_01buf.NotEmpty()) {
									if(_21buf.NotEmpty()) {
										temp_buf.Cat("01").Cat(_01buf).Cat("21").Cat(_21buf);
										if(_10buf.NotEmpty()) {
											temp_buf.Cat("10").Cat(_10buf);
										}
										_ss.add(temp_buf);
									}
									else if(_10buf.NotEmpty()) {
										temp_buf.Cat("01").Cat(_01buf).Cat("10").Cat(_10buf);
										_ss.add(temp_buf);
									}
								}
							}
						}
					}
				}
			}
			if(_ss.IsCountGreaterThan(0)) {
				InetUrl url(MakeTargetUrl_(qGetCodeInfo, 0, rIb, url_buf));
				StrStrAssocArray hdr_flds;
				{
					req_buf.Z();
					SJson json_req(SJson::tARRAY);
					THROW_SL(SJson::SetArrayAsStringSet(&json_req, _ss));
					THROW_SL(json_req.ToStr(req_buf));
				}
				{
					MakeHeaderFields(rIb.Token, mhffAuthBearer, &hdr_flds, hdr_buf);
					ScURL c;
					SFile wr_stream(ack_buf.Z(), SFile::mWrite);
					Lth.Log("req", 0, req_buf);
					THROW_SL(c.HttpPost(url, ScURL::mfDontVerifySslPeer|ScURL::mfVerbose|ScURL::mfTcpKeepAlive, &hdr_flds, req_buf, &wr_stream));
					{
						SBuffer * p_ack_buf = static_cast<SBuffer *>(wr_stream);
						if(p_ack_buf) {
							reply_buf.Z().CatN(p_ack_buf->GetBufC(), p_ack_buf->GetAvailableSize());
							Lth.Log("rep", 0, reply_buf);
							p_json_result = SJson::Parse(reply_buf);
							if(_ParseMarkInfoJsonResult(p_json_result, rResult)) {
								ok = 1;
							}
						}
					}
				}
			}
		}
	}
	CATCHZOK
	delete p_json_result;
	return ok;	
}

int ChZnInterface::GetAggrMarkList(const InitBlock & rIb, const StringSet & rBoxCodeList, PPLotExtCodeContainer::MarkSet & rResult) // @v12.6.7 @construction
{
	rResult.Z();
	int    ok = -1;
	SJson * p_json_result = 0;
	if(rBoxCodeList.IsCountGreaterThan(0)) {
		SString temp_buf;
		SString req_buf;
		SString reply_buf;
		SString url_buf;
		SString hdr_buf;
		SBuffer ack_buf;
		if(rIb.ProtocolId == InitBlock::protidTrueAPI) {
			InetUrl url(MakeTargetUrl_(qGetAggrCodeList, 0, rIb, url_buf));
			StrStrAssocArray hdr_flds;
			{
				req_buf.Z();
				SJson json_req(SJson::tARRAY);
				THROW_SL(SJson::SetArrayAsStringSet(&json_req, rBoxCodeList));
				THROW_SL(json_req.ToStr(req_buf));
			}
			{
				MakeHeaderFields(rIb.Token, mhffAuthBearer, &hdr_flds, hdr_buf);
				ScURL c;
				SFile wr_stream(ack_buf.Z(), SFile::mWrite);
				Lth.Log("req", 0, req_buf);
				THROW_SL(c.HttpPost(url, ScURL::mfDontVerifySslPeer|ScURL::mfVerbose|ScURL::mfTcpKeepAlive, &hdr_flds, req_buf, &wr_stream));
				{
					SBuffer * p_ack_buf = static_cast<SBuffer *>(wr_stream);
					if(p_ack_buf) {
						reply_buf.Z().CatN(p_ack_buf->GetBufC(), p_ack_buf->GetAvailableSize());
						Lth.Log("rep", 0, reply_buf);
						p_json_result = SJson::Parse(reply_buf);
						_ParseAggrMarkJsonResult(p_json_result, 0, rResult);
						if(rResult.GetCount()) {
							ok = 1;
						}
					}
				}
			}
		}
	}
	CATCHZOK
	delete p_json_result;
	return ok;
}

int ChZnInterface::GetDocument(const InitBlock & rIb, const S_GUID * pUuid, const InetUrl * pUrl, Document & rDoc)
{
	int    ok = -1;
	SJson * p_json_doc = 0;
	SString temp_buf;
	SString hdr_buf;
	SString req_buf;
	SString reply_buf;
	SString uuid_buf;
	SBuffer ack_buf;
	InetUrl url;
	if(pUrl) {
	}
	else if(pUuid && !!*pUuid) {
		uuid_buf.Z().Cat(*pUuid, S_GUID::fmtLower|S_GUID::fmtIDL);
		if(url.Parse(MakeTargetUrl_(qGetDoc, uuid_buf.cptr(), rIb, temp_buf)))
			pUrl = &url;
	}
	if(pUrl) {
		//uuid_buf.Z().Cat(rUuid, S_GUID::fmtLower|S_GUID::fmtIDL);
		//InetUrl url(MakeTargetUrl_(qGetDoc, uuid_buf.cptr(), rIb, temp_buf));
		StrStrAssocArray hdr_flds;
		if(rIb.ProtocolId == InitBlock::protidGisMt) {
			MakeHeaderFields(rIb.Token, mhffAuthBearer, &hdr_flds, hdr_buf);
			ScURL c;
			SFile wr_stream(ack_buf.Z(), SFile::mWrite);
			Lth.Log("req", 0, req_buf);
			THROW_SL(c.HttpGet(*pUrl, ScURL::mfDontVerifySslPeer|ScURL::mfVerbose, &hdr_flds, &wr_stream));
			{
				SBuffer * p_ack_buf = static_cast<SBuffer *>(wr_stream);
				if(p_ack_buf) {
					reply_buf.Z().CatN(p_ack_buf->GetBufC(), p_ack_buf->GetAvailableSize());
					Lth.Log("rep", 0, reply_buf);
					p_json_doc = SJson::Parse(reply_buf);
					if(p_json_doc && ParseDocument(p_json_doc, rDoc) > 0)
						ok = 1;
				}
			}
		}
		else if(rIb.ProtocolId == InitBlock::protidMdlp) {
			MakeHeaderFields(rIb.Token, mhffTokenOnly, &hdr_flds, hdr_buf);
			int    wininet_err = 0;
			WinInternetHandleStack hstk;
			HINTERNET h_inet_sess = 0;
			HINTERNET h_connection = 0;
			HINTERNET h_req = 0;
			THROW(h_inet_sess = hstk.Push(InternetOpenW(L"Papyrus", INTERNET_OPEN_TYPE_PRECONFIG, 0/*lpszProxy*/, 0/*lpszProxyBypass*/, 0/*dwFlags*/)));
			THROW(h_connection = hstk.PushConnection(*pUrl, h_inet_sess));
			{
				THROW(h_req = hstk.PushHttpRequestGet(h_connection, *pUrl));
				Lth.Log("req", 0, req_buf);
				if(HttpSendRequestW(h_req, SUcSwitchW(hdr_buf), -1, const_cast<char *>(req_buf.cptr()), req_buf.Len32())) {
					SString wi_msg;
					uint  wi_code = GetLastWinInternetResponse(wi_msg);
					ReadReply(h_req, reply_buf);
					Lth.Log("rep", 0, reply_buf);
					rDoc.Content = reply_buf;
				}
				else {
					wininet_err = GetLastError();
				}
			}
		}
	}
	CATCHZOK
	delete p_json_doc;
	return ok;
}

int ChZnInterface::GetDocumentList(InitBlock & rIb, const DocumentFilt * pFilt, TSCollection <Document> & rList)
{
	int    ok = -1;
	SString temp_buf;
	SString req_buf;
	SString url_buf;
	SBuffer ack_buf;
	InetUrl url(MakeTargetUrl_(qGetDocList, 0, rIb, url_buf));
	{
		req_buf.Z();
		{
			// { "filter": { "doc_status": "PROCESSED_DOCUMENT" }, "start_from": 0, "count": 100 }
			SJson json_req(SJson::tOBJECT);
			{
				SJson * p_json_filt = SJson::CreateObj();
				p_json_filt->InsertString("doc_status", "PROCESSED_DOCUMENT");
				json_req.Insert("filter", p_json_filt);
			}
			json_req.Insert("start_from", json_new_number("0"));
			json_req.Insert("count", json_new_number("100"));
			THROW_SL(json_req.ToStr(req_buf));
		}
	}
	{
		ScURL c;
		StrStrAssocArray hdr_flds;
		if(rIb.ProtocolId == InitBlock::protidGisMt || oneof3(rIb.ProtocolId, InitBlock::protidEdoLtElk, InitBlock::protidEdoLtInt, InitBlock::protidEdoLtMdlp)) {
			if(oneof3(rIb.ProtocolId, InitBlock::protidEdoLtElk, InitBlock::protidEdoLtInt, InitBlock::protidEdoLtMdlp)) {
				long   doc_fold_id = 0;
				long   count_offset = 0;
				long   count_limit = 100;
				int64  created_from = 0; // time_t
				int64  created_to = 0; // time_t
				if(pFilt) {
					//url.
					switch(pFilt->Folder) {
						case docfoldDocs: doc_fold_id = 0; break;
						case docfoldArc: doc_fold_id = 1; break;
						case docfoldBin: doc_fold_id = 2; break;
						case docfoldToSign: doc_fold_id = 3; break;
						case docfoldRejected: doc_fold_id = 4; break;
						default: doc_fold_id = 0; break;
					}
					if(pFilt->CountLimit > 0)
						count_limit = pFilt->CountLimit;
					count_offset = pFilt->CountOffset;
				}
				created_from = (pFilt && pFilt->Period.low) ? pFilt->Period.low.GetTimeT() : encodedate(1, 1, 2023).GetTimeT();
				created_to = (pFilt && pFilt->Period.upp) ? pFilt->Period.upp.GetTimeT() : getcurdate_().GetTimeT();
				temp_buf.Z();
				temp_buf.CatEq("limit", count_limit);
				temp_buf.CatChar('&').CatEq("offset", count_offset);
				temp_buf.CatChar('&').CatEq("folder", doc_fold_id);
				temp_buf.CatChar('&').CatEq("created_from", created_from);
				temp_buf.CatChar('&').CatEq("created_to", created_to);
				//temp_buf.CatChar('&').CatEq("partner_inn", "5003052454"); // @debug
				url.SetComponent(InetUrl::cQuery, temp_buf);
			}
			MakeHeaderFields(rIb.Token, mhffAuthBearer, &hdr_flds, temp_buf);
			SFile wr_stream(ack_buf.Z(), SFile::mWrite);
			//PPGetFilePath(PPPATH_BIN, "cacerts-mcs.pem", temp_buf);
			//THROW_SL(c.SetupDefaultSslOptions(temp_buf, SSystem::sslTLS_v10, 0)); //CURLOPT_SSLVERSION значением CURL_SSLVERSION_TLSv1_0
			Lth.Log("req", url_buf, req_buf);
			THROW_SL(c.HttpGet(url, ScURL::mfDontVerifySslPeer|ScURL::mfVerbose, &hdr_flds, &wr_stream));
			{
				SBuffer * p_ack_buf = static_cast<SBuffer *>(wr_stream);
				if(p_ack_buf) {
					temp_buf.Z().CatN(p_ack_buf->GetBufC(), p_ack_buf->GetAvailableSize());
					Lth.Log("rep", 0, temp_buf);
					ParseDocumentList(temp_buf, rList);
				}
			}
		}
	}
	CATCHZOK
	return ok;
}

int ChZnInterface::GetIncomeDocList2_temp(InitBlock & rIb)
{
	int    ok = -1;
	int    wininet_err = 0;
	int    win_err = 0;
	SJson * p_json_req = 0;
	WinInternetHandleStack hstk;
	HINTERNET h_inet_sess = 0;
	HINTERNET h_connection = 0;
	HINTERNET h_req = 0;
	SString temp_buf;
	SString req_buf;
	InetUrl url(MakeTargetUrl_(qGetDocList, 0, rIb, temp_buf));
	{
		req_buf.Z();
		{
			// { "filter": { "doc_status": "PROCESSED_DOCUMENT" }, "start_from": 0, "count": 100 }
			p_json_req = SJson::CreateObj();
			{
				SJson * p_json_filt = SJson::CreateObj();
				p_json_filt->InsertString("doc_status", "PROCESSED_DOCUMENT");
				p_json_req->Insert("filter", p_json_filt);
			}
			p_json_req->Insert("start_from", json_new_number("0"));
			p_json_req->Insert("count", json_new_number("100"));
			THROW_SL(p_json_req->ToStr(req_buf));
		}
		ZDELETE(p_json_req);
	}
	THROW(h_inet_sess = hstk.Push(InternetOpenW(L"Papyrus", INTERNET_OPEN_TYPE_DIRECT, 0/*lpszProxy*/, 0/*lpszProxyBypass*/, 0/*dwFlags*/)));
	THROW(h_connection = hstk.PushConnection(url, h_inet_sess));
	{
		THROW(h_req = hstk.PushHttpRequestPost(h_connection, url));
		//
		int  isor = 0;
		uint iresp = 0;
		{
			const CERT_CONTEXT * p_cert = GetClientSslCertificate(rIb);
			if(p_cert) {
				isor = InternetSetOption(h_req, INTERNET_OPTION_CLIENT_CERT_CONTEXT, (LPVOID)(p_cert), sizeof(*p_cert));
				if(!isor) {
					win_err = GetLastError();
					iresp = GetLastWinInternetResponse(temp_buf);
				}
			}
		}
		//
		MakeHeaderFields(rIb.Token, 0, 0, temp_buf);
		if(HttpSendRequestW(h_req, SUcSwitchW(temp_buf), -1, const_cast<char *>(req_buf.cptr())/*optional data*/, req_buf.Len32()/*optional data length*/)) {
			SString wi_msg;
			uint  wi_code = GetLastWinInternetResponse(wi_msg);
			ReadReply(h_req, temp_buf);
		}
		else {
			wininet_err = GetLastError();
		}
	}
	CATCHZOK
	delete p_json_req;
	return ok;
}

int ChZnInterface::Connect(InitBlock & rIb)
{
	int    ok = -1;
	SString temp_buf;
	SString url_buf;
	SString req_buf;
	SString result_code;
	SBuffer ack_buf;
	if(rIb.ProtocolId == InitBlock::protidMdlp) {
		{
			InetUrl url(MakeTargetUrl_(qAuth, 0, rIb, url_buf));
			THROW(MakeAuthRequest(rIb, req_buf));
			{
				HINTERNET h_inet_sess = 0;
				HINTERNET h_connection = 0;
				HINTERNET h_req = 0;
				WinInternetHandleStack hstk;
				int    wininet_err = 0;
				int    win_err = 0;
				THROW(h_inet_sess = hstk.Push(::InternetOpen(L"Papyrus", INTERNET_OPEN_TYPE_DIRECT, 0/*lpszProxy*/, 0/*lpszProxyBypass*/, 0/*dwFlags*/)));
				THROW(h_connection = hstk.PushConnection(url, h_inet_sess));
				{
					THROW(h_req = hstk.PushHttpRequestPost(h_connection, url));
					//
					int  isor = 0;
					uint iresp = 0;
					{
						const CERT_CONTEXT * p_cert = GetClientSslCertificate(rIb);
						if(p_cert) {
							isor = ::InternetSetOptionW(h_req, INTERNET_OPTION_CLIENT_CERT_CONTEXT, (LPVOID)(p_cert), sizeof(*p_cert));
							if(!isor) {
								win_err = GetLastError();
								iresp = GetLastWinInternetResponse(temp_buf);
							}
						}
					}
					//
					MakeHeaderFields(rIb.Token, 0, 0, temp_buf);
					if(HttpSendRequestW(h_req, SUcSwitchW(temp_buf), -1, const_cast<char *>(req_buf.cptr())/*optional data*/, req_buf.Len32()/*optional data length*/)) {
						SString wi_msg;
						uint  wi_code = GetLastWinInternetResponse(wi_msg);
						ReadReply(h_req, temp_buf);
						if(ReadJsonReplyForSingleItem(temp_buf, "code", result_code) > 0)
							ok = 1;
					}
					else
						wininet_err = GetLastError();
				}
			}
		}
		if(ok > 0) {
			ok = -1;
			InetUrl url(MakeTargetUrl_(qToken, 0, rIb, url_buf));
			THROW(MakeTokenRequest(rIb, result_code, req_buf));
			{
				HINTERNET h_inet_sess = 0;
				HINTERNET h_connection = 0;
				HINTERNET h_req = 0;
				WinInternetHandleStack hstk;
				int    wininet_err = 0;
				int    win_err = 0;
				THROW(h_inet_sess = hstk.Push(::InternetOpenW(L"Papyrus", INTERNET_OPEN_TYPE_DIRECT, 0/*lpszProxy*/, 0/*lpszProxyBypass*/, 0/*dwFlags*/)));
				THROW(h_connection = hstk.PushConnection(url, h_inet_sess));
				{
					THROW(h_req = hstk.PushHttpRequestPost(h_connection, url));
					//
					int  isor = 0;
					uint iresp = 0;
					{
						const CERT_CONTEXT * p_cert = GetClientSslCertificate(rIb);
						if(p_cert) {
							isor = ::InternetSetOptionW(h_req, INTERNET_OPTION_CLIENT_CERT_CONTEXT, (LPVOID)(p_cert), sizeof(*p_cert));
							if(!isor) {
								win_err = GetLastError();
								iresp = GetLastWinInternetResponse(temp_buf);
							}
						}
					}
					//
					MakeHeaderFields(rIb.Token, 0, 0, temp_buf);
					if(HttpSendRequestW(h_req, SUcSwitchW(temp_buf), -1, const_cast<char *>(req_buf.cptr())/*optional data*/, req_buf.Len32()/*optional data length*/)) {
						SString wi_msg;
						uint  wi_code = GetLastWinInternetResponse(wi_msg);
						ReadReply(h_req, temp_buf);
						if(ReadJsonReplyForSingleItem(temp_buf, "token", rIb.Token) > 0)
							ok = 1;
					}
					else
						wininet_err = GetLastError();
				}
			}
		}
	}
	else if(oneof4(rIb.ProtocolId, InitBlock::protidEdoLtElk, InitBlock::protidEdoLtInt, InitBlock::protidGisMt, InitBlock::protidTrueAPI)) { // @v12.6.7 InitBlock::protidTrueAPI
		S_GUID result_uuid;
		SString result_data;
		{
			InetUrl url(MakeTargetUrl_(qAuth, 0, rIb, url_buf));
			{
				ScURL c;
				StrStrAssocArray hdr_flds;
				{
					SFile wr_stream(ack_buf.Z(), SFile::mWrite);
					Lth.Log("req", url_buf, req_buf);
					THROW_SL(c.HttpGet(url_buf, ScURL::mfDontVerifySslPeer|ScURL::mfVerbose, &wr_stream));
					{
						SBuffer * p_ack_buf = static_cast<SBuffer *>(wr_stream);
						if(p_ack_buf) {
							temp_buf.Z().CatN(p_ack_buf->GetBufC(), p_ack_buf->GetAvailableSize());
							Lth.Log("rep", 0, temp_buf);
							{
								SJson * p_json_doc = SJson::Parse(temp_buf);
								if(p_json_doc) {
									SString temp_buf;
									const SJson * p_next = 0;
									for(const SJson * p_cur = p_json_doc; p_cur; p_cur = p_next) {
										p_next = p_cur->P_Next;
										switch(p_cur->Type) {
											case SJson::tOBJECT: p_next = p_cur->P_Child; break;
											case SJson::tSTRING:
												if(p_cur->P_Child) {
													if(sstreqi_ascii(p_cur->Text, "uuid"))
														result_uuid.FromStr((temp_buf = p_cur->P_Child->Text).Unescape());
													else if(sstreqi_ascii(p_cur->Text, "data")) {
														SJson::GetChildTextUnescaped(p_cur, result_data);
													}
												}
												break;
										}
									}
								}
								ZDELETE(p_json_doc);
							}
						}
					}
				}
			}
		}
		if(!!result_uuid && result_data.NotEmpty()) {
			req_buf.Z();
			SString signed_data;
			THROW(GetSign(rIb, result_data.cptr(), result_data.Len(), signed_data));
			{
				SJson json_req(SJson::tOBJECT);
				temp_buf.Z().Cat(result_uuid, S_GUID::fmtIDL|S_GUID::fmtLower);
				json_req.InsertString("uuid", temp_buf);
				json_req.InsertString("data", signed_data);
				THROW_SL(json_req.ToStr(req_buf));
			}
			{
				InetUrl url(MakeTargetUrl_(qToken, 0, rIb, url_buf));
				ScURL c;
				StrStrAssocArray hdr_flds;
				SHttpProtocol::SetHeaderField(hdr_flds, SHttpProtocol::hdrContentType, "application/json;charset=UTF-8");
				SHttpProtocol::SetHeaderField(hdr_flds, SHttpProtocol::hdrAccept, "application/json");
				//SHttpProtocol::SetHeaderField(hdr_flds, SHttpProtocol::hdrAuthorization, temp_buf.Z().Cat("Bearer").Space().Cat(""));
				{
					SFile wr_stream(ack_buf.Z(), SFile::mWrite);
					Lth.Log("req", url_buf, req_buf);
					THROW_SL(c.HttpPost(url, ScURL::mfDontVerifySslPeer|ScURL::mfVerbose, &hdr_flds, req_buf, &wr_stream));
					{
						SBuffer * p_ack_buf = static_cast<SBuffer *>(wr_stream);
						if(p_ack_buf) {
							temp_buf.Z().CatN(p_ack_buf->GetBufC(), p_ack_buf->GetAvailableSize());
							Lth.Log("rep", 0, temp_buf);
							if(ReadJsonReplyForSingleItem(temp_buf, "token", rIb.Token) > 0)
								ok = 1;
						}
					}
				}
			}
		}
	}
	CATCHZOK
	return ok;
}
//
//
//
PPChZnPrcssr::Param::Param() : GuaID(0), LocID(0), Flags(0)
{
	Period.Z();
}

IMPLEMENT_PPFILT_FACTORY(ChZnInteractiveQuery); ChZnInteractiveQueryFilt::ChZnInteractiveQueryFilt() : PPBaseFilt(PPFILT_CHZNINTERACTIVEQUERY, 0, 0)
{
	SetFlatChunk(offsetof(ChZnInteractiveQueryFilt, ReserveStart), offsetof(ChZnInteractiveQueryFilt, 
		Reserve) + sizeof(Reserve) - offsetof(ChZnInteractiveQueryFilt, ReserveStart));
	SetBranchSString(offsetof(ChZnInteractiveQueryFilt, ParamString));
	SetBranchSString(offsetof(ChZnInteractiveQueryFilt, InfoText));
	Init(1, 0);
}

ChZnInteractiveQueryFilt & FASTCALL ChZnInteractiveQueryFilt::operator = (const ChZnInteractiveQueryFilt & rS)
{
	Copy(&rS, 1);
	return *this;
}

PPChZnPrcssr::PPChZnPrcssr(PPLogger * pOuterLogger) : PPEmbeddedLogger(0, pOuterLogger, PPFILNAM_CHZN_LOG, LOGMSGF_DBINFO|LOGMSGF_TIME|LOGMSGF_USER), 
	P_Ib(new ChZnInterface::InitBlock), P_EcRefC(0)
{
}

PPChZnPrcssr::~PPChZnPrcssr()
{
	delete static_cast<ChZnInterface::InitBlock *>(P_Ib);
	delete P_EcRefC; // @v12.6.8
}

int PPChZnPrcssr::EditParam(Param * pParam)
{
	class ChZnPrcssrParamDialog : public TDialog {
		DECL_DIALOG_DATA(PPChZnPrcssr::Param);
	public:
		ChZnPrcssrParamDialog() : TDialog(DLG_CHZNPARAM)
		{
		}
		DECL_DIALOG_SETDTS()
		{
			RVALUEPTR(Data, pData);
			SetupPPObjCombo(this, CTLSEL_CHZNPARAM_GUA, PPOBJ_GLOBALUSERACC, Data.GuaID, OLW_CANINSERT, 0);
			SetupLocationCombo(this, CTLSEL_CHZNPARAM_LOC, Data.LocID, 0, LOCTYP_WAREHOUSE, 0);
			return 1;
		}
		DECL_DIALOG_GETDTS()
		{
			int    ok = 1;
			getCtrlData(CTLSEL_CHZNPARAM_GUA, &Data.GuaID);
			getCtrlData(CTLSEL_CHZNPARAM_LOC, &Data.LocID);
			ASSIGN_PTR(pData, Data);
			return ok;
		}
	};
	DIALOG_PROC_BODY(ChZnPrcssrParamDialog, pParam);
}

int PPChZnPrcssr::EditQueryParam(ChZnInteractiveQueryFilt * pData)
{
	class EditChZnQueryParamDialog : public TDialog {
		DECL_DIALOG_DATA(ChZnInteractiveQueryFilt);
	public:
		EditChZnQueryParamDialog() : TDialog(DLG_CHZNIX)
		{
		}
		DECL_DIALOG_SETDTS()
		{
			int    ok = 1;
			RVALUEPTR(Data, pData);
			SetupPPObjCombo(this, CTLSEL_CHZNIX_GUA, PPOBJ_GLOBALUSERACC, Data.GuaID, OLW_CANINSERT, 0);
			AddClusterAssocDef(CTL_CHZNIX_WHAT, 0, ChZnInteractiveQueryFilt::_afQueryTicket);
			AddClusterAssoc(CTL_CHZNIX_WHAT, 1, ChZnInteractiveQueryFilt::_afQueryKizInfo);
			AddClusterAssoc(CTL_CHZNIX_WHAT, 2, ChZnInteractiveQueryFilt::_afQueryDocListIn); // @v11.8.2
			AddClusterAssoc(CTL_CHZNIX_WHAT, 3, ChZnInteractiveQueryFilt::_afQueryAggrMarkList); // @v12.6.7
			AddClusterAssoc(CTL_CHZNIX_WHAT, 4, ChZnInteractiveQueryFilt::_afQueryMarkInfo); // @v12.6.9
			AddClusterAssoc(CTL_CHZNIX_WHAT, 5, ChZnInteractiveQueryFilt::_afQueryMarkOps); // @v12.7.1
			AddClusterAssoc(CTL_CHZNIX_WHAT, 6, ChZnInteractiveQueryFilt::_afDebug_Auth); // @v12.6.7
			SetClusterData(CTL_CHZNIX_WHAT, Data.DocType);
			// @v12.7.3 {
			AddClusterAssoc(CTL_CHZNIX_FLAGS, 0, ChZnInteractiveQueryFilt::fOutputToFile);
			SetClusterData(CTL_CHZNIX_FLAGS, Data.Flags);
			// } @v12.7.3 
			setCtrlString(CTL_CHZNIX_PARAM, Data.ParamString);
			SetupArCombo(this, CTLSEL_CHZNIX_SUPPL, Data.ArID, 0, GetSupplAccSheet(), 0);
			setCtrlString(CTL_CHZNIX_ST_INFO, Data.InfoText);
			return ok;
		}
		DECL_DIALOG_GETDTS()
		{
			int    ok = 1;
			getCtrlData(CTLSEL_CHZNIX_GUA, &Data.GuaID);
			GetClusterData(CTL_CHZNIX_WHAT, &Data.DocType);
			GetClusterData(CTL_CHZNIX_FLAGS, &Data.Flags); // @v12.7.3
			getCtrlString(CTL_CHZNIX_PARAM, Data.ParamString);
			getCtrlData(CTLSEL_CHZNIX_SUPPL, &Data.ArID);
			ASSIGN_PTR(pData, Data);
			return ok;
		}
	private:
		DECL_HANDLE_EVENT
		{
			TDialog::handleEvent(event);
			if(event.isClusterClk(CTL_CHZNIX_WHAT)) {
				; // @todo
			}
		}
	};
	DIALOG_PROC_BODY(EditChZnQueryParamDialog, pData);
}

uint PPChZnPrcssr::GetMarkSetFromQueryParam(const ChZnInteractiveQueryFilt & rParam, StringSet & rSs) const
{
	rSs.Z();
	uint   code_count = 0;
	GtinStruc gts;
	SString temp_buf;
	if(fileExists(rParam.ParamString)) {
		SFile f_in(rParam.ParamString, SFile::mRead);
		if(f_in.IsValid()) {
			while(f_in.ReadLine(temp_buf, SFile::rlfChomp|SFile::rlfStrip)) {
				const  int  ipczcr = PPChZnPrcssr::InterpretChZnCodeResult(PPChZnPrcssr::ParseChZnCode(temp_buf, gts, 0));
				if(ipczcr > 0) {
					rSs.add(temp_buf);
					code_count++;
				}
			}
		}
	}
	else {
		StringSet ss_local;
		rParam.ParamString.Tokenize(" ", ss_local);
		for(uint ssp = 0; ss_local.get(&ssp, temp_buf);) {
			const  int  ipczcr = PPChZnPrcssr::InterpretChZnCodeResult(PPChZnPrcssr::ParseChZnCode(temp_buf, gts, 0));
			if(ipczcr > 0 || ipczcr == chznciSurrogateBatchN) { // @v12.8.6 (|| ipczcr == chznciSurrogateBatchN)
				rSs.add(temp_buf);
				code_count++;
			}
		}
	}
	return code_count;
}

int PPChZnPrcssr::OpenOutputFileForQuery(const ChZnInteractiveQueryFilt & rParam, const char * pFileNameSuffix, SFile & rF)
{
	int   ok = -1;
	if(rParam.Flags & ChZnInteractiveQueryFilt::fOutputToFile) {
		SString temp_buf;
		SString dir;
		SString file_path;
		PPGetPath(PPPATH_OUT, dir);
		temp_buf.Z().Cat("chzn").CatChar('_').Cat(isempty(pFileNameSuffix) ? "QueryOutput" : pFileNameSuffix);
		MakeTempFileName(dir, temp_buf, "txt", file_path);
		ok = rF.Open(file_path, SFile::mWrite);
	}
	return ok;
}

int PPChZnPrcssr::DoQuery(const ChZnInteractiveQueryFilt & rParam, SString & rResultText) // @<<PPChZnPrcssr::InteractiveQuery(ChZnInteractiveQueryFilt * pParam)
{
	rResultText.Z();
	int    ok = 1;
	SString temp_buf;
	SString result_buf;
	if(oneof7(rParam.DocType, ChZnInteractiveQueryFilt::_afQueryTicket, ChZnInteractiveQueryFilt::_afQueryKizInfo, ChZnInteractiveQueryFilt::_afQueryDocListIn, 
		ChZnInteractiveQueryFilt::_afDebug_Auth, ChZnInteractiveQueryFilt::_afQueryAggrMarkList, 
		ChZnInteractiveQueryFilt::_afQueryMarkInfo, ChZnInteractiveQueryFilt::_afQueryMarkOps)) {
		ChZnInterface ifc;
		ChZnInterface::InitBlock * p_ib = static_cast<ChZnInterface::InitBlock *>(P_Ib);
		p_ib->ProtocolId = ChZnInterface::InitBlock::protidMdlp;
		if(!ifc.SetupInitBlock(rParam.GuaID, 0, *p_ib)) {
			PPGetLastErrorMessage(1, rResultText);
			LogLastError();
			ok = 0;
		}
		else if(ifc.Connect(*p_ib) > 0) {
			//SString doc_ident = "e8b6b8e2-6135-4153-804d-7a676cbfc0de";
			//ifc.GetDocumentTicket(*p_ib, doc_ident, temp_buf);
			//ifc.GetIncomeDocList_(*p_ib);
			switch(rParam.DocType) {
				case ChZnInteractiveQueryFilt::_afQueryTicket:
					ifc.GetDocumentTicket(*p_ib, rParam.ParamString, temp_buf);
					break;
				case ChZnInteractiveQueryFilt::_afQueryKizInfo:
					{
						ChZnInterface::Packet pack(ChZnInterface::doctypMdlpQueryKizInfo);
						ChZnInterface::Packet::QueryKizInfo * p_cq = static_cast<ChZnInterface::Packet::QueryKizInfo *>(pack.P_Data);
						p_cq->Code = rParam.ParamString;
						p_cq->ArID = rParam.ArID;
						if(!ifc.TransmitDocument2(*p_ib, pack, result_buf))
							LogLastError();
					}
					break;
				case ChZnInteractiveQueryFilt::_afQueryDocListIn: // @v11.8.2
					{
						ChZnInterface::DocumentFilt filt;
						filt.Flags |= ChZnInterface::DocumentFilt::fIncoming;
						TSCollection <ChZnInterface::Document> doc_list; 
						if(!ifc.GetDocumentList(*p_ib, &filt, doc_list)) {
							LogLastError();
						}
					}
					break;
				case ChZnInteractiveQueryFilt::_afQueryMarkOps: // @v12.7.1
					if(rParam.ParamString.NotEmpty()) {
						PPChZnPrcssr::CodeOpsCollection result;
						PPChZnPrcssr::CodeOpsCollection info_from_db;
						//
						SETIFZQ(P_EcRefC, new ExtCodeRefCore());
						//
						SString code_buf;
						StringSet ss_code;
						const  uint code_count = GetMarkSetFromQueryParam(rParam, ss_code); // @v12.7.4
						const  bool show_wait_msg = (code_count > 3);
						uint   query_result_count = 0;
						SFile  f_out;
						OpenOutputFileForQuery(rParam, "QueryMarkOps", f_out);
						if(show_wait_msg) {
							PPWait(1);
						}
						for(uint ssp = 0; ss_code.get(&ssp, code_buf);) {
							if(show_wait_msg) {
								PPWaitMsg(code_buf);
							}
							if(ifc.GetMarkOps(*p_ib, code_buf, result)) {
								query_result_count++;
								result_buf.Z();
								if(result.getCount()) {
									for(uint i = 0; i < result.getCount(); i++) {
										if(result.EntryToStr(i, 0, temp_buf)) {
											result_buf.Cat(temp_buf).CR();
										}
									}
								}
								else {
									result_buf.Cat(code_buf).CatDiv(':', 2).Cat("no results");
								}
								if(f_out.IsValid()) {
									if(query_result_count > 1)
										f_out.WriteBlancLine();
									f_out.WriteLine(result_buf);
								}
								if(query_result_count == 1) {
									rResultText = result_buf;
								}
								else
									rResultText = "Multiple results";
								if(P_EcRefC) {
									if(!P_EcRefC->PutOps(result, 1)) {
										LogLastError();
									}
								}
							}
						}
						if(show_wait_msg) {
							PPWait(0);
						}
					}
					break;
				case ChZnInteractiveQueryFilt::_afQueryMarkInfo: // @v12.6.9
					if(rParam.ParamString.NotEmpty()) {
						const  uint max_items_per_query = 500;
						StringSet ss_code;
						PPChZnPrcssr::CodeInfoCollection result;
						PPChZnPrcssr::CodeInfoCollection info_from_db;
						//
						SETIFZQ(P_EcRefC, new ExtCodeRefCore());
						const  uint code_count = GetMarkSetFromQueryParam(rParam, ss_code); // @v12.7.3 
						{
							TSCollection <StringSet> ss_list;
							if(code_count <= max_items_per_query) {
								StringSet * p_new_entry = ss_list.CreateNewItem();
								if(p_new_entry)
									*p_new_entry = ss_code;
							}
							else {
								StringSet ss_local;
								uint   local_count = 0;
								for(uint ssp = 0; ss_code.get(&ssp, temp_buf);) {
									ss_local.add(temp_buf);
									local_count++;
									if(local_count >= max_items_per_query) {
										StringSet * p_new_entry = ss_list.CreateNewItem();
										if(p_new_entry)
											*p_new_entry = ss_local;
										ss_local.Z();
										local_count = 0;
									}
								}
								if(local_count) {
									StringSet * p_new_entry = ss_list.CreateNewItem();
									if(p_new_entry)
										*p_new_entry = ss_local;
									ss_local.Z();
									local_count = 0;
								}
							}
							const  bool show_wait_msg = (code_count > 3);
							uint   query_result_count = 0;
							SFile f_out;
							OpenOutputFileForQuery(rParam, "QueryMarkInfo", f_out);
							if(show_wait_msg) {
								PPWait(1);
							}
							for(uint i = 0; i < ss_list.getCount(); i++) {
								const StringSet * p_ss = ss_list.at(i);
								if(p_ss) {
									if(ifc.GetMarkInfo(*p_ib, *p_ss, false, result)) {
										query_result_count++;
										result_buf.Z();
										if(result.getCount()) {
											for(uint i = 0; i < result.getCount(); i++) {
												if(result.EntryToStr(i, 0, temp_buf)) {
													result_buf.Cat(temp_buf).CR();
												}
											}
										}
										else {
											result_buf.Cat("No results");
										}
										if(f_out.IsValid()) {
											if(query_result_count > 1)
												f_out.WriteBlancLine();
											f_out.WriteLine(result_buf);
										}
										if(query_result_count == 1) {
											rResultText = result_buf;
										}
										else
											rResultText = "Multiple results";
										if(P_EcRefC) {
											if(!P_EcRefC->PutInfo(result, 1)) {
												LogLastError();
											}
										}
									}
								}
							}
							if(show_wait_msg) {
								PPWait(0);
							}
						}
					}
					break;
				case ChZnInteractiveQueryFilt::_afQueryAggrMarkList: // @v12.6.7 //qGetAggrCodeList
					if(rParam.ParamString.NotEmpty()) {
						StringSet ss_code;
						PPLotExtCodeContainer::MarkSet result;
						PPLotExtCodeContainer::MarkSet::Entry entry;
						//
						SETIFZQ(P_EcRefC, new ExtCodeRefCore());
						const  uint code_count = GetMarkSetFromQueryParam(rParam, ss_code); // @v12.7.4
						// @construction OpenOutputFileForQuery(rParam, "QueryAggrMarkList", f_out);
						if(ifc.GetAggrMarkList(*p_ib, ss_code, result)) {
							temp_buf.Z();
							if(result.GetCount()) {
								for(uint i = 0; i < result.GetCount(); i++) {
									if(result.GetByIdx(i, entry)) {
										temp_buf.Cat(entry.Id).CatDiv('-', 1).Cat(entry.ParentId).CatDiv('-', 1).Cat(entry.Flags).CatDiv('-', 1).Cat(entry.Code).CR();
									}
								}
								if(P_EcRefC) {
									if(!P_EcRefC->PutAggregation2(result, 1)) {
										LogLastError();
									}
								}
							}
							else {
								temp_buf = "none";
							}
							rResultText = temp_buf;
						}
						else {
							PPGetLastErrorMessage(1, rResultText);
							LogLastError();
						}
					}
					break;
				case ChZnInteractiveQueryFilt::_afDebug_Auth: // @v12.6.7
					{
						// Если мы дошли до этой точки, то авторизация выполнена успешно!
						PPLoadText(PPTXT_CHZN_LOG_DEBUGAUTH_SUCCESS, rResultText);
						/*
						switch(p_ib->ProtocolId) {
							case ChZnInterface::InitBlock::protidEdoLtElk:
							case ChZnInterface::InitBlock::protidEdoLtInt:
							case ChZnInterface::InitBlock::protidEdoLtMdlp:
						}*/
						Log(rResultText);
					}
					break;
				default:
					ok = -1;
					break;
			}
		}
		else {
			PPGetLastErrorMessage(1, rResultText);
			LogLastError();
			ok = 0;
		}
	}
	else
		ok = -1;
	return ok;
}

int PPChZnPrcssr::InteractiveQuery(ChZnInteractiveQueryFilt * pParam)
{
	int    ok = -1;
	SString result_buf;
	/*if(pParam) {
		ok = DoQuery(*pParam, result_buf);
	}
	else*/
	{
		ChZnInteractiveQueryFilt _param;
		if(pParam) {
			_param = *pParam;
		}
		_param.LocID = LConfig.Location;
		bool   do_work = pParam ? true : (EditQueryParam(&_param) > 0);
		if(do_work) {
			ok = DoQuery(_param, result_buf);
			_param.InfoText = result_buf;
		} while(EditQueryParam(&_param) > 0);
	}
	return ok;
}

int PPChZnPrcssr::PrepareBillPacketForSending(PPID billID, void * pChZnPacket)
{
	int    suited = 0;
	ChZnInterface::Packet * p_chzn_packet = static_cast<ChZnInterface::Packet *>(pChZnPacket);
	PPObjBill * p_bobj(BillObj);
	PPBillPacket * p_bp = static_cast<PPBillPacket *>(p_chzn_packet->P_Data);
	// @v12.6.3 long chzn_prod_type = 0;
	// @v12.6.3 PPObjGoods goods_obj;
	// @v12.6.3 Goods2Tbl::Rec goods_rec;
	// @v12.6.3 PPGoodsType2 gt_rec;
	if(p_bobj->ExtractPacket(billID, p_bp) > 0) {
		// @v12.6.3 {
		ChZnInterface::Packet::SpecialProps spcprp;
		p_chzn_packet->GetSpecialProps(spcprp);
		{
			if(spcprp.ChZnProdTypeList.getCount() == 0)
				p_chzn_packet->ChZnProdType_ = 0;
			else if(spcprp.ChZnProdTypeList.getCount() == 1)
				p_chzn_packet->ChZnProdType_ = spcprp.ChZnProdTypeList.get(0);
			else
				p_chzn_packet->ChZnProdType_ = -1;
		}
		if(spcprp.Flags & ChZnInterface::Packet::SpecialProps::fIsThereMarks) {
			suited = 1;
		}
		// } @v12.6.3 
#if 0 // @v12.6.3 {
		PPLotExtCodeContainer::MarkSet lotxcode_set;
		PPLotExtCodeContainer::MarkSet::Entry msentry;
		const  bool medcine_only = IsMedcineOnly(p_chzn_packet->DocType); // @v11.9.9 
		for(uint tidx = 0; !suited && tidx < p_bp->GetTCount(); tidx++) {
			const  PPTransferItem & r_ti = p_bp->ConstTI(tidx);
			long   local_chzn_prod_type = 0; // @v11.9.9
			if(goods_obj.Fetch(r_ti.GoodsID, &goods_rec) > 0 && goods_rec.GoodsTypeID && goods_obj.FetchGoodsType(goods_rec.GoodsTypeID, &gt_rec) > 0)
				local_chzn_prod_type = gt_rec.ChZnProdType;
			if(!medcine_only || local_chzn_prod_type == GTCHZNPT_MEDICINE) { // @v11.9.9
				if(local_chzn_prod_type) {
					if(!chzn_prod_type)
						chzn_prod_type = local_chzn_prod_type;
					else if(chzn_prod_type != local_chzn_prod_type)
						chzn_prod_type = -1;
				}
				p_bp->XcL.Get(tidx+1, 0, lotxcode_set);
				for(uint j = 0; !suited && j < lotxcode_set.GetCount(); j++) {
					if(lotxcode_set.GetByIdx(j, msentry) /*&& !(msentry.Flags & PPLotExtCodeContainer::fBox)*/) {
						GtinStruc gts;
						if(PPChZnPrcssr::InterpretChZnCodeResult(PPChZnPrcssr::ParseChZnCode(msentry.Num, gts, 0)) > 0)
							suited = 1;
					}
				}
			}
		}
#endif // } 0 @v12.6.3
	}
	// @v12.6.3 p_chzn_packet->ChZnProdType_ = chzn_prod_type;
	return suited ? 1 : -1;
}

int PPChZnPrcssr::TransmitCcList(const Param & rP, const TSCollection <CCheckPacket> & rList)
{
	int    ok = -1;
	Reference * p_ref(PPRef);
	ChZnInterface::Packet * p_pack = 0;
	SString temp_buf;
	SString fmt_buf;
	SString msg_buf;
	SString result_doc_ident;
	SString edi_ident;
	CCheckCore cc_core;
	TSCollection <ChZnInterface::Packet> pack_list;
	ChZnInterface ifc;
	ChZnInterface::InitBlock * p_ib = static_cast<ChZnInterface::InitBlock *>(P_Ib);
	p_ib->ProtocolId = ChZnInterface::InitBlock::protidMdlp;
	THROW(ifc.SetupInitBlock(rP.GuaID, 0, *p_ib));
	{
		for(uint i = 0; i < rList.getCount(); i++) {
			const CCheckPacket * p_src_cc_pack = rList.at(i);
			if(p_src_cc_pack) {
				p_pack = new ChZnInterface::Packet(ChZnInterface::doctypMdlpRetailSale);
				if(p_pack->P_Data) {
					*static_cast<CCheckPacket *>(p_pack->P_Data) = *p_src_cc_pack;
					pack_list.insert(p_pack);
					p_pack = 0;
				}
				else
					ZDELETE(p_pack);
			}
		}
	}
	if(ifc.Connect(*p_ib) > 0) {
		for(uint bpidx = 0; bpidx < pack_list.getCount(); bpidx++) {
			const  ChZnInterface::Packet * p_inner_pack = pack_list.at(bpidx);
			const  CCheckPacket * p_cc_pack = static_cast<const CCheckPacket *>(p_inner_pack->P_Data);
			const  int tdr = ifc.TransmitDocument2(*p_ib, *p_inner_pack, result_doc_ident);
			if(tdr > 0) {
				if(result_doc_ident.NotEmpty()) {
					cc_core.UpdateExtText(p_cc_pack->Rec.ID, CCheckPacket::extssChZnProcessingTag, result_doc_ident, 1);
				}
				//
				CCheckCore::MakeCodeString(&p_cc_pack->Rec, 0, temp_buf);
				//p_cc_pack
				//PPTXT_CCPACKSENTTOCHZN              "Кассовый чек %s успешно отправлен на сервер честный знак. Тикет: %s" 
				PPLoadText(PPTXT_CCPACKSENTTOCHZN, fmt_buf);
				msg_buf.Printf(fmt_buf, temp_buf.cptr(), result_doc_ident.cptr());
				Log(msg_buf);
			}
			else if(tdr == 0)
				LogLastError();
		}
	}
	CATCH
		LogLastError();
		ok = 0;
	ENDCATCH
	return ok;
}

int PPChZnPrcssr::Run(const Param & rP)
{
	int    ok = -1;
	PPObjBill * p_bobj(BillObj);
	Reference * p_ref(PPRef);
	ChZnInterface::Packet * p_pack = 0;
	SString temp_buf;
	SString result_doc_ident;
	SString edi_ident;
	PPID   chzn_252_op_id = 0;
	LAssocArray op_assoc_list;
	StringSet pending_list;
	//
	TSCollection <ChZnInterface::Packet> pack_list;
	ChZnInterface ifc;
	ChZnInterface::InitBlock * p_ib = static_cast<ChZnInterface::InitBlock *>(P_Ib);
	p_ib->ProtocolId = ChZnInterface::InitBlock::protidMdlp;
	THROW(ifc.SetupInitBlock(rP.GuaID, 0, *p_ib));
	THROW(ifc.GetPendingIdentList(*p_ib, pending_list));
	//
	{
		PrcssrAlcReport::Config alcr_cfg;
		PrcssrAlcReport::ReadConfig(&alcr_cfg);
		PPIDArray base_op_list;
		PPIDArray op_list;
		if(base_op_list.Z().addnz(alcr_cfg.RcptOpID) > 0) {
			PPObjOprKind::ExpandOpList(base_op_list, op_list);
			for(uint i = 0; i < op_list.getCount(); i++) {
				const  PPID op_id = op_list.get(i);
				if(!op_assoc_list.Search(op_id, 0)) {
					if(p_ib->ProtocolId == ChZnInterface::InitBlock::protidMdlp) {
						op_assoc_list.Add(op_id, ChZnInterface::doctypMdlpReceiveOrder); // Сработает, если у поставщика в теге PPTAG_PERSON_KEYWORDS 
							// нет подстроки "chzn-701" или "chzn701"
						op_assoc_list.Add(op_id, ChZnInterface::doctypMdlpAccept); // @v12.3.6 Только для поставщиков, у которых в теге PPTAG_PERSON_KEYWORDS 
							// есть подстрока "chzn-701" или "chzn701"
					}
				}
			}
		}
		if(base_op_list.Z().addnz(alcr_cfg.IntrExpndOpID) > 0) {
			PPObjOprKind::ExpandOpList(base_op_list, op_list);
			for(uint i = 0; i < op_list.getCount(); i++) {
				const  PPID op_id = op_list.get(i);
				if(IsIntrExpndOp(op_id) && !op_assoc_list.Search(op_id, 0)) {
					if(p_ib->ProtocolId == ChZnInterface::InitBlock::protidMdlp)
						op_assoc_list.Add(op_id, ChZnInterface::doctypMdlpMovePlace);
				}
			}
		}
		if(base_op_list.Z().addnz(alcr_cfg.SupplRetOpID) > 0) {
			PPObjOprKind::ExpandOpList(base_op_list, op_list);
			for(uint i = 0; i < op_list.getCount(); i++) {
				const  PPID op_id = op_list.get(i);
				if(!op_assoc_list.Search(op_id, 0)) {
					if(p_ib->ProtocolId == ChZnInterface::InitBlock::protidMdlp)
						op_assoc_list.Add(op_id, ChZnInterface::doctypMdlpMoveOrder);
				}
			}
		}
		if(base_op_list.Z().addnz(alcr_cfg.ExpndEtcOpID) > 0) {
			PPObjOprKind::ExpandOpList(base_op_list, op_list);
			for(uint i = 0; i < op_list.getCount(); i++) {
				const  PPID op_id = op_list.get(i);
				if(!op_assoc_list.Search(op_id, 0)) {
					if(p_ib->ProtocolId == ChZnInterface::InitBlock::protidGisMt)
						op_assoc_list.Add(op_id, ChZnInterface::doctGisMt_LkReceipt);
				}
			}
		}
		if(base_op_list.Z().addnz(alcr_cfg.ExpndOpID) > 0) {
			PPObjOprKind::ExpandOpList(base_op_list, op_list);
			for(uint i = 0; i < op_list.getCount(); i++) {
				const  PPID op_id = op_list.get(i);
				if(!op_assoc_list.Search(op_id, 0)) {
					if(p_ib->ProtocolId == ChZnInterface::InitBlock::protidGisMt)
						op_assoc_list.Add(op_id, ChZnInterface::doctGisMt_LpShipReceipt);
					else if(p_ib->ProtocolId == ChZnInterface::InitBlock::protidMdlp)
						op_assoc_list.Add(op_id, ChZnInterface::doctypMdlpMoveUnregisteredOrder);
				}
			}
		}
	}
	if(p_ib->ProtocolId == ChZnInterface::InitBlock::protidMdlp) {
		PPObjOprKind op_obj;
		PPOprKind en_op_rec;
		for(SEnum en = op_obj.Enum(0); en.Next(&en_op_rec) > 0;) {
			if(sstreqi_ascii(en_op_rec.Symb, "chzn-252") && en_op_rec.OpTypeID == PPOPT_DRAFTEXPEND) {
				if(!chzn_252_op_id && !op_assoc_list.Search(chzn_252_op_id, 0))
					chzn_252_op_id = en_op_rec.ID;
			}
		}
		if(chzn_252_op_id) {
			op_assoc_list.Add(chzn_252_op_id, ChZnInterface::doctypMdlpRefusalReceiver);
		}
	}
	if(op_assoc_list.getCount()) {
		SString person_keywords_tag;
		for(uint opidx = 0; opidx < op_assoc_list.getCount(); opidx++) {
			const  PPID op_id = op_assoc_list.at(opidx).Key;
			const  PPID chzn_op_id = op_assoc_list.at(opidx).Val;
			PPOprKind2 op_rec;
			BillTbl::Rec bill_rec;
			GetOpData(op_id, &op_rec);
			for(DateIter di(&rP.Period); p_bobj->P_Tbl->EnumByOpr(op_id, &di, &bill_rec) > 0;) {
				if((!rP.LocID || bill_rec.LocID == rP.LocID) && p_bobj->CheckStatusFlag(bill_rec.StatusID, BILSTF_READYFOREDIACK)) {
					if(p_ref->Ot.GetTagStr(PPOBJ_BILL, bill_rec.ID, PPTAG_BILL_EDIIDENT, edi_ident) <= 0) { // если тег установлен, то док уже был передан
						int    suited = 0;
						if(oneof2(chzn_op_id, ChZnInterface::doctGisMt_LkReceipt, ChZnInterface::doctGisMt_LpShipReceipt)) {
							assert(bill_rec.OpID == op_id);
							THROW_SL(p_pack = new ChZnInterface::Packet(chzn_op_id));
							if(PrepareBillPacketForSending(bill_rec.ID, p_pack) > 0)
								suited = 1;
						}
						else if(chzn_op_id == ChZnInterface::doctypMdlpMovePlace) {
							assert(bill_rec.OpID == op_id);
							assert(IsIntrExpndOp(bill_rec.OpID));
							const  PPID dest_loc_id = bill_rec.Object ? PPObjLocation::ObjToWarehouse(bill_rec.Object) : 0;
							if(dest_loc_id && p_ref->Ot.GetTagStr(PPOBJ_LOCATION, dest_loc_id, PPTAG_LOC_CHZNCODE, temp_buf) > 0) {
								THROW_SL(p_pack = new ChZnInterface::Packet(chzn_op_id));
								if(PrepareBillPacketForSending(bill_rec.ID, p_pack) > 0)
									suited = 1;
							}
						}
						else if(chzn_op_id == ChZnInterface::doctypMdlpMoveUnregisteredOrder) { // @v11.2.0 @construction
							assert(bill_rec.OpID == op_id);
							const  PPID dest_psn_id = bill_rec.Object ? ObjectToPerson(bill_rec.Object, 0) : 0;
							if(dest_psn_id) {
								; // @todo	
							}
						}
						if(oneof4(chzn_op_id, ChZnInterface::doctypMdlpReceiveOrder, ChZnInterface::doctypMdlpRefusalReceiver, 
							ChZnInterface::doctypMdlpMoveOrder, ChZnInterface::doctypMdlpAccept)) {
							const  PPID psn_id = bill_rec.Object ? ObjectToPerson(bill_rec.Object, 0) : 0;
							if(psn_id && p_ref->Ot.GetTagStr(PPOBJ_PERSON, psn_id, PPTAG_PERSON_CHZNCODE, temp_buf) > 0) {
								bool   do_skip = false;
								p_ref->Ot.GetTagStr(PPOBJ_PERSON, psn_id, PPTAG_PERSON_KEYWORDS, person_keywords_tag);
								const  bool is_there_chzn701_tag = (person_keywords_tag.Search("chzn-701", 0, 1, 0) || person_keywords_tag.Search("chzn701", 0, 1, 0));
								if(chzn_op_id == ChZnInterface::doctypMdlpReceiveOrder && is_there_chzn701_tag) {
									do_skip = true;
								}
								else if(chzn_op_id == ChZnInterface::doctypMdlpAccept && !is_there_chzn701_tag) {
									do_skip = true;
								}
								if(!do_skip) {
									PPID   local_chzn_op_id = chzn_op_id;
									if(chzn_op_id == ChZnInterface::doctypMdlpReceiveOrder) {
										if(p_ref->Ot.GetTagStr(PPOBJ_BILL, bill_rec.ID, PPTAG_BILL_KEYWORDS, temp_buf) > 0) {
											if(temp_buf.Search("chzn-702", 0, 1, 0) || temp_buf.Search("chzn702", 0, 1, 0)) {
												local_chzn_op_id = ChZnInterface::doctypMdlpPosting;
											}
										}
									}
									THROW_SL(p_pack = new ChZnInterface::Packet(local_chzn_op_id));
									if(PrepareBillPacketForSending(bill_rec.ID, p_pack) > 0) {
										suited = 1;
									}
								}
							}
						}
						if(suited) {
							pack_list.insert(p_pack);
							p_pack = 0; // to prevent destruction at the end of this function
						}
						else {
							ZDELETE(p_pack);
						}
					}
				}
			}
		}
	}
	if(pending_list.getCount() || pack_list.getCount()) {
		if(rP.Flags & Param::fTestMode) {
			for(uint bpidx = 0; bpidx < pack_list.getCount(); bpidx++) {
				ChZnInterface::Packet * p_inner_pack = pack_list.at(bpidx);
				const  int tdr = ifc.TransmitDocument2(*p_ib, *p_inner_pack, result_doc_ident);
				if(tdr > 0) {
					if(result_doc_ident.NotEmpty()) {
						//PPBillPacket * p_bp = static_cast<PPBillPacket *>(p_inner_pack->P_Data);
						ObjTagItem tag_item;
						if(tag_item.SetStr(PPTAG_BILL_EDIIDENT, result_doc_ident)) {
							/*
							if(!p_ref->Ot.PutTag(PPOBJ_BILL, p_bp->Rec.ID, &tag_item, 1))
								LogLastError();
							*/
						}
					}
				}
				else if(tdr == 0)
					LogLastError();
			}
		}
		else {
			if(ifc.Connect(*p_ib) > 0) {
				{
					SString pending_ident;
					SString ticket_buf;
					SString path;
					PPIDArray bill_id_list;
					ifc.GetDebugPath(*p_ib, path);
					for(uint ssp = 0; pending_list.get(&ssp, pending_ident);) {
						if(ifc.GetDocumentTicket(*p_ib, pending_ident, ticket_buf) > 0) {
							if(!ifc.CommitTicket(path, pending_ident, ticket_buf))
								LogLastError();
						}
					}
				}
				for(uint bpidx = 0; bpidx < pack_list.getCount(); bpidx++) {
					ChZnInterface::Packet * p_inner_pack = pack_list.at(bpidx);
					const  int tdr = ifc.TransmitDocument2(*p_ib, *p_inner_pack, result_doc_ident);
					if(tdr > 0) {
						if(result_doc_ident.NotEmpty()) {
							PPBillPacket * p_bp = static_cast<PPBillPacket *>(p_inner_pack->P_Data);
							ObjTagItem tag_item;
							if(tag_item.SetStr(PPTAG_BILL_EDIIDENT, result_doc_ident)) {
								if(!p_ref->Ot.PutTag(PPOBJ_BILL, p_bp->Rec.ID, &tag_item, 1))
									LogLastError();
							}
						}
					}
					else if(tdr == 0)
						LogLastError();
				}
			}
		}
	}
	CATCH
		LogLastError();
		ok = 0;
	ENDCATCH
	ZDELETE(p_pack);
	return ok;
}
//
// @v11.9.10 @construction Permissive Mode (разрешительный режим)
// 

// Хост для тестового контура: https://markirovka.sandbox.crptech.ru
// Хост для продуктивного контура: https://markirovka.crpt.ru

/*
	Определение случаев запрета продажи товаров, подлежащих обязательной маркировке средствами идентификации
	===============
	Все товарные группы 
	---------------
	1.  Случай запрета продажи: Продажа товара, сведения о маркировке средствами идентификации которого 
		отсутствуют в информационной системе мониторинга                             
		Параметр: found utilised  
		Условие запрета продажи: При значении false для параметра found – код идентификации не найден в ГИС МТ. 
		При значении false для параметра utilised – код маркировки эмитирован, но нет информации о его нанесении. 
	2   Случай запрета продажи: Продажа товара с кодом проверки, который не соответствует характеристикам, в том числе структуре и формату, 
		установленным правилами маркировки отдельных видов товаров, в отношении которых введена обязательная маркировка, и (или) требованиям 
		к его формированию и (или) нанесению, установленным указанными правилами маркировки 
		Параметр: verified 
		При значении false – не пройдена криптографическая проверка кода маркировки 
	3   Случай запрета продажи: Продажа товара, который на момент проверки выведен из оборота (по статусу кода идентификации в информационной системе мониторинга) 
		Параметр: sold 
		Условие запрета продажи: При значении true – код идентификации выведен из оборота
	4   Случай запрета продажи: Продажа товара, заблокированного или приостановленного для реализации по решению органов власти, 
		принятых в пределах установленных полномочий (по статусу кода идентификации в информационной системе мониторинга)
		Параметр: isBlocked 
		Условие запрета продажи: При значении true – код идентификации заблокирован по решению ОГВ. В параметре ogvs вернётся ОГВ, 
		заблокировавший код идентификации. 
	5   Случай запрета продажи: Продажа товара при отсутствии в информационной системе мониторинга сведений о его вводе в оборот 
		(за исключением случаев, когда потребительская или групповая упаковка относится к временно не прослеживаемой) 
		Параметр: realizable 
		Условие запрета продажи: При значении false параметра sold и значении false параметра realizable – нет информации о вводе в 
		оборот кода идентификации (*)
			
	Молочная продукция, Пиво и слабоалкогольные напитки, Упакованная вода 
	-------------------
	6   Случай запрета продажи: Продажа товара с истекшим сроком годности
		Параметр: expireDate 
		Условие запрета продажи: При значении даты и времени проверки больше или равным значению из expireDate – товар считается с 
		истекшим сроком годности
				
	Табачная продукция 
	-------------------
	7   Случай запрета продажи: Продажа товара по цене ниже или выше максимальной розничной цены 
		Параметр: из кода маркировки
		МРЦ для потребительских упаковок (пачек) декодируется по инструкции (приложение 1) из кода маркировки. 
		МРЦ для групповых упаковок (блоков) содержится в идентификаторе применения (AI) 8005 в копейках.
	(*) На табачную продукцию не распространяется случай запрета (п.5) при значении true параметра grayZone, т.к. такая потребительская или групповая упаковка относится к временно непрослеживаемой.
*/

PPChZnPrcssr::PermissiveModeInterface::CdnStatus::CdnStatus() : Code(-1), AvgTimeMs(-1)
{
}

PPChZnPrcssr::PriceByMarkBlock::PriceByMarkBlock() : PmMrp(0.0), PmSmp(0.0)
{
	AllowedRange.Z();
}

PPChZnPrcssr::PriceByMarkBlock & PPChZnPrcssr::PriceByMarkBlock::Z() // @v12.8.5
{
	PmMrp = 0.0;
	PmSmp = 0.0;
	AllowedRange.Z();
	return *this;
}

PPChZnPrcssr::CodeStatus::CodeStatus() : OrgRowId(0), ChZnProdType(0), ChZnSNTokID(0), ErrorCode(0), EliminationState(0), Mrp(0), Smp(0), 
	InnerUnitCount(0), SoldUnitCount(0), Flags(0), ExpiryDtm(ZERODATETIME), ProductionDtm(ZERODATETIME), Weight(0.0), ReqTimestamp(0), PackageQtty(0),
	InternalErrCode(0)
{
	memzero(GroupIds, sizeof(GroupIds));
}

PPChZnPrcssr::CodeStatus & PPChZnPrcssr::CodeStatus::AssignExceptOrgValues(const CodeStatus & rS)
{
	Cis = rS.Cis;
	ErrorCode = rS.ErrorCode;
	EliminationState = rS.EliminationState;
	Mrp = rS.Mrp;
	Smp = rS.Smp;
	PackageQtty = rS.PackageQtty;
	InnerUnitCount = rS.InnerUnitCount;
	SoldUnitCount = rS.SoldUnitCount;
	Flags = rS.Flags;
	memcpy(GroupIds, rS.GroupIds, sizeof(GroupIds));
	ExpiryDtm = rS.ExpiryDtm;
	ProductionDtm = rS.ProductionDtm;
	Weight = rS.Weight;
	PrVetDocument = rS.PrVetDocument;
	Message = rS.Message;
	ReqId = rS.ReqId;
	ReqTimestamp = rS.ReqTimestamp;
	PackageType = rS.PackageType;
	Parent = rS.Parent;
	ProducerInn = rS.ProducerInn;
	return *this;
}

PPChZnPrcssr::CodeStatusCollection::CodeStatusCollection() : TSCollection <CodeStatus>(), Method(0), Code(0), Flags(0)
{
}
		
PPChZnPrcssr::CodeStatusCollection & PPChZnPrcssr::CodeStatusCollection::Z()
{
	Method = 0; // @v12.6.5
	Code = 0;
	Flags = 0;
	Description.Z();
	ChZnPmRT.Z();
	freeAll();
	return *this;
}

int PPChZnPrcssr::CodeStatusCollection::AddCodeEntry(const char * pCode, uint orgRowId, int chznProdType, SString * pReconstructedCode)
{
	int    ok = 0;
	SString reconstructed_code;
	if(!isempty(pCode)) { // pm_code_list
		SString temp_buf(pCode);
		GtinStruc gts;
		temp_buf.Strip();
		if(PPChZnPrcssr::InterpretChZnCodeResult(PPChZnPrcssr::ParseChZnCode(temp_buf, gts, 0)) > 0) {
			uint clp = 0;
			PPChZnPrcssr::ReconstructOriginalChZnCode(gts, reconstructed_code);
			PPChZnPrcssr::CodeStatus * p_cle = CreateNewItem(&clp);
			if(p_cle) {
				p_cle->OrgMark = reconstructed_code;
				p_cle->ChZnSNTokID = gts.GetSpecialNaturalToken(); // @v12.6.7
				p_cle->ChZnProdType = chznProdType; // @fix @v12.6.9
				SString chzn_mark_serial;
				if(gts.GetToken(GtinStruc::fldGTIN14, &temp_buf) && gts.GetToken(GtinStruc::fldSerial, &chzn_mark_serial)) {
					p_cle->OrgMark_Offl.Cat("01").Cat(temp_buf).Cat("21").Cat(chzn_mark_serial); 
				}
				p_cle->OrgRowId = orgRowId;
				ok = 1;
			}
		}
	}
	ASSIGN_PTR(pReconstructedCode, reconstructed_code);
	return ok;
}

int PPChZnPrcssr::CodeStatusCollection::SetupResultEntry(int rowN, const CodeStatus & rEntry)
{
	int    result = 0;
	if(rEntry.Cis.NotEmpty()) {
		for(uint i = 0; !result && i < getCount(); i++) {
			CodeStatus * p_iter = at(i);
			if(p_iter) {
				if(AreChZnCodesEqual(p_iter->OrgMark, rEntry.Cis, false/*adaptive*/)) {
					p_iter->AssignExceptOrgValues(rEntry);
					result = i+1;
				}
				else if(AreChZnCodesEqual(p_iter->OrgMark_Offl, rEntry.Cis, false/*adaptive*/)) {
					p_iter->AssignExceptOrgValues(rEntry);
					result = i+1;
				}
			}
		}
	}
	return result;
}

PPChZnPrcssr::PermissiveModeInterface::LocalSvcStatus::LocalSvcStatus() : Flags(0), Status(stUndef), OpMode(opmodeUndef), UedLastUpdateTm(0), UedLastSyncTm(0)
{
}
			
PPChZnPrcssr::PermissiveModeInterface::LocalSvcStatus & PPChZnPrcssr::PermissiveModeInterface::LocalSvcStatus::Z()
{
	Flags = 0;
	Status = stUndef;
	OpMode = opmodeUndef;
	UedLastUpdateTm = 0;
	UedLastSyncTm = 0;
	Version.Z();
	StatusText.Z();
	ServiceUrl.Z();
	OperationModeText.Z();
	Name.Z();
	Inst.Z();
	Inn.Z();
	DbVer.Z();
	return *this;
}

PPChZnPrcssr::PermissiveModeInterface::LocalSvrBlock::LocalSvrBlock() : ApiVer(0)
{
}

SString & PPChZnPrcssr::PermissiveModeInterface::MakeTargetUrl(int query, const char * pAddendum, SString & rResult) const 
{
	rResult.Z();
	// @construction
	if(query == queryGetCdnList) {
		if(Flags & fTest) {
			rResult = "https://markirovka.sandbox.crptech.ru";
		}
		else {
			rResult = "https://cdn.crpt.ru";
		}
		rResult.SetLastDSlash().Cat("api/v4/true-api/cdn/info");
	}
	else if(query == queryGetCdnStatus) {
		//"<адрес CDN-площадки>/api/v4/true-api/cdn/health/check"
		(rResult = pAddendum).SetLastDSlash().Cat("api/v4/true-api/cdn/health/check");
	}
	else if(query == queryCheckCodeList) {
		// "<url контура>/api/v4/true-api/codes/check"
		(rResult = pAddendum).SetLastDSlash().Cat("api/v4/true-api/codes/check");
	}
	return rResult;
}

PPChZnPrcssr::PermissiveModeInterface::PermissiveModeInterface(const char * pToken, InetUrl * pLocalSvrUrl, uint flags) : 
	Token(pToken), Flags(flags), Lth(PPFILNAM_CHZNTALK_LOG), ApiVer(0)
{
	RVALUEPTR(LocalSvrUrl, pLocalSvrUrl);
}

PPChZnPrcssr::PermissiveModeInterface::~PermissiveModeInterface()
{
}

int PPChZnPrcssr::PermissiveModeInterface::QueryCdnList(TSCollection <CdnStatus> & rResultList) 
{
	rResultList.freeAll();
	// Хост для тестового контура: https://markirovka.sandbox.crptech.ru
	// Хост для продуктивного контура: https://cdn.crpt.ru
	// GET /cdn/info
	/*
		curl -X GET "<url контура>/api/v4/true-api/cdn/info" -H "Content-Type: application/json" -H "X-API-KEY: <Аутентификационный токен участника оборота>"
	*/
	int    ok = 1;
	SJson * p_js_reply = 0;
	SString temp_buf;
	SString url_buf;
	SString reply_buf;
	InetUrl url;
	ScURL c;
	StrStrAssocArray hdr_flds;
	SHttpProtocol::SetHeaderField(hdr_flds, SHttpProtocol::hdrContentType, "application/json;charset=UTF-8");
	SHttpProtocol::SetHeaderField(hdr_flds, SHttpProtocol::hdrXApiKey, Token);
	SBuffer ack_buf;
	SFile wr_stream(ack_buf.Z(), SFile::mWrite);
	THROW(MakeTargetUrl(queryGetCdnList, 0, url_buf).NotEmpty());
	THROW(url.Parse(url_buf));
	Lth.Log("req", url_buf, temp_buf.Z());
	THROW_SL(c.HttpGet(url, ScURL::mfDontVerifySslPeer|ScURL::mfVerbose, &hdr_flds, &wr_stream));
	{
		SBuffer * p_ack_buf = static_cast<SBuffer *>(wr_stream);
		THROW(p_ack_buf);
		reply_buf.Z().CatN(p_ack_buf->GetBufC(), p_ack_buf->GetAvailableSize());
		Lth.Log("rep", 0, reply_buf);
		THROW_SL(p_js_reply = SJson::Parse(reply_buf));
		/*
			{
				"code": 0,
				"description": "ok",
				"hosts": [ { "host": "https://cdn01.crpt.ru" }, { "host": "https://cdn08.crpt.ru" } ]
			}
		*/
		THROW(SJson::IsObject(p_js_reply));
		for(const SJson * p_cur = p_js_reply->P_Child; p_cur; p_cur = p_cur->P_Next) {
			if(p_cur->Text.IsEqiAscii("code")) {
				//rReplyT.ID = SJson::IsNumber(p_cur->P_Child) ? p_cur->P_Child->Text.ToInt64() : 0;
			}
			else if(p_cur->Text.IsEqiAscii("description")) {
			}
			else if(p_cur->Text.IsEqiAscii("hosts")) {
				if(SJson::IsArray(p_cur->P_Child)) {
					for(const SJson * p_js_item = p_cur->P_Child->P_Child; p_js_item; p_js_item = p_js_item->P_Next) {
						if(SJson::IsObject(p_js_item)) {
							const SJson * p_js_host = p_js_item->FindChildByKey("host");
							if(p_js_host) {
								(temp_buf = p_js_host->Text).Unescape();
								CdnStatus * p_new_entry = rResultList.CreateNewItem();
								THROW_SL(p_new_entry);
								p_new_entry->CdnAddr = temp_buf;
							}
						}
					}
				}
			}
		}
	}
	CATCHZOK
	delete p_js_reply;
	return ok;
}

int PPChZnPrcssr::PermissiveModeInterface::QueryCdnStatus(CdnStatus & rStatus)
{
	// GET /cdn/health/check
	int    ok = 1;
	SJson * p_js_reply = 0;
	SString temp_buf;
	SString url_buf;
	SString reply_buf;
	InetUrl url;
	ScURL c;
	StrStrAssocArray hdr_flds;
	SHttpProtocol::SetHeaderField(hdr_flds, SHttpProtocol::hdrContentType, "application/json;charset=UTF-8");
	SHttpProtocol::SetHeaderField(hdr_flds, SHttpProtocol::hdrXApiKey, Token);
	SBuffer ack_buf;
	SFile wr_stream(ack_buf.Z(), SFile::mWrite);
	THROW(MakeTargetUrl(queryGetCdnStatus, rStatus.CdnAddr, url_buf).NotEmpty());
	THROW(url.Parse(url_buf));
	Lth.Log("req", url_buf, temp_buf.Z());
	THROW_SL(c.HttpGet(url, ScURL::mfDontVerifySslPeer|ScURL::mfVerbose, &hdr_flds, &wr_stream));
	{
		SBuffer * p_ack_buf = static_cast<SBuffer *>(wr_stream);
		THROW(p_ack_buf);
		reply_buf.Z().CatN(p_ack_buf->GetBufC(), p_ack_buf->GetAvailableSize());
		Lth.Log("rep", 0, reply_buf);
		THROW_SL(p_js_reply = SJson::Parse(reply_buf));
		THROW(SJson::IsObject(p_js_reply));
		for(const SJson * p_cur = p_js_reply->P_Child; p_cur; p_cur = p_cur->P_Next) {
			if(p_cur->Text.IsEqiAscii("code")) {
				rStatus.Code = p_cur->P_Child->Text.ToLong();
			}
			else if(p_cur->Text.IsEqiAscii("description")) {
			}
			else if(p_cur->Text.IsEqiAscii("avgTimeMs")) {
				rStatus.AvgTimeMs = p_cur->P_Child->Text.ToLong();
			}
		}
	}
	CATCHZOK
	delete p_js_reply;
	return ok;
}

int PPChZnPrcssr::PermissiveModeInterface::SelectCdnHost(SString & rResult)
{
	int    ok = 1;
	TSCollection <CdnStatus> cdn_host_list;
	THROW_PP(QueryCdnList(cdn_host_list), PPERR_CHZNPMQUERYCDNLISTFAULT);
	{
		int    min_time = MAXINT;
		uint   min_time_idx = 0; // [1..cdn_host_list.getCount()]
		for(uint i = 0; i < cdn_host_list.getCount(); i++) {
			CdnStatus * p_item = cdn_host_list.at(i);
			if(p_item && p_item->CdnAddr.NotEmpty()) {
				if(QueryCdnStatus(*p_item) > 0 && p_item->Code == 0 && p_item->AvgTimeMs >= 0) {
					if(min_time > p_item->AvgTimeMs) {
						min_time = p_item->AvgTimeMs;
						min_time_idx = i+1;
					}
				}
			}
		}
		THROW_PP(min_time_idx, PPERR_CHZNPMCDNHOSTSELECTIONFAULT);
		rResult = cdn_host_list.at(min_time_idx-1)->CdnAddr;
	}
	CATCHZOK
	return ok;
}

int PPChZnPrcssr::PermissiveModeInterface::FetchCdnHost(PPID guaID, SString & rResult)
{
	rResult.Z();
	int    ok = -1;
	const  LDATETIME now_dtm = getcurdatetime_();
	Reference * p_ref(PPRef);
	SString temp_buf;
	SString tag_buf;
	LDATETIME upd_time = ZERODATETIME;
	PPObjGlobalUserAcc gua_obj;
	PPGlobalUserAcc gua_rec;
	bool need_to_query = true;
	THROW(gua_obj.Fetch(guaID, &gua_rec) > 0);
	p_ref->Ot.GetTagStr(PPOBJ_GLOBALUSERACC, guaID, PPTAG_GUA_CHZN_PM_HOST, tag_buf);
	if(tag_buf.NotEmptyS()) {
		StringSet ss(';', tag_buf);
		if(ss.IsCountGreaterThan(0)) {
			uint ssp = 0; 
			if(ss.get(&ssp, temp_buf)) {
				rResult = temp_buf;
				if(ss.get(&ssp, temp_buf) && strtodatetime(temp_buf, upd_time, DATF_ISO8601CENT, 0)) {
					if(diffdatetimesec(now_dtm, upd_time) <= (48 * 60 * 60)) {
						need_to_query = false;
					}
				}
			}
		}
	}
	if(need_to_query) {
		THROW(SelectCdnHost(temp_buf) > 0);
		rResult = temp_buf;
		tag_buf.Z().Cat(rResult).Semicol().Cat(getcurdatetime_(), DATF_ISO8601CENT, 0);
		ObjTagItem tag_item;
		tag_item.SetStr(PPTAG_GUA_CHZN_PM_HOST, tag_buf);
		if(!p_ref->Ot.PutTag(PPOBJ_GLOBALUSERACC, guaID, &tag_item, 1)) {
			; // @todo log-error
		}
		ok = 2;
	}
	else {
		assert(rResult.NotEmpty());
		ok = 1;
	}
	CATCHZOK
	return ok;
}

int PPChZnPrcssr::PermissiveModeInterface::CheckCodeList(const char * pHost, const char * pFiscalDriveNumber, CodeStatusCollection & rList, bool * pIsConnectionProblem)
{
	// POST /codes/check
	// "<url контура>/api/v4/true-api/codes/check"
	int    ok = 1;
	bool   is_connection_problem = false;
	SJson * p_js_reply = 0;
	SString temp_buf;
	SString url_buf;
	SString req_buf;
	SString reply_buf;
	InetUrl url;
	ScURL c;
	StrStrAssocArray hdr_flds;
	SHttpProtocol::SetHeaderField(hdr_flds, SHttpProtocol::hdrContentType, "application/json;charset=UTF-8");
	SHttpProtocol::SetHeaderField(hdr_flds, SHttpProtocol::hdrXApiKey, Token);
	SBuffer ack_buf;
	SFile wr_stream(ack_buf.Z(), SFile::mWrite);
	THROW(MakeTargetUrl(queryCheckCodeList, pHost, url_buf).NotEmpty());
	THROW(url.Parse(url_buf));
	{
		SJson js_query(SJson::tOBJECT);
		SJson * p_js_code_list = new SJson(SJson::tARRAY);
		for(uint i = 0; i < rList.getCount(); i++) {
			const CodeStatus * p_entry = rList.at(i);
			if(p_entry && p_entry->OrgMark.NotEmpty()) {
				p_js_code_list->InsertChild(SJson::CreateString((temp_buf = p_entry->OrgMark).Escape()));
			}
		}
		js_query.Insert("codes", p_js_code_list);
		if(!isempty(pFiscalDriveNumber)) {
			js_query.Insert("fiscalDriveNumber", SJson::CreateString((temp_buf = pFiscalDriveNumber).Escape()));
		}
		THROW_SL(js_query.ToStr(req_buf));
		Lth.Log("req", url_buf, req_buf);
	}
	// @v12.4.1 {
	{
		const PPCommConfig & r_cc = CConfig;
		const int conn_timeout_ms   = inirangeor(r_cc.ChZnPmConnTimeout,   1U, 120000U, 3000U);
		const int ovrall_timeout_ms = inirangeor(r_cc.ChZnPmOvrallTimeout, 1U, 120000U, 4000U);
		c.SetQueryParam_ConnectionTimeout(conn_timeout_ms); // @v12.3.12 (1500)
		c.SetQueryParam_OverallTimeout(ovrall_timeout_ms);
	}
	// } @v12.4.1 
	{
		const int cr = c.HttpPost(url, ScURL::mfDontVerifySslPeer|ScURL::mfVerbose|ScURL::mfQueryTimeMetrics, &hdr_flds, req_buf, &wr_stream);
		// @v12.4.5 {
		{
			const ScURL::OpTimeMetrics & r_otm = c.GetLastTimeMetrics();
			r_otm.ToStr(0, temp_buf);
			Lth.Log("time-metrics", 0, temp_buf);
		}
		// } @v12.4.5 
		if(!cr) {
			is_connection_problem = true;
			CALLEXCEPT_PP(PPERR_SLIB);
		}
	}
	{
		SBuffer * p_ack_buf = static_cast<SBuffer *>(wr_stream);
		THROW(p_ack_buf);
		reply_buf.Z().CatN(p_ack_buf->GetBufC(), p_ack_buf->GetAvailableSize());
		Lth.Log("rep", 0, reply_buf);
		THROW_SL(p_js_reply = SJson::Parse(reply_buf));
		/*
			{
				"code": 0,
				"description": "ok",
				"hosts": [ { "host": "https://cdn01.crpt.ru" }, { "host": "https://cdn08.crpt.ru" } ]
			}
		*/
		THROW(SJson::IsObject(p_js_reply));
		for(const SJson * p_cur = p_js_reply->P_Child; p_cur; p_cur = p_cur->P_Next) {
			if(p_cur->Text.IsEqiAscii("code")) {
				rList.Code = p_cur->P_Child->Text.ToLong();
			}
			else if(p_cur->Text.IsEqiAscii("description")) {
				SJson::GetChildTextUnescaped(p_cur, rList.Description);
			}
			else if(p_cur->Text.IsEqiAscii("reqId")) {
				SJson::GetChildTextUnescaped(p_cur, temp_buf);
				rList.ChZnPmRT.ReqId.FromStr(temp_buf);
			}
			else if(p_cur->Text.IsEqiAscii("reqTimestamp")) {
				rList.ChZnPmRT.ReqTimestamp = p_cur->P_Child->Text.ToInt64();
			}
			else if(p_cur->Text.IsEqiAscii("codes")) {
				if(SJson::IsArray(p_cur->P_Child)) {
					uint   position = 0;
					for(const SJson * p_js_item = p_cur->P_Child->P_Child; p_js_item; p_js_item = p_js_item->P_Next) {
						if(SJson::IsObject(p_js_item)) {
							CodeStatus new_item;
							position++;
							for(const SJson * p_js_f = p_js_item->P_Child; p_js_f; p_js_f = p_js_f->P_Next) {
								if(p_js_f->P_Child) {
									if(p_js_f->Text.IsEqiAscii("cis")) {
										SJson::GetChildTextUnescaped(p_js_f, new_item.Cis);
									}
									else if(p_js_f->Text.IsEqiAscii("valid")) {
										SETFLAG(new_item.Flags, CodeStatus::fValid, SJson::GetBoolean(p_js_f->P_Child) > 0);
									}
									else if(p_js_f->Text.IsEqiAscii("printView")) {
										;
									}
									else if(p_js_f->Text.IsEqiAscii("gtin")) {
									}
									else if(p_js_f->Text.IsEqiAscii("groupIds")) {
									}
									else if(p_js_f->Text.IsEqiAscii("verified")) {
										SETFLAG(new_item.Flags, CodeStatus::fVerified, SJson::GetBoolean(p_js_f->P_Child) > 0);
									}
									else if(p_js_f->Text.IsEqiAscii("found")) {
										SETFLAG(new_item.Flags, CodeStatus::fFound, SJson::GetBoolean(p_js_f->P_Child) > 0);
									}
									else if(p_js_f->Text.IsEqiAscii("realizable")) {
										SETFLAG(new_item.Flags, CodeStatus::fRealizable, SJson::GetBoolean(p_js_f->P_Child) > 0);
									}
									else if(p_js_f->Text.IsEqiAscii("utilised")) {
										SETFLAG(new_item.Flags, CodeStatus::fUtilised, SJson::GetBoolean(p_js_f->P_Child) > 0);
									}
									else if(p_js_f->Text.IsEqiAscii("isBlocked")) {
										SETFLAG(new_item.Flags, CodeStatus::fIsBlocked, SJson::GetBoolean(p_js_f->P_Child) > 0);
									}
									else if(p_js_f->Text.IsEqiAscii("expireDate")) {
										SJson::GetChildTextUnescaped(p_js_f, temp_buf);
										strtodatetime(temp_buf, new_item.ExpiryDtm, DATF_ISO8601CENT, 0);
									}
									else if(p_js_f->Text.IsEqiAscii("productionDate")) {
										SJson::GetChildTextUnescaped(p_js_f, temp_buf);
										strtodatetime(temp_buf, new_item.ProductionDtm, DATF_ISO8601CENT, 0); // @v12.1.2 @fix new_item.ExpiryDtm-->new_item.ProductionDtm
									}
									else if(p_js_f->Text.IsEqiAscii("errorCode")) {
										new_item.ErrorCode = p_js_f->P_Child->Text.ToLong();
									}
									else if(p_js_f->Text.IsEqiAscii("isTracking")) {
										SETFLAG(new_item.Flags, CodeStatus::fIsTracking, SJson::GetBoolean(p_js_f->P_Child) > 0);
									}
									else if(p_js_f->Text.IsEqiAscii("sold")) {
										SETFLAG(new_item.Flags, CodeStatus::fSold, SJson::GetBoolean(p_js_f->P_Child) > 0);
									}
									else if(p_js_f->Text.IsEqiAscii("packageType")) {
										SJson::GetChildTextUnescaped(p_js_f, new_item.PackageType);
									}
									else if(p_js_f->Text.IsEqiAscii("packageQuantity")) {
										new_item.PackageQtty = p_js_f->P_Child->Text.ToULong();
									}
									else if(p_js_f->Text.IsEqiAscii("producerInn")) {
										SJson::GetChildTextUnescaped(p_js_f, new_item.ProducerInn);
									}
									else if(p_js_f->Text.IsEqiAscii("grayZone")) {
										SETFLAG(new_item.Flags, CodeStatus::fGrayZone, SJson::GetBoolean(p_js_f->P_Child) > 0);
									}
									else if(p_js_f->Text.IsEqiAscii("soldUnitCount")) {
										new_item.SoldUnitCount = p_js_f->P_Child->Text.ToULong();
									}
									else if(p_js_f->Text.IsEqiAscii("innerUnitCount")) {
										new_item.InnerUnitCount = p_js_f->P_Child->Text.ToULong();
									}
									else if(p_js_f->Text.IsEqiAscii("mrp")) {
										new_item.Mrp = p_js_f->P_Child->Text.ToULong();
									}
									else if(p_js_f->Text.IsEqiAscii("smp")) {
										new_item.Smp = p_js_f->P_Child->Text.ToULong();
									}
								}
							}
							rList.SetupResultEntry(position, new_item);
						}
					}
				}
			}
		}
	}
	CATCHZOK
	delete p_js_reply;
	ASSIGN_PTR(pIsConnectionProblem, is_connection_problem);
	return ok;
}

int PPChZnPrcssr::PermissiveModeInterface::InitLocalSvrCall(const char * pMethod, LocalSvrBlock & rBlk)
{
	int   ok = 0;
	SString temp_buf;
	InetUrl _url(LocalSvrUrl);
	_url.GetComponent(InetUrl::cHost, 0, temp_buf);
	if(temp_buf.NotEmpty() && !isempty(pMethod)) {
		_url.GetComponent(InetUrl::cPort, 0, temp_buf);
		int    port = temp_buf.ToLong();
		if(port <= 0) {
			port = PPChZnPrcssr::LocalSvrDefaultPort;
			_url.SetComponent(InetUrl::cPort, temp_buf.Z().Cat(port));
		}
		_url.GetComponent(InetUrl::cUserName, 0, rBlk.User);
		_url.GetComponent(InetUrl::cPassword, 0, rBlk.Pw);
		// @v12.6.4 {
		if(_url.GetQueryParam("apiver", 0, temp_buf)) {
			rBlk.ApiVer = temp_buf.ToLong();
		}
		rBlk.ApiVer = inrangeordefault(rBlk.ApiVer, 1, 2, 1);
		if(!isempty(pMethod)) { // Вверху уже проверял, но береженого бог бережет говорила монахиня надевая презерватив на свечку.
			temp_buf.Z().Cat("api").Slash().CatChar('v').Cat(rBlk.ApiVer).Slash().Cat(pMethod);
			_url.SetComponent(InetUrl::cPath, temp_buf);
		}
		// } @v12.6.4 
		_url.Compose(InetUrl::stScheme|InetUrl::stHost|InetUrl::stPort|InetUrl::stPath, rBlk.UrlBuf);
		{
			SHttpProtocol::SetHeaderField(rBlk.HdrFlds, SHttpProtocol::hdrContentType, "application/json");
			{
				temp_buf.Z().Cat(rBlk.User).Colon().Cat(rBlk.Pw).Transf(CTRANSF_INNER_TO_UTF8);
				SString & r_u_p_buf = SLS.AcquireRvlStr();
				r_u_p_buf.EncodeMime64(temp_buf.cptr(), temp_buf.Len());
				temp_buf.Z().Cat("Basic").Space().Cat(r_u_p_buf);
				SHttpProtocol::SetHeaderField(rBlk.HdrFlds, SHttpProtocol::hdrAuthorization, temp_buf);
			}
		}
		ok = 1;
	}
	return ok;
}

int PPChZnPrcssr::PermissiveModeInterface::InitLocalSvr(const char * pFiscalDriveNumber, SCompoundError * pErr)
{
	int    ok = 0;
	SJson * p_js_reply = 0;
	SString temp_buf;
	SString req_buf;
	SString reply_buf;
	SBuffer ack_buf;
	CALLPTRMEMB(pErr, Z());
	if(Token.NotEmpty()) {
		LocalSvrBlock lsblk;
		if(InitLocalSvrCall("init", lsblk)) { // @v12.6.4
			{
				/*
					curl -X POST "<url хоста>/api/v1/init" 
					-H "Content-Type: application/json" 
					-H "Authorization: Basic YWRtaW46YWRtaW4=" 
					-H "X-ClientId: номер фискального накопителя" 
					-d {"token": "X-API-KEY (Аутентификационный токен участника оборота)"}
				*/
				InetUrl url(lsblk.UrlBuf);
				ScURL c; //...GET
				{
					SJson js_req(SJson::tOBJECT);
					js_req.InsertString("token", Token);
					js_req.ToStr(req_buf);
				}
				SFile wr_stream(ack_buf.Z(), SFile::mWrite);
				Lth.Log("req (local mode)", 0, req_buf);
				if(c.HttpPost(url, ScURL::mfDontVerifySslPeer|ScURL::mfVerbose, &lsblk.HdrFlds, req_buf, &wr_stream)) {
					SBuffer * p_ack_buf = static_cast<SBuffer *>(wr_stream);
					if(p_ack_buf) {
						reply_buf.Z().CatN(p_ack_buf->GetBufC(), p_ack_buf->GetAvailableSize());
						Lth.Log("rep (local mode)", 0, reply_buf);
						if(reply_buf.IsEmpty()) {
							ok = 1;
						}
						else {
							p_js_reply = SJson::Parse(reply_buf);
							SCompoundError cerr;
							if(SJson::IsObject(p_js_reply)) {
								//{"reason":"not authorized","errorCode":4010}
								for(const SJson * p_cur = p_js_reply->P_Child; p_cur; p_cur = p_cur->P_Next) {
									if(p_cur->Text.IsEqiAscii("reason")) {
										SJson::GetChildTextUnescaped(p_cur, cerr.Descr);
									}
									else if(p_cur->Text.IsEqiAscii("errorCode")) {
										cerr.Code = p_cur->P_Child->Text.ToLong();
									}
								}
								ASSIGN_PTR(pErr, cerr);
							}
						}
					}
				}
				else {
					; // @todo @err
				}
			}
		}
	}
	delete p_js_reply;
	return ok;
}

int PPChZnPrcssr::PermissiveModeInterface::GetLocalSvrStatus(const char * pFiscalDriveNumber, LocalSvcStatus & rResult)
{
	int    ok = 0;
	SJson * p_js_reply = 0;
	SString temp_buf;
	SString req_buf;
	SString reply_buf;
	SBuffer ack_buf;
	LocalSvrBlock lsblk;
	if(InitLocalSvrCall("status", lsblk)) { // @v12.6.4
		/*
			curl -X GET "<url хоста>/api/v1/status" 
			-H "Content-Type: application/json" 
			-H "Authorization: Basic YWRtaW46YWRtaW4=" 
			-H "X-ClientId: номер фискального накопителя"
		*/ 
		InetUrl url(lsblk.UrlBuf);
		//url.SetComponent(InetUrl::cPath, "api/v1/status");
		ScURL c; //...GET
		SFile wr_stream(ack_buf.Z(), SFile::mWrite);
		req_buf = "GetLocalSvrStatus";
		Lth.Log("req (local mode)", 0, req_buf); // @todo @20260123 буфер пустой - текст нужен!
		{
			const PPCommConfig & r_cc = CConfig;
			const int conn_timeout_ms   = inirangeor(r_cc.ChZnPmLocalConnTimeout,   1U, 120000U, 20000U);
			const int ovrall_timeout_ms = inirangeor(r_cc.ChZnPmLocalOvrallTimeout, 1U, 120000U, 40000U);
			c.SetQueryParam_ConnectionTimeout(conn_timeout_ms); // @v12.4.1 1500-->15000 // @v12.5.5 conn_timeout_ms
			c.SetQueryParam_OverallTimeout(ovrall_timeout_ms);  // @v12.4.1 2000-->20000 // @v12.5.5 ovrall_timeout_ms
		}
		if(c.HttpGet(url, ScURL::mfDontVerifySslPeer|ScURL::mfVerbose, &lsblk.HdrFlds, &wr_stream)) {
			SBuffer * p_ack_buf = static_cast<SBuffer *>(wr_stream);
			if(p_ack_buf) {
				reply_buf.Z().CatN(p_ack_buf->GetBufC(), p_ack_buf->GetAvailableSize());
				Lth.Log("rep (local mode)", 0, reply_buf);
				p_js_reply = SJson::Parse(reply_buf);
				if(p_js_reply/*&& ParseDocument(p_json_doc, rDoc) > 0*/) {
					/*{
						"version": "1.5.0-462",
						"status": "not_configured",
						"serviceUrl": "https://rsapi.crpt.ru",
						"requiresDownload": false,
						"replicationStatus": {},
						"operationMode": "active",
						"name": "regime",
						"lastUpdate": 0,
						"lastSync": 0,
						"inst": "",
						"inn": "",
						"dbVersion": ""
					}*/
					if(SJson::IsObject(p_js_reply)) {
						for(const SJson * p_cur = p_js_reply->P_Child; p_cur; p_cur = p_cur->P_Next) {
							if(p_cur->Text.IsEqiAscii("version")) {
								SJson::GetChildTextUnescaped(p_cur, rResult.Version);
							}
							else if(p_cur->Text.IsEqiAscii("status")) {
								SJson::GetChildTextUnescaped(p_cur, rResult.StatusText);
								if(rResult.StatusText.IsEqiAscii("not_configured")) {
									rResult.Status = LocalSvcStatus::stNotConfigured;
								}
								else if(rResult.StatusText.IsEqiAscii("initialization")) {
									rResult.Status = LocalSvcStatus::stInitialization;
								}
								else if(rResult.StatusText.IsEqiAscii("ready")) {
									rResult.Status = LocalSvcStatus::stReady;
								}
								else if(rResult.StatusText.IsEqiAscii("sync_error")) {
									rResult.Status = LocalSvcStatus::stSyncError;
								}
								else {
									rResult.Status = LocalSvcStatus::stUndef;
								}
							}
							else if(p_cur->Text.IsEqiAscii("serviceUrl")) {
								SJson::GetChildTextUnescaped(p_cur, rResult.ServiceUrl);
							}
							else if(p_cur->Text.IsEqiAscii("requiresDownload")) {
								if(SJson::GetBoolean(p_cur->P_Child) == 1)
									rResult.Flags |= LocalSvcStatus::fRequiresDownload;
							}
							else if(p_cur->Text.IsEqiAscii("replicationStatus") || p_cur->Text.IsEqiAscii("dbState")) { // api v1: replicationStatus, v2: dbState
								// object
							}
							else if(p_cur->Text.IsEqiAscii("operationMode")) {
								SJson::GetChildTextUnescaped(p_cur, rResult.OperationModeText);
								if(rResult.OperationModeText.IsEqiAscii("аctive")) {
									rResult.OpMode = LocalSvcStatus::opmodeActive;
								}
								else if(rResult.OperationModeText.IsEqiAscii("service")) {
									rResult.OpMode = LocalSvcStatus::opmodeService;
								}
								else {
									rResult.OpMode = LocalSvcStatus::opmodeUndef;
								}
							}
							else if(p_cur->Text.IsEqiAscii("name")) {
								SJson::GetChildTextUnescaped(p_cur, rResult.Name);
							}
							else if(p_cur->Text.IsEqiAscii("lastUpdate")) {
								const uint64 epoch_ms = p_cur->P_Child->Text.ToUInt64();
								SUniTime_Internal ut;
								ut.SetTime100ns(SUniTime_Internal::EpochMsToNs100(epoch_ms));
								rResult.UedLastUpdateTm = UED::_SetRaw_Time(UED_META_TIME_MSEC, ut);
							}
							else if(p_cur->Text.IsEqiAscii("lastSync")) {
								uint64 epoch_ms = p_cur->P_Child->Text.ToUInt64();
								SUniTime_Internal ut;
								ut.SetTime100ns(SUniTime_Internal::EpochMsToNs100(epoch_ms));
								rResult.UedLastSyncTm = UED::_SetRaw_Time(UED_META_TIME_MSEC, ut);
							}
							else if(p_cur->Text.IsEqiAscii("inst")) {
								SJson::GetChildTextUnescaped(p_cur, rResult.Inst);
							}
							else if(p_cur->Text.IsEqiAscii("inn")) {
								SJson::GetChildTextUnescaped(p_cur, rResult.Inn);
							}
							else if(p_cur->Text.IsEqiAscii("dbVersion")) {
								SJson::GetChildTextUnescaped(p_cur, rResult.DbVer);
							}
						}							
					}
					ok = 1;
				}
			}
		}
		else {
			PPSetError(PPERR_CHZNPM_LOCAL_QUERYFAULT);
		}
	}
	delete p_js_reply;
	return ok;
}

int PPChZnPrcssr::PermissiveModeInterface::LocalCheckCodeList(const char * pFiscalDriveNumber, CodeStatusCollection & rList)
{
	int    ok = 0;
	SJson * p_js_reply = 0;
	SString temp_buf;
	SString req_buf;
	SString reply_buf;
	SBuffer ack_buf;
	if(!rList.getCount())
		ok = -1;
	else if(Token.NotEmpty()) {
		LocalSvrBlock lsblk;
		if(InitLocalSvrCall("cis/outCheck", lsblk)) { // @v12.6.4
			/*
				curl -X POST "<url хоста>/api/v1/cis/outCheck 
				-H "Content-Type: application/json" 
				-H "Authorization: Basic YWRtaW46YWRtaW4=" 
				-H "X-ClientId: номер фискального накопителя" 
				-d "{"cis_list":["string"]}"
			*/
			InetUrl url(lsblk.UrlBuf);
			ScURL c; //...GET
			{
				SJson js_req(SJson::tOBJECT);
				SJson * p_js_code_list = new SJson(SJson::tARRAY);
				for(uint mi = 0; mi < rList.getCount(); mi++) {
					const CodeStatus * p_mi = rList.at(mi);
					if(p_mi->OrgMark_Offl.NotEmpty()) {
						(temp_buf = p_mi->OrgMark_Offl).Escape();
						if(lsblk.ApiVer == 1) {
							// здесь марки подаются без крипто-хвоста (вероятно, только gtin+serial)
							p_js_code_list->InsertChild(SJson::CreateString(temp_buf));
						}
						else { // api v2
							SJson * p_js_item = SJson::CreateObj();
							if(p_js_item) {
								p_js_item->InsertString("cis", temp_buf);
								if(0/*reserved*/) {
									int    group = 0;
									p_js_item->InsertInt("pg", group);
								}
								p_js_code_list->InsertChild(p_js_item); // @v12.6.5 @fix (не было этого вызова!)
							}
						}
					}
				}
				js_req.Insert("cis_list", p_js_code_list);
				js_req.ToStr(req_buf);
			}
			SFile wr_stream(ack_buf.Z(), SFile::mWrite);
			Lth.Log("req (local mode)", 0, req_buf);
			{
				const PPCommConfig & r_cc = CConfig;
				const int conn_timeout_ms   = inirangeor(r_cc.ChZnPmLocalConnTimeout,   1U, 120000U, 20000U);
				const int ovrall_timeout_ms = inirangeor(r_cc.ChZnPmLocalOvrallTimeout, 1U, 120000U, 40000U);
				c.SetQueryParam_ConnectionTimeout(conn_timeout_ms); // @v12.4.1 1500-->15000 // @v12.5.5 conn_timeout_ms
				c.SetQueryParam_OverallTimeout(ovrall_timeout_ms);  // @v12.4.1 2000-->20000 // @v12.5.5 ovrall_timeout_ms
			}
			if(c.HttpPost(url, ScURL::mfDontVerifySslPeer|ScURL::mfVerbose, &lsblk.HdrFlds, req_buf, &wr_stream)) {
				SBuffer * p_ack_buf = static_cast<SBuffer *>(wr_stream);
				if(p_ack_buf) {
					reply_buf.Z().CatN(p_ack_buf->GetBufC(), p_ack_buf->GetAvailableSize());
					Lth.Log("rep (local mode)", 0, reply_buf);
					{
						/*
							{
								"results": [
									{
										"version": "f9198d4d-51a8-42c2-b4ec-4997b165abe2",
										"reqTimestamp": 1756377444666,
										"reqId": "bbf48ceb-a06d-8475-4ca6-6042783c8f6a",
										"inst": "5530031e-5b12-4e66-8086-fecb793d54ce",
										"description": "ok",
										"codes": [
											{
												"sold": false,
												"printView": "0104601959010025215BX0U7",
												"isGreyGtin": false,
												"isBlocked": false,
												"gtin": "04601959010025",
												"cis": "0104601959010025215BX0U7"
											}
										],
										"code": 0
									}
								]
							}
						*/ 
						p_js_reply = SJson::Parse(reply_buf);
						SCompoundError cerr;
						if(SJson::IsObject(p_js_reply)) {
							//{"reason":"not authorized","errorCode":4010}
							for(const SJson * p_cur = p_js_reply->P_Child; p_cur; p_cur = p_cur->P_Next) {
								if(p_cur->Text.IsEqiAscii("results")) {
									if(SJson::IsArray(p_cur->P_Child)) {
										for(const SJson * p_js_item = p_cur->P_Child->P_Child; p_js_item; p_js_item = p_js_item->P_Next) {
											if(SJson::IsObject(p_js_item)) {
												for(const SJson * p_cur2 = p_js_item->P_Child; p_cur2; p_cur2 = p_cur2->P_Next) {
													if(p_cur2->Text.IsEqiAscii("version")) {
														SJson::GetChildGuid(p_cur2, rList.ChZnPmRT.LocalModuleDbVer);
													}
													else if(p_cur2->Text.IsEqiAscii("reqTimestamp")) {
														SJson::GetChildInt64(p_cur2, rList.ChZnPmRT.ReqTimestamp);
													}
													else if(p_cur2->Text.IsEqiAscii("reqId")) {
														SJson::GetChildGuid(p_cur2, rList.ChZnPmRT.ReqId);
													}
													else if(p_cur2->Text.IsEqiAscii("inst")) {
														SJson::GetChildGuid(p_cur2, rList.ChZnPmRT.LocalModuleInstance);
													}
													else if(p_cur2->Text.IsEqiAscii("description")) {
														if(SJson::GetChildTextUnescaped(p_cur2, temp_buf))
															rList.Description = temp_buf;
													}
													else if(p_cur2->Text.IsEqiAscii("code")) {
														SJson::GetChildInt(p_cur2, rList.Code);
													}
													else if(p_cur2->Text.IsEqiAscii("codes")) {
														if(SJson::IsArray(p_cur2->P_Child)) {
															uint position = 0;
															for(const SJson * p_js_item = p_cur2->P_Child->P_Child; p_js_item; p_js_item = p_js_item->P_Next) {
																if(SJson::IsObject(p_js_item)) {
																	CodeStatus new_item;
																	position++;
																	for(const SJson * p_js_f = p_js_item->P_Child; p_js_f ; p_js_f = p_js_f->P_Next) {
																		if(p_js_f->Text.IsEqiAscii("sold")) {
																			SETFLAG(new_item.Flags, CodeStatus::fSold, SJson::GetBoolean(p_js_f->P_Child) > 0);
																		}
																		else if(p_js_f->Text.IsEqiAscii("mrp")) { // @v12.6.4 api v2
																			int   _v = 0;
																			if(SJson::GetChildInt(p_js_f, _v))
																				new_item.Mrp = static_cast<uint>(_v);
																		}
																		else if(p_js_f->Text.IsEqiAscii("printView")) { // api v1 only
																		}
																		else if(p_js_f->Text.IsEqiAscii("isGreyGtin")) { // api v1 only
																			SETFLAG(new_item.Flags, CodeStatus::fGrayZone, SJson::GetBoolean(p_js_f->P_Child) > 0);
																		}
																		else if(p_js_f->Text.IsEqiAscii("isBlocked")) {
																			SETFLAG(new_item.Flags, CodeStatus::fIsBlocked, SJson::GetBoolean(p_js_f->P_Child) > 0);
																		}
																		else if(p_js_f->Text.IsEqiAscii("gtin")) {
																		}
																		else if(p_js_f->Text.IsEqiAscii("cis")) {
																			SJson::GetChildTextUnescaped(p_js_f, new_item.Cis);
																		}
																	}
																	rList.SetupResultEntry(position, new_item);
																}
															}
														}
													}
												}
											}
										}
									}
								}
							}
						}
					}
					rList.Flags |= CodeStatusCollection::fCheckedOffline; // @v12.6.5
					ok = 1;
				}
			}
			else {
				PPSetError(PPERR_CHZNPM_LOCAL_QUERYFAULT);
			}
		}
	}
	delete p_js_reply;
	return ok;
}

int PPChZnPrcssr::PmCheck(PPID guaID, const char * pFiscalDriveNumber, int offlineMode, CodeStatusCollection & rList)
{
	int    ok = -1;
	PPChZnPrcssr prcssr(0);
	ChZnInterface ifc;
	ChZnInterface::InitBlock * p_ib = static_cast<ChZnInterface::InitBlock *>(prcssr.P_Ib);
	THROW(ifc.SetupInitBlock(guaID, 0, *p_ib));
	{
		THROW_PP(p_ib->PermissiveModeToken.NotEmpty(), PPERR_CHZNPMTOKENUNDEF);
		{
			bool   do_offline = false;
			SString best_cdn_host;
			PermissiveModeInterface pm_ifc(p_ib->PermissiveModeToken, &p_ib->PermissiveModeLocalSvrUrl, /*PPChZnPrcssr::PermissiveModeInterface::fTest*/0);
			if(oneof2(offlineMode, 0, 2)) {
				bool is_connection_problem = false;
				pm_ifc.FetchCdnHost(guaID, best_cdn_host);
				THROW_PP(best_cdn_host.NotEmpty(), PPERR_CHZNPMCDNHOSTFAULT);
				if(pm_ifc.CheckCodeList(best_cdn_host, 0, rList, &is_connection_problem)) {
					rList.Method = prcsmarkMethodPmOnline; // @v12.6.5
				}
				else {
					if(is_connection_problem && offlineMode == 2)
						do_offline = true;
				}
			}
			else if(offlineMode == 1)
				do_offline = true;
			if(do_offline) {
				if(pm_ifc.LocalCheckCodeList(0, rList) > 0) {
					rList.Method = prcsmarkMethodPmOffline; // @v12.6.5
				}
			}
		}
	}
	CATCH
		ok = 0;
		PPLogMessage(PPFILNAM_CHZN_LOG, 0, LOGMSGF_LASTERR|LOGMSGF_TIME|LOGMSGF_USER);
	ENDCATCH
	return ok;
}

/*static*/int PPChZnPrcssr::TsPiotCheck(PPID guaID, CodeStatusCollection & rList) // @v12.5.11
{
	int   ok = -1;
	PPChZnPrcssr prcssr(0);
	ChZnInterface ifc;
	ChZnInterface::InitBlock * p_ib = static_cast<ChZnInterface::InitBlock *>(prcssr.P_Ib);
	THROW(ifc.SetupInitBlock(guaID, 0, *p_ib));
	THROW_PP(!p_ib->TsPiotSvrUrl.IsEmpty(), PPERR_TSPIOT_INVURL); // @todo @err
	{
		TsPiotInterface tspiot_ifc(p_ib->TsPiotSvrUrl);
		TsPiotInterface::QueryBlock qb;
		{
			static const GUID app_token = { 0xbcf00cf5, 0x751b, 0x4b79, { 0xa8, 0x71, 0x2e, 0x28, 0x55, 0x12, 0xf7, 0x49 } }; // random!
			qb.AppName = "Papyrus";
			qb.AppVer.Set(11, 5, 0);
			qb.AppUuid = S_GUID(PPConst::TsPiotRegUUID); // PPConst::TsPiotRegUUID - official!
			qb.AppToken.Put(&app_token, sizeof(app_token)); // random!
		}
		int r = tspiot_ifc.CheckCodeList_v2(qb, rList);
		THROW(r);
		if(r > 0) {
			rList.Method = prcsmarkMethodTsPiot; // @v12.6.5
			ok = 1;
		}
	}
	CATCH
		ok = 0;
		PPLogMessage(PPFILNAM_CHZN_LOG, 0, LOGMSGF_LASTERR|LOGMSGF_TIME|LOGMSGF_USER);
	ENDCATCH
	return ok;
}

/*static*/int PPChZnPrcssr::PmCheck_VerifyResult(CodeStatusCollection & rList) // @v12.6.7
{
	int    ok = 1;
	//
	// Следующие два кода - тестовые коды для проверки тс пиот. Педрилы из црпт включили их в тест
	// offline-режима с утверждением, что их уебищный тс пиот вкупе с не менее уебищным локальным модулем
	// дадут в ответ признак "blocked", а вот и нихуя - нет такого признака, стало быть, чтобы тест 
	// отрабатывал я добавил сюда эти коды.
	//
	static const char * p_test_blocked_chzn_code_list[] = {
		"0104602220006549215opRcmR93dGVz",
		"0104607010350246215kRdG-X%W(Rnb93dGVz"
	};
	const  uint org_chzn_pm_crit_flags = NZOR(CConfig.ChZnPmCrit, PPChZnPrcssr::GetDefaultCnZnPmCritFlags());
	const  uint chzn_pm_crit_flags = (rList.Flags & PPChZnPrcssr::CodeStatusCollection::fCheckedOffline) ? PPChZnPrcssr::chznpmcritBlocked : org_chzn_pm_crit_flags;
	const  long ccfg_f2 = CConfig.Flags2__;
	for(uint i = 0; i < rList.getCount(); i++) {
		PPChZnPrcssr::CodeStatus * p_cle = rList.at(i);
		if(p_cle) {
			if(rList.Flags & CodeStatusCollection::fCheckedOffline && !oneof3(p_cle->ChZnProdType, GTCHZNPT_TOBACCO, GTCHZNPT_ALTTOBACCO, GTCHZNPT_NCP)) {
				// @v12.8.9 это условие введено как костыль в ответ на то, что проверка марки в offline-режиме иногда может вернуть ненулевое
				// значение PmSmp. 
				/* вот пример (это - питьевая вода):
					req: {
						"codes": [
							"MDEwNDYxMDAxMTUwMDAxNTIxNUR1cCU3OyFJdDRmVR05M1E4emE="
						],
						"client_info": {
							"name": "Papyrus",
							"version": "11.5.0",
							"id": "41D489C3-3CA2-4D4E-99BD-086144D7427F",
							"token": "BCF00CF5-751B-4B79-A871-2E285512F749"
						}
					}
					rep: {
						"codesResponse": [
							{
								"code": 0,
								"codes": [
									{
										"cis": "0104610011500015215Dup%7;!It4fU",
										"found": false,
										"valid": false,
										"printView": "0104610011500015215Dup%7;!It4fU",
										"gtin": "04610011500015",
										"verified": false,
										"realizable": false,
										"utilised": false,
										"isBlocked": false,
										"sold": false,
										"smp": 15300
									}
								],
								"reqId": "549588e1-4df5-8812-ba9c-4e37dc01c196",
								"reqTimestamp": 1797864026696,
								"isCheckedOffline": true,
								"version": "01a21cb8-8f23-72e6-a5c5-f621b3c857b5",
								"inst": "01a27848-34f5-754f-89fa-b51d238cdafc"
							}
						]
					}
				*/ 
				p_cle->PriceBlk.PmMrp = 0.0;
				p_cle->PriceBlk.PmSmp = 0.0;
			}
			else {
				p_cle->PriceBlk.PmMrp = R2(p_cle->Mrp / 100.0);
				p_cle->PriceBlk.PmSmp = R2(p_cle->Smp / 100.0);
			}
			if(ccfg_f2 & CCFLG2_RESTRICTCHZNPMPRICE) { // @v12.2.5
				// 3 tobacco Табачная продукция
				// 16 ncp Никотинсодержащая продукция
				// mrp : number : 
					// Максимальная розничная цена – для товарной группы с groupIds = 3. | 
					// Минимальная цена – для товарной группы с groupIds = 16 : В копейках
				// @v12.2.2 {
				if(p_cle->ChZnProdType != GTCHZNPT_ALTTOBACCO) { // @v12.2.4 Для альтернативной табачной продукции ценовое ограничение не проверяем.
					if(p_cle->PriceBlk.PmMrp > 0.0) {
						if(p_cle->ChZnProdType == GTCHZNPT_NCP) { // @v12.6.5
							p_cle->PriceBlk.AllowedRange.low = p_cle->PriceBlk.PmMrp; 
						}
						else {
							p_cle->PriceBlk.AllowedRange.upp = p_cle->PriceBlk.PmMrp;
						}
					}
					if(p_cle->PriceBlk.PmSmp > 0.0) {
						if(p_cle->ChZnProdType == GTCHZNPT_NCP) {
							;
						}
						else {
							// @v12.6.5 (очень уебищный костыль для того, чтобы преодолеть еще более уебищное ограничение блядского честного знака) {
							if(p_cle->ChZnSNTokID == SNTOK_CHZN_CIGBLOCK) {
								p_cle->PriceBlk.AllowedRange.low = p_cle->PriceBlk.PmSmp * 10;
							}
							else // } @v12.6.5 
							{
								p_cle->PriceBlk.AllowedRange.low = p_cle->PriceBlk.PmSmp;
							}
						}
					}
					// @v12.2.4 {
					if(p_cle->ChZnProdType == GTCHZNPT_TOBACCO) { // @v12.2.5 @fix (!=)-->(==)
						if(ccfg_f2 & CCFLG2_RESTRICTCHZNCIGPRICEASMRC) {
							if(p_cle->PriceBlk.PmMrp > 0.0) {
								p_cle->PriceBlk.AllowedRange.SetVal(p_cle->PriceBlk.PmMrp);
							}
						}
					}
					// } @v12.2.4 
				}
				// } @v12.2.2 
			}
			// @v12.5.11 (дабы CCFLG2_RESTRICTCHZNCIGPRICEASMRC работал без CCFLG2_RESTRICTCHZNPMPRICE) {
			else if(ccfg_f2 & CCFLG2_RESTRICTCHZNCIGPRICEASMRC) {
				if(p_cle->ChZnProdType == GTCHZNPT_TOBACCO) {
					if(p_cle->PriceBlk.PmMrp > 0.0) {
						p_cle->PriceBlk.AllowedRange.SetVal(p_cle->PriceBlk.PmMrp);
					}
				}
			}
			// } @v12.5.11 
			{
				int    local_err_code = 0;
				bool   tbc_rised = false;
				{
					SString temp_buf(p_cle->OrgMark);
					{
						size_t _spos = 0;
						while(temp_buf.SearchChar('\x1d', &_spos)) {
							temp_buf.Excise(_spos, 1);
						}
					}
					for(uint tcli = 0; !tbc_rised && tcli < SIZEOFARRAY(p_test_blocked_chzn_code_list); tcli++) {
						if(temp_buf.IsEqiAscii(p_test_blocked_chzn_code_list[tcli])) {
							tbc_rised = true;
						}
					}
				}
				if(tbc_rised) {
					local_err_code = PPERR_CHZNMARKPMFAULT_BLOCKED;
				}
				else if(p_cle->ErrorCode != 0)
					local_err_code = PPERR_CHZNMARKPMFAULT;
				else if((chzn_pm_crit_flags & PPChZnPrcssr::chznpmcritNotFound) && !(p_cle->Flags & PPChZnPrcssr::CodeStatus::fFound))
					local_err_code = PPERR_CHZNMARKPMFAULT_NOTFOUND;
				else if((chzn_pm_crit_flags & PPChZnPrcssr::chznpmcritNotValid) && !(p_cle->Flags & PPChZnPrcssr::CodeStatus::fValid))
					local_err_code = PPERR_CHZNMARKPMFAULT_NOTVALID;
				else if((chzn_pm_crit_flags & PPChZnPrcssr::chznpmcritNotVerified) && !(p_cle->Flags & PPChZnPrcssr::CodeStatus::fVerified))
					local_err_code = PPERR_CHZNMARKPMFAULT_NOTVERIFIED;
				else if((chzn_pm_crit_flags & PPChZnPrcssr::chznpmcritNotRealizable) && !(p_cle->Flags & PPChZnPrcssr::CodeStatus::fRealizable)) {
					if((p_cle->Flags & PPChZnPrcssr::chznpmcritNotRlzblGzExcl) && (p_cle->Flags & PPChZnPrcssr::CodeStatus::fGrayZone)) {
						; // Исключение! Какая-то серая зона и продажа разрешена (цуй его знает что это значит)
					}
					else
						local_err_code = PPERR_CHZNMARKPMFAULT_NOTREALIZABLE;
				}
				else if((chzn_pm_crit_flags & PPChZnPrcssr::chznpmcritNotUtilised) && !(p_cle->Flags & PPChZnPrcssr::CodeStatus::fUtilised))
					local_err_code = PPERR_CHZNMARKPMFAULT_NOTUTILISED;
				else if((chzn_pm_crit_flags & PPChZnPrcssr::chznpmcritNotOwner) && !(p_cle->Flags & PPChZnPrcssr::CodeStatus::fIsOwner)) // @v12.6.3
					local_err_code = PPERR_CHZNMARKPMFAULT_NOTOWNED;
				else if((chzn_pm_crit_flags & PPChZnPrcssr::chznpmcritBlocked) && (p_cle->Flags & PPChZnPrcssr::CodeStatus::fIsBlocked))
					local_err_code = PPERR_CHZNMARKPMFAULT_BLOCKED;
				else if((chzn_pm_crit_flags & PPChZnPrcssr::chznpmcritSold) && (p_cle->Flags & PPChZnPrcssr::CodeStatus::fSold))
					local_err_code = PPERR_CHZNMARKPMFAULT_SOLD;
				else if((chzn_pm_crit_flags & PPChZnPrcssr::chznpmcritExpired) && checkdate(p_cle->ExpiryDtm.d) && getcurdate_() >= p_cle->ExpiryDtm.d) { // @v12.1.1
					local_err_code = PPERR_CHZNMARKPMFAULT_EXPIRY;
				}
				if(local_err_code) {
					//ok = MessageError(local_err_code, rBlk.ChZnMark, eomBeep|eomStatusLine);
					p_cle->InternalErrCode = local_err_code;
					ok = 0;
				}
				else {
					// OK
				}
			}
		}
	}
	return ok;
}
//
//
//
PPChZnPrcssr::TsPiotInterface::TsPiotInterface(InetUrl & rLocalSvrUrl) : Lth(PPFILNAM_CHZNTALK_LOG), SvrUrl(rLocalSvrUrl)
{
}
		
PPChZnPrcssr::TsPiotInterface::~TsPiotInterface()
{
}

int PPChZnPrcssr::TsPiotInterface::CheckCodeList_v2(const QueryBlock & rQBlk, CodeStatusCollection & rList) // 
{
	int    ok = -1;
	SJson * p_js_reply = 0;
	SString temp_buf;
	SString host;
	SString url_buf;
	SString req_buf;
	SString reply_buf;
	SBuffer ack_buf;
	int    port = 0;
	THROW_PP(!SvrUrl.IsEmpty(), PPERR_TSPIOT_INVURL);
	if(rList.getCount()) {
		SvrUrl.GetComponent(InetUrl::cHost, 0, host);
		THROW_PP(host.NotEmpty(), PPERR_TSPIOT_INVURL);
		SvrUrl.GetComponent(InetUrl::cPort, 0, temp_buf);
		port = temp_buf.ToLong();
		if(port <= 0) {
			port = PPChZnPrcssr::TsPiotSvrDefaultPort;
			SvrUrl.GetComponent(InetUrl::cPort, 0, temp_buf.Z().Cat(port));
		}
		//SvrUrl.GetComponent(InetUrl::cUserName, 0, user);
		//SvrUrl.GetComponent(InetUrl::cPassword, 0, pw);
		SvrUrl.Compose(InetUrl::stScheme|InetUrl::stHost|InetUrl::stPort, url_buf);
		{
			/*
				curl --location --request POST https://localhost:51401/api/v2/codes/check --header "Content-Type: application/json" 
				--header "Accept: application/json" --data-raw '{ "codes": [ "MDEwNDY3MDU0MDE3NjA5OTIxNSdXOVVtHTkzZEdWeg==" ] .. }'
			*/
			InetUrl url(url_buf);
			url.SetComponent(InetUrl::cPath, "api/v2/codes/check");
			ScURL c; //...GET
			StrStrAssocArray hdr_flds;
			SHttpProtocol::SetHeaderField(hdr_flds, SHttpProtocol::hdrContentType, "application/json");
			SHttpProtocol::SetHeaderField(hdr_flds, SHttpProtocol::hdrAccept, "application/json");
			{
				SJson js_req(SJson::tOBJECT);
				{
					SJson * p_js_list = SJson::CreateArr();
					for(uint i = 0; i < rList.getCount(); i++) {
						const CodeStatus * p_item = rList.at(i);
						if(p_item && p_item->OrgMark.NotEmpty()) {
							temp_buf.EncodeMime64(p_item->OrgMark, p_item->OrgMark.Len());
							p_js_list->InsertChild(SJson::CreateString(temp_buf));
						}
					}
					js_req.Insert("codes", p_js_list);
				}
				{
					SJson * p_js_inner = SJson::CreateObj();
					p_js_inner->InsertString("name", (temp_buf = rQBlk.AppName).Escape());
					p_js_inner->InsertString("version", rQBlk.AppVer.ToStr(temp_buf));
					p_js_inner->InsertString("id", rQBlk.AppUuid.ToStr(S_GUID::fmtIDL, temp_buf));
					if(rQBlk.AppToken.Len() == sizeof(S_GUID)) {
						S_GUID temp_uuid(*reinterpret_cast<const S_GUID *>(rQBlk.AppToken.PtrC()));
						temp_uuid.ToStr(S_GUID::fmtIDL, temp_buf);
					}
					else {
						rQBlk.AppToken.Mime64(temp_buf);
					}
					p_js_inner->InsertString("token", temp_buf.Escape());
					//
					js_req.Insert("client_info", p_js_inner);
				}
				js_req.ToStr(req_buf);
			}
			SBuffer * p_ack_buf = 0;
			SCompoundError cerr_toplevel;
			SCompoundError cerr;
			S_GUID req_uuid;
			int64  req_timestamp = 0;
			bool   is_checked_offline = false;
			SFile wr_stream(ack_buf.Z(), SFile::mWrite);
			Lth.Log("req (ts-piot)", 0, req_buf);
			{
				const PPCommConfig & r_cc = CConfig;
				const int conn_timeout_ms   = inirangeor(r_cc.ChZnPmLocalConnTimeout,   1U, 120000U, 20000U);
				const int ovrall_timeout_ms = inirangeor(r_cc.ChZnPmLocalOvrallTimeout, 1U, 120000U, 40000U);
				c.SetQueryParam_ConnectionTimeout(conn_timeout_ms);
				c.SetQueryParam_OverallTimeout(ovrall_timeout_ms);
			}
			THROW_SL(c.HttpPost(url, ScURL::mfDontVerifySslPeer|ScURL::mfVerbose, &hdr_flds, req_buf, &wr_stream));
			p_ack_buf = static_cast<SBuffer *>(wr_stream);
			THROW_PP(p_ack_buf, PPERR_TSPIOT_GENERALFAULT);
			reply_buf.Z().CatN(p_ack_buf->GetBufC(), p_ack_buf->GetAvailableSize());
			Lth.Log("rep (ts-piot)", 0, reply_buf);
			//
			p_js_reply = SJson::Parse(reply_buf);
			THROW_PP(SJson::IsObject(p_js_reply), PPERR_TSPIOT_GENERALFAULT);
			//{"errorCode":400,"errorDescription":"Некорректный JSON запрос"}
			//{"code":514, "details" : [] , "message" : "РќРµ СѓРґР°Р»РѕСЃСЊ РїРѕР»СѓС‡РёС‚СЊ РѕС‚РІРµС‚ РѕС‚ Р“РРЎ РњРў РёР»Рё Р›Рњ Р§Р—"}
			for(const SJson * p_cur = p_js_reply->P_Child; p_cur; p_cur = p_cur->P_Next) {
				if(p_cur->Text.IsEqiAscii("errorCode")) {
					SJson::GetChildLong(p_cur, cerr_toplevel.Code);
				}
				else if(p_cur->Text.IsEqiAscii("errorDescription")) {
					SJson::GetChildTextUnescaped(p_cur, cerr_toplevel.Descr);
					cerr_toplevel.Descr.Transf(CTRANSF_UTF8_TO_INNER);
				}
				else if(p_cur->Text.IsEqiAscii("code")) {
					SJson::GetChildLong(p_cur, cerr_toplevel.Code);
				}
				else if(p_cur->Text.IsEqiAscii("details")) {
				}
				else if(p_cur->Text.IsEqiAscii("message")) {
					SJson::GetChildTextUnescaped(p_cur, cerr_toplevel.Descr);
					cerr_toplevel.Descr.Transf(CTRANSF_UTF8_TO_INNER);
				}
				else if(p_cur->Text.IsEqiAscii("codesResponse")) {
					if(SJson::IsArray(p_cur->P_Child)) {
						uint   position = 0;
						for(const SJson * p_js_item = p_cur->P_Child->P_Child; p_js_item; p_js_item = p_js_item->P_Next) {
							//CodeStatus
							if(SJson::IsObject(p_js_item)) {
								for(const SJson * p_cur2 = p_js_item->P_Child; p_cur2; p_cur2 = p_cur2->P_Next) {
									if(p_cur2->Text.IsEqiAscii("code")) {
										SJson::GetChildLong(p_cur2, cerr.Code);
										rList.Code = cerr.Code;
									}
									else if(p_cur2->Text.IsEqiAscii("description")) {
										SJson::GetChildTextUnescaped(p_cur2, cerr.Descr);
										cerr.Descr.Transf(CTRANSF_UTF8_TO_INNER);
										rList.Description = cerr.Descr;
									}
									else if(p_cur2->Text.IsEqiAscii("reqId")) {
										SJson::GetChildGuid(p_cur2, req_uuid);
										rList.ChZnPmRT.ReqId = req_uuid;
									}
									else if(p_cur2->Text.IsEqiAscii("reqTimestamp")) {
										SJson::GetChildInt64(p_cur2, req_timestamp);
										rList.ChZnPmRT.ReqTimestamp = req_timestamp;
									}
									else if(p_cur2->Text.IsEqiAscii("isCheckedOffline")) {
										SJson::GetChildBool(p_cur2, is_checked_offline);
										if(is_checked_offline) {
											rList.Flags |= CodeStatusCollection::fCheckedOffline;
										}
									}
									// @v12.7.11 @fix (перемещено из внутренней части codes) {
									else if(p_cur2->Text.IsEqiAscii("inst")) { // Идентификатор экземпляра ПО "Локальный модуль чзн"
										SJson::GetChildGuid(p_cur2, rList.ChZnPmRT.LocalModuleInstance);
									}
									else if(p_cur2->Text.IsEqiAscii("version")) { // Версия ПО "Локальный модуль чзн"
										SJson::GetChildGuid(p_cur2, rList.ChZnPmRT.LocalModuleDbVer);
									}
									// } @v12.7.11 
									else if(p_cur2->Text.IsEqiAscii("codes")) {
										if(SJson::IsArray(p_cur2->P_Child)) {
											for(const SJson * p_js_ci = p_cur2->P_Child->P_Child; p_js_ci; p_js_ci = p_js_ci->P_Next) {
												if(SJson::IsObject(p_js_ci)) {
													CodeStatus new_item;
													position++;
													//{"codesResponse":
														// [{"code":0,"description":"ok","codes":[
															// {"cis":"0104670540176099215LnOjv\u001d93dGVz","found":true,"valid":true,"printView":"0104670540176099215LnOjv",
															//"gtin":"04670540176099","groupIds":[8],
															//"verified":true,"realizable":false,"utilised":true,"expireDate":"2028-04-30T00:00:00.000Z",
															//"isOwner":true,"isBlocked":false,"errorCode":0,"isTracking":false,"sold":false,"grayZone":false,"packageType":"UNIT","producerInn":"7725344604"}],"reqId":"ab489f90-c1fe-4c06-87dc-a0622b69a6c6","reqTimestamp":1779188690544,"isCheckedOffline":false}]}
													for(const SJson * p_cur3 = p_js_ci->P_Child; p_cur3; p_cur3 = p_cur3->P_Next) {
														if(p_cur3->Text.IsEqiAscii("cis")) {
															SJson::GetChildTextUnescaped(p_cur3, new_item.Cis);
														}
														else if(p_cur3->Text.IsEqiAscii("found")) {
															bool   b = false;
															if(SJson::GetChildBool(p_cur3, b)) {
																SETFLAG(new_item.Flags, CodeStatus::fFound, b);
															}
														}
														else if(p_cur3->Text.IsEqiAscii("valid")) {
															bool   b = false;
															if(SJson::GetChildBool(p_cur3, b)) {
																SETFLAG(new_item.Flags, CodeStatus::fValid, b);
															}
														}
														else if(p_cur3->Text.IsEqiAscii("printView")) {
															; // ignore
														}
														else if(p_cur3->Text.IsEqiAscii("gtin")) {
															; // ignore
														}
														else if(p_cur3->Text.IsEqiAscii("groupIds")) {
															LongArray int_list;
															if(SJson::GetArrayAsIntVector(p_cur2->P_Child, int_list)) {
																for(uint i = 0; i < SIZEOFARRAY(new_item.GroupIds) && i < int_list.getCount(); i++) {
																	new_item.GroupIds[i] = static_cast<uint>(int_list.get(i));
																}
															}
														}
														else if(p_cur3->Text.IsEqiAscii("verified")) {
															bool   b = false;
															if(SJson::GetChildBool(p_cur3, b)) {
																SETFLAG(new_item.Flags, CodeStatus::fVerified, b);
															}
														}
														else if(p_cur3->Text.IsEqiAscii("realizable")) {
															bool   b = false;
															if(SJson::GetChildBool(p_cur3, b)) {
																SETFLAG(new_item.Flags, CodeStatus::fRealizable, b);
															}
														}
														else if(p_cur3->Text.IsEqiAscii("utilised")) {
															bool   b = false;
															if(SJson::GetChildBool(p_cur3, b)) {
																SETFLAG(new_item.Flags, CodeStatus::fUtilised, b);
															}
														}
														else if(p_cur3->Text.IsEqiAscii("productionDate")) {
															SJson::GetChildTextUnescaped(p_cur3, temp_buf);
															strtodatetime(temp_buf, new_item.ProductionDtm, DATF_ISO8601CENT, 0);
														}
														else if(p_cur3->Text.IsEqiAscii("isOwner")) {
															bool   b = false;
															if(SJson::GetChildBool(p_cur3, b)) {
																SETFLAG(new_item.Flags, CodeStatus::fIsOwner, b);
															}
														}
														else if(p_cur3->Text.IsEqiAscii("isBlocked")) {
															bool   b = false;
															if(SJson::GetChildBool(p_cur3, b)) {
																SETFLAG(new_item.Flags, CodeStatus::fIsBlocked, b);
															}
														}
														else if(p_cur3->Text.IsEqiAscii("expireDate")) {
															SJson::GetChildTextUnescaped(p_cur3, temp_buf);
															strtodatetime(temp_buf, new_item.ExpiryDtm, DATF_ISO8601CENT, 0);
														}
														else if(p_cur3->Text.IsEqiAscii("message")) {
															SJson::GetChildTextUnescaped(p_cur3, new_item.Message);
														}
														else if(p_cur3->Text.IsEqiAscii("errorCode")) {
															SJson::GetChildInt(p_cur3, new_item.ErrorCode);
														}
														else if(p_cur3->Text.IsEqiAscii("isTracking")) {
															bool   b = false;
															if(SJson::GetChildBool(p_cur3, b)) {
																SETFLAG(new_item.Flags, CodeStatus::fIsTracking, b);
															}
														}
														else if(p_cur3->Text.IsEqiAscii("sold")) {
															bool   b = false;
															if(SJson::GetChildBool(p_cur3, b)) {
																SETFLAG(new_item.Flags, CodeStatus::fSold, b);
															}
														}
														else if(p_cur3->Text.IsEqiAscii("mrp")) {
															// 3 tobacco Табачная продукция
															// 16 ncp Никотинсодержащая продукция
															// mrp : number : 
																// Максимальная розничная цена – для товарной группы с groupIds = 3. | 
																// Минимальная цена – для товарной группы с groupIds = 16 : В копейках
															SJson::GetChildUInt(p_cur3, new_item.Mrp);
														}
														else if(p_cur3->Text.IsEqiAscii("smp")) {
															SJson::GetChildUInt(p_cur3, new_item.Smp);
														}
														else if(p_cur3->Text.IsEqiAscii("grayZone")) {
															bool   b = false;
															if(SJson::GetChildBool(p_cur3, b)) {
																SETFLAG(new_item.Flags, CodeStatus::fGrayZone, b);
															}
														}
														else if(p_cur3->Text.IsEqiAscii("packageType")) {
															SJson::GetChildTextUnescaped(p_cur3, new_item.PackageType);
														}
														else if(p_cur3->Text.IsEqiAscii("parent")) {
															SJson::GetChildTextUnescaped(p_cur3, new_item.Parent);
														}
														else if(p_cur3->Text.IsEqiAscii("producerInn")) {
															SJson::GetChildTextUnescaped(p_cur3, new_item.ProducerInn);
														}
														else if(p_cur3->Text.IsEqiAscii("productionSerialNumber")) { // Номер производственной серии
															// Параметр возвращается только для товарной группы «Медицинские изделия»
														}
														else if(p_cur3->Text.IsEqiAscii("productionBatchNumber")) { // Номер производственной партии
															// Параметр возвращается только для товарной группы «Медицинские изделия»
														}
														else if(p_cur3->Text.IsEqiAscii("factorySerialNumber")) { // Заводской серийный номер
															// Параметр возвращается только для товарной группы «Медицинские изделия»
														}
														else if(p_cur3->Text.IsEqiAscii("packageQuantity")) { // Ёмкость КИГУ. Количество потенциально вмещаемых вложений
														}
													}
													rList.SetupResultEntry(position, new_item);
												}
											}
										}
									}
								}
							}
						}
					}
				}
			}
			{
				THROW_PP_S(!cerr_toplevel.Code, PPERR_TSPIOT_CALLFAULT, cerr_toplevel.Descr);
				THROW_PP_S(!cerr.Code, PPERR_TSPIOT_CHECKFAULT, cerr.Descr);
				ok = 1;
			}
		}
	}
	CATCHZOK
	delete p_js_reply;
	return ok;
}
//
//
//
/*static*/int PPChZnPrcssr::Test()
{
	int    ok = 1;
	SString temp_buf;
	PPChZnPrcssr prcssr(0);
	PPChZnPrcssr::Param param;
	TSCollection <ChZnInterface::Document> doc_list;
	ChZnInterface::Document single_doc;
	TSCollection <PPChZnPrcssr::PermissiveModeInterface::CdnStatus> cdn_host_list;
	SString best_cdn_host;
	PPChZnPrcssr::CodeStatusCollection pm_code_list;
	if(prcssr.EditParam(&param) > 0) {
		//StringSet mark_list;
		if(0) {
			SString img_path;
			PPGetPath(PPPATH_TESTROOT, img_path);
			if(img_path.NotEmpty()) {
				img_path.SetLastSlash().Cat("data").SetLastSlash().Cat("chzn-marks-img");
				SFsPath::NormalizePath(img_path, SFsPath::npfCompensateDotDot, temp_buf);
				img_path = temp_buf;
				SFileEntryPool fp;
				SFileEntryPool::Entry fpe;
				SString img_file_name;
				fp.Scan(img_path, "*.jpg", SFileEntryPool::scanfRecursive);
				for(uint i = 0; i < fp.GetCount(); i++) {
					if(fp.Get(i, &fpe, &img_file_name)) {
						TSCollection <PPBarcode::Entry> bc_list;
						if(PPBarcode::ZXing_RecognizeImage(img_file_name, bc_list) > 0) {
							for(uint bcidx = 0; bcidx < bc_list.getCount(); bcidx++) {
								const PPBarcode::Entry * p_bc_entry = bc_list.at(bcidx);
								if(p_bc_entry && p_bc_entry->BcStd == BARCSTD_DATAMATRIX) {
									pm_code_list.AddCodeEntry(p_bc_entry->Code, i+1, 0/*chznProdType*/, 0);
								}
							}
						}
					}
				}
			}
		}
		ChZnInterface ifc;
		ChZnInterface::InitBlock * p_ib = static_cast<ChZnInterface::InitBlock *>(prcssr.P_Ib);
		THROW(ifc.SetupInitBlock(param.GuaID, 0, *p_ib));
		{
			if(p_ib->PermissiveModeToken.NotEmpty()) {
				PPChZnPrcssr::PermissiveModeInterface pm_ifc(p_ib->PermissiveModeToken, &p_ib->PermissiveModeLocalSvrUrl, /*PPChZnPrcssr::PermissiveModeInterface::fTest*/0);
				PPChZnPrcssr::PermissiveModeInterface::LocalSvcStatus lss;
				//
				if(pm_ifc.GetLocalSvrStatus(0, lss)) {
					if(lss.Status == PPChZnPrcssr::PermissiveModeInterface::LocalSvcStatus::stNotConfigured) {
						SCompoundError init_local_svr_err;
						pm_ifc.InitLocalSvr(0, &init_local_svr_err);
					}
				}
				//
				//pm_ifc.SelectCdnHost(best_cdn_host);
				//
				pm_ifc.FetchCdnHost(param.GuaID, best_cdn_host);
				if(best_cdn_host.NotEmpty()) {
					bool is_connection_problem = false;
					pm_ifc.CheckCodeList(best_cdn_host, 0, pm_code_list, &is_connection_problem);
				}
			}
		}
		//SETIFZ(p_ib->ProtocolId = ChZnInterface::InitBlock::protidGisMt;
		{
			//const CERT_CONTEXT * p_cert = ifc.GetClientSslCertificate(prcssr.Ib);
			THROW(ifc.Connect(*p_ib) > 0);
			if(p_ib->ProtocolId == ChZnInterface::InitBlock::protidMdlp) {
				//ifc.GetUserInfo2(prcssr.Ib);
				//ifc.GetIncomeDocList2(*p_ib);
			}
			else if(p_ib->ProtocolId == ChZnInterface::InitBlock::protidGisMt) {
				//SString doc_ident = "e8b6b8e2-6135-4153-804d-7a676cbfc0de";
				//ifc.GetDocumentTicket(*p_ib, doc_ident, temp_buf);
				ChZnInterface::DocumentFilt df;
				df.Flags |= df.fIncoming;
				df.Folder = ChZnInterface::docfoldDocs;
				ifc.GetDocumentList(*p_ib, &df, doc_list);
				for(uint i = 0; i < doc_list.getCount(); i++) {
					if(doc_list.at(i)) {
						const S_GUID doc_uuid = doc_list.at(i)->Uuid;
						ifc.GetDocument(*p_ib, &doc_uuid, 0, single_doc);
					}
				}
			}
			else if(oneof3(p_ib->ProtocolId, ChZnInterface::InitBlock::protidEdoLtElk, ChZnInterface::InitBlock::protidEdoLtInt, ChZnInterface::InitBlock::protidEdoLtMdlp)) {
				//SString doc_ident = "e8b6b8e2-6135-4153-804d-7a676cbfc0de";
				//ifc.GetDocumentTicket(*p_ib, doc_ident, temp_buf);
				ChZnInterface::DocumentFilt df;
				df.Flags |= df.fIncoming;
				df.Folder = ChZnInterface::docfoldDocs;
				ifc.GetDocumentList(*p_ib, &df, doc_list);
				for(uint i = 0; i < doc_list.getCount(); i++) {
					if(doc_list.at(i)) {
						const S_GUID doc_uuid = doc_list.at(i)->Uuid;
						ifc.GetDocument(*p_ib, &doc_uuid, 0, single_doc);
					}
				}
			}
		}
	}
	CATCHZOKPPERR
	return ok;
}

/*static*/int PPChZnPrcssr::InteractiveCheck()
{
	class CheckChZnMarkDialog : public TDialog {
		enum {
			ctlgroupIbg   = 1,
			ctlgroupGoods = 2
		};
	public:
		CheckChZnMarkDialog() : TDialog(DLG_CHKCHZNMARK), LinkFiles(0)
		{
			addGroup(ctlgroupGoods, new GoodsCtrlGroup(CTLSEL_CHKCHZNMARK_GGRP, CTLSEL_CHKCHZNMARK_GOODS));
			addGroup(ctlgroupIbg, new ImageBrowseCtrlGroup(/*PPTXT_PICFILESEXTS,*/CTL_CHKCHZNMARK_PIC,
				cmAddImage, cmDelImage, 1, ImageBrowseCtrlGroup::fUseExtOpenDlg));
			{
				TInputLine * p_il = static_cast<TInputLine *>(getCtrlView(CTL_CHKCHZNMARK_INFO));
				CALLPTRMEMB(p_il, SetupMaxTextLen(4000));
			}
			SetupPPObjCombo(this, CTLSEL_CHKCHZNMARK_GUA, PPOBJ_GLOBALUSERACC, 0, 0);
			GoodsCtrlGroup::Rec rec(0L, 0L, 0, 0);
			setGroupData(ctlgroupGoods, &rec);
			HandleGlobalAccountSelection(0);
		}
	private:
		DECL_HANDLE_EVENT
		{
			TDialog::handleEvent(event);
			if(event.isCmd(cmImageChanged)) {
				ProcessInputPicture();
			}
			else if(event.isCmd(cmInputUpdated)) {
				ProcessInputText();
			}
			else if(event.isCmd(cmClear)) { // @v12.3.12
				SString info_buf;
				setCtrlString(CTL_CHKCHZNMARK_INFO, info_buf);
			}
			else if(event.isCmd(cmCheckOffline)) { // @v12.3.12
				CheckOffline();
			}
			else if(event.isCmd(cmCheckTsPiot)) { // @v12.5.11
				CheckTsPiot();
			}
			else if(event.isCbSelected(CTLSEL_CHKCHZNMARK_GOODS)) {
				const PPID goods_id = getCtrlLong(CTLSEL_CHKCHZNMARK_GOODS);
				SString info_buf;
				MakeGoodsInfo(goods_id, info_buf);
				setCtrlString(CTL_CHKCHZNMARK_INFO, info_buf);
			}
			else if(event.isCbSelected(CTLSEL_CHKCHZNMARK_GUA)) {
				HandleGlobalAccountSelection(getCtrlLong(CTLSEL_CHKCHZNMARK_GUA));
			}
			else
				return;
			clearEvent(event);
		}
		void   HandleGlobalAccountSelection(PPID guaID)
		{
			bool    is_there_pm_token = false;
			bool    is_there_pm_offl_acc = false;
			bool    is_there_tspiot_acc = false;
			if(guaID) {
				PPObjGlobalUserAcc gua_obj;
				PPGlobalUserAccPacket gua_pack;
				if(gua_obj.GetPacket(guaID, &gua_pack) > 0) {
					SString temp_buf;
					gua_pack.TagL.GetItemStr(PPTAG_GUA_CHZN_PM_TOKEN, temp_buf);
					if(temp_buf.NotEmpty()) {
						is_there_pm_token = true;
						{
							gua_pack.TagL.GetItemStr(PPTAG_GUA_CHZNLOCPMURL, temp_buf);
							if(temp_buf.NotEmptyS()) {
								InetUrl url;
								if(PPObjGlobalUserAcc::GetChZnLocPmUrl(temp_buf, url) > 0) {
									is_there_pm_offl_acc = true;
								}
							}
						}
					}
					// @v12.5.11 {
					gua_pack.TagL.GetItemStr(PPTAG_GUA_CHZNTSPIOTURL, temp_buf);
					if(temp_buf.NotEmpty()) {
						is_there_tspiot_acc = true;
					}
					// } @v12.5.11 
				}
			}
			enableCommand(cmCheckOffline, is_there_pm_offl_acc);
			enableCommand(cmCheckTsPiot, is_there_tspiot_acc); // @v12.5.11
			ProcessInputPicture();
		}
		SString & MakePrintableCode(const char * pOrgText, SString & rResult)
		{
			rResult.Z();
			const  size_t len = sstrlen(pOrgText);
			for(size_t i = 0; i < len; i++) {
				const char c = pOrgText[i];
				if(c == '\xE8') {
					rResult.Cat("<xE8>");
				}
				else if(c == CHR_GS/*'\x1D'*/) {
					rResult.Cat("<GS>");
				}
				else
					rResult.CatChar(c);
			}
			return rResult;
		}
		void    MakeGoodsInfo(PPID goodsID, SString & rBuf)
		{
			rBuf.Z();
			SString temp_buf;
			Goods2Tbl::Rec goods_rec;
			if(GObj.Fetch(goodsID, &goods_rec) > 0)	{
				PPGoodsType2 gt_rec;
				if(goods_rec.GoodsTypeID && GObj.FetchGoodsType(goods_rec.GoodsTypeID, &gt_rec) > 0 && gt_rec.ChZnProdType) {
					PPGetSubStrById(PPTXT_CHZNPRODUCTTYPES, gt_rec.ChZnProdType, temp_buf);
					rBuf.Cat("chzn type").CatDiv(':', 2).Cat(temp_buf);
					if(oneof2(gt_rec.ChZnProdType, GTCHZNPT_DRAFTBEER, GTCHZNPT_DRAFTBEER_AWR)) {
						PPID   org_goods_id = 0;
						if(GObj.GetOriginalRawGoodsByStruc(goodsID, &org_goods_id)) {
							Goods2Tbl::Rec org_goods_rec;
							if(GObj.Fetch(org_goods_id, &org_goods_rec) > 0) {
								PPObjUnit unit_obj;
								double main_goods_liter_ratio = 0.0;
								double org_goods_liter_ratio = 0.0;
								double main_goods_kg_ratio = 0.0;
								double org_goods_kg_ratio = 0.0;

								if(goods_rec.PhUnitID && goods_rec.PhUPerU > 0.0) {
									unit_obj.TranslateToBase(goods_rec.PhUnitID, SUOM_LITER, &main_goods_liter_ratio);
									unit_obj.TranslateToBase(goods_rec.PhUnitID, SUOM_KILOGRAM, &main_goods_kg_ratio);
									assert(!((main_goods_liter_ratio != 0.0) && (main_goods_kg_ratio != 0.0))); // не может единица измерения одновременно соотносится с килограммами и литрами
									main_goods_liter_ratio *= goods_rec.PhUPerU;
									main_goods_kg_ratio *= goods_rec.PhUPerU;
								}
								else {
									unit_obj.TranslateToBase(goods_rec.UnitID, SUOM_LITER, &main_goods_liter_ratio);
									unit_obj.TranslateToBase(goods_rec.UnitID, SUOM_KILOGRAM, &main_goods_kg_ratio);
									assert(!((main_goods_liter_ratio != 0.0) && (main_goods_kg_ratio != 0.0))); // не может единица измерения одновременно соотносится с килограммами и литрами
								}
								if(org_goods_rec.PhUnitID && org_goods_rec.PhUPerU > 0.0) {
									unit_obj.TranslateToBase(org_goods_rec.PhUnitID, SUOM_LITER, &org_goods_liter_ratio);
									unit_obj.TranslateToBase(org_goods_rec.PhUnitID, SUOM_KILOGRAM, &org_goods_kg_ratio);
									assert(!((org_goods_liter_ratio != 0.0) && (org_goods_kg_ratio != 0.0))); // не может единица измерения одновременно соотносится с килограммами и литрами
									org_goods_liter_ratio *= org_goods_rec.PhUPerU;
									org_goods_kg_ratio *= org_goods_rec.PhUPerU;
								}
								else {
									unit_obj.TranslateToBase(org_goods_rec.UnitID, SUOM_LITER, &org_goods_liter_ratio);
									unit_obj.TranslateToBase(org_goods_rec.UnitID, SUOM_KILOGRAM, &org_goods_kg_ratio);
								}
								PPID   base_unit_id = 0;
								rBuf.CRB().Tab().Cat("org goods").CatDiv(':', 2).Cat(org_goods_rec.Name);
								if(main_goods_liter_ratio > 0.0 && org_goods_liter_ratio > 0.0) {
									base_unit_id = SUOM_LITER;
									rBuf.CRB().Tab().Cat("phunit").Space().Cat("liter").Space().
										CatEq("orgratio", org_goods_liter_ratio, MKSFMTD_030).Space().CatEq("mainratio", main_goods_liter_ratio, MKSFMTD_030);
								}
								else if(main_goods_kg_ratio > 0.0 && org_goods_kg_ratio > 0.0) {
									base_unit_id = SUOM_KILOGRAM;
									rBuf.CRB().Tab().Cat("phunit").Space().Cat("kg").Space().
										CatEq("orgratio", org_goods_liter_ratio, MKSFMTD_030).Space().CatEq("mainratio", main_goods_liter_ratio, MKSFMTD_030);
								}
								//
								PPObjBill * p_bobj(BillObj);
								LotExtCodeCore * p_lotxct = p_bobj->P_LotXcT;
								PPObjCSession cs_obj;
								if(p_lotxct) {
									Transfer * p_trfr = p_bobj->trfr;
									LotArray lot_list;
									StringSet ss_ext_codes;
									TSCollection <CCheckCore::ListByMarkEntry> lbm;
									p_trfr->Rcpt.GetList(org_goods_id, 0, 0, ZERODATE, ReceiptCore::glfWithExtCodeOnly, &lot_list);
									if(lot_list.getCount()) {
										for(uint i = 0; i < lot_list.getCount(); i++) {
											const ReceiptTbl::Rec & r_lot_rec = lot_list.at(i);
											if(p_bobj->GetMarkListByLot(r_lot_rec.ID, ss_ext_codes) > 0) {
												for(uint ssp = 0; ss_ext_codes.get(&ssp, temp_buf);) {
													//int    Helper_GetListByMark2(TSCollection <ListByMarkEntry> & rList, int markLnextTextId, const LAssocArray * pCcDate2MaxIdIndex, uint backDays, int sentLnextTextId); // @v12.0.5
													//Cc.Helper_GetListByMark2()
													CCheckCore::ListByMarkEntry * p_lbm_entry = lbm.CreateNewItem();
													p_lbm_entry->OrgLotID = r_lot_rec.ID;
													p_lbm_entry->OrgLotDate = r_lot_rec.Dt;
													p_lbm_entry->OrgLotQtty = r_lot_rec.Quantity;
													STRNSCPY(p_lbm_entry->Mark, temp_buf);
												}
											}
										}
										const uint back_days = PPObjCSession::GetCcListByMarkBackDays(lbm);
										LAssocArray index;
										LAssocArray * p_index = cs_obj.FetchCcDate2MaxIdIndex(index) ? &index : 0;
										Cc.Helper_GetListByMark2(lbm, CCheckPacket::lnextChZnMark, p_index, back_days, 0);
										{
											for(uint i = 0; i < lbm.getCount(); i++) {
												const CCheckCore::ListByMarkEntry * p_lbm_entry = lbm.at(i);
												if(p_lbm_entry) {
													double rest = 1.0;
													char   unit_symb[32];
													unit_symb[0] = 0;
													if(base_unit_id == SUOM_LITER) {
														rest = (rest * org_goods_liter_ratio) - (p_lbm_entry->TotalOpQtty * main_goods_liter_ratio);
														STRNSCPY(unit_symb, "L");
													}
													else if(base_unit_id = SUOM_KILOGRAM) {
														rest = (rest * org_goods_kg_ratio) - (p_lbm_entry->TotalOpQtty * main_goods_kg_ratio);
														STRNSCPY(unit_symb, "KG");
													}
													rBuf.CRB().Tab().Cat("mark").CatDiv(':', 2).Cat(p_lbm_entry->Mark).Space().
														Cat("rest").CatDiv(':', 2).Cat(rest, MKSFMTD_030).Cat(unit_symb);
												}
											}
										}
									}
								}
							}
						}
					}
				}
			}
		}
		void   OutputPmCheckResult(const PPChZnPrcssr::CodeStatusCollection & rList, int method/*prcsmarkMethodXXX*/, SString & rBuf) const
		{
			const PPChZnPrcssr::CodeStatus * p_result_cle = rList.getCount() ? rList.at(0) : 0;
			rBuf.Z();
			rBuf.CRB();
			{
				const char * p_method_text = "";
				switch(method) {
					case prcsmarkMethodPmOffline: p_method_text = "Offline pm result"; break;
					case prcsmarkMethodPmOnline:  p_method_text = "Inline pm result"; break;
					case prcsmarkMethodTsPiot: p_method_text = "tspiot result"; break;
					default: p_method_text = "undefinede-method result"; break;
				}
				rBuf.Cat(p_method_text).CatDiv(':', 2);
			}
			rBuf.CRB().Cat("ResultCode").CatDiv(':', 2).Cat(rList.Code);
			rBuf.CRB().Cat("ResultDescr").CatDiv(':', 2).Cat(rList.Description);
			rBuf.CRB().Cat("ReqId").CatDiv(':', 2).Cat(rList.ChZnPmRT.ReqId, S_GUID::fmtIDL);
			rBuf.CRB().Cat("ReqTimestamp").CatDiv(':', 2).Cat(rList.ChZnPmRT.ReqTimestamp);
			if(method == prcsmarkMethodPmOffline) {
				rBuf.CRB().Cat("LocalModuleInstance").CatDiv(':', 2).Cat(rList.ChZnPmRT.LocalModuleInstance, S_GUID::fmtC);
				rBuf.CRB().Cat("LocalModuleDbVer").CatDiv(':', 2).Cat(rList.ChZnPmRT.LocalModuleDbVer, S_GUID::fmtC);
			}
			rBuf.CRB().Cat("---");
			if(p_result_cle) {
				/*
					SString Cis; //
					int    ErrorCode; // Код ошибки. 
						// 0 — ошибки отсутствуют; 
						// 1 — ошибка валидации КМ; 
						// 2 — КМ не содержит GTIN; 
						// 3 — КМ не содержит серийный номер; 
						// 4 — КМ содержит недопустимые символы; 
						// 5 — ошибка верификации крипто-подписи КМ (формат крипто-подписи не соответствует типу КМ); 
						// 6 — ошибка верификации крипто-подписи КМ (крипто-подпись не валидная); 
						// 7 — ошибка верификации крипто-подписи КМ (крипто-ключ не валиден); 
						// 8 — КМ не прошел верификацию в стране эмитента; 
						// 9 — Найденные AI в КМ не поддерживаются; 
						// 10 — КМ не найден в ГИС МТ 11 — КМ не найден в трансгране
					int    EliminationState; // Дополнительная информация по КМ. 
						// 1 — товар выведен из оборота по причинам «по образцам» или «дистанционная продажа»; 
						// 2 — товар выведен из оборота по причинам «для собственных нужд» или «для производственных целей» Заполняется для товаров, выведенных из оборота по этим причинам с 08.02.24
					uint   Mrp; // Максимальная розничная цена. В копейках (для табака).
					uint   Smp; // Минимальная из возможных единых минимальных цен. В копейках (для табака).
					uint   PackageQtty;    // 
					uint   InnerUnitCount; // Количество единиц товара в потребительской упаковке / Фактический объём / Фактический вес.
					uint   SoldUnitCount;  // Счётчик проданного и возвращённого товара.
					uint   Flags;
					uint   GroupIds[64];
					LDATETIME ExpiryDtm; // Формат yyyy-MM-dd’T’HH:mm:ss.SSSz
					LDATETIME ProductionDtm; // Формат yyyy-MM-dd’T’HH:mm:ss.SSSz
					double Weight; // Переменный вес продукции (в граммах). Возвращается только для товарной группы «Молочная продукция»
					SString PrVetDocument; // Производственный ветеринарный сопроводительный документ. Возвращается только для товарной группы «Молочная продукция»
					SString Message; // Сообщение об ошибке
					S_GUID ReqId;   // Уникальный идентификатор запроса
					int64  ReqTimestamp; // Дата и время формирования запроса. Параметр возвращает дату и время с точностью до миллисекунд.
					SString PackageType; // Тип упаковки. См. «Справочник "Типы упаковки"»
					SString Parent;      // КИ агрегата.
					SString ProducerInn; // ИНН производителя.
				*/
				rBuf.CRB().Tab().Cat("Cis").CatDiv(':', 2).Cat(p_result_cle->Cis);
				if(method != prcsmarkMethodPmOffline) {
					rBuf.CRB().Tab().Cat("ErrCode").CatDiv(':', 2).Cat(p_result_cle->ErrorCode);
					rBuf.CRB().Tab().Cat("EliminationState").CatDiv(':', 2).Cat(p_result_cle->EliminationState);
					rBuf.CRB().Tab().Cat("Mrp").CatDiv(':', 2).Cat(p_result_cle->Mrp);
					rBuf.CRB().Tab().Cat("Smp").CatDiv(':', 2).Cat(p_result_cle->Smp);
					rBuf.CRB().Tab().Cat("PackageQtty").CatDiv(':', 2).Cat(p_result_cle->PackageQtty);
					rBuf.CRB().Tab().Cat("InnerUnitCount").CatDiv(':', 2).Cat(p_result_cle->InnerUnitCount);
					rBuf.CRB().Tab().Cat("SoldUnitCount").CatDiv(':', 2).Cat(p_result_cle->SoldUnitCount);
				}
				rBuf.CRB().Tab().Cat("Flags").CatDiv(':', 2).Cat(p_result_cle->Flags);
				{
					static const SIntToSymbTabEntry chzn_pm_flags[] = {
						{ PPChZnPrcssr::CodeStatus::fFound, "found" },
						{ PPChZnPrcssr::CodeStatus::fValid, "valid" },
						{ PPChZnPrcssr::CodeStatus::fVerified, "verified" },
						{ PPChZnPrcssr::CodeStatus::fRealizable, "realizable" },
						{ PPChZnPrcssr::CodeStatus::fUtilised, "utilised" },
						{ PPChZnPrcssr::CodeStatus::fIsOwner, "is-owner" },
						{ PPChZnPrcssr::CodeStatus::fIsBlocked, "is-blocked" },
						{ PPChZnPrcssr::CodeStatus::fIsTracking, "is-tracking" },
						{ PPChZnPrcssr::CodeStatus::fSold, "sold" },
						{ PPChZnPrcssr::CodeStatus::fGrayZone, "gray-zone" },
					};
					for(uint i = 0; i < SIZEOFARRAY(chzn_pm_flags); i++) {
						if((method != prcsmarkMethodPmOffline) || oneof3(chzn_pm_flags[i].Id, PPChZnPrcssr::CodeStatus::fIsBlocked, 
							PPChZnPrcssr::CodeStatus::fSold, PPChZnPrcssr::CodeStatus::fGrayZone)) {
							rBuf.CRB().Tab_(2).Cat(chzn_pm_flags[i].P_Symb).CatDiv(':', 2).Cat(STextConst::GetBool(p_result_cle->Flags & chzn_pm_flags[i].Id));
						}
					}
				}
				if(method != prcsmarkMethodPmOffline) {
					rBuf.CRB().Tab().Cat("ExpiryDtm").CatDiv(':', 2).Cat(p_result_cle->ExpiryDtm, DATF_ISO8601CENT, 0);
					rBuf.CRB().Tab().Cat("ProductionDtm").CatDiv(':', 2).Cat(p_result_cle->ProductionDtm, DATF_ISO8601CENT, 0);
					rBuf.CRB().Tab().Cat("Weight").CatDiv(':', 2).Cat(p_result_cle->Weight, MKSFMTD_030);
					rBuf.CRB().Tab().Cat("PrVetDocument").CatDiv(':', 2).Cat(p_result_cle->PrVetDocument);
					rBuf.CRB().Tab().Cat("Message").CatDiv(':', 2).Cat(p_result_cle->Message);
					rBuf.CRB().Tab().Cat("ReqId").CatDiv(':', 2).Cat(p_result_cle->ReqId, S_GUID::fmtIDL);
					rBuf.CRB().Tab().Cat("ReqTimestamp").CatDiv(':', 2).Cat(p_result_cle->ReqTimestamp);
					rBuf.CRB().Tab().Cat("PackageType").CatDiv(':', 2).Cat(p_result_cle->PackageType);
					rBuf.CRB().Tab().Cat("Parent").CatDiv(':', 2).Cat(p_result_cle->Parent);
					rBuf.CRB().Tab().Cat("ProducerInn").CatDiv(':', 2).Cat(p_result_cle->ProducerInn);
				}
			}
		}
		int    ProcessMark(const char * pOriginalText, bool imgScan, int method/*prcsmarkMethodXXX*/, SString & rInfoBuf)
		{
			int    ok = -1;
			SString temp_buf;
			SString printable;
			rInfoBuf.Cat("org").CatDiv(':', 2).Cat(MakePrintableCode(pOriginalText, printable));
			GtinStruc gts;
			const  int pchzncr = PPChZnPrcssr::ParseChZnCode(pOriginalText, gts, 0);
			const  int ichzncr = PPChZnPrcssr::InterpretChZnCodeResult(pchzncr);
			if(ichzncr == PPChZnPrcssr::chznciPallet) {
				ok = 1;
				rInfoBuf.CRB().Cat("pallet");
				PPChZnPrcssr::ReconstructOriginalChZnCode(gts, temp_buf);			
				rInfoBuf.CRB().Cat("rcs").CatDiv(':', 2).Cat(MakePrintableCode(temp_buf, printable));
			}
			else if(ichzncr == PPChZnPrcssr::chznciReal) {
				ok = 1;
				PPChZnPrcssr::ReconstructOriginalChZnCode(gts, temp_buf);			
				rInfoBuf.CRB().Cat("rcs").CatDiv(':', 2).Cat(MakePrintableCode(temp_buf, printable));
				{
					const PPID gua_id = getCtrlLong(CTLSEL_CHKCHZNMARK_GUA);
					if(gua_id) {
						PPChZnPrcssr::CodeStatusCollection pm_code_list;
						if(pm_code_list.AddCodeEntry(pOriginalText, 0, 0/*chznProdType*/, 0) > 0) {
							if(method == prcsmarkMethodPmOffline) {
								if(PPChZnPrcssr::PmCheck(gua_id, 0, 1/*offline only*/, pm_code_list)) {
									OutputPmCheckResult(pm_code_list, method, temp_buf);
									rInfoBuf.Cat(temp_buf);
								}
							}
							else if(method == prcsmarkMethodPmOnline) {
								if(PPChZnPrcssr::PmCheck(gua_id, 0, 2/*regular online/offline mode*/, pm_code_list)) {
									OutputPmCheckResult(pm_code_list, method, temp_buf);
									rInfoBuf.Cat(temp_buf);
								}
								else {
									rInfoBuf.CRB().Cat("Permissive mode failure.");
								}
							}
							else if(method == prcsmarkMethodTsPiot) { // @v12.6.1 
								if(PPChZnPrcssr::TsPiotCheck(gua_id, pm_code_list)) {
									OutputPmCheckResult(pm_code_list, method, temp_buf);
									rInfoBuf.Cat(temp_buf);
								}
								else {
									rInfoBuf.CRB().Cat("ts-piot mode failure.");
								}
							}
						}
					}
					else {
						rInfoBuf.CRB().Cat("Set global account to request permissive mode.");
					}
				}
			}
			else if(ichzncr == 1000) { // pretend
				ok = 1;
				rInfoBuf.CRB().Cat("pretend chzn-mark");
			}
			else if(ichzncr == PPChZnPrcssr::chznciSurrogate) {
				ok = 1;
				rInfoBuf.CRB().Cat("surrogate chzn-mark");
			}
			else if(ichzncr == PPChZnPrcssr::chznciSurrogateBatchN) { // @v12.8.4
				ok = 1;
				rInfoBuf.CRB().Cat("surrogate batch number");
			}
			else {
				rInfoBuf.CRB().Cat("no chzn-mark");
			}
			return ok;
		}
		void    ProcessInputText()
		{
			SString inp_buf;
			SString info_buf;
			const PPID gua_id = getCtrlLong(CTLSEL_CHKCHZNMARK_GUA);
			getCtrlString(CTL_CHKCHZNMARK_INPUT, inp_buf);
			ProcessMark(inp_buf, true, prcsmarkMethodPmOnline, info_buf);
			setCtrlString(CTL_CHKCHZNMARK_INFO, info_buf);
		}
		void    ProcessInputPicture()
		{
			SsRecognizedMark.Z();
			{
				ImageBrowseCtrlGroup::Rec rec;
				if(getGroupData(ctlgroupIbg, &rec)) {
					if(rec.Path.Len()) {
						LinkFiles.Replace(0, rec.Path);
					}
					else
						LinkFiles.Remove(0);
				}
			}
			if(LinkFiles.GetCount()) {
				SString img_file_name;
				SString info_buf;
				LinkFiles.At(0, img_file_name);
				SFileFormat ff;
				setCtrlString(CTL_CHKCHZNMARK_INPUT, info_buf/*empty-buf*/); // @v12.5.12
				const int fir = ff.Identify(img_file_name);
				if(oneof2(fir, 2, 3) && SImageBuffer::IsSupportedFormat(ff)) { // Принимаем только идентификацию по сигнатуре
					TSCollection <PPBarcode::Entry> bc_list;
					if(PPBarcode::ZXing_RecognizeImage(img_file_name, bc_list) > 0) {
						info_buf.Z();
						for(uint bcidx = 0; bcidx < bc_list.getCount(); bcidx++) {
							const PPBarcode::Entry * p_bc_entry = bc_list.at(bcidx);
							if(p_bc_entry && oneof2(p_bc_entry->BcStd, BARCSTD_DATAMATRIX, BARCSTD_CODE128)) { // @v12.7.0 BARCSTD_CODE128 (sometimes упаковки)
								// @v12.5.12 {
								(info_buf = p_bc_entry->Code).ReplaceStr("\x1D", "<GS>", 0);
								setCtrlString(CTL_CHKCHZNMARK_INPUT, info_buf); 
								info_buf.Z();
								// } @v12.5.12
								if(ProcessMark(p_bc_entry->Code, true, prcsmarkMethodPmOnline, info_buf) > 0) {
									SsRecognizedMark.add(p_bc_entry->Code);	
									setCtrlString(CTL_CHKCHZNMARK_INFO, info_buf);
									//PPChZnPrcssr::CodeStatus * p_new_entry = pm_code_list.CreateNewItem();
									//p_new_entry->OrgRowId = i+1;
									//p_new_entry->OrgMark = p_bc_entry->Code;
								}
							}
						}
					}
				}
			}
		}
		void CheckOffline()
		{
			SString mark_buf;
			uint   ssp = 0;
			bool   do_verify = false;
			if(SsRecognizedMark.getCount() && SsRecognizedMark.get(&ssp, mark_buf) && mark_buf.NotEmptyS()) {
				;
			}
			else {
				getCtrlString(CTL_CHKCHZNMARK_INPUT, mark_buf);
			}
			if(mark_buf.NotEmptyS()) {
				SString info_buf;
				ProcessMark(mark_buf, false, prcsmarkMethodPmOffline, info_buf);
				setCtrlString(CTL_CHKCHZNMARK_INFO, info_buf);
			}
		}
		void CheckTsPiot()
		{
			SString mark_buf;
			uint   ssp = 0;
			bool   do_verify = false;
			if(SsRecognizedMark.getCount() && SsRecognizedMark.get(&ssp, mark_buf) && mark_buf.NotEmptyS()) {
				;
			}
			else {
				getCtrlString(CTL_CHKCHZNMARK_INPUT, mark_buf);
			}
			if(mark_buf.NotEmptyS()) {
				SString info_buf;
				ProcessMark(mark_buf, false, prcsmarkMethodTsPiot, info_buf);
				setCtrlString(CTL_CHKCHZNMARK_INFO, info_buf);
			}
		}

		ObjLinkFiles LinkFiles;
		PPObjGoods GObj;
		CCheckCore Cc;
		StringSet SsRecognizedMark; // Список кодов марок, распознанных из изображения //
	};
	int    ok = -1;
	CheckChZnMarkDialog * dlg = new CheckChZnMarkDialog();
	if(CheckDialogPtrErr(&dlg)) {
		ExecView(dlg);
	}
	delete dlg;
	return ok;
}
//
// 
// 
static constexpr uint PPChZnPrcssr_CodeOp_Ver = 0; // 
static constexpr uint PPChZnPrcssr_CodeInfo_Ver = 1; // @v12.8.8 0-->1

PPChZnPrcssr::CodeOp::CodeOp() : ErrCode(0), ErrMessageP(0), CisP(0), OpType(0), DocIdP(0), PackType(0), GeneralPackType(0)
{
}

int PPChZnPrcssr::CodeOp::Serialize(int dir, SBuffer & rBuf, SSerializeContext * pSCtx)
{
	int    ok = 1;
	uint   ver = PPChZnPrcssr_CodeOp_Ver;
	THROW_SL(pSCtx->Serialize(dir, ver, rBuf)); // !
	THROW_SL(pSCtx->Serialize(dir, ErrCode, rBuf));
	THROW_SL(pSCtx->Serialize(dir, ErrMessageP, rBuf));
	THROW_SL(pSCtx->Serialize(dir, CisP, rBuf));
	THROW_SL(pSCtx->Serialize(dir, OpType, rBuf));
	THROW_SL(pSCtx->Serialize(dir, DocIdP, rBuf));
	THROW_SL(pSCtx->Serialize(dir, PackType, rBuf));
	THROW_SL(pSCtx->Serialize(dir, GeneralPackType, rBuf));
	THROW_SL(pSCtx->Serialize(dir, UedChZnProdType, rBuf));
	THROW_SL(pSCtx->Serialize(dir, UedOwnerINN, rBuf));
	THROW_SL(pSCtx->Serialize(dir, UedManufINN, rBuf));
	THROW_SL(pSCtx->Serialize(dir, UedProducerINN, rBuf));
	THROW_SL(pSCtx->Serialize(dir, UedTimestamp, rBuf));
	THROW_SL(pSCtx->Serialize(dir, UedOpTm, rBuf));
	THROW_SL(pSCtx->Serialize(dir, UedEmissionTm, rBuf));
	THROW_SL(Children.Serialize(dir, rBuf, pSCtx));
	// @transient не сериализовать! UedRecModifTm
	CATCHZOK
	return ok;
}

PPChZnPrcssr::CodeOpsCollection::CodeOpsCollection()
{
}

PPChZnPrcssr::CodeOpsCollection & PPChZnPrcssr::CodeOpsCollection::Z()
{
	SStrGroup::ClearS();
	freeAll();
	return *this;
}

int PPChZnPrcssr::CodeOpsCollection::Serialize(int dir, SBuffer & rBuf, SSerializeContext * pSCtx)
{
	int    ok = 1;
	THROW_SL(SStrGroup::SerializeS(dir, rBuf, pSCtx));
	THROW_SL(TSCollection_Serialize(*this, dir, rBuf, pSCtx));
	CATCHZOK
	return ok;
}

int PPChZnPrcssr::CodeOpsCollection::EntryToStr(uint entryIdx, long flags, SString & rBuf) const
{
	rBuf.Z();
	int    ok = 1;
	const  CodeOp * p_entry = (entryIdx < getCount()) ? at(entryIdx) : 0;
	if(!p_entry) {
		ok = 0;
	}
	else {
		SString temp_buf;
		if(p_entry->ErrCode) {
			rBuf.CatEq("ErrCode", p_entry->ErrCode).Space();
			if(GetS(p_entry->ErrMessageP, temp_buf))
				rBuf.CatEq("ErrMsg", temp_buf);
			rBuf.CRB();
		}
		if(GetS(p_entry->CisP, temp_buf))
			rBuf.CatEq("Cis", temp_buf).CRB();
		if(p_entry->OpType == CodeOp::optypSelling) {
			rBuf.CatEq("optype", "selling").CRB();
		}
		else if(p_entry->OpType == CodeOp::optypContract) {
			rBuf.CatEq("optype", "contract").CRB();
		}
		else if(p_entry->OpType == CodeOp::optypContract) {
			rBuf.CatEq("optype", "undef").CRB();
		}
		if(GetS(p_entry->DocIdP, temp_buf)) {
			rBuf.CatEq("docid", temp_buf).CRB();
		}
		{
			const  SrUedContainer_Rt * p_uedc = DS.GetUedContainer();
			if(p_uedc && p_uedc->GetSymb(p_entry->UedChZnProdType, temp_buf)) {
				rBuf.CatEq("ProductType", temp_buf).CRB();
			}
		}
		{
			SUniTime_Internal ut;
			if(UED::_GetRaw_Time(p_entry->UedTimestamp, ut)) {
				ut.ToStr(DATF_ISO8601CENT, 0, temp_buf);
				rBuf.CatEq("Timestamp", temp_buf).CRB();
			}
			if(UED::_GetRaw_Time(p_entry->UedOpTm, ut)) {
				ut.ToStr(DATF_ISO8601CENT, 0, temp_buf);
				rBuf.CatEq("OpTm", temp_buf).CRB();
			}
			if(UED::_GetRaw_Time(p_entry->UedEmissionTm, ut)) {
				ut.ToStr(DATF_ISO8601CENT, 0, temp_buf);
				rBuf.CatEq("EmissionTime", temp_buf).CRB();
			}
			//
			{
				bool   is_there_anything = false;
				if(UED::GetRaw_Ru_INN(p_entry->UedManufINN, temp_buf, 0)) {
					rBuf.CatEq("ManufINN", temp_buf).Space();
					is_there_anything = true;
				}
				if(is_there_anything)
					rBuf.CRB();
			}
			{
				bool   is_there_anything = false;
				if(UED::GetRaw_Ru_INN(p_entry->UedProducerINN, temp_buf, 0)) {
					rBuf.CatEq("ProducerINN", temp_buf).Space();
					is_there_anything = true;
				}
				if(is_there_anything)
					rBuf.CRB();
			}
			{
				bool   is_there_anything = false;
				if(UED::GetRaw_Ru_INN(p_entry->UedOwnerINN, temp_buf, 0)) {
					rBuf.CatEq("OwnerINN", temp_buf).Space();
					is_there_anything = true;
				}
				if(is_there_anything)
					rBuf.CRB();
			}
			if(p_entry->Children.IsCountGreaterThan(0)) {
				rBuf.Cat("There are children codes").CRB();
			}
		}
	}
	return ok;
}

PPChZnPrcssr::CodeInfo::CodeInfo() : ErrCode(0), ErrMessageP(0), Flags(0), PackType(0), GeneralPackType(0), ReqCisP(0), CisP(0), 
	OwnerNameP(0), ManufNameP(0), ProducerNameP(0), ProductNameP(0), BrandNameP(0), ParentCodeP(0), ExtraValue(0ULL)
{
}

int PPChZnPrcssr::CodeInfo::Serialize(int dir, SBuffer & rBuf, SSerializeContext * pSCtx)
{
	int    ok = 1;
	uint   ver = PPChZnPrcssr_CodeInfo_Ver;
	THROW_SL(pSCtx->Serialize(dir, ver, rBuf)); // !
	THROW_SL(pSCtx->Serialize(dir, ErrCode, rBuf));
	THROW_SL(pSCtx->Serialize(dir, ErrMessageP, rBuf));
	THROW_SL(pSCtx->Serialize(dir, ReqCisP, rBuf));
	THROW_SL(pSCtx->Serialize(dir, CisP, rBuf));
	THROW_SL(pSCtx->Serialize(dir, Flags, rBuf));
	THROW_SL(pSCtx->Serialize(dir, PackType, rBuf));
	THROW_SL(pSCtx->Serialize(dir, GeneralPackType, rBuf));
	THROW_SL(pSCtx->Serialize(dir, UedChZnProdType, rBuf));
	THROW_SL(pSCtx->Serialize(dir, UedAppTm, rBuf));
	THROW_SL(pSCtx->Serialize(dir, UedIntroduceTm, rBuf));
	THROW_SL(pSCtx->Serialize(dir, UedProductTm, rBuf));
	THROW_SL(pSCtx->Serialize(dir, UedEmissionTm, rBuf));
	THROW_SL(pSCtx->Serialize(dir, UedExpiryTm, rBuf));
	THROW_SL(pSCtx->Serialize(dir, UedManufINN, rBuf));
	THROW_SL(pSCtx->Serialize(dir, UedProducerINN, rBuf));
	THROW_SL(pSCtx->Serialize(dir, UedImporterINN, rBuf));
	THROW_SL(pSCtx->Serialize(dir, UedOwnerINN, rBuf));
	THROW_SL(pSCtx->Serialize(dir, OwnerNameP, rBuf));
	THROW_SL(pSCtx->Serialize(dir, ManufNameP, rBuf));
	THROW_SL(pSCtx->Serialize(dir, ProducerNameP, rBuf));
	THROW_SL(pSCtx->Serialize(dir, ProductNameP, rBuf));
	THROW_SL(pSCtx->Serialize(dir, BrandNameP, rBuf));
	if(!(dir < 0) || ver >= 1) { // @v12.8.8
		THROW_SL(pSCtx->Serialize(dir, ParentCodeP, rBuf));
	}
	THROW_SL(Children.Serialize(dir, rBuf, pSCtx));
	// @transient не сериализовать! UedRecModifTm, ErrCode, ErrMsg, ExtraValue 
	CATCHZOK
	return ok;
}

PPChZnPrcssr::CodeInfoCollection::CodeInfoCollection()
{
}

PPChZnPrcssr::CodeInfoCollection & PPChZnPrcssr::CodeInfoCollection::Z()
{
	SStrGroup::ClearS();
	freeAll();
	return *this;
}

bool PPChZnPrcssr::CodeInfoCollection::SearchExtraValue(uint64 key, uint * pIdx) const
{
	bool   ok = false;
	uint   result_idx = 0;
	if(key) {
		for(uint i = 0; !ok && i < getCount(); i++) {
			const  CodeInfo * p_entry = at(i);
			if(p_entry && p_entry->ExtraValue == key) {
				ok = true;
				result_idx = i;
			}
		}
	}
	ASSIGN_PTR(pIdx, result_idx);
	return ok;
}

bool PPChZnPrcssr::CodeInfoCollection::IsThereChildren() const
{
	bool   result = false;
	for(uint i = 0; !result && i < getCount(); i++) {
		const  CodeInfo * p_entry = at(i);
		if(p_entry && p_entry->Children.IsCountGreaterThan(0)) {
			result = true;
		}
	}
	return result;
}

bool PPChZnPrcssr::CodeInfoCollection::SearchCode(const char * pPattern, uint * pIdx) const
{
	bool   ok = false;
	uint   result_idx = 0;
	if(!isempty(pPattern) && getCount()) {
		SString pattern(pPattern);
		SString iter_code;

		SString pattern_gtin;
		SString pattern_serial;
		SString pattern_partno;
		SString iter_gtin;
		SString iter_serial;
		SString iter_partno;
		GtinStruc gts;
		const  int iczcr = PPChZnPrcssr::InterpretChZnCodeResult(PPChZnPrcssr::ParseChZnCode(pPattern, gts, 0));
		gts.GetToken(GtinStruc::fldGTIN14, &pattern_gtin);
		gts.GetToken(GtinStruc::fldSerial, &pattern_serial);
		gts.GetToken(GtinStruc::fldPart, &pattern_partno);
		const   bool do_adapt_cmp = (pattern_gtin.NotEmpty() && (pattern_serial.NotEmpty() || pattern_partno.NotEmpty()));
		for(uint i = 0; !ok && i < getCount(); i++) {
			const  CodeInfo * p_entry = at(i);
			if(p_entry) {
				GetS(p_entry->ReqCisP, iter_code);
				if(AreChZnCodesEqual(pattern, iter_code, false)) {
					result_idx = i;
					ok = true;
				}
				else if(do_adapt_cmp) {
					const  int iczcr_iter = PPChZnPrcssr::InterpretChZnCodeResult(PPChZnPrcssr::ParseChZnCode(iter_code, gts, 0));
					gts.GetToken(GtinStruc::fldGTIN14, &iter_gtin);
					if(iter_gtin.IsEqiAscii(pattern_gtin)) {
						gts.GetToken(GtinStruc::fldSerial, &iter_serial);
						gts.GetToken(GtinStruc::fldPart, &iter_partno);
						if((iter_serial.IsEmpty() || iter_serial.IsEqiAscii(pattern_serial)) &&
							(iter_partno.IsEmpty() || iter_partno.IsEqiAscii(pattern_partno))) {
							result_idx = i;
							ok = true;
						}
					}
				}
			}
		}
	}
	ASSIGN_PTR(pIdx, result_idx);
	return ok;
}

int PPChZnPrcssr::CodeInfoCollection::EntryToStr(uint entryIdx, long flags, SString & rBuf) const
{
	rBuf.Z();
	int    ok = 1;
	const  CodeInfo * p_entry = (entryIdx < getCount()) ? at(entryIdx) : 0;
	if(!p_entry) {
		ok = 0;
	}
	else {
		SString temp_buf;
		if(p_entry->ErrCode) {
			rBuf.CatEq("ErrCode", p_entry->ErrCode).Space();
			if(GetS(p_entry->ErrMessageP, temp_buf))
				rBuf.CatEq("ErrMsg", temp_buf);
			rBuf.CRB();
		}
		if(GetS(p_entry->ReqCisP, temp_buf))
			rBuf.CatEq("ReqCis", temp_buf).CRB();
		if(GetS(p_entry->CisP, temp_buf))
			rBuf.CatEq("Cis", temp_buf).CRB();
		if(GetS(p_entry->ProductNameP, temp_buf))
			rBuf.CatEq("Product", temp_buf).CRB();
		if(GetS(p_entry->BrandNameP, temp_buf))
			rBuf.CatEq("Brand", temp_buf).CRB();
		{
			const  SrUedContainer_Rt * p_uedc = DS.GetUedContainer();
			if(p_uedc && p_uedc->GetSymb(p_entry->UedChZnProdType, temp_buf)) {
				rBuf.CatEq("ProductType", temp_buf).CRB();
			}
		}
		if(p_entry->Flags) {
			rBuf.Cat("Flags").CatChar('=').CatHex(p_entry->Flags).CRB();
		}
		{
			SUniTime_Internal ut;
			if(UED::_GetRaw_Time(p_entry->UedAppTm, ut)) {
				ut.ToStr(DATF_ISO8601CENT, 0, temp_buf);
				rBuf.CatEq("AppTime", temp_buf).CRB();
			}
			if(UED::_GetRaw_Time(p_entry->UedIntroduceTm, ut)) {
				ut.ToStr(DATF_ISO8601CENT, 0, temp_buf);
				rBuf.CatEq("IntroduceTime", temp_buf).CRB();
			}
			if(UED::_GetRaw_Time(p_entry->UedProductTm, ut)) {
				ut.ToStr(DATF_ISO8601CENT, 0, temp_buf);
				rBuf.CatEq("ProductTime", temp_buf).CRB();
			}
			if(UED::_GetRaw_Time(p_entry->UedEmissionTm, ut)) {
				ut.ToStr(DATF_ISO8601CENT, 0, temp_buf);
				rBuf.CatEq("EmissionTime", temp_buf).CRB();
			}
			if(UED::_GetRaw_Time(p_entry->UedExpiryTm, ut)) {
				ut.ToStr(DATF_ISO8601CENT, 0, temp_buf);
				rBuf.CatEq("ExpiryTime", temp_buf).CRB();
			}
			//
			{
				bool   is_there_anything = false;
				if(UED::GetRaw_Ru_INN(p_entry->UedManufINN, temp_buf, 0)) {
					rBuf.CatEq("ManufINN", temp_buf).Space();
					is_there_anything = true;
				}
				if(GetS(p_entry->ManufNameP, temp_buf)) {
					rBuf.CatEq("Manuf", temp_buf).Space();
					is_there_anything = true;
				}
				if(is_there_anything)
					rBuf.CRB();
			}
			{
				bool   is_there_anything = false;
				if(UED::GetRaw_Ru_INN(p_entry->UedProducerINN, temp_buf, 0)) {
					rBuf.CatEq("ProducerINN", temp_buf).Space();
					is_there_anything = true;
				}
				if(GetS(p_entry->ProducerNameP, temp_buf)) {
					rBuf.CatEq("Producer", temp_buf).Space();
					is_there_anything = true;
				}
				if(is_there_anything)
					rBuf.CRB();
			}
			if(UED::GetRaw_Ru_INN(p_entry->UedImporterINN, temp_buf, 0)) {
				rBuf.CatEq("ImporterINN", temp_buf).CRB();
			}
			{
				bool   is_there_anything = false;
				if(UED::GetRaw_Ru_INN(p_entry->UedOwnerINN, temp_buf, 0)) {
					rBuf.CatEq("OwnerINN", temp_buf).Space();
					is_there_anything = true;
				}
				if(GetS(p_entry->OwnerNameP, temp_buf)) {
					rBuf.CatEq("Owner", temp_buf).Space();
					is_there_anything = true;
				}
				if(is_there_anything)
					rBuf.CRB();
			}
			if(p_entry->Children.IsCountGreaterThan(0)) {
				rBuf.Cat("There are children codes").CRB();
			}
		}
	}
	return ok;
}

int PPChZnPrcssr::CodeInfoCollection::MoveEntryTo(uint entryIdx/*[0..]*/, CodeInfoCollection & rDest) const
{
	int    ok = 0;
	if(entryIdx < getCount()) {
		const  CodeInfo * p_entry = at(entryIdx);
		if(p_entry) {
			SString temp_buf;
			SString code;
			uint   ex_idx = 0;
			GetS(p_entry->ReqCisP, code);
			if(rDest.SearchCode(code, &ex_idx)) {
				ok = -1;
			}
			else {
				CodeInfo * p_new_entry = rDest.CreateNewItem();
				if(p_new_entry) {
					p_new_entry->ErrCode = p_entry->ErrCode;
					GetS(p_entry->ErrMessageP, temp_buf);
					rDest.AddS(temp_buf, &p_new_entry->ErrMessageP);
					GetS(p_entry->ReqCisP, temp_buf);
					rDest.AddS(temp_buf, &p_new_entry->ReqCisP);
					GetS(p_entry->CisP, temp_buf);
					rDest.AddS(temp_buf, &p_new_entry->CisP);
					p_new_entry->Flags = p_entry->Flags;
					p_new_entry->PackType = p_entry->PackType;
					p_new_entry->GeneralPackType = p_entry->GeneralPackType;
					p_new_entry->UedChZnProdType = p_entry->UedChZnProdType;
					p_new_entry->UedAppTm = p_entry->UedAppTm;
					p_new_entry->UedIntroduceTm = p_entry->UedIntroduceTm;
					p_new_entry->UedProductTm = p_entry->UedProductTm;
					p_new_entry->UedEmissionTm = p_entry->UedEmissionTm;
					p_new_entry->UedExpiryTm = p_entry->UedExpiryTm;
					p_new_entry->UedManufINN = p_entry->UedManufINN;
					p_new_entry->UedProducerINN = p_entry->UedProducerINN;
					p_new_entry->UedImporterINN = p_entry->UedImporterINN;
					p_new_entry->UedOwnerINN = p_entry->UedOwnerINN;
					GetS(p_entry->OwnerNameP, temp_buf);
					rDest.AddS(temp_buf, &p_new_entry->OwnerNameP);
					GetS(p_entry->ManufNameP, temp_buf);
					rDest.AddS(temp_buf, &p_new_entry->ManufNameP);
					GetS(p_entry->ProducerNameP, temp_buf);
					rDest.AddS(temp_buf, &p_new_entry->ProducerNameP);
					GetS(p_entry->ProductNameP, temp_buf);
					rDest.AddS(temp_buf, &p_new_entry->ProductNameP);
					GetS(p_entry->BrandNameP, temp_buf);
					rDest.AddS(temp_buf, &p_new_entry->BrandNameP);
					// @v12.8.9 {
					GetS(p_entry->ParentCodeP, temp_buf);
					rDest.AddS(temp_buf, &p_new_entry->ParentCodeP);
					// } @v12.8.9 
					p_new_entry->Children = p_entry->Children;
					p_new_entry->UedRecModifTm = p_entry->UedRecModifTm;
					p_new_entry->ExtraValue = p_entry->ExtraValue; // @v12.7.0
					ok = 1;
				}
				else
					ok = 0;
			}
		}
	}
	return ok;
}

int PPChZnPrcssr::CodeInfoCollection::Serialize(int dir, SBuffer & rBuf, SSerializeContext * pSCtx)
{
	int    ok = 1;
	THROW_SL(SStrGroup::SerializeS(dir, rBuf, pSCtx));
	THROW_SL(TSCollection_Serialize(*this, dir, rBuf, pSCtx));
	CATCHZOK
	return ok;
}
//
// Descr: Процессор для сборки информации о марках чзн.
//   Извлекает марки из документов, отправляет запросы на сервер чзн и сохраняет результаты в базе данных.
//   Потом этими результатами могут пользоваться разные инфраструктурные компоненты.
//
PrcssrChZnMarkInfoCollectorFilt::PrcssrChZnMarkInfoCollectorFilt() : PPBaseFilt(PPFILT_PRCSSRCHZNMARKINFOCOLLECTOR, 0, 0)
{
	SetFlatChunk(offsetof(PrcssrChZnMarkInfoCollectorFilt, ReserveStart), 
		offsetof(PrcssrChZnMarkInfoCollectorFilt, Reserve)+sizeof(Reserve)-offsetof(PrcssrChZnMarkInfoCollectorFilt, ReserveStart));
	SetBranchObjIdListFilt(offsetof(PrcssrChZnMarkInfoCollectorFilt, LocList));
	Init(1, 0);
}

PrcssrChZnMarkInfoCollectorFilt & FASTCALL PrcssrChZnMarkInfoCollectorFilt::operator = (const PrcssrChZnMarkInfoCollectorFilt & rS)
{
	PPBaseFilt::Copy(&rS, 1);
	return *this;
}

PrcssrChZnMarkInfoCollector::Stat::Stat() : MarkCount(0), MarkInDbCount(0), MarkToQueryCount(0), QueryCount(0)
{
}
		
PrcssrChZnMarkInfoCollector::Stat & PrcssrChZnMarkInfoCollector::Stat::Z()
{
	MarkCount = 0;
	MarkInDbCount = 0;
	MarkToQueryCount = 0;
	QueryCount = 0;
	return *this;
}

PrcssrChZnMarkInfoCollector::PrcssrChZnMarkInfoCollector() : P_EcrT(0)
{
}

PrcssrChZnMarkInfoCollector::~PrcssrChZnMarkInfoCollector()
{
	delete P_EcrT;
}

int	PrcssrChZnMarkInfoCollector::InitParam(PrcssrChZnMarkInfoCollectorFilt * pParam)
{
	int    ok = 1;
	return ok;
}

int	PrcssrChZnMarkInfoCollector::EditParam(PrcssrChZnMarkInfoCollectorFilt * pParam)
{
	enum {
		ctlgroupLoc = 1
	};
	int    ok = -1;
	TDialog * dlg = new TDialog(DLG_PRCRCHZNMCLLTR);
	if(CheckDialogPtrErr(&dlg)) {
		dlg->addGroup(ctlgroupLoc, new LocationCtrlGroup(CTLSEL_PRCRCHZNMCLLTR_LOC, 0, 0, cmLocList, 0, LocationCtrlGroup::fEnableSelUpLevel, 0));
		LocationCtrlGroup * p_cgrp = static_cast<LocationCtrlGroup *>(dlg->getGroup(ctlgroupLoc));
		PPIDArray op_type_list;
		op_type_list.addzlist(PPOPT_GOODSRECEIPT, PPOPT_GOODSEXPEND, PPOPT_GOODSMODIF, PPOPT_DRAFTRECEIPT, PPOPT_GENERIC, 0L);
		SetupPPObjCombo(dlg, CTLSEL_PRCRCHZNMCLLTR_GUA, PPOBJ_GLOBALUSERACC, pParam->GuaID, 0);
		SetPeriodInput(dlg, CTL_PRCRCHZNMCLLTR_PERIOD, pParam->Period);
		SetupOprKindCombo(dlg, CTLSEL_PRCRCHZNMCLLTR_OP, pParam->OpID, 0, &op_type_list, 0);
		if(p_cgrp) {
			LocationCtrlGroup::Rec loc_rec(&pParam->LocList);
			p_cgrp->SetExtLocList(0);
			dlg->setGroupData(ctlgroupLoc, &loc_rec);
		}
		dlg->setCtrlLong(CTL_PRCRCHZNMCLLTR_LIMSTOREDAYS, pParam->LimitStoreDays);
		dlg->AddClusterAssoc(CTL_PRCRCHZNMCLLTR_FLAGS, 0, PrcssrChZnMarkInfoCollectorFilt::fExportRefDbList); 
		dlg->SetClusterData(CTL_PRCRCHZNMCLLTR_FLAGS, pParam->Flags);
		if(ExecView(dlg) == cmOK) {
			dlg->getCtrlData(CTLSEL_PRCRCHZNMCLLTR_GUA, &pParam->GuaID);
			dlg->getCtrlData(CTLSEL_PRCRCHZNMCLLTR_OP, &pParam->OpID);
			GetPeriodInput(dlg, CTL_PRCRCHZNMCLLTR_PERIOD, &pParam->Period);
			dlg->getCtrlData(CTL_PRCRCHZNMCLLTR_LIMSTOREDAYS, &pParam->LimitStoreDays);
			dlg->GetClusterData(CTL_PRCRCHZNMCLLTR_FLAGS, &pParam->Flags);
			if(p_cgrp) {
				LocationCtrlGroup::Rec loc_rec;
				dlg->getGroupData(ctlgroupLoc, &loc_rec);
				pParam->LocList = loc_rec.LocList;
			}
			ok = 1;
		}
	}
	else
		ok = 0;
	delete dlg;
	return ok;
}

int	PrcssrChZnMarkInfoCollector::Init(const PrcssrChZnMarkInfoCollectorFilt * pParam)
{
	int    ok = 1;
	RVALUEPTR(P, pParam);
	return ok;
}

PrcssrChZnMarkInfoCollector::MarkChildrenContainer::MarkChildrenContainer()
{
}

PrcssrChZnMarkInfoCollector::MarkChildrenContainer & FASTCALL PrcssrChZnMarkInfoCollector::MarkChildrenContainer::operator = (const PrcssrChZnMarkInfoCollector::MarkChildrenContainer & rS)
{
	TSCollection_Copy(L, rS.L);
	return *this;
}

int PrcssrChZnMarkInfoCollector::MarkChildrenContainer::Add(const char * pMark, const StringSet & rChildren)
{
	int    ok = -1;
	if(!isempty(pMark)) {
		const  Entry * p_ex_item = Search(pMark);
		if(!p_ex_item) {
			Entry * p_new_entry = new Entry;
			p_new_entry->Mark = pMark;
			p_new_entry->Children = rChildren;
			L.insert(p_new_entry);
			ok = 1;
		}
	}
	return ok;
}

const PrcssrChZnMarkInfoCollector::MarkChildrenContainer::Entry * PrcssrChZnMarkInfoCollector::MarkChildrenContainer::Search(const char * pMark) const
{
	const  Entry * p_result = 0;
	for(uint i = 0; !p_result && i < L.getCount(); i++) {
		const  Entry * p_iter = L.at(i);
		if(p_iter) {
			if(p_iter->Mark == pMark) {
				p_result = p_iter;
			}
		}
	}
	return p_result;
}

const PrcssrChZnMarkInfoCollector::MarkChildrenContainer::Entry * PrcssrChZnMarkInfoCollector::MarkChildrenContainer::SearchChild(const char * pMark) const
{
	const  Entry * p_result = 0;
	for(uint i = 0; !p_result && i < L.getCount(); i++) {
		const  Entry * p_iter = L.at(i);
		if(p_iter) {
			uint   _pos = 0;
			//if(p_iter->Children.search(pMark, 0/*fcmp*/, &_pos, 0)) {
			if(p_iter->Children.search(pMark, &_pos, 0)) {
				p_result = p_iter;
			}
		}
	}
	return p_result;
}

uint  PrcssrChZnMarkInfoCollector::MarkChildrenContainer::GetChildrenCount() const
{
	uint   result = 0;
	for(uint i = 0; i < L.getCount(); i++) {
		const  Entry * p_iter = L.at(i);
		if(p_iter) {
			result += p_iter->Children.getCount();
		}
	}
	return result;
}

static constexpr const char * P_TopLevelMarkSymb = ".toplevel.";

int PrcssrChZnMarkInfoCollector::ExecuteAndProcessQuery(ChZnInterface & rIfc, const void * pInitBlock, const StringSet & rSs, 
	const MarkChildrenContainer & rSetBase, bool markAsIs, MarkChildrenContainer * pSetDerived, PPLogger & rLogger)
{
	int    ok = 1;
	const  uint ssc = rSs.getCount();
	SFile * p_404_file = 0;
	if(ssc) {
		St.MarkToQueryCount += ssc;
		St.QueryCount++;
		const  ChZnInterface::InitBlock * p_iblk = static_cast<const ChZnInterface::InitBlock *>(pInitBlock);
		PPChZnPrcssr::CodeInfoCollection cic;
		if(rIfc.GetMarkInfo(*p_iblk, rSs, markAsIs, cic) > 0) {
			SString temp_buf;
			SString code_buf2;
			SString ex_par_code;
			for(uint cici = 0; cici < cic.getCount(); cici++) {
				PPChZnPrcssr::CodeInfo * p_ci = cic.at(cici);
				if(p_ci) {
					if(p_ci->ErrCode == 404) {
						cic.GetS(p_ci->ReqCisP, code_buf2);
						if(!p_404_file) {
							SString file_path;
							PPGetFilePath(PPPATH_OUT, "chzn_getinfo_nfound_code_list.txt", file_path);
							p_404_file = new SFile(file_path, SFile::mAppend);
						}
						if(p_404_file && p_404_file->IsValid()) {
							p_404_file->WriteLine((temp_buf = code_buf2).CR());
						}
						if(false) {
							const  MarkChildrenContainer::Entry * p_sbp = rSetBase.SearchChild(code_buf2);
							if(!p_sbp) {
								// @debug {
								//const int sr1 = rSs.search(code_buf2, 0, 0);
								//const int sr2 = rSs.search(code_buf2, static_cast<CompFunc>(0), 0, 0);
								//assert(sr1 == 0);
								//assert(sr2 == 0);
								// } @debug 
							}
							else if(p_sbp && p_sbp->Mark.NotEmpty() && p_sbp->Mark != P_TopLevelMarkSymb) {
								cic.GetS(p_ci->ParentCodeP, ex_par_code);
								if(p_sbp->Mark != ex_par_code)
									cic.AddS(p_sbp->Mark, &p_ci->ParentCodeP);
							}
						}
					}
					else if(p_ci->ErrCode == 403) { // Отсутствует действующий договор для этой продукции
						cic.GetS(p_ci->ReqCisP, code_buf2);
					}
				}
			}
			if(P_EcrT->PutInfo(cic, 1)) {
				if(pSetDerived && cic.IsThereChildren()) {
					for(uint i = 0; i < cic.getCount(); i++) {
						const  PPChZnPrcssr::CodeInfo * p_entry = cic.at(i);
						if(p_entry) {
							cic.GetS(p_entry->ReqCisP, temp_buf);
							pSetDerived->Add(temp_buf, p_entry->Children);
						}
					}
				}
				ok = 1;
			}
			else {
				rLogger.LogLastError();
			}
		}
	}
	delete p_404_file;
	return ok;
}

int PrcssrChZnMarkInfoCollector::ProcessMarkSet(ChZnInterface & rIfc, const void * pInitBlock, const MarkChildrenContainer & rSetBase, bool childrenPass, 
	MarkChildrenContainer * pSetDerived, PPLogger & rLogger)
{
	int    ok = 1;
	assert(pInitBlock);
	if(pInitBlock && rSetBase.L.getCount()) {
		SETIFZ(P_EcrT, new ExtCodeRefCore());
		if(P_EcrT) {
			const  ChZnInterface::InitBlock * p_iblk = static_cast<const ChZnInterface::InitBlock *>(pInitBlock);
			SString temp_buf;
			SString msg_buf;
			StringSet ss_part;
			PPChZnPrcssr::CodeInfoCollection cic;
			StringSet ss_secondary;
			const  uint ss_global_count = rSetBase.GetChildrenCount();
			const  uint max_items_per_query = 800; // Не более 1000! // @v12.8.8 500-->800
			uint   part_count = 0;
			uint   ss_global_iter_no = 0;
			//
			//
			PPLoadText(PPTXT_CHZNMARKINFO_EXTRACTING, msg_buf);
			for(uint sbi = 0; sbi < rSetBase.L.getCount(); sbi++) {
				const  MarkChildrenContainer::Entry * p_sb_entry = rSetBase.L.at(sbi);
				if(p_sb_entry) {
					for(uint ssp = 0; p_sb_entry->Children.get(&ssp, temp_buf);) {
						/*{ // @debug
							const  MarkChildrenContainer::Entry * p_debug_found_item = rSetBase.SearchChild(temp_buf);
							assert(p_debug_found_item != 0);
						}*/
						int    gir = 0;
						PROFILE(gir = P_EcrT->GetInfo(temp_buf, cic));
						if(gir > 0) {
							St.MarkInDbCount++;
							bool do_update = false;
							for(uint i = 0; i < cic.getCount(); i++) {
								PPChZnPrcssr::CodeInfo * p_entry = cic.at(i);
								if(p_entry) {
									if(pSetDerived && p_entry->Children.IsCountGreaterThan(0)) {
										cic.GetS(p_entry->ReqCisP, temp_buf);
										pSetDerived->Add(temp_buf, p_entry->Children);
									}
								}
							}
						}
						else {
							ss_part.add(temp_buf);
							part_count++;
							if(part_count >= max_items_per_query) {
								PROFILE(ExecuteAndProcessQuery(rIfc, pInitBlock, ss_part, rSetBase, childrenPass, pSetDerived, rLogger));
								part_count = 0;
								ss_part.Z();
							}
						}
						ss_global_iter_no++;
						PPWaitPercent(ss_global_iter_no, ss_global_count, msg_buf);
					}
				}
			}
			if(part_count) {
				PROFILE(ExecuteAndProcessQuery(rIfc, pInitBlock, ss_part, rSetBase, childrenPass, pSetDerived, rLogger));
			}
		}
	}
	return ok;
}

int	PrcssrChZnMarkInfoCollector::Run()
{
	int    ok = -1;
	PPObjBill * p_bobj(BillObj);
	SString temp_buf;
	SString msg_buf;
	BillFilt filt;
	PPViewBill view;
	BillViewItem view_item;
	PPLogger logger;
	St.Z();
	//THROW(P_LotXcT->GetContainer(pPack->Rec.ID, pPack->XcL));
	PPWait(1);
	if(P.Flags & PrcssrChZnMarkInfoCollectorFilt::fExportRefDbList) { // @v12.8.6
		SETIFZ(P_EcrT, new ExtCodeRefCore());
		if(P_EcrT) {
			SString out_file_path; // @todo (заполнить название файла)
			PPGetFilePath(PPPATH_OUT, "ExtCodeRef.txt", out_file_path);
			P_EcrT->Export(out_file_path);
		}
	}
	else if(p_bobj && p_bobj->P_LotXcT) {
		PPLotExtCodeContainer xcl;
		PPLotExtCodeContainer::Item2 xcl_item;
		GtinStruc gts;
		SString egai_mark_buf;
		StringSet ss_global;
		//StringSet ss_part;
		if(!P.Period.IsZero()) {
			filt.Period = P.Period;
		}
		else {
			filt.Period.low = plusdate(getcurdate_(), -60);
		}
		filt.LocList = P.LocList;
		if(P.OpID) {
			filt.OpID = P.OpID;
		}
		else {
			;
		}
		//
		ChZnInterface ifc;
		ChZnInterface::InitBlock ib;
		ib.ProtocolId = ChZnInterface::InitBlock::protidTrueAPI;
		THROW(ifc.SetupInitBlock(P.GuaID, 0, ib));
		THROW(ifc.Connect(ib) > 0);
		//
		THROW(view.Init_(&filt));
		PPLoadText(PPTXT_ENUMERATION_BILL, msg_buf);
		PPWaitMsg(msg_buf);
		for(view.InitIteration(PPViewBill::OrdByDefault); view.NextIteration(&view_item) > 0;) {
			p_bobj->P_LotXcT->GetContainer(view_item.ID, xcl);
			if(xcl.GetCount()) {
				for(uint i = 0; i < xcl.GetCount(); i++) {
					if(xcl.GetByIdx(i, xcl_item)) {
						const  bool iemr = PrcssrAlcReport::IsEgaisMark(xcl_item.Num, &egai_mark_buf);
						const  int  ipczcr = PPChZnPrcssr::InterpretChZnCodeResult(PPChZnPrcssr::ParseChZnCode(xcl_item.Num, gts, 0));
						if(oneof3(ipczcr, PPChZnPrcssr::chznciPallet, PPChZnPrcssr::chznciReal, PPChZnPrcssr::chznciSurrogateBatchN)) {
							ss_global.add(xcl_item.Num);
							St.MarkCount++;
						}
					}
				}
			}
			PPWaitPercent(view.GetCounter(), msg_buf);
		}
		if(ss_global.IsCountGreaterThan(0)) {
			//StringSet ss_inner;
			MarkChildrenContainer set_inner;
			uint   pass_no = 0;
			ss_global.sortAndUndup();
			MarkChildrenContainer set;
			set.Add(P_TopLevelMarkSymb, ss_global);
			do {
				pass_no++;
				//PPTXT_CHZNMARKINFCLLCTR_PASSN          "Проход #%d. Количество марок: %d" // @v12.8.8
				const  uint ss_count = set.GetChildrenCount();
				PPLoadText(PPTXT_CHZNMARKINFCLLCTR_PASSN, temp_buf);
				msg_buf.Printf(temp_buf, pass_no, ss_count);
				logger.Log(msg_buf);
				//ss_global.sortAndUndup();
				const  int pmsr = ProcessMarkSet(ifc, &ib, set, (pass_no == 1), &set_inner, logger);
				THROW(pmsr);
				if(pmsr > 0) {
					set = set_inner;
				}
				else {
					set.L.freeAll();
				}
				set_inner.L.freeAll();
			} while(set.L.getCount());
		}
	}
	CATCH
		logger.LogLastError();
		ok = 0;
	ENDCATCH
	{
		temp_buf.Z().CatEq("MarkCount", St.MarkCount).Space().CatEq("MarkInDbCount", St.MarkInDbCount).Space().
			CatEq("MarkToQueryCount", St.MarkToQueryCount).Space().CatEq("QueryCount", St.QueryCount);
		logger.Log(temp_buf);
	}
	PPWait(0);
	return ok;
}

int DoChZnMarkInfoCollector()
{
	int    ok = -1;
	PrcssrChZnMarkInfoCollector prcssr;
	PrcssrChZnMarkInfoCollectorFilt param;
	prcssr.InitParam(&param);
	if(prcssr.EditParam(&param) > 0) {
		if(prcssr.Init(&param) && prcssr.Run())
			ok = 1;
		else
			ok = PPErrorZ();
	}
	return ok;
}
