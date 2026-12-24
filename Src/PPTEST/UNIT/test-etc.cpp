// TEST-ETC.CPP
// Copyright (c) A.Sobolev 2023, 2024, 2025, 2026
// @codepage UTF-8
// Модуль тестирования разных функций. В основном в процессе разработки.
//
#include <pp.h>
#pragma hdrstop
#include <combaseapi.h>
#include "..\slib\bzip3\include\libbz3.h"
#include "libsais.h"
#include "..\OSF\zstd\lib\include\divsufsort.h"
#include <wsctl.h>
//
//
//
SLTEST_R(ImportPo)
{
	// C:\Papyrus\Src\Rsrc\Data\iso-codes
	// C:\Papyrus\Src\Rsrc\Data\iso-codes\iso_15924
	SString temp_buf;
	SString path_buf;
	PoBlock blk(0);
	SDirEntry de;
	SString base_dir("/Papyrus/Src/Rsrc/Data/iso-codes/iso_15924/");
	(temp_buf = base_dir).Cat("*.po");
	for(SDirec sd(temp_buf); sd.Next(&de) > 0;) {
		if(!de.IsSelf() && !de.IsUpFolder() && (de.IsFolder() || de.IsFile())) {
			de.GetNameA(base_dir, temp_buf);
			SFsPath::NormalizePath(temp_buf, SFsPath::npfCompensateDotDot, path_buf);
			blk.Import(path_buf, 0, 0);
		}
	}
	blk.Finish();
	blk.Sort();
	{
		SJson * p_js = blk.ExportToJson();
		if(p_js) {
			p_js->ToStr(temp_buf);
			(path_buf = base_dir).SetLastDSlash().Cat("importpo-out-file.json");
			SFile f_out(path_buf, SFile::mWrite);
			f_out.Write(temp_buf.cptr(), temp_buf.Len());
		}
	}
	return CurrentStatus;
}

SLTEST_R(HASHTAB)
{
	SString in_buf;
	SString line_buf;
	{
		const uint test_iter_count = 1000000;
		const size_t ht_size_tab[] = { 10, 100, 1000, 100000 };
		for(uint hts_idx = 0; hts_idx < SIZEOFARRAY(ht_size_tab); hts_idx++) {
			size_t ht_size = ht_size_tab[hts_idx];
			uint   _count = 0;
			SStrCollection ptr_collection;
			PtrHashTable ht(ht_size);

			(in_buf = GetSuiteEntry()->InPath).SetLastSlash().Cat("email-list.txt");
			SFile inf(in_buf, SFile::mRead);
			THROW(SLCHECK_NZ(inf.IsValid()));
			while(inf.ReadLine(line_buf, SFile::rlfChomp)) {
				char * p_str = newStr(line_buf);
				THROW(SLCHECK_NZ(ptr_collection.insert(p_str)));
				//
				// Нечетные позиции вставляем в кэш, четные - нет
				//
				if(_count % 2) {
					THROW(SLCHECK_NZ(ht.Add(p_str, _count+1, 0)));
				}
				else {
					//
				}
				_count++;
			}
			THROW(SLCHECK_EQ(ptr_collection.getCount(), _count));
			for(uint i = 0; i < test_iter_count; i++) {
				uint idx = SLS.GetTLA().Rg.GetUniformInt(_count);
				THROW(SLCHECK_LT((long)idx, (long)_count));
				char * p_str = ptr_collection.at(idx);
				{
					uint val = 0;
					uint pos = 0;
					if(idx % 2) {
						SLCHECK_NZ(ht.Search(p_str, &val, &pos));
						void * ptr = ht.Get(pos);
						SLCHECK_NZ(ptr);
						SLCHECK_EQ(ptr, (const void *)p_str);
						SLCHECK_EQ(val, idx+1);
					}
					else {
						SLCHECK_Z(ht.Search(p_str, &val, &pos));
					}
				}
			}
		}
	}
	{
		//
		// 
		//
		const size_t ht_size_tab[] = { 10, 100, 1000, 100000 };
		for(uint hts_idx = 0; hts_idx < SIZEOFARRAY(ht_size_tab); hts_idx++) {
			size_t ht_size = ht_size_tab[hts_idx];
			uint   _count = 0;
			SStrCollection ptr_collection;
			TokenSymbHashTable tsht(ht_size);

			(in_buf = GetSuiteEntry()->InPath).SetLastSlash().Cat("email-list.txt");
			SFile inf(in_buf, SFile::mRead);
			THROW(SLCHECK_NZ(inf.IsValid()));
			while(inf.ReadLine(line_buf, SFile::rlfChomp)) {
				char * p_str = newStr(line_buf);
				THROW(SLCHECK_NZ(ptr_collection.insert(p_str)));
				_count++;
			}
			THROW(SLCHECK_EQ(ptr_collection.getCount(), _count));
			{
				for(long key = 1; key < ptr_collection.getCountI(); key++) {
					SLCHECK_Z(tsht.Get(key, 0));
					SLCHECK_NZ(tsht.Put(key, ptr_collection.at(key-1)));
				}
			}
			{
				for(long key = 1; key < ptr_collection.getCountI(); key++) {
					SLCHECK_EQ(tsht.Put(key, ptr_collection.at(key-1)), 1);
				}
			}
			{
				for(long key = 1; key < ptr_collection.getCountI(); key++) {
					SLCHECK_NZ(tsht.Get(key, &line_buf));
					SLCHECK_EQ(line_buf, ptr_collection.at(key-1));
				}
			}
		}
	}
	CATCH
		CurrentStatus = 0;
	ENDCATCH
	return CurrentStatus;
}
//
// @sandbox {
// Отработка итераторов
//
SLTEST_R(iterator)
{
	class _Container {
	public:
		class Iterator {
			const _Container & R_Obj;
		public:
			Iterator(const _Container & rObj) : R_Obj(rObj), Idx(0)
			{
			}
			Iterator(const Iterator & rS) : R_Obj(rS.R_Obj), Idx(rS.Idx)
			{
			}
			bool operator == (const Iterator & rS) const
			{
				return (&rS.R_Obj == &R_Obj && rS.Idx == Idx);
			}
			bool operator != (const Iterator & rS) const
			{
				return (&rS.R_Obj != &R_Obj || rS.Idx != Idx);
			}
			const int * operator * () const { return &R_Obj[Idx]; }
			const int & operator & () const { return R_Obj[Idx]; }
			Iterator & operator++ ()
			{
				if(Idx < R_Obj.C)
					Idx++;
				return *this;
			}
			Iterator operator++ (int)
			{
				Iterator preserve(*this);
				if(Idx < R_Obj.C)
					Idx++;
				return preserve;
			}
			uint   Idx;
		};
		_Container() : C(0)
		{
			MEMSZERO(Items);
		}
		const int & operator [](size_t idx) const
		{ 
			static int dummy = 0;
			return (idx < C) ? Items[idx] : dummy;
		}
		Iterator begin() const
		{
			Iterator it(*this);
			return it;
		}
		Iterator end() const
		{
			Iterator it(*this);
			it.Idx = C;
			return it;
		}
		int    Items[1024];
		uint   C;
	};
	{
		_Container c;
		int pattern_sum = 0;
		{
			for(uint i = 0; i < 103; i++) {
				c.Items[i] = (int)(i+1);
				c.C++;
				pattern_sum += (i+1);
			}
		}
		{
			int s = 0;
			for(auto item : c) {
				s += *item;
			}
			assert(s == pattern_sum);
		}
	}
	return CurrentStatus;
}

// } @sandbox

SLTEST_R(GUID) // @v11.7.11
{
	SString temp_buf;
	GUID win_guid;
	{
		S_GUID u;
		SLCHECK_NZ(u.IsZero());
		u.Generate();
		SLCHECK_Z(u.IsZero());
		S_GUID u2(u);
		SLCHECK_EQ(u2, u);
		u2.Z();
		SLCHECK_Z(u2 == u);
		SLCHECK_Z(u2);
	}
	{
		S_GUID u;
		SLCHECK_NZ(S_GUID::IsEmpty(0));
		SLCHECK_NZ(S_GUID::IsEmpty(&u));
		u.Generate();
		SLCHECK_NZ(!S_GUID::IsEmpty(&u));
	}
	{
		const char * p_guid_text1 = "{076A7660-6891-4E8B-A9D7-E7A8B074267B}";
		const char * p_guid_text2 = "076A7660-6891-4E8B-A9D7-E7A8B074267B";
		const char * p_guid_text3 = "076a7660-6891-4e8b-a9d7-e7a8b074267b";
		S_GUID u;
		S_GUID u2;
		u.FromStr(p_guid_text1);
		u2.FromStr(p_guid_text2);
		SLCHECK_Z(CLSIDFromString(SUcSwitchW(p_guid_text1), &win_guid));
		SLCHECK_Z(SMem::Cmp(&win_guid, &u, sizeof(S_GUID)));
		SLCHECK_NZ(u2 == u);
		u.ToStr(S_GUID::fmtIDL, temp_buf);
		SLCHECK_EQ(temp_buf, p_guid_text2);
		u.ToStr(S_GUID::fmtIDL|S_GUID::fmtLower, temp_buf);
		SLCHECK_EQ(temp_buf, p_guid_text3);
	}
	// @v11.9.3 {
	{
		S_GUID prev_uuid;
		for(uint i = 0; i < 1000; i++) {
			S_GUID u(SCtrGenerate_);
			S_GUID u2;
			if(i) {
				SLCHECK_NZ(u != prev_uuid);
			}
			u.ToStr(S_GUID::fmtIDL, temp_buf);
			u2.FromStr(temp_buf);
			SLCHECK_NZ(u == u2);
			temp_buf.Quot('{', '}');
			SLCHECK_Z(CLSIDFromString(SUcSwitchW(temp_buf), &win_guid));
			SLCHECK_NZ(u == win_guid);
			//
			prev_uuid = u;
		}
	}
	// } @v11.9.3 
	return CurrentStatus;
}

SLTEST_R(bzip3)
{
	{
		//SetInfo("Compressing shakespeare.txt back and forth in memory");
		// Read the entire "shakespeare.txt" file to memory:
		SFile f_inp(MakeInputFilePath("shakespeare.txt"), SFile::mRead|SFile::mBinary);
		//FILE * fp = fopen("shakespeare.txt", "rb");
		//fseek(fp, 0, SEEK_END);
		//int64 fsize = 0LL;
		STempBuffer in_buf(SKILOBYTE(16));
		size_t in_buf_size = 0;
		//f_inp.CalcSize(&fsize);
		//size_t size = ftell(fp);
		//fseek(fp, 0, SEEK_SET);
		THROW(SLCHECK_NZ(f_inp.IsValid()));
		THROW(SLCHECK_NZ(in_buf.IsValid()));
		THROW(SLCHECK_NZ(f_inp.ReadAll(in_buf, 0, &in_buf_size)));
		assert(in_buf.GetSize() >= in_buf_size);
		{
			//uint8 * buffer = (uint8 *)SAlloc::M(size);
			//fread(buffer, 1, size, fp);
			//fclose(fp);
			// Compress the file:
			size_t out_size = bz3_bound(in_buf_size);
			STempBuffer out_buf(out_size);
			//uint8 * outbuf = (uint8 *)SAlloc::M(out_size);
			THROW(SLCHECK_NZ(out_buf.IsValid()));
			THROW(SLCHECK_EQ(bz3_compress(SMEGABYTE(1), in_buf.ucptr(), static_cast<uint8 *>(out_buf.vptr()), in_buf_size, &out_size), BZ3_OK));
			//printf("%d => %d\n", size, out_size);
			{
				// Decompress the file.
				size_t inflated_size = in_buf_size * 2;
				STempBuffer inflate_buf(inflated_size);
				THROW(SLCHECK_NZ(inflate_buf.IsValid()));
				THROW(SLCHECK_EQ(bz3_decompress(out_buf.ucptr(), static_cast<uint8 *>(inflate_buf.vptr()), out_size, &inflated_size), BZ3_OK));
				THROW(SLCHECK_EQ(inflated_size, in_buf_size));
				{
					bool debug_mark = false;
					for(uint i = 0; i < inflated_size; i++) {
						if(inflate_buf[i] != in_buf[i]) {
							debug_mark = true;
						}
					}
				}
				THROW(SLCHECK_Z(memcmp(inflate_buf.vcptr(), in_buf.vcptr(), in_buf_size)));
				//printf("%d => %d\n", out_size, size);
				//SAlloc::F(buffer);
				//SAlloc::F(outbuf);
				//return 0;
			}
		}
	}
	CATCH
		CurrentStatus = 0;
	ENDCATCH
	return CurrentStatus;
}

struct TestFixtureSuffixArray {
	TestFixtureSuffixArray() : SfxArray_Sais(0), SfxArray_DivSufSort(0), InBuf(SKILOBYTE(16)), InBufSize(0)
	{
	}
	int Init(const char * pInFileName)
	{
		int    ok = 1;
		SFile f_inp(pInFileName, SFile::mRead|SFile::mBinary);
		THROW(f_inp.IsValid());
		THROW(InBuf.IsValid());
		THROW(f_inp.ReadAll(InBuf, 0, &InBufSize));
		assert(InBuf.GetSize() >= InBufSize);
		THROW(SfxArray_Sais = new int32[InBufSize]);
		THROW(SfxArray_DivSufSort = new int32[InBufSize]);
		CATCHZOK
		return ok;
	}
	~TestFixtureSuffixArray()
	{
		delete [] SfxArray_Sais;
		delete [] SfxArray_DivSufSort;
	}
	STempBuffer InBuf;
	size_t InBufSize;
	int32 * SfxArray_Sais;
	int32 * SfxArray_DivSufSort;
};

SLTEST_FIXTURE(SuffixArray, TestFixtureSuffixArray)
{
	// int32_t libsais(const uint8_t * T, int32_t * SA, int32_t n, int32_t fs, int32_t * freq);
	// int divsufsort(const uchar * T, int * SA, int n, int openMP);
	// benchmark=sais;divsufsort
	int    bm = -1;
	if(pBenchmark == 0) {
		THROW(SLCHECK_NZ(F.Init(MakeInputFilePath("shakespeare.txt"))));
		bm = 0;
	}
	else if(sstreqi_ascii(pBenchmark, "sais"))
		bm = 1;
	else if(sstreqi_ascii(pBenchmark, "divsufsort"))
		bm = 2;
	//SFile f_inp(MakeInputFilePath("shakespeare.txt"), SFile::mRead|SFile::mBinary);
	//STempBuffer in_buf(SKILOBYTE(16));
	//int32 * sfxarray_sais = 0;
	//int32 * sfxarray_divsufsort = 0;
	//size_t in_buf_size = 0;
	
	//f_inp.CalcSize(&fsize);
	//size_t size = ftell(fp);
	//fseek(fp, 0, SEEK_SET);
	
	//THROW(SLCHECK_NZ(f_inp.IsValid()));
	//THROW(SLCHECK_NZ(in_buf.IsValid()));
	//THROW(SLCHECK_NZ(f_inp.ReadAll(in_buf, 0, &in_buf_size)));
	//assert(in_buf.GetSize() >= in_buf_size);
	if(bm == 0) {
		//sfxarray_sais = new int32[in_buf_size];
		THROW(SLCHECK_Z(libsais(F.InBuf.ucptr(), (int32_t *)F.SfxArray_Sais, static_cast<int32>(F.InBufSize), 0, 0/*freq*/)));
		//sfxarray_divsufsort = new int32[in_buf_size];
		THROW(SLCHECK_Z(divsufsort(F.InBuf.ucptr(), (int *)F.SfxArray_DivSufSort, static_cast<int>(F.InBufSize), 0)));
		THROW(SLCHECK_Z(memcmp(F.SfxArray_Sais, F.SfxArray_DivSufSort, F.InBufSize * sizeof(int32))));
		{
			const char * p_pattern = "trophies";
			LongArray pos_list_fallback;
			LongArray pos_list;
			SaIndex saidx;
			saidx.SetText(F.InBuf, F.InBufSize);
			saidx.Utf8ToLower();
			THROW(SLCHECK_NZ(saidx.Build()));
			uint cf = saidx.Search_fallback(p_pattern, &pos_list_fallback);
			uint c = saidx.Search(p_pattern, &pos_list);
			pos_list_fallback.sort();
			pos_list.sort();
			SLCHECK_LE(0U, cf);
			SLCHECK_EQ(cf, c);
			SLCHECK_NZ(pos_list.IsEq(&pos_list_fallback));
		}
	}
	else if(bm == 1) {
		memzero(F.SfxArray_Sais, F.InBufSize * sizeof(int));
		THROW(SLCHECK_Z(libsais(F.InBuf.ucptr(), (int32_t *)F.SfxArray_Sais, static_cast<int32>(F.InBufSize), 0, 0/*freq*/)));
	}
	else if(bm == 2) {
		memzero(F.SfxArray_DivSufSort, F.InBufSize);
		THROW(SLCHECK_Z(divsufsort(F.InBuf.ucptr(), (int *)F.SfxArray_DivSufSort, static_cast<int>(F.InBufSize), 0)));
	}
	CATCH
		CurrentStatus = 0;
	ENDCATCH
	return CurrentStatus;
}

SLTEST_R(WinToken)
{
	SetInfo("@construction");
	/*
	HANDLE h = SSystem::GetLocalSystemProcessToken();
	SSystem::WinUserBlock wub;
	uint   guhf = 0;
	BOOL   loaded_profile = false;
	PROFILEINFO profile_info;
	HANDLE h_cmd_pipe = 0;
	wub.UserName = _T("petroglif\\sobolev");
	wub.Password = _T("AntonSobolev1969");
	bool guhr = SSystem::GetUserHandle(wub, guhf, loaded_profile, profile_info, h_cmd_pipe);
	*/
	return CurrentStatus;
}

SLTEST_R(WsCtl)
{
#if 1 // {	
	const char * p_js_text = "{\"account\": {\"login\": \"abc\", \"password\": \"Аб\\tВгД\" }, \"app\": { \"enable\": [ \"abc\", \"123\" ], \"disable\" : [ \"def\", \"456\", \"fheroes2.exe\" ] }}";
	WsCtl_ClientPolicy cp;
	SString temp_buf;
	SJson * p_js = SJson::Parse(p_js_text);
	SJson * p_js2 = 0;
	{
		THROW(SLCHECK_NZ(p_js));
		SLCHECK_NZ(cp.FromJsonObj(p_js));
		SLCHECK_EQ(cp.SysUser, "abc");
		SLCHECK_EQ(cp.SysPassword, "Аб\tВгД");
		SLCHECK_EQ(cp.SsAppEnabled.getCount(), 2U);
		SLCHECK_EQ(cp.SsAppDisabled.getCount(), 3U);
		{
			for(uint ssp = 0, i = 0; cp.SsAppEnabled.get(&ssp, temp_buf); i++) {
				if(i == 0) {
					SLCHECK_EQ(temp_buf, "abc");
				}
				else if(i == 1) {
					SLCHECK_EQ(temp_buf, "123");
				}
			}
		}
		{
			for(uint ssp = 0, i = 0; cp.SsAppDisabled.get(&ssp, temp_buf); i++) {
				if(i == 0) {
					SLCHECK_EQ(temp_buf, "def");
				}
				else if(i == 1) {
					SLCHECK_EQ(temp_buf, "456");
				}
				else if(i == 2) {
					SLCHECK_EQ(temp_buf, "fheroes2.exe");
				}
			}
		}
	}
	{
		p_js2 = cp.ToJsonObj();
		SLCHECK_NZ(p_js2);
		WsCtl_ClientPolicy cp2;
		SLCHECK_NZ(cp2.FromJsonObj(p_js2));
		SLCHECK_NZ(cp2 == cp);
	}
	{
		// Для этого блока нужны права значительные права доступа к реестру. По-этому его блокируем и отрабатываем только под отладчиком.
		const bool enable_test = false;
		if(enable_test) {
			int r = cp.Apply();
			SLCHECK_NZ(r);
		}
	}
	CATCH
		;
	ENDCATCH
	delete p_js;
	delete p_js2;
#endif // } 0
	return CurrentStatus;
}
//
//
//
/*
    latitude at point 1, lat1 (degrees, exact)
    longitude at point 1, lon1 (degrees, always 0)
    azimuth at point 1, azi1 (clockwise from north in degrees, exact)
    latitude at point 2, lat2 (degrees, accurate to 10e-18 deg)
    longitude at point 2, lon2 (degrees, accurate to 10e-18 deg)
    azimuth at point 2, azi2 (degrees, accurate to 10e-18 deg)
    geodesic distance from point 1 to point 2, s12 (meters, exact)
    arc distance on the auxiliary sphere, a12 (degrees, accurate to 10e-18 deg)
    reduced length of the geodesic, m12 (meters, accurate to 0.1 pm)
    the area under the geodesic, S12 (m2, accurate to 1 mm2)
*/
struct GeodTestRecord {
	GeodTestRecord() : Azi1(0.0), Azi2(0.0), GeodDistance(0.0), ArcDistance(0.0), M12(0.0), S12(0.0)
	{
	}
	bool   FASTCALL IsEq(const GeodTestRecord & rS) const
	{
		bool   ok = true;
		THROW(P1 == rS.P1);
		THROW(P2 == rS.P2);
		THROW(feqeps(Azi1, rS.Azi1, 1E-7));
		THROW(feqeps(Azi2, rS.Azi2, 1E-7));
		THROW(feqeps(GeodDistance, rS.GeodDistance, 1E-4));
		THROW(feqeps(ArcDistance, rS.ArcDistance, 1E-7));
		THROW(feqeps(M12, rS.M12, 1E-4));
		THROW(feqeps(S12, rS.S12, 6));
		CATCHZOK
		return ok;
	}
	SGeoPosLL P1;        // Point 1 (degrees, exact). Lon always 0.
	double Azi1;         // Azimuth at point 1 (clockwise from north in degrees, exact)
	SGeoPosLL P2;        // Point 2 (degrees, exact).
	double Azi2;         // Azimuth at point 2 (degrees, accurate to 10e-18 deg)
	double GeodDistance; // Geodesic distance [P1, P2] (meters, exact)
	double ArcDistance;  // Arc distance [P1, P2] (degrees, accurate to 10e-18 deg)
	double M12;          // reduced length of the geodesic, m12 (meters, accurate to 0.1 pm)
	double S12;          // the area under the geodesic, S12 (m2, accurate to 1 mm2)
};

SLTEST_R(SGeo)
{
	SString in_file_name(MakeInputFilePath("GeodTest.dat"));
	SGeo   sg;
	uint   line_no = 0;
	SString line_buf;
	SString temp_buf;
	{
		StringSet ss;
		SFile f_in(in_file_name, SFile::mRead);
		THROW(SLCHECK_NZ(f_in.IsValid()));
		while(f_in.ReadLine(line_buf, SFile::rlfChomp)) {
			line_no++;
			volatile int  _test_result = 0; // @debug
			GeodTestRecord rec;
			ss.Z();
			line_buf.Tokenize(" \t", ss);
			uint   fld_count = 0;
			for(uint ssp = 0; ss.get(&ssp, temp_buf);) {
				fld_count++;
				switch(fld_count) {
					case 1: rec.P1.Lat = temp_buf.ToReal(); break;
					case 2: rec.P1.Lon = temp_buf.ToReal(); break;
					case 3: rec.Azi1 = temp_buf.ToReal(); break;
					case 4: rec.P2.Lat = temp_buf.ToReal(); break;
					case 5: rec.P2.Lon = temp_buf.ToReal(); break;
					case 6: rec.Azi2 = temp_buf.ToReal(); break;
					case 7: rec.GeodDistance = temp_buf.ToReal(); break;
					case 8: rec.ArcDistance = temp_buf.ToReal(); break;
					case 9: rec.M12 = temp_buf.ToReal(); break;
					case 10: rec.S12 = temp_buf.ToReal(); break;
				}
			}
			SLCHECK_EQ(fld_count, 10U);
			if(fld_count == 10) {
				{
					GeodTestRecord test_rec;
					double _m12 = 0.0;
					double _m21 = 0.0;
					test_rec.ArcDistance = sg.Direct(rec.P1, rec.Azi1, 0, rec.GeodDistance, &test_rec.P2, &test_rec.Azi2, &test_rec.GeodDistance, &test_rec.M12, &_m12, &_m21, &test_rec.S12);
					//test_rec.P1 = rec.P1;
					//test_rec.Azi1 = rec.Azi1;
					//SLCHECK_NZ(test_rec.IsEq(rec));

					//SLCHECK_NZ(test_rec.P1 == rec.P1);
					SLCHECK_NZ(test_rec.P2 == rec.P2);
					//SLCHECK_EQ_TOL(test_rec.Azi1, rec.Azi1, 1E-1);
					SLCHECK_EQ_TOL(test_rec.Azi2, rec.Azi2, 1E-1);
					SLCHECK_EQ_TOL(test_rec.GeodDistance, rec.GeodDistance, 1E-4);
					SLCHECK_EQ_TOL(test_rec.ArcDistance, rec.ArcDistance, 1E-7);
					SLCHECK_EQ_TOL(test_rec.M12, rec.M12, 1E-4);
					// SLCHECK_EQ_TOL(test_rec.S12, rec.S12, 10);

					test_rec.ArcDistance = sg.Direct(rec.P1, rec.Azi1, sg.GEOD_ARCMODE, rec.ArcDistance, &test_rec.P2, &test_rec.Azi2, &test_rec.GeodDistance, &test_rec.M12, &_m12, &_m21, &test_rec.S12);
					//test_rec.P1 = rec.P1;
					//test_rec.Azi1 = rec.Azi1;
					//SLCHECK_NZ(test_rec.IsEq(rec));

					//SLCHECK_NZ(test_rec.P1 == rec.P1);
					SLCHECK_NZ(test_rec.P2 == rec.P2);
					//SLCHECK_EQ_TOL(test_rec.Azi1, rec.Azi1, 1E-1);
					SLCHECK_EQ_TOL(test_rec.Azi2, rec.Azi2, 1E-1);
					SLCHECK_EQ_TOL(test_rec.GeodDistance, rec.GeodDistance, 1E-4);
					SLCHECK_EQ_TOL(test_rec.ArcDistance, rec.ArcDistance, 1E-7);
					SLCHECK_EQ_TOL(test_rec.M12, rec.M12, 1E-4);
					// SLCHECK_EQ_TOL(test_rec.S12, rec.S12, 10);
				}
				{
					GeodTestRecord test_rec;
					double _m12 = 0.0;
					double _m21 = 0.0;
					test_rec.ArcDistance = sg.Inverse(rec.P1, rec.P2, &test_rec.GeodDistance, &test_rec.Azi1, &test_rec.Azi2, &test_rec.M12, &_m12, &_m21, &test_rec.S12);
					//test_rec.P1 = rec.P1;
					//test_rec.P2 = rec.P2;
					//SLCHECK_NZ(test_rec.IsEq(rec));

					//SLCHECK_NZ(test_rec.P1 == rec.P1);
					//SLCHECK_NZ(test_rec.P2 == rec.P2);
					SLCHECK_EQ_TOL(test_rec.Azi1, rec.Azi1, 1E-1);
					SLCHECK_EQ_TOL(test_rec.Azi2, rec.Azi2, 1E-1);
					SLCHECK_EQ_TOL(test_rec.GeodDistance, rec.GeodDistance, 1E-4);
					SLCHECK_EQ_TOL(test_rec.ArcDistance, rec.ArcDistance, 1E-7);
					SLCHECK_EQ_TOL(test_rec.M12, rec.M12, 1E-4);
					// SLCHECK_EQ_TOL(test_rec.S12, rec.S12, 10);
				}
            }
		}
	}
	CATCH
		CurrentStatus = 0;
	ENDCATCH
	return CurrentStatus;
}

struct Bechmark_ByRefVsByVal_TestStruct {
	const void * Ptr;
	uint32 A;
	//uint8  BigChunk[1024];
	uint32 B;
};

static __declspec(noinline) cdecl Bechmark_ByRefVsByVal_TestStruct Bechmark_ByRefVsByVal_Func_ByVal(uint arg)
{
	Bechmark_ByRefVsByVal_TestStruct data;
	data.Ptr = (arg & 1) ? "abcdef" : "ghijkl";
	data.A = (arg << 1);
	data.B = (arg >> 2);
	return data;
}

static __declspec(noinline) cdecl void Bechmark_ByRefVsByVal_Func_ByRef(uint arg, Bechmark_ByRefVsByVal_TestStruct & rRef)
{
	rRef.Ptr = (arg & 1) ? "abcdef" : "ghijkl";
	rRef.A = (arg << 1);
	rRef.B = (arg >> 2);
}

static __declspec(noinline) cdecl std::string Bechmark_ByRefVsByVal_Func_StdString_ByVal(uint /*arg*/)
{
	std::string result;
	result.append("abcdef");
	return result;
}

static __declspec(noinline) cdecl void Bechmark_ByRefVsByVal_Func_StdString_ByRef(uint /*arg*/, std::string & rBuf)
{
	rBuf.clear();
	rBuf.append("abcdef");
}

static volatile uint64 Bechmark_ByRefVsByVal_ResultSum = 0;

SLTEST_R(Bechmark_ByRefVsByVal)
{
	// volatile нужны дабы компилятор не пытался оптимизировать циклы и все прочее
	volatile uint round_count = 1000000000U;
	volatile uint sum_a = 0;
	volatile uint sum_b = 0;
	volatile size_t sum_len = 0;
	if(pBenchmark == 0) {
		;	
	}
	else if(sstreqi_ascii(pBenchmark, "byref")) {
		for(uint i = 0; i < round_count; ++i) {
			Bechmark_ByRefVsByVal_TestStruct data;
			Bechmark_ByRefVsByVal_Func_ByRef(i, data);
			sum_a += data.A;
			sum_b += data.B;
			sum_len += strlen(static_cast<const char *>(data.Ptr));
		}
	}
	else if(sstreqi_ascii(pBenchmark, "byval")) {
		for(uint i = 0; i < round_count; ++i) {
			Bechmark_ByRefVsByVal_TestStruct data = Bechmark_ByRefVsByVal_Func_ByVal(i);
			sum_a += data.A;
			sum_b += data.B;
			sum_len += strlen(static_cast<const char *>(data.Ptr));
		}
	}
	else if(sstreqi_ascii(pBenchmark, "stdstring_byref")) {
		for(uint i = 0; i < round_count; ++i) {
			std::string data;
			Bechmark_ByRefVsByVal_Func_StdString_ByRef(i, data);
			sum_len += data.length();
		}
	}
	else if(sstreqi_ascii(pBenchmark, "stdstring_byref_recycle")) {
		std::string data;
		for(uint i = 0; i < round_count; ++i) {
			Bechmark_ByRefVsByVal_Func_StdString_ByRef(i, data);
			sum_len += data.length();
		}
	}
	else if(sstreqi_ascii(pBenchmark, "stdstring_byval")) {
		for(uint i = 0; i < round_count; ++i) {
			std::string data = Bechmark_ByRefVsByVal_Func_StdString_ByVal(i);
			sum_len += data.length();
		}
	}
	Bechmark_ByRefVsByVal_ResultSum += (sum_a + sum_b + sum_len);
	return CurrentStatus;
}

SLTEST_R(ObjTypeSymb)
{
	struct Test_ObjSymbEntry {
		const  char * P_Symb;
		long   Id;
		long   HsId;
	};
	static Test_ObjSymbEntry __Test_ObjSymbList[] = {
		{ "UNIT",           PPOBJ_UNIT,          PPHS_UNIT },
		{ "QUOTKIND",       PPOBJ_QUOTKIND,      PPHS_QUOTKIND },
		{ "LOCATION",       PPOBJ_LOCATION,      PPHS_LOCATION },
		{ "GOODS",          PPOBJ_GOODS,         PPHS_GOODS },
		{ "GOODSGROUP",     PPOBJ_GOODSGROUP,    PPHS_GOODSGROUP },
		{ "BRAND",          PPOBJ_BRAND,         PPHS_BRAND },
		{ "GOODSTYPE",      PPOBJ_GOODSTYPE,     PPHS_GOODSTYPE },
		{ "GOODSCLASS",     PPOBJ_GOODSCLASS,    PPHS_GOODSCLASS },
		{ "GOODSARCODE",    PPOBJ_GOODSARCODE,   PPHS_GOODSARCODE },
		{ "PERSON",         PPOBJ_PERSON,        PPHS_PERSON },
		{ "PERSONKIND",     PPOBJ_PERSONKIND,      PPHS_PERSONKIND },
		{ "PERSONSTATUS",   PPOBJ_PRSNSTATUS,    PPHS_PERSONSTATUS },
		{ "PERSONCATEGORY", PPOBJ_PRSNCATEGORY,  PPHS_PERSONCATEGORY },
		{ "GLOBALUSER",     PPOBJ_GLOBALUSERACC, PPHS_GLOBALUSER },
		{ "DL600",          PPOBJ_DL600DATA,     PPHS_DL600 },
		{ "WORLD",          PPOBJ_WORLD,         PPHS_WORLD },
		{ "CITY",           PPOBJ_WORLD | (WORLDOBJ_CITY << 16),    PPHS_CITY },
		{ "COUNTRY",        PPOBJ_WORLD | (WORLDOBJ_COUNTRY << 16), PPHS_COUNTRY },
		{ "QUOT",           PPOBJ_QUOT2,         PPHS_QUOT },
		{ "CURRENCY",       PPOBJ_CURRENCY,      PPHS_CURRENCY },
		{ "CURRATETYPE",    PPOBJ_CURRATETYPE,   PPHS_CURRATETYPE },
		{ "SPECSERIES",     PPOBJ_SPECSERIES,    PPHS_SPECSERIES },
		{ "SCARD",          PPOBJ_SCARD,         PPHS_SCARD },
		{ "SCARDSERIES",    PPOBJ_SCARDSERIES,   PPHS_SCARDSERIES },
		{ "POSNODE",        PPOBJ_CASHNODE,      PPHS_POSNODE },
		{ "CURRATEIDENT",   PPOBJ_CURRATEIDENT,  PPHS_CURRATEIDENT },
		{ "UHTTSCARDOP",    PPOBJ_UHTTSCARDOP,   PPHS_UHTTSCARDOP },
		{ "LOT",            PPOBJ_LOT,           PPHS_LOT },
		{ "BILL",           PPOBJ_BILL,          PPHS_BILL },
		{ "UHTTSTORE",      PPOBJ_UHTTSTORE,     PPHS_UHTTSTORE },
		{ "OPRKIND",        PPOBJ_OPRKIND,       PPHS_OPRKIND },
		{ "WORKBOOK",       PPOBJ_WORKBOOK,      PPHS_WORKBOOK },
		{ "CCHECK",         PPOBJ_CCHECK,        PPHS_CCHECK },
		{ "PROCESSOR",      PPOBJ_PROCESSOR,     PPHS_PROCESSOR },
		{ "TSESSION",       PPOBJ_TSESSION,      PPHS_TSESSION },
		{ "STYLOPALM",      PPOBJ_STYLOPALM,     PPHS_STYLOPALM },
		{ "STYLODEVICE",    PPOBJ_STYLOPALM,     PPHS_STYLODEVICE }
	};

	int    ok = 1;
	SString temp_buf;
	SString symb;
	long   ext_param = 0;
	PPID   obj_type = 0;
	for(uint i = 0; i < SIZEOFARRAY(__Test_ObjSymbList); i++) {
		Test_ObjSymbEntry & r_entry = __Test_ObjSymbList[i];
		ext_param = 0;
		obj_type = 0;
		{
			temp_buf = r_entry.P_Symb;
			obj_type = DS.GetObjectTypeBySymb(temp_buf, &ext_param);
			SLCHECK_EQ(r_entry.Id, MakeLong(obj_type, ext_param));
			if(r_entry.HsId != PPHS_STYLODEVICE) { // Дублированный (запасной) символ
				SLCHECK_LT(0, DS.GetObjectTypeSymb(r_entry.Id, symb));
				SLCHECK_NZ(sstreqi_ascii(symb, temp_buf));
			}
		}
		{
			(temp_buf = r_entry.P_Symb).ToLower();
			obj_type = DS.GetObjectTypeBySymb(temp_buf, &ext_param);
			SLCHECK_EQ(r_entry.Id, MakeLong(obj_type, ext_param));
			if(r_entry.HsId != PPHS_STYLODEVICE) { // Дублированный (запасной) символ
				SLCHECK_LT(0, DS.GetObjectTypeSymb(r_entry.Id, symb));
				SLCHECK_NZ(sstreqi_ascii(symb, temp_buf));
			}
		}
	}
	{
		ext_param = 0;
		obj_type = 0;
		{
			temp_buf = "CANTRY";
			obj_type = DS.GetObjectTypeBySymb(temp_buf, &ext_param);
			SLCHECK_EQ(0L, MakeLong(obj_type, ext_param));
			symb = "abracadabra";
			SLCHECK_EQ(0, DS.GetObjectTypeSymb(31139, symb));
			SLCHECK_NZ(symb.IsEmpty());
		}
		{
			temp_buf = "id";
			obj_type = DS.GetObjectTypeBySymb(temp_buf, &ext_param);
			SLCHECK_EQ(0L, MakeLong(obj_type, ext_param));
			symb = "abracadabra";
			SLCHECK_EQ(0, DS.GetObjectTypeSymb(31139, symb));
			SLCHECK_NZ(symb.IsEmpty());
		}
	}
	return CurrentStatus;
}


struct BarcodeArray_TestEntry {
	const char * P_Barcode;
	double Qtty;
	bool   Preferred;
};

static void BarcodeArray_TestEntry_To_BarcodeArray(const BarcodeArray_TestEntry * pList, size_t listCount, BarcodeArray & rDest)
{
	assert(pList);
	assert(listCount > 0);
	rDest.clear();
	LongArray pref_idx_list;
	for(size_t i = 0; i < listCount; i++) {
		const BarcodeArray_TestEntry & r_entry = pList[i];
		BarcodeTbl::Rec bc_rec;
		bc_rec.GoodsID = 1000;
		STRNSCPY(bc_rec.Code, r_entry.P_Barcode);
		bc_rec.Qtty = r_entry.Qtty;
		if(r_entry.Preferred) {
			pref_idx_list.add(static_cast<long>(i));
		}
		rDest.insert(&bc_rec);
	}
	for(uint j = 0; j < pref_idx_list.getCount(); j++) {
		rDest.SetPreferredItem(pref_idx_list.get(j));
	}
}

SLTEST_R(BarcodeArray)
{
	BarcodeTbl::Rec bc_rec;
	BarcodeArray bc_list;
	{
		const BarcodeArray_TestEntry list[] {
			{ "4600949140018", 1.0, false },
			{ "4607096000899", 1.0, false }			
		};
		BarcodeArray_TestEntry_To_BarcodeArray(list, SIZEOFARRAY(list), bc_list);
		uint   single_item_idx = 0;
		const BarcodeTbl::Rec * p_si = bc_list.GetSingleItem(&single_item_idx, 0);
		SLCHECK_EQ(single_item_idx, 0U);
		SLCHECK_NZ(p_si);
		if(p_si) {
			SLCHECK_NZ(sstreq(p_si->Code, list[0].P_Barcode));
		}
	}
	{
		const BarcodeArray_TestEntry list[] {
			{ "4690228006845", 1, false },
			{ "4607041425166", 1, false },
		};
		BarcodeArray_TestEntry_To_BarcodeArray(list, SIZEOFARRAY(list), bc_list);
		uint   single_item_idx = 0;
		const BarcodeTbl::Rec * p_si = bc_list.GetSingleItem(&single_item_idx, 0);
		SLCHECK_EQ(single_item_idx, 0U);
		SLCHECK_NZ(p_si);
		if(p_si) {
			SLCHECK_NZ(sstreq(p_si->Code, list[0].P_Barcode));
		}
	}
	{
		const BarcodeArray_TestEntry list[] {
			{ "4690228030901", 1, false },
			{ "4690228030918", 1, false },
		};
		BarcodeArray_TestEntry_To_BarcodeArray(list, SIZEOFARRAY(list), bc_list);
		uint   single_item_idx = 0;
		const BarcodeTbl::Rec * p_si = bc_list.GetSingleItem(&single_item_idx, 0);
		SLCHECK_EQ(single_item_idx, 0U);
		SLCHECK_NZ(p_si);
		if(p_si) {
			SLCHECK_NZ(sstreq(p_si->Code, list[0].P_Barcode));
		}
	}
	{
		const BarcodeArray_TestEntry list[] {
			{ "4690228028885", 1, false },
			{ "4690228028892", 1, false },
		};
		BarcodeArray_TestEntry_To_BarcodeArray(list, SIZEOFARRAY(list), bc_list);
		uint   single_item_idx = 0;
		const BarcodeTbl::Rec * p_si = bc_list.GetSingleItem(&single_item_idx, 0);
		SLCHECK_EQ(single_item_idx, 0U);
		SLCHECK_NZ(p_si);
		if(p_si) {
			SLCHECK_NZ(sstreq(p_si->Code, list[0].P_Barcode));
		}
	}
	{
		const BarcodeArray_TestEntry list[] {
			{ "46902280288", 1, false }, // neither ean nor upc
			{ "46902280287", 1, false }, // neither ean nor upc
		};
		BarcodeArray_TestEntry_To_BarcodeArray(list, SIZEOFARRAY(list), bc_list);
		{
			uint   single_item_idx = 0;
			const BarcodeTbl::Rec * p_si = bc_list.GetSingleItem(&single_item_idx, 0);
			SLCHECK_EQ(single_item_idx, 0U);
			SLCHECK_NZ(p_si);
			if(p_si) {
				SLCHECK_NZ(sstreq(p_si->Code, list[0].P_Barcode));
			}
		}
		{
			uint   single_item_idx = 0;
			const BarcodeTbl::Rec * p_si = bc_list.GetSingleItem(&single_item_idx, BarcodeArray::sifValidEanUpcOnly);
			SLCHECK_EQ(single_item_idx, 0U);
			SLCHECK_Z(p_si);
		}
	}
	{
		const BarcodeArray_TestEntry list[] {
			{ "3700353610365", 1, false },
			{ "3700353610389", 1, false },
			{ "8717662020117", 1, true },
			{ "8717662020834", 1, false },
			{ "3700353612048", 1, false },
			{ "3700353611362", 1, false },
			{ "3700353611393", 1, false },
			{ "3700353610327", 1, false },
			{ "5060199510129", 1, false },
		};
		BarcodeArray_TestEntry_To_BarcodeArray(list, SIZEOFARRAY(list), bc_list);
		uint   single_item_idx = 0;
		const BarcodeTbl::Rec * p_si = bc_list.GetSingleItem(&single_item_idx, 0);
		SLCHECK_EQ(single_item_idx, 2U);
		SLCHECK_NZ(p_si);
		if(p_si) {
			SLCHECK_NZ(sstreq(p_si->Code, list[2].P_Barcode));
		}
	}
	{
		const BarcodeArray_TestEntry list[] {
			{ "3700353610365", 1, false },
			{ "3700353610389", 1, false },
			{ "87176620201", 1, true }, // neither ean nor upc
			{ "8717662020834", 1, false },
			{ "3700353612048", 1, false },
			{ "3700353611362", 1, false },
			{ "3700353611393", 1, false },
			{ "3700353610327", 1, false },
			{ "5060199510129", 1, false },
		};
		BarcodeArray_TestEntry_To_BarcodeArray(list, SIZEOFARRAY(list), bc_list);
		{
			uint   single_item_idx = 0;
			const BarcodeTbl::Rec * p_si = bc_list.GetSingleItem(&single_item_idx, 0);
			SLCHECK_EQ(single_item_idx, 2U);
			SLCHECK_NZ(p_si);
			if(p_si) {
				SLCHECK_NZ(sstreq(p_si->Code, list[2].P_Barcode));
			}
		}
		{
			uint   single_item_idx = 0;
			const BarcodeTbl::Rec * p_si = bc_list.GetSingleItem(&single_item_idx, BarcodeArray::sifValidEanUpcOnly);
			SLCHECK_EQ(single_item_idx, 0U);
			SLCHECK_NZ(p_si);
			if(p_si) {
				SLCHECK_NZ(sstreq(p_si->Code, list[0].P_Barcode));
			}
		}
	}
	{
		const BarcodeArray_TestEntry list[] {
			{ "3700353610365", 1, false },
			{ "3700353610389", 1, false },
			{ "8717662020117", 1, true }, // first preferred item 
			{ "8717662020834", 1, false },
			{ "3700353612048", 1, true }, // second preferred item - it will be preferred because it's position greater than previos preferred item
			{ "3700353611362", 1, false },
			{ "3700353611393", 1, false },
			{ "3700353610327", 1, false },
			{ "5060199510129", 1, false },
		};
		BarcodeArray_TestEntry_To_BarcodeArray(list, SIZEOFARRAY(list), bc_list);
		uint   single_item_idx = 0;
		const BarcodeTbl::Rec * p_si = bc_list.GetSingleItem(&single_item_idx, 0);
		SLCHECK_EQ(single_item_idx, 4U);
		SLCHECK_NZ(p_si);
		if(p_si) {
			SLCHECK_NZ(sstreq(p_si->Code, list[4].P_Barcode));
		}
	}
	{
		const BarcodeArray_TestEntry list[] {
			{ "4850017004371", 1, true },
		};
		BarcodeArray_TestEntry_To_BarcodeArray(list, SIZEOFARRAY(list), bc_list);
		uint   single_item_idx = 0;
		const BarcodeTbl::Rec * p_si = bc_list.GetSingleItem(&single_item_idx, 0);
		SLCHECK_EQ(single_item_idx, 0U);
		SLCHECK_NZ(p_si);
		if(p_si) {
			SLCHECK_NZ(sstreq(p_si->Code, list[0].P_Barcode));
		}
	}
	return CurrentStatus;
}

struct SRecPageManager_DataEntry {
	static SRecPageManager_DataEntry * Generate(uint size)
	{
		SRecPageManager_DataEntry * p_result = 0;
		if(size) {
			p_result = static_cast<SRecPageManager_DataEntry *>(SAlloc::M(size+sizeof(SRecPageManager_DataEntry)));
			if(p_result) {
				p_result->Size = size;
				p_result->RowId = 0;
				SLS.GetTLA().Rg.ObfuscateBuffer(p_result+1, size);
			}
		}
		return p_result;
	}
	uint   Size;
	uint64 RowId;
};

class SlTestFixtureRecPageManager {
public:
	SlTestFixtureRecPageManager()
	{
	}
	//
	// ARG(rMgr IN): Менеджер записей
	// ARG(pPage IN): Страница, в которую вставляются записи
	// ARG(maxRecSize IN): Максимальный размер записи (фактический размер генерируется случайным образом, но не более maxRecSize)
	// ARG(rDataList OUT): Коллекция, в которую добавляется дубликат вставленной записи для последующей верификации
	// ARG(rStat OUT): Статистика страницы, полученная после вставки записи, для последующей верификации
	//
	int InsertOnPage(SRecPageManager & rMgr, SDataPage_ * pPage, const uint maxRecSize, SCollection & rDataList, SDataPageHeader::Stat & rStat)
	{
		int    ok = 1;
		uint rs = SLS.GetTLA().Rg.GetUniformIntPos(maxRecSize+1);
		assert(rs > 0);
		SRecPageManager_DataEntry * p_entry = SRecPageManager_DataEntry::Generate(rs);
		assert(p_entry);
		TSVector <SRecPageFreeList::Entry> free_list;
		int  gflpr = rMgr.GetFreeListForPage(pPage, free_list);
		uint tail_size = 0;
		const SRecPageFreeList::Entry * p_free_entry = SRecPageFreeList::FindOptimalFreeEntry(free_list, p_entry->Size, &tail_size);
		if(p_free_entry) {
			const uint64 rowid = p_free_entry->RowId;
			THROW(p_entry->Size <= p_free_entry->FreeSize);
			int wr = rMgr.WriteToPage(pPage, rowid, p_entry+1, p_entry->Size);
			THROW(wr > 0);
			THROW(pPage->GetStat(rStat, &free_list));
			p_entry->RowId = rowid;
			rDataList.insert(p_entry);
			p_entry = 0;
		}
		else {
			SAlloc::F(p_entry);							
			ok = -1;
		}
		CATCHZOK
		return ok;
	}
	//
	// ARG(rMgr IN): Менеджер записей
	// ARG(pPage IN): Страница, в которую вставляются записи
	// ARG(maxRecSize IN): Максимальный размер записи (фактический размер генерируется случайным образом, но не более maxRecSize)
	// ARG(rDataList OUT): Коллекция, в которую добавляется дубликат вставленной записи для последующей верификации
	//
	int UpdateOnPage(SRecPageManager & rMgr, SDataPage_ * pPage, const uint maxRecSize, SCollection & rDataList, uint dataListEntryIdx)
	{
		assert(pPage != 0);
		int    ok = 1;
		uint   rs = SLS.GetTLA().Rg.GetUniformIntPos(maxRecSize+1);
		assert(rs > 0);
		SRecPageManager_DataEntry * p_entry = static_cast<SRecPageManager_DataEntry *>(rDataList.at(dataListEntryIdx));
		assert(p_entry);
		SRecPageManager_DataEntry * p_upd_entry = SRecPageManager_DataEntry::Generate(rs);
		assert(p_upd_entry);
		uint64 rowid = p_entry->RowId;
		SDataPageHeader::Stat st;
		STempBuffer rec_buf(maxRecSize*2); // В это буфер мы будем считывать записи для верификации
		assert(rec_buf.IsValid());
		const int updr = rMgr.UpdateOnPage(pPage, rowid, p_upd_entry+1, p_upd_entry->Size);
		THROW(updr);
		THROW(pPage->GetStat(st, 0));
		{
			p_upd_entry->RowId = rowid;
			if(updr > 0) {
				rDataList.atFree(dataListEntryIdx);
				p_entry = 0;
				rDataList.atInsert(dataListEntryIdx, p_upd_entry);

				SRecPageManager_DataEntry * p_upd_entry2 = static_cast<SRecPageManager_DataEntry *>(rDataList.at(dataListEntryIdx));
				assert(p_upd_entry2 == p_upd_entry);

				uint  seq = 0;
				uint  ofs = 0;
				THROW(SRecPageManager::SplitRowId(p_upd_entry->RowId, &seq, &ofs));
				const uint read_result = pPage->Read(ofs, rec_buf, rec_buf.GetSize());
				THROW(read_result);
				if(read_result) {
					THROW(read_result == p_upd_entry->Size);
					THROW(memcmp(rec_buf, (p_upd_entry+1), read_result) == 0);
				}
			}
			else
				ok = -1; // Новая запись слишком велика для изменения в пределех одной страницы
		}
		THROW(pPage->GetStat(st, 0));
		THROW(rMgr.VerifyFreeList());
		CATCH
			ok = 0;
		ENDCATCH
		return ok;
	}
};

SLTEST_FIXTURE(SRecPageManager, SlTestFixtureRecPageManager)
{
	bool debug_mark = false;
	{
		SRecPageManager mgr(SMEGABYTE(4));
		SDataPage_ * p_page = mgr.AllocatePage(SDataPageHeader::tRecord);
		if(p_page) {
			const uint page_offs_list[] = { 32U, 65U, 130U, 259U, 517U };
			for(uint ofsidx = 0; ofsidx < SIZEOFARRAY(page_offs_list); ofsidx++) {
				const uint page_offs = page_offs_list[ofsidx];
				for(uint total_size = 1; total_size < SMEGABYTE(3); total_size++) {
					SDataPageHeader::RecPrefix pfx_wr;
					SDataPageHeader::RecPrefix pfx_rd;
					pfx_wr.SetTotalSize(total_size, SDataPageHeader::RecPrefix::fDeleted);
					const uint32 wr = p_page->WriteRecPrefix(page_offs, pfx_wr);
					SLCHECK_NZ(wr);
					SLCHECK_EQ(pfx_wr.PayloadSize+pfx_wr.GetPrefixSize(), pfx_wr.TotalSize);
					const uint32 rr = p_page->ReadRecPrefix(page_offs, pfx_rd);
					SLCHECK_NZ(rr);
					SLCHECK_EQ(rr, wr);
					SLCHECK_EQ(pfx_wr.PayloadSize, pfx_rd.PayloadSize);
					SLCHECK_EQ(pfx_wr.TotalSize, pfx_rd.TotalSize);
					SLCHECK_EQ((pfx_wr.Flags & SDataPageHeader::RecPrefix::fDeleted), (pfx_rd.Flags & SDataPageHeader::RecPrefix::fDeleted));
				}
			}
		}
	}
	{
		//
		// Тестирование работы в рамках единственной страницы данных
		//
		const uint   max_rec_size = 500;
		const uint   page_size = SKILOBYTE(512);
		const uint32 page_type = SDataPageHeader::tRecord;
		uint8 rec_buf[max_rec_size*2]; // В это буфер мы будем считывать записи для верификации
		SRecPageManager mgr(page_size);
		SDataPage_ * p_page = mgr.AllocatePage(page_type);
		SLCHECK_NZ(p_page);
		if(p_page) {
			//
			// Каждая итерация следующиего цикла: 
			// -- вставляет записи на страницу до тех пор пока там есть место,
			// -- проверяет валидность вставленных записей
			// -- удаляет все записи
			// таким образом, в конце цикла страница пуста и мы можем повторить то же самое снова
			//
			for(uint iter_idx = 0; iter_idx < 40; iter_idx++) {
				SCollection data_list;
				SDataPageHeader::Stat stat;
				//
				// Вставляем случайные записи сколько возможно
				//
				do {
					int iopr = F.InsertOnPage(mgr, p_page, max_rec_size, data_list, stat);
					SLCHECK_NZ(iopr);
				} while(CurrentStatus && stat.UsableBlockSize > 0);
				SLCHECK_NZ(data_list.getCount());
				{
					//
					// Проверяем вставленные записи
					//
					for(uint i = 0; i < data_list.getCount(); i++) {
						const SRecPageManager_DataEntry * p_entry = static_cast<const SRecPageManager_DataEntry *>(data_list.at(i));
						if(p_entry) {
							uint  seq = 0;
							uint  ofs = 0;
							SLCHECK_NZ(SRecPageManager::SplitRowId(p_entry->RowId, &seq, &ofs));
							const uint read_result = p_page->Read(ofs, rec_buf, sizeof(rec_buf));
							SLCHECK_NZ(read_result);
							if(read_result) {
								SLCHECK_EQ(read_result, p_entry->Size);
								SLCHECK_Z(memcmp(rec_buf, (p_entry+1), read_result));
							}
						}
					}
				}
				{
					//
					// Удаляем вставленные записи группами по 2 или 3 записи
					// для проверки слияния свободных областей
					//
					int _2_3_trigger = 0; // 0 - 2 records to delete, 1 - 3 records to delete
					uint recs_deleted = 0;
					const uint org_recs_count = data_list.getCount();
					while(data_list.getCount()) {
						uint recs_to_delete = 0;
						if(_2_3_trigger)
							recs_to_delete = MIN(3U, data_list.getCount());
						else
							recs_to_delete = MIN(2U, data_list.getCount());
						assert(oneof3(recs_to_delete, 1, 2, 3) && recs_to_delete <= data_list.getCount());
						//
						if(recs_to_delete == 3) {
							// удаляем в порядке 3 - 1 - 2
							uint64 rowid_list[3];
							rowid_list[0] = static_cast<const SRecPageManager_DataEntry *>(data_list.at(2))->RowId;
							rowid_list[1] = static_cast<const SRecPageManager_DataEntry *>(data_list.at(0))->RowId;
							rowid_list[2] = static_cast<const SRecPageManager_DataEntry *>(data_list.at(1))->RowId;
							for(uint j = 0; j < SIZEOFARRAY(rowid_list); j++) {
								SLCHECK_NZ(mgr.DeleteFromPage(p_page, rowid_list[j]));
								SLCHECK_NZ(mgr.VerifyFreeList());
								recs_deleted++;
							}
							data_list.atFree(0);
							data_list.atFree(0);
							data_list.atFree(0);
						}
						else if(recs_to_delete == 2) {
							// удаляем в порядке 2 - 1
							uint64 rowid_list[2];
							rowid_list[0] = static_cast<const SRecPageManager_DataEntry *>(data_list.at(1))->RowId;
							rowid_list[1] = static_cast<const SRecPageManager_DataEntry *>(data_list.at(0))->RowId;
							for(uint j = 0; j < SIZEOFARRAY(rowid_list); j++) {
								SLCHECK_NZ(mgr.DeleteFromPage(p_page, rowid_list[j]));
								SLCHECK_NZ(mgr.VerifyFreeList());
								recs_deleted++;
							}
							data_list.atFree(0);
							data_list.atFree(0);
						}
						else {
							assert(recs_to_delete == 1);
							// удаляем в порядке 2 - 1
							uint64 rowid_list[1];
							rowid_list[0] = static_cast<const SRecPageManager_DataEntry *>(data_list.at(0))->RowId;
							for(uint j = 0; j < SIZEOFARRAY(rowid_list); j++) {
								SLCHECK_NZ(mgr.DeleteFromPage(p_page, rowid_list[j]));
								SLCHECK_NZ(mgr.VerifyFreeList());
								recs_deleted++;
							}
							data_list.atFree(0);
						}
						//
						_2_3_trigger = !_2_3_trigger;
					}
					{
						SDataPageHeader::Stat st;
						SLCHECK_NZ(p_page->GetStat(st, 0));
						SLCHECK_NZ(st.IsPageFree());
					}
				}
			}
			{
				// Тест изменения записи в рамках единственной страницы
				// Сейчас страница p_page пуста
				//
				// План теста: 
				// - Единственная запись:
				//   -- Генерируем случайную запись и вставляем ее на страницу затем
				//      многократно генерируем новые данные случайного размера и обновляем ими вставленную изначально запись
				// - Две последние записи:
				//   -- Вставляем на страницу случайные записи насколько хватает места
				//      Предпоследнюю запись пытаемся многократно изменить
				SCollection data_list;
				{
					//
					// Тестирование вставки и изменения единственной записи на странице
					//
					TSVector <SRecPageFreeList::Entry> free_list;
					uint rs = SLS.GetTLA().Rg.GetUniformIntPos(max_rec_size+1);
					if(rs > 0) {		
						SRecPageManager_DataEntry * p_entry = SRecPageManager_DataEntry::Generate(rs);
						if(p_entry) {
							int gflpr = mgr.GetFreeListForPage(p_page, free_list);
							uint tail_size = 0;
							const SRecPageFreeList::Entry * p_free_entry = SRecPageFreeList::FindOptimalFreeEntry(free_list, p_entry->Size, &tail_size);
							if(p_free_entry) {
								const uint64 rowid = p_free_entry->RowId;
								SLCHECK_LE(p_entry->Size, p_free_entry->FreeSize);
								int wr = mgr.WriteToPage(p_page, rowid, p_entry+1, p_entry->Size);
								SLCHECK_NZ(wr > 0);
								p_entry->RowId = rowid;
								data_list.insert(p_entry);
								p_entry = 0;
								const uint data_list_idx = data_list.getCount()-1;
								for(uint i = 0; i < 1000; i++) {
									int uopr = F.UpdateOnPage(mgr, p_page, max_rec_size, data_list, data_list_idx);
									SLCHECK_NZ(uopr > 0); // Запись единственная по этому не может быть, что не хватило места на странице
								}
							}
						}
					}
				}
				{
					//
					// Тестирование изменения последней записи на странице
					//   вставляем записи до тех пор пока не останется менее max_rec_size свободных байт
					//   далее вставляем последнюю запись и модифицируем ее много раз
					//
					SDataPageHeader::Stat stat;
					do {
						int iopr = F.InsertOnPage(mgr, p_page, max_rec_size, data_list, stat);
						SLCHECK_NZ(iopr);
					} while(CurrentStatus && stat.UsableBlockSize > max_rec_size);
					if(CurrentStatus) {
						//
						// Теперь вставляем последнюю запись, которую будем нещадно модифицировать
						//
						const uint preserve_data_list_count = data_list.getCount();
						int iopr = 0;
						do {
							iopr = F.InsertOnPage(mgr, p_page, max_rec_size, data_list, stat);
						} while(iopr < 0);
						SLCHECK_NZ(iopr > 0);
						SLCHECK_EQ(data_list.getCount(), preserve_data_list_count+1);
						if(CurrentStatus) {
							const uint data_list_idx = data_list.getCount()-1;
							uint  success_count = 0;
							uint  iter_no = 0;
							for(; CurrentStatus && iter_no < 10000; iter_no++) {
								int uopr = F.UpdateOnPage(mgr, p_page, max_rec_size, data_list, data_list_idx);
								SLCHECK_NZ(uopr);
								if(uopr > 0)
									success_count++;
							}
							debug_mark = true;
						}
					}
				}
				{
					// Теперь мы меняем произвольные записи на странице много раз
					if(CurrentStatus) {
						uint  success_count = 0;
						uint  iter_no = 0;
						for(; CurrentStatus && iter_no < 100000; iter_no++) {
							uint   data_list_idx = SLS.GetTLA().Rg.GetUniformIntPos(data_list.getCount()+1)-1;
							assert(data_list_idx < data_list.getCount());
							int uopr = F.UpdateOnPage(mgr, p_page, max_rec_size, data_list, data_list_idx);
							SLCHECK_NZ(uopr);
							if(uopr > 0)
								success_count++;
						}
						debug_mark = true;
					}
				}
			}
		}
	}
	{
		const uint page_size_list[] = { 512, 512 * 2, 512 * 3, 512 * 4, 512 * 5, 512 * 6, 512 * 1024, SMEGABYTE(2) };
		for(uint psi = 0; psi < SIZEOFARRAY(page_size_list); psi++) {
			const uint page_size = page_size_list[psi];
			for(uint seq = 1; seq < SMEGABYTE(1); seq += 7) {
				uint offset_list[1024];
				uint offset_list_count = 0;
				{
					for(uint i = sizeof(SDataPageHeader); i < 128; i++) {
						offset_list[offset_list_count++] = i;
					}
				}
				offset_list[offset_list_count++] = page_size-1;
				{
					for(uint i = 129; offset_list_count < SIZEOFARRAY(offset_list) && i < page_size; i += 119) {
						offset_list[offset_list_count++] = i;
					}
				}
				SLCHECK_Z(SRecPageManager::MakeRowId(page_size, seq, page_size)); // ошибочное смещение
				SLCHECK_Z(SRecPageManager::MakeRowId(page_size, 0, page_size-7)); // ошибочный номер страницы (0)
				for(uint oi = 0; oi < offset_list_count; oi++) {
					const uint offs = offset_list[oi];
					uint64 row_id = SRecPageManager::MakeRowId(page_size, seq, offs);
					SLCHECK_NZ(row_id);
					uint seq__ = 0;
					uint ofs__ = 0;
					SRecPageManager::SplitRowId_WithPageSizeCheck(row_id, page_size, &seq__, &ofs__);
					SLCHECK_EQ(seq__, seq);
					SLCHECK_EQ(ofs__, offs);
				}
			}			
		}
	}
	{
		SCollection data_list;
		const uint entry_count = 1000;
		const uint max_rec_size = 500;
		SRecPageManager rm(4096);
		{
			for(uint i = 0; i < entry_count; i++) {
				uint rs = SLS.GetTLA().Rg.GetUniformIntPos(max_rec_size+1);
				if(rs > 0) {
					SRecPageManager_DataEntry * p_entry = SRecPageManager_DataEntry::Generate(rs);
					if(p_entry) {
						uint64 row_id = 0;
						const int write_result = rm.Write(&row_id, SDataPageHeader::tRecord, p_entry+1, p_entry->Size);
						SLCHECK_NZ(write_result);
						if(write_result) {
							p_entry->RowId = row_id;
							data_list.insert(p_entry);
						}
						else
							SAlloc::F(p_entry);
					}
				}
			}
		}
		{
			for(uint i = 0; i < data_list.getCount(); i++) {
				const SRecPageManager_DataEntry * p_entry = static_cast<const SRecPageManager_DataEntry *>(data_list.at(i));
				if(p_entry) {
					uint8 rec_buf[max_rec_size*2];
					const uint read_result = rm.Read(p_entry->RowId, rec_buf, sizeof(rec_buf));
					SLCHECK_NZ(read_result);
					if(read_result) {
						SLCHECK_EQ(read_result, p_entry->Size);
						SLCHECK_Z(memcmp(rec_buf, (p_entry+1), read_result));
					}
				}
			}
		}
	}
	return CurrentStatus;
}

SLTEST_R(PPExprParser)
{
	struct TestExpr {
		const char * P_Expr;
		double EstResult;
	};
	// sieve[0,45;100?0,40;500?0,3](lottag.manufprice)
	const TestExpr expr_list_valid[] = {
		{ "518.3 * 1.1E4", 5701300 },
		{ "1.7E-4 - 1.1E-5", 0.000159 },
		{ " 4* ( 6 + 3 ) ", 36 },
		{ " 1.3 / (11 - 9)", 0.65 },
		{ "sieve[0,45;100?0,40;500?0,3](200.1)", 0.4 },
		{ "sieve[0,45;100?0,40;500?0,3](100)", 0.4 },
		{ "sieve[0,45;100?0,40;500?0,3](99.99)", 0.45 },
		//{ "sieve[0.0; 5?1; 6?2; 7?3](5.5)", 2.0 },
		{ "0.719 = 0.7 + 0.019", 1.0 },
		{ "0.719 != 0.7 + 0.019", 0.0 },
		{ "0.719 != 0.7 * 0.019", 1.0 },
		{ "1.5 > 1.4", 1.0 },
		{ "0.5 > 1.4", 0.0 },
		{ "0.5 >= 1.4", 0.0 },
		{ "1.5 >= 1.5", 1.0 },
		{ "?(1.9 >= 1.5, 7, 8.9)", 7.0 },
		{ "?(1.9 <= 1.5, 7, 8.9)", 8.9 },
		{ "1.5 >= 1.0001", 1.0 },
		{ "-5 <= 0.0", 1.0 },
		{ "-5 <= -2 * 2.5", 1.0 },
		{ "-1.5 * 2 - 2 = -2 * 2.5", 1.0 },
		{ "sin(pi/2)", sin(SMathConst::Pi/2.0) },
		{ "cos(pi/4)", cos(SMathConst::Pi/4.0) },
		{ "1", 1.0 },
		{ "1 + 1000", 1001.0 },
		{ "2 + 1000 * 7", 7002.0 },
	};
	const  double tolerance = 1.0e-8;
	double result = 0.0;
	for(uint i = 0; i < SIZEOFARRAY(expr_list_valid); i++) {
		const  char * p_expr = expr_list_valid[i].P_Expr;
		const  double est_result = expr_list_valid[i].EstResult;
		SLCHECK_NZ(PPExprParser::CalcExpression(p_expr, &result, 0/*const PPCalcFuncList * pFuncList*/, 0/*ExprEvalContext * pCtx*/));
		SLCHECK_EQ_TOL(result, est_result, tolerance);
	}
	return CurrentStatus;
}

SLTEST_R(Wildberries_ApiKey)
{
	SString in_buf;
	SString left_buf;
	SString right_buf;
	(in_buf = GetSuiteEntry()->InPath).SetLastSlash().Cat("apikey.txt");
	SFile inf(in_buf, SFile::mRead);
	while(inf.ReadLine(in_buf, SFile::rlfChomp|SFile::rlfStrip)) {
		if(in_buf.Divide(':', left_buf, right_buf) > 0) {
			if(left_buf.IsEqiAscii("wildberries")) {
				PPMarketplaceInterface_Wildberries::ApiTokenDecodeResult tr;
				int r = PPMarketplaceInterface_Wildberries::ParseApiToken(right_buf, &tr);
				if(right_buf == "badapikey") {
					SLCHECK_Z(r);
				}
				else {
					SLCHECK_NZ(r);
				}
			}
		}
	}
	return CurrentStatus;
}

SLTEST_R(PPSync) // @v12.4.1 @construction
{
	//
	// План теста:
	// -- Создаем пустой каталог, в котором будет находится файл блокировок ppsync.bin
	// -- Из основной функции создаем один мьютекс и блокируем его. Этот мьютекс будем проверять из всех потоков.
	// -- Из основной функции создаем один мьютекс, блокируем и сразу снимаем с него блокировку. Этот мьютекс будем проверять из всех потоков.
	// -- Создаем несколько потоков каждый из которых со случайным интервалом времени пытается блокировать один из группы предопределенных мьютексов,
	//   а затем снова разблокирует через 250ms.
	//   Все такие попытки должны быть удачными.
	//
	constexpr uint max_thread_count = 3;

	class CommonData {
	public:
		CommonData(const char * pPath) : Path(pPath), LockedMutexObj(PPOBJ_ACCOUNT2, 51), UnlockedMutexObj(PPOBJ_GOODSSTRUC, 2202),
			LockedMutexId(0), UnlockedMutexId(0), MaxThrIterCount(50)
		{
			memzero(ThreadResultList, sizeof(ThreadResultList));
			MutexObjList.Add(PPOBJ_PERSON, 1001);
			MutexObjList.Add(PPOBJ_GOODS, 2003);
			MutexObjList.Add(PPOBJ_BILL, 10101);
			MutexObjList.Add(PPOBJ_BILL, 10102);
			MutexObjList.Add(PPOBJ_CSESSION, 4012);
			MutexObjList.Add(PPOBJ_UNIT, 1);
			MutexObjList.Add(PPOBJ_TSESSION, 5101);
			MutexObjList.Add(PPOBJ_PROCESSOR, 1011);
			MutexObjList.Add(PPOBJ_PROCESSOR, 1111);
			MutexObjList.Add(PPOBJ_GOODS, 2004);
			MutexObjList.Add(PPOBJ_GOODS, 2005);
			MutexObjList.Add(PPOBJ_UNIT, 3);
			MutexObjList.Add(PPOBJ_UNIT, 11);
			MutexObjList.Add(PPOBJ_BILL, 10202);
			for(uint i = 0; i < SIZEOFARRAY(ThreadResultList); i++) {
				ThreadResultList[i] = 1;
			}
		}
		const SString Path;
		PPObjIDArray MutexObjList;
		const SObjID LockedMutexObj;
		const SObjID UnlockedMutexObj;
		const  uint MaxThrIterCount;
		long   LockedMutexId;
		long   UnlockedMutexId;
		int    ThreadResultList[max_thread_count];
	};
	HANDLE thread_list[max_thread_count];
	SString temp_buf;
	SString path;
	memzero(thread_list, sizeof(thread_list));
	(path = GetSuiteEntry()->OutPath).SetLastSlash().Cat("ppsync");
	{
		S_GUID uuid(SCtrGenerate_);
		uuid.ToStr(S_GUID::fmtPlain, temp_buf);
		path.SetLastSlash().Cat(temp_buf);
	}
	THROW(SFile::CreateDir(path));
	{
		class _LocalThread : public PPThread {
		public:
			_LocalThread(CommonData & rData, uint thrIdx) : PPThread(PPThread::kUnknown, "Test-PPSync", 0), ThrIdx(thrIdx), R_Data(rData)
			{
				InitStartupSignal();
			}
			virtual void Startup()
			{
				PPThread::Startup();
				SignalStartup();
			}
			virtual void Run()
			{
				//R_Data.ThreadResultList[ThrIdx] = 1;
				const long processing_time_s = 120;
				const LDATETIME start_dtm = getcurdatetime_();
				PPSync sync;
				THROW(sync.Init(R_Data.Path));
				{
					LongArray idx_list;
					{
						for(uint i = 0; i < R_Data.MutexObjList.getCount(); i++) {
							idx_list.add(i);
						}
						idx_list.shuffle();
					}
					uint  iter_no = 0;
					const int r1 = 0;//sync.GetObjMutexState(R_Data.LockedMutexObj.Obj, R_Data.LockedMutexObj.Id);
					const int r2 = 0;//sync.GetObjMutexState(R_Data.UnlockedMutexObj.Obj, R_Data.UnlockedMutexObj.Id);
					THROW(r1 > 0);
					THROW(r2 <= 0);
					do {
						const uint create_mutex_try_count_max = 4;
						uint create_mutex_try_count = 0;
						for(uint i = 0; i < idx_list.getCount(); i++) {
							iter_no++;
							const uint idx = idx_list.get(i);
							const SObjID & r_oid = R_Data.MutexObjList.at(idx);
							long  mtx_id = 0;
							//const uint _delay_ms = SLS.GetTLA().Rg.GetUniformIntPos(6000) + 500/*гарантированно больше 500 чтоб другой поток успел снять блокировку если устанавливал*/;
							const uint _delay_ms = 1000 + (idx * 50);
							SDelay(_delay_ms);
							//int r = sync.GetObjMutexState(r_oid.Obj, r_oid.Id);
							int r3 = 0;
							for(create_mutex_try_count = 0; r3 <= 0 && create_mutex_try_count < create_mutex_try_count_max; create_mutex_try_count++) {
								r3 = sync.CreateMutex_(DS.GetConstTLA().GetThreadID(), r_oid.Obj, r_oid.Id, &mtx_id, 0);
							}
							if(r3 > 0) {
								SDelay(10);
								sync.ReleaseMutex(mtx_id);
							}
							else {
								CALLEXCEPT();
							}
						}
					} while(diffdatetimesec(getcurdatetime_(), start_dtm) < processing_time_s);
				}
				CATCH
					R_Data.ThreadResultList[ThrIdx] = 0;
				ENDCATCH
			}
			CommonData & R_Data;
			const uint ThrIdx;
		};
		CommonData commdata(path);
		PPSync main_thr_sync;
		THROW(main_thr_sync.Init(commdata.Path));
		THROW(main_thr_sync.CreateMutex_(DS.GetConstTLA().GetThreadID(), commdata.LockedMutexObj.Obj, commdata.LockedMutexObj.Id, &commdata.LockedMutexId, 0));
		THROW(main_thr_sync.CreateMutex_(DS.GetConstTLA().GetThreadID(), commdata.UnlockedMutexObj.Obj, commdata.UnlockedMutexObj.Id, &commdata.UnlockedMutexId, 0));
		THROW(main_thr_sync.ReleaseMutex(commdata.UnlockedMutexId));
		SDelay(500);
		{
			uint   tc = 0;
			{
				for(uint i = 0; i < max_thread_count; i++) {
					_LocalThread * p_thr = new _LocalThread(commdata, i);
					if(p_thr) {
						p_thr->Start(1);
						thread_list[tc++] = *p_thr;
					}
				}
			}
			WaitForMultipleObjects(tc, thread_list, TRUE, INFINITE);
			{
				for(uint i = 0; i < max_thread_count; i++) {
					SLCHECK_NZ(commdata.ThreadResultList[i]);
				}
			}
		}
	}
	CATCH
		CurrentStatus = 0;
	ENDCATCH
	return CurrentStatus;
}

SLTEST_R(LocalStateBinderyCore) // @v12.5.9
{
	constexpr uint max_iter = 1000;
	constexpr uint max_serial_iter = 50;
	constexpr uint max_serial_sub_iter = 100;
	constexpr uint serial_delay_ms = 15;

	uint   err_count = 0;
	SString temp_buf;
	SString path;
	{
		long   path_seq = 0;
		(path = GetSuiteEntry()->OutPath).SetLastSlash().Cat("LocalStateBindery");
		do {
			(temp_buf = path).SetLastSlash().CatLongZ(++path_seq, 4);
		} while(SFile::IsDir(temp_buf));
		path = temp_buf;
		LocalStateBinderyCore instance(SConstructorTest, path);
		SLCHECK_NZ(instance.IsValid());
		if(instance.IsValid()) {
			uint8  buf_to_put[4096];
			SBuffer buf_to_work;
			SBuffer buf_to_read;
			SBuffer buf_to_fetch;
			SRandGenerator & r_rg = SLS.GetTLA().Rg;
			{
				//
				// Static State
				//
				for(uint i = 0; i < max_iter; i++) {
					LocalStateBinderyCore::StateIdent ident;
					const uint buf_to_put_size = r_rg.GetUniformIntPos(4011);
					r_rg.ObfuscateBuffer(buf_to_put, buf_to_put_size);
					ident.Kind = LocalStateBinderyCore::kViewPosition;
					ident.Subj = (i % 5) + 1;
					PPID   new_id = 0;
					PPID   test_id = 0;
					PPID   test_id2 = 0;
					buf_to_work.Z().Write(buf_to_put, buf_to_put_size);
					int    rr = instance.RegisterState(&new_id, ident, buf_to_work, 1);
					int    gr = 0;
					int    gr2 = 0;
					int    vr = 0;
					if(rr) {
						gr = instance.GetState(ident, &test_id, &buf_to_read);
						if(gr > 0) {
							if(test_id == new_id && buf_to_read.IsEq(buf_to_work))
								vr = 1;
						}
						//
						buf_to_fetch.Z();
						gr2 = instance.FetchState(ident, &test_id2, &buf_to_fetch);
						SLCHECK_NZ(buf_to_fetch.IsEq(buf_to_read));
						SLCHECK_EQ(gr2, 2); // Так как RegisterState внес данные в кэш, то этот вызов должен быть строго из памяти
						buf_to_read.Z();
					}
					if(!rr || gr <= 0 || !vr) {
						err_count++;
					}
					SDelay(serial_delay_ms);
				}
			}
			SLCHECK_Z(err_count);
			if(!err_count) {
				//
				// Serial State
				//
				for(uint si = 0; si < max_serial_iter; si++) {
					const  int64  subj = (si + 1);
					TSCollection <LocalStateBinderyCore::SerialEntry> pattern_list;
					uint   local_err_count = 0;
					for(uint i = 0; i < max_serial_sub_iter; i++) {
						LocalStateBinderyCore::StateIdent ident;
						const uint buf_to_put_size = r_rg.GetUniformIntPos(4011);
						r_rg.ObfuscateBuffer(buf_to_put, buf_to_put_size);
						ident.Kind = LocalStateBinderyCore::kInput;
						ident.Subj = subj;
						PPID   new_id = 0;
						PPID   test_id = 0;
						buf_to_work.Z().Write(buf_to_put, buf_to_put_size);
						const  int rr = instance.RegisterState(&new_id, ident, buf_to_work, 1);
						if(!rr) {
							local_err_count++;
						}
						else {
							LocalStateBinderyCore::SerialEntry * p_new_entry = pattern_list.CreateNewItem();
							p_new_entry->ID = new_id;
							p_new_entry->Buf = buf_to_work;
						}
						SDelay(serial_delay_ms);
					}
					err_count += local_err_count;
					SLCHECK_Z(local_err_count);
					if(!local_err_count) {
						TSCollection <LocalStateBinderyCore::SerialEntry> test_list;
						TSCollection <LocalStateBinderyCore::SerialEntry> test_list2;
						LocalStateBinderyCore::StateIdent ident;
						ident.Kind = LocalStateBinderyCore::kInput;
						ident.Subj = subj;
						const  int gr = instance.GetStateSerial(ident, 0, &test_list);
						if(gr > 0) {
							SLCHECK_EQ(test_list.getCount(), pattern_list.getCount());
							if(test_list.getCount() == pattern_list.getCount()) {
								for(uint tli = 0; tli < test_list.getCount(); tli++) {
									const LocalStateBinderyCore::SerialEntry * p_test_entry = test_list.at(tli);
									assert(p_test_entry);
									SLCHECK_NZ(p_test_entry);
									if(p_test_entry) {
										uint   pli = 0;
										const  bool sr = pattern_list.lsearch(&p_test_entry->ID, &pli, CMPF_LONG);
										SLCHECK_NZ(sr);
										if(sr) {
											const LocalStateBinderyCore::SerialEntry * p_pattern_entry = pattern_list.at(pli);
											assert(p_pattern_entry);
											SLCHECK_NZ(p_pattern_entry);
											if(p_pattern_entry) {
												SLCHECK_NZ(p_pattern_entry->Buf.IsEq(p_test_entry->Buf));
											}
										}
									}
								}
							}
							const  int gr2 = instance.FetchStateSerial(ident, 0, &test_list2);
							SLCHECK_EQ(gr2, 2); // Так как RegisterState внес данные в inmem-список, то этот вызов должен быть строго из памяти
							{
								if(test_list2.getCount() == pattern_list.getCount()) {
									for(uint tli = 0; tli < test_list2.getCount(); tli++) {
										const LocalStateBinderyCore::SerialEntry * p_test_entry = test_list2.at(tli);
										assert(p_test_entry);
										SLCHECK_NZ(p_test_entry);
										if(p_test_entry) {
											uint   pli = 0;
											const  bool sr = pattern_list.lsearch(&p_test_entry->ID, &pli, CMPF_LONG);
											SLCHECK_NZ(sr);
											if(sr) {
												const LocalStateBinderyCore::SerialEntry * p_pattern_entry = pattern_list.at(pli);
												assert(p_pattern_entry);
												SLCHECK_NZ(p_pattern_entry);
												if(p_pattern_entry) {
													SLCHECK_NZ(p_pattern_entry->Buf.IsEq(p_test_entry->Buf));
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
	return CurrentStatus;
}

SLTEST_R(ChZnCode)
{
	int    bm = -1;
	SString temp_buf;
	SString out_buf;

	if(pBenchmark == 0) 
		bm = 0;
	else if(sstreqi_ascii(pBenchmark, "bigset")) 
		bm = 1;
	if(bm == 0) {
		(temp_buf = GetSuiteEntry()->InPath).SetLastSlash().Cat("chzn-marks.txt");
		SFile f_in(temp_buf, SFile::mRead);
		if(f_in.IsValid()) {
			PPGetPath(PPPATH_TESTROOT, temp_buf);
			(temp_buf = GetSuiteEntry()->OutPath).SetLastSlash().Cat("chzn-marks-result-regular_test.txt");
			SFile f_out2(temp_buf, SFile::mWrite);
			if(f_out2.IsValid()) {
				uint   line_no = 0;
				while(f_in.ReadLine(temp_buf, SFile::rlfChomp|SFile::rlfStrip)) {
					line_no++;
					size_t comment_pos = 0;
					if(temp_buf.Search("///", 0, 0, &comment_pos)) {
						temp_buf.Trim(comment_pos).Strip();
					}
					if(temp_buf.NotEmpty()) {
						const  SString original_text(temp_buf);
						GtinStruc gts;
						(temp_buf = original_text).Transf(CTRANSF_UTF8_TO_INNER);
						const  int pczcr = PPChZnPrcssr::ParseChZnCode(temp_buf, gts, 0);
						const  int ntok = gts.GetSpecialNaturalToken();
						SLCHECK_NZ(pczcr);
						out_buf.Z().CR().Cat(original_text).Space().CatEq("parse-result", pczcr).CatChar('(').Cat(ntok).CatChar(')');
						gts.Debug_Output(temp_buf);
						out_buf.CR().Cat(temp_buf);
						f_out2.WriteLine(out_buf);
					}
				}
			}
		}
	}
	else if(bm == 1) {
		(temp_buf = GetSuiteEntry()->InPath).SetLastSlash().Cat("chzn-marks-profile.txt");
		SFile f_in(temp_buf, SFile::mRead);
		if(f_in.IsValid()) {
			while(f_in.ReadLine(temp_buf, SFile::rlfChomp|SFile::rlfStrip)) {
				size_t comment_pos = 0;
				if(temp_buf.Search("///", 0, 0, &comment_pos)) {
					temp_buf.Trim(comment_pos).Strip();
				}
				if(temp_buf.NotEmpty()) {
					const  SString original_text(temp_buf);
					GtinStruc gts;
					(temp_buf = original_text).Transf(CTRANSF_UTF8_TO_INNER);
					PPChZnPrcssr::ParseChZnCode(temp_buf, gts, 0);
				}
			}
		}
	}
	return CurrentStatus;
}

int _ParseAggrMarkJsonResult(const SJson * pJs, long parentId, PPLotExtCodeContainer::MarkSet & rResult);

SLTEST_R(PPLotExtCodeContainer)
{
	SString temp_buf;
	SString fn_in;
	SString fn_out;
	(fn_in = GetSuiteEntry()->InPath).SetLastSlash().Cat("chzn_mark_aggr_list.json");
	SJson * p_js = SJson::ParseFile(fn_in);
	SJson * p_js2 = 0;
	if(p_js) {
		PPLotExtCodeContainer::MarkSet ms;
		PPLotExtCodeContainer::MarkSet ms2;
		const  int  r = _ParseAggrMarkJsonResult(p_js, 0, ms);		
		SLCHECK_NZ(r);
		SLCHECK_NZ(ms.GetCount());
		if(r) {
			SJson * p_js_reverse = ms.ToJson(0);
			if(p_js_reverse) {
				(fn_out = GetSuiteEntry()->OutPath).SetLastSlash().Cat("chzn_mark_aggr_list-reverse.json");
				{
					SFile f_out(fn_out, SFile::mWrite);
					p_js_reverse->ToStr(temp_buf);
					f_out.Write(temp_buf.cptr(), temp_buf.Len());
				}
				{
					p_js2 = SJson::ParseFile(fn_out);
					SLCHECK_NZ(p_js2);
					const  int  r2 = _ParseAggrMarkJsonResult(p_js2, 0, ms2);		
					SLCHECK_NZ(r2);
				}
				const   bool is_eq = ms.IsEq(ms2);
				SLCHECK_NZ(is_eq);
				//const  int cr = SFile::Compare(fn_in, fn_out, 0);
				//SLCHECK_EQ(cr, 1);
			}
		}
	}
	delete p_js;
	delete p_js2;
	return CurrentStatus;
}
//
// Descr: Тест функции PPChZnPrcssr::EstimateQuantityAdequacy(uint itemQtty, uint minPackage, uint markCount)
//   Приоритет диагностики
//     1) M == Q            → eqarOK
//     2) M == 0            → eqarMcZero
//     3) M > Q             → eqarMcGtQtty
//     4) P <= 1            → eqarUndefPackage   // только если 0 < M < Q
//     5) иначе             → eqarOK / eqarUndecomposable
//
SLTEST_R(PPChZnPrcssr_EstimateQuantityAdequacy) // @v12.7.10
{
	struct TestEntry {
		uint   MinPackage;
		uint   ItemQtty;
		uint   MarkCount;
		int    ExpectedResult;
	};
	//
	// В этой функции три тестовых набора, подготовленных разными LLM'ами. Все три набора проходят проверку.
	//

	static const TestEntry test_entry_list2[] = {
		//           P        Q        M   expected
		// ----- P == 1: приоритет McZero / McGtQtty над UndefPackage
		{  1,        0,        0,  PPChZnPrcssr::eqarOK             }, // M == Q
		{  1,        1,        1,  PPChZnPrcssr::eqarOK             },
		{  1,       10,       10,  PPChZnPrcssr::eqarOK             },
		{  1,      100,      100,  PPChZnPrcssr::eqarOK             },
		{  1,        1,        0,  PPChZnPrcssr::eqarMcZero         }, // раньше UndefPackage
		{  1,        5,        0,  PPChZnPrcssr::eqarMcZero         },
		{  1,       10,        0,  PPChZnPrcssr::eqarMcZero         },
		{  1,      100,        0,  PPChZnPrcssr::eqarMcZero         },
		{  1,        0,        1,  PPChZnPrcssr::eqarMcGtQtty       }, // раньше UndefPackage
		{  1,        1,        2,  PPChZnPrcssr::eqarMcGtQtty       },
		{  1,       10,       11,  PPChZnPrcssr::eqarMcGtQtty       },
		{  1,      100,      101,  PPChZnPrcssr::eqarMcGtQtty       },
		{  1,        2,        1,  PPChZnPrcssr::eqarUndefPackage   }, // 0 < M < Q
		{  1,        5,        3,  PPChZnPrcssr::eqarUndefPackage   },
		{  1,       10,        1,  PPChZnPrcssr::eqarUndefPackage   },
		{  1,       10,        9,  PPChZnPrcssr::eqarUndefPackage   },
		{  1,      100,        1,  PPChZnPrcssr::eqarUndefPackage   },
		{  1,      100,       50,  PPChZnPrcssr::eqarUndefPackage   },
		{  1,      100,       99,  PPChZnPrcssr::eqarUndefPackage   },
		// ----- M == Q, P > 1 → OK (в т.ч. Q == 0)
		{  6,        0,        0,  PPChZnPrcssr::eqarOK             },
		{  6,        1,        1,  PPChZnPrcssr::eqarOK             },
		{  6,        5,        5,  PPChZnPrcssr::eqarOK             },
		{  6,        6,        6,  PPChZnPrcssr::eqarOK             },
		{  6,      100,      100,  PPChZnPrcssr::eqarOK             },
		{  8,        0,        0,  PPChZnPrcssr::eqarOK             },
		{  8,        7,        7,  PPChZnPrcssr::eqarOK             },
		{  8,        8,        8,  PPChZnPrcssr::eqarOK             },
		{  8,      100,      100,  PPChZnPrcssr::eqarOK             },
		{ 10,        0,        0,  PPChZnPrcssr::eqarOK             },
		{ 10,        9,        9,  PPChZnPrcssr::eqarOK             },
		{ 10,       10,       10,  PPChZnPrcssr::eqarOK             },
		{ 10,      999,      999,  PPChZnPrcssr::eqarOK             },
		{ 12,        0,        0,  PPChZnPrcssr::eqarOK             },
		{ 12,       11,       11,  PPChZnPrcssr::eqarOK             },
		{ 12,       12,       12,  PPChZnPrcssr::eqarOK             },
		{ 12,      144,      144,  PPChZnPrcssr::eqarOK             },
		{ 48,        0,        0,  PPChZnPrcssr::eqarOK             },
		{ 48,        1,        1,  PPChZnPrcssr::eqarOK             },
		{ 48,       47,       47,  PPChZnPrcssr::eqarOK             },
		{ 48,       48,       48,  PPChZnPrcssr::eqarOK             },
		{ 48,      480,      480,  PPChZnPrcssr::eqarOK             },
		// ----- M == 0, Q > 0, P > 1 → McZero (раньше, чем UndefPackage / Undecomposable)
		{  6,        1,        0,  PPChZnPrcssr::eqarMcZero         },
		{  6,        6,        0,  PPChZnPrcssr::eqarMcZero         },
		{  6,      100,        0,  PPChZnPrcssr::eqarMcZero         },
		{  8,        8,        0,  PPChZnPrcssr::eqarMcZero         },
		{  8,      100,        0,  PPChZnPrcssr::eqarMcZero         },
		{ 10,        1,        0,  PPChZnPrcssr::eqarMcZero         },
		{ 10,      100,        0,  PPChZnPrcssr::eqarMcZero         },
		{ 12,       12,        0,  PPChZnPrcssr::eqarMcZero         },
		{ 48,       48,        0,  PPChZnPrcssr::eqarMcZero         },
		{ 48,      480,        0,  PPChZnPrcssr::eqarMcZero         },
		// ----- M > Q, P > 1 → McGtQtty
		{  6,        0,        1,  PPChZnPrcssr::eqarMcGtQtty       },
		{  6,        1,        2,  PPChZnPrcssr::eqarMcGtQtty       },
		{  6,        6,        7,  PPChZnPrcssr::eqarMcGtQtty       },
		{  6,      100,      101,  PPChZnPrcssr::eqarMcGtQtty       },
		{  8,        5,        6,  PPChZnPrcssr::eqarMcGtQtty       },
		{  8,        8,      100,  PPChZnPrcssr::eqarMcGtQtty       },
		{ 10,        1,        2,  PPChZnPrcssr::eqarMcGtQtty       },
		{ 10,      100,      101,  PPChZnPrcssr::eqarMcGtQtty       },
		{ 12,       12,       13,  PPChZnPrcssr::eqarMcGtQtty       },
		{ 48,        0,        1,  PPChZnPrcssr::eqarMcGtQtty       },
		{ 48,       48,       49,  PPChZnPrcssr::eqarMcGtQtty       },
		// ----- Q < P: упаковки невозможны; 0 < M < Q → Undecomposable
		{  6,        2,        1,  PPChZnPrcssr::eqarUndecomposable },
		{  6,        3,        2,  PPChZnPrcssr::eqarUndecomposable },
		{  6,        4,        3,  PPChZnPrcssr::eqarUndecomposable },
		{  6,        5,        1,  PPChZnPrcssr::eqarUndecomposable },
		{  6,        5,        4,  PPChZnPrcssr::eqarUndecomposable },
		{  8,        3,        2,  PPChZnPrcssr::eqarUndecomposable },
		{  8,        7,        1,  PPChZnPrcssr::eqarUndecomposable },
		{  8,        7,        6,  PPChZnPrcssr::eqarUndecomposable },
		{ 10,        4,        3,  PPChZnPrcssr::eqarUndecomposable },
		{ 10,        9,        1,  PPChZnPrcssr::eqarUndecomposable },
		{ 10,        9,        8,  PPChZnPrcssr::eqarUndecomposable },
		{ 12,        7,        6,  PPChZnPrcssr::eqarUndecomposable },
		{ 12,       11,        1,  PPChZnPrcssr::eqarUndecomposable },
		{ 12,       11,       10,  PPChZnPrcssr::eqarUndecomposable },
		{ 48,       47,        1,  PPChZnPrcssr::eqarUndecomposable },
		{ 48,       47,       46,  PPChZnPrcssr::eqarUndecomposable },
		// ----- P=6, разложимо
		{  6,        6,        1,  PPChZnPrcssr::eqarOK             }, // 1×6
		{  6,        7,        2,  PPChZnPrcssr::eqarOK             }, // 1×6 + 1
		{  6,        8,        3,  PPChZnPrcssr::eqarOK             },
		{  6,        9,        4,  PPChZnPrcssr::eqarOK             },
		{  6,       10,        5,  PPChZnPrcssr::eqarOK             },
		{  6,       11,        6,  PPChZnPrcssr::eqarOK             },
		{  6,       12,        1,  PPChZnPrcssr::eqarOK             }, // 1×12
		{  6,       12,        2,  PPChZnPrcssr::eqarOK             }, // 2×6
		{  6,       12,        7,  PPChZnPrcssr::eqarOK             }, // 1×6 + 6
		{  6,       13,        2,  PPChZnPrcssr::eqarOK             }, // 1×12 + 1
		{  6,       13,        3,  PPChZnPrcssr::eqarOK             }, // 2×6 + 1
		{  6,       18,        1,  PPChZnPrcssr::eqarOK             },
		{  6,       18,        2,  PPChZnPrcssr::eqarOK             },
		{  6,       18,        3,  PPChZnPrcssr::eqarOK             },
		{  6,       24,        4,  PPChZnPrcssr::eqarOK             },
		{  6,       30,        1,  PPChZnPrcssr::eqarOK             },
		{  6,       30,        2,  PPChZnPrcssr::eqarOK             },
		{  6,       30,        3,  PPChZnPrcssr::eqarOK             },
		{  6,       30,        4,  PPChZnPrcssr::eqarOK             },
		{  6,       30,        5,  PPChZnPrcssr::eqarOK             }, // 5×6, m_min == m_max
		{  6,       36,        6,  PPChZnPrcssr::eqarOK             }, // r==0, m_min == P == m_max
		{  6,       48,        1,  PPChZnPrcssr::eqarOK             },
		{  6,       48,        8,  PPChZnPrcssr::eqarOK             },
		{  6,       60,       10,  PPChZnPrcssr::eqarOK             },
		{  6,      100,        5,  PPChZnPrcssr::eqarOK             }, // 1×96 + 4
		{  6,      100,       16,  PPChZnPrcssr::eqarOK             },
		{  6,      100,       20,  PPChZnPrcssr::eqarOK             },
		// ----- P=6, неразложимо
		{  6,        6,        2,  PPChZnPrcssr::eqarUndecomposable }, // лишняя марка к 1×6
		{  6,        8,        1,  PPChZnPrcssr::eqarUndecomposable },
		{  6,        8,        2,  PPChZnPrcssr::eqarUndecomposable },
		{  6,        8,        4,  PPChZnPrcssr::eqarUndecomposable },
		{  6,        9,        2,  PPChZnPrcssr::eqarUndecomposable },
		{  6,        9,        3,  PPChZnPrcssr::eqarUndecomposable },
		{  6,        9,        5,  PPChZnPrcssr::eqarUndecomposable },
		{  6,       10,        3,  PPChZnPrcssr::eqarUndecomposable },
		{  6,       10,        4,  PPChZnPrcssr::eqarUndecomposable },
		{  6,       10,        6,  PPChZnPrcssr::eqarUndecomposable },
		{  6,       11,        1,  PPChZnPrcssr::eqarUndecomposable },
		{  6,       11,        2,  PPChZnPrcssr::eqarUndecomposable },
		{  6,       11,        5,  PPChZnPrcssr::eqarUndecomposable },
		{  6,       12,        3,  PPChZnPrcssr::eqarUndecomposable }, // лишняя марка к 2×6
		{  6,       13,        1,  PPChZnPrcssr::eqarUndecomposable },
		{  6,       13,        7,  PPChZnPrcssr::eqarUndecomposable },
		{  6,       18,        4,  PPChZnPrcssr::eqarUndecomposable },
		{  6,       20,        1,  PPChZnPrcssr::eqarUndecomposable },
		{  6,       20,        2,  PPChZnPrcssr::eqarUndecomposable },
		{  6,       20,        6,  PPChZnPrcssr::eqarUndecomposable },
		{  6,       24,        5,  PPChZnPrcssr::eqarUndecomposable },
		{  6,       30,        6,  PPChZnPrcssr::eqarUndecomposable }, // лишняя марка к 5×6
		{  6,       36,       12,  PPChZnPrcssr::eqarUndecomposable },
		{  6,      100,        2,  PPChZnPrcssr::eqarUndecomposable },
		{  6,      100,        3,  PPChZnPrcssr::eqarUndecomposable },
		{  6,      100,        4,  PPChZnPrcssr::eqarUndecomposable },
		// ----- P=8, разложимо
		{  8,        8,        1,  PPChZnPrcssr::eqarOK             },
		{  8,        9,        2,  PPChZnPrcssr::eqarOK             },
		{  8,       10,        3,  PPChZnPrcssr::eqarOK             },
		{  8,       15,        8,  PPChZnPrcssr::eqarOK             },
		{  8,       16,        1,  PPChZnPrcssr::eqarOK             },
		{  8,       16,        2,  PPChZnPrcssr::eqarOK             },
		{  8,       16,        9,  PPChZnPrcssr::eqarOK             },
		{  8,       24,        1,  PPChZnPrcssr::eqarOK             },
		{  8,       24,        2,  PPChZnPrcssr::eqarOK             },
		{  8,       24,        3,  PPChZnPrcssr::eqarOK             },
		{  8,       32,        2,  PPChZnPrcssr::eqarOK             },
		{  8,       32,        4,  PPChZnPrcssr::eqarOK             },
		{  8,       40,        3,  PPChZnPrcssr::eqarOK             },
		{  8,       40,        4,  PPChZnPrcssr::eqarOK             },
		{  8,       40,        5,  PPChZnPrcssr::eqarOK             }, // 5×8, m_min == m_max
		{  8,       40,        9,  PPChZnPrcssr::eqarOK             },
		{  8,       64,        1,  PPChZnPrcssr::eqarOK             },
		{  8,       64,        6,  PPChZnPrcssr::eqarOK             },
		{  8,       64,        7,  PPChZnPrcssr::eqarOK             },
		{  8,       64,        8,  PPChZnPrcssr::eqarOK             }, // r==0, m_min == P == m_max
		{  8,       80,       10,  PPChZnPrcssr::eqarOK             },
		{  8,      100,        5,  PPChZnPrcssr::eqarOK             }, // 1×96 + 4
		{  8,      100,        8,  PPChZnPrcssr::eqarOK             },
		{  8,      100,       12,  PPChZnPrcssr::eqarOK             },
		{  8,      100,       13,  PPChZnPrcssr::eqarOK             },
		// ----- P=8, неразложимо
		{  8,        8,        2,  PPChZnPrcssr::eqarUndecomposable },
		{  8,       10,        1,  PPChZnPrcssr::eqarUndecomposable },
		{  8,       10,        2,  PPChZnPrcssr::eqarUndecomposable },
		{  8,       10,        4,  PPChZnPrcssr::eqarUndecomposable },
		{  8,       10,        9,  PPChZnPrcssr::eqarUndecomposable },
		{  8,       15,        1,  PPChZnPrcssr::eqarUndecomposable },
		{  8,       15,        2,  PPChZnPrcssr::eqarUndecomposable },
		{  8,       15,        6,  PPChZnPrcssr::eqarUndecomposable },
		{  8,       15,        7,  PPChZnPrcssr::eqarUndecomposable },
		{  8,       16,        3,  PPChZnPrcssr::eqarUndecomposable },
		{  8,       24,        4,  PPChZnPrcssr::eqarUndecomposable },
		{  8,       32,        5,  PPChZnPrcssr::eqarUndecomposable },
		{  8,       40,        6,  PPChZnPrcssr::eqarUndecomposable }, // лишняя марка к 5×8
		{  8,       40,        7,  PPChZnPrcssr::eqarUndecomposable },
		{  8,      100,        4,  PPChZnPrcssr::eqarUndecomposable },
		// ----- P=10, разложимо
		{ 10,       10,        1,  PPChZnPrcssr::eqarOK             },
		{ 10,       11,        2,  PPChZnPrcssr::eqarOK             },
		{ 10,       15,        6,  PPChZnPrcssr::eqarOK             },
		{ 10,       19,       10,  PPChZnPrcssr::eqarOK             },
		{ 10,       20,        1,  PPChZnPrcssr::eqarOK             },
		{ 10,       20,        2,  PPChZnPrcssr::eqarOK             },
		{ 10,       50,        1,  PPChZnPrcssr::eqarOK             },
		{ 10,       50,        2,  PPChZnPrcssr::eqarOK             },
		{ 10,       50,        3,  PPChZnPrcssr::eqarOK             },
		{ 10,       50,        4,  PPChZnPrcssr::eqarOK             },
		{ 10,       50,        5,  PPChZnPrcssr::eqarOK             },
		{ 10,       50,       41,  PPChZnPrcssr::eqarOK             }, // 1×10 + 40
		{ 10,       80,        1,  PPChZnPrcssr::eqarOK             },
		{ 10,       80,        2,  PPChZnPrcssr::eqarOK             },
		{ 10,       80,        7,  PPChZnPrcssr::eqarOK             },
		{ 10,       80,        8,  PPChZnPrcssr::eqarOK             }, // 8×10, m_min == m_max
		{ 10,      100,        1,  PPChZnPrcssr::eqarOK             },
		{ 10,      100,        2,  PPChZnPrcssr::eqarOK             },
		{ 10,      100,        3,  PPChZnPrcssr::eqarOK             },
		{ 10,      100,        8,  PPChZnPrcssr::eqarOK             },
		{ 10,      100,        9,  PPChZnPrcssr::eqarOK             },
		{ 10,      100,       10,  PPChZnPrcssr::eqarOK             },
		{ 10,      100,       11,  PPChZnPrcssr::eqarOK             },
		{ 10,      100,       19,  PPChZnPrcssr::eqarOK             },
		{ 10,      101,        2,  PPChZnPrcssr::eqarOK             }, // 1×100 + 1
		{ 10,      250,        7,  PPChZnPrcssr::eqarOK             },
		{ 10,     1000,       10,  PPChZnPrcssr::eqarOK             },
		{ 10,     1000,       95,  PPChZnPrcssr::eqarOK             }, // слепая зона модели (любые kP)
		{ 10,     1000,      100,  PPChZnPrcssr::eqarOK             },
		// ----- P=10, неразложимо
		{ 10,       10,        2,  PPChZnPrcssr::eqarUndecomposable },
		{ 10,       15,        1,  PPChZnPrcssr::eqarUndecomposable },
		{ 10,       15,        5,  PPChZnPrcssr::eqarUndecomposable },
		{ 10,       15,       14,  PPChZnPrcssr::eqarUndecomposable },
		{ 10,       19,        1,  PPChZnPrcssr::eqarUndecomposable },
		{ 10,       19,        9,  PPChZnPrcssr::eqarUndecomposable },
		{ 10,       50,        6,  PPChZnPrcssr::eqarUndecomposable },
		{ 10,       50,       42,  PPChZnPrcssr::eqarUndecomposable },
		{ 10,       50,       45,  PPChZnPrcssr::eqarUndecomposable }, // d < P-1
		{ 10,       80,        9,  PPChZnPrcssr::eqarUndecomposable }, // лишняя марка к 8×10
		{ 10,       81,        1,  PPChZnPrcssr::eqarUndecomposable },
		{ 10,      101,        1,  PPChZnPrcssr::eqarUndecomposable },
		// ----- P=12, разложимо
		{ 12,       12,        1,  PPChZnPrcssr::eqarOK             },
		{ 12,       13,        2,  PPChZnPrcssr::eqarOK             },
		{ 12,       23,       12,  PPChZnPrcssr::eqarOK             },
		{ 12,       24,        1,  PPChZnPrcssr::eqarOK             },
		{ 12,       24,        2,  PPChZnPrcssr::eqarOK             },
		{ 12,       25,        2,  PPChZnPrcssr::eqarOK             }, // 1×24 + 1
		{ 12,       25,        3,  PPChZnPrcssr::eqarOK             },
		{ 12,       25,       14,  PPChZnPrcssr::eqarOK             },
		{ 12,       36,        1,  PPChZnPrcssr::eqarOK             },
		{ 12,       36,        2,  PPChZnPrcssr::eqarOK             },
		{ 12,       36,        3,  PPChZnPrcssr::eqarOK             },
		{ 12,       48,        1,  PPChZnPrcssr::eqarOK             },
		{ 12,       48,        4,  PPChZnPrcssr::eqarOK             },
		{ 12,       60,        3,  PPChZnPrcssr::eqarOK             },
		{ 12,       60,        5,  PPChZnPrcssr::eqarOK             },
		{ 12,       72,        1,  PPChZnPrcssr::eqarOK             },
		{ 12,       72,        6,  PPChZnPrcssr::eqarOK             },
		{ 12,      100,        5,  PPChZnPrcssr::eqarOK             }, // 1×96 + 4
		{ 12,      100,        6,  PPChZnPrcssr::eqarOK             },
		{ 12,      100,        8,  PPChZnPrcssr::eqarOK             },
		{ 12,      100,       10,  PPChZnPrcssr::eqarOK             },
		{ 12,      144,        1,  PPChZnPrcssr::eqarOK             },
		{ 12,      144,       10,  PPChZnPrcssr::eqarOK             },
		{ 12,      144,       11,  PPChZnPrcssr::eqarOK             },
		{ 12,      144,       12,  PPChZnPrcssr::eqarOK             }, // r==0, m_min == P == m_max
		// ----- P=12, неразложимо
		{ 12,       12,        2,  PPChZnPrcssr::eqarUndecomposable },
		{ 12,       23,        1,  PPChZnPrcssr::eqarUndecomposable },
		{ 12,       23,       11,  PPChZnPrcssr::eqarUndecomposable },
		{ 12,       25,        1,  PPChZnPrcssr::eqarUndecomposable },
		{ 12,       25,        4,  PPChZnPrcssr::eqarUndecomposable },
		{ 12,       25,       13,  PPChZnPrcssr::eqarUndecomposable },
		{ 12,       36,        4,  PPChZnPrcssr::eqarUndecomposable }, // лишняя марка к 3×12
		{ 12,       72,        7,  PPChZnPrcssr::eqarUndecomposable }, // лишняя марка к 6×12
		{ 12,      100,        4,  PPChZnPrcssr::eqarUndecomposable },
		// ----- P=48, разложимо
		{ 48,       48,        1,  PPChZnPrcssr::eqarOK             },
		{ 48,       49,        2,  PPChZnPrcssr::eqarOK             },
		{ 48,       50,        3,  PPChZnPrcssr::eqarOK             },
		{ 48,       95,       48,  PPChZnPrcssr::eqarOK             }, // 1×48 + 47
		{ 48,       96,        1,  PPChZnPrcssr::eqarOK             },
		{ 48,       96,        2,  PPChZnPrcssr::eqarOK             },
		{ 48,      100,       53,  PPChZnPrcssr::eqarOK             },
		{ 48,      144,        1,  PPChZnPrcssr::eqarOK             },
		{ 48,      144,        2,  PPChZnPrcssr::eqarOK             },
		{ 48,      144,        3,  PPChZnPrcssr::eqarOK             },
		{ 48,      192,        3,  PPChZnPrcssr::eqarOK             },
		{ 48,      192,        4,  PPChZnPrcssr::eqarOK             },
		{ 48,      240,        5,  PPChZnPrcssr::eqarOK             },
		{ 48,      480,        1,  PPChZnPrcssr::eqarOK             },
		{ 48,      480,        8,  PPChZnPrcssr::eqarOK             },
		{ 48,      480,        9,  PPChZnPrcssr::eqarOK             },
		{ 48,      480,       10,  PPChZnPrcssr::eqarOK             }, // 10×48, m_min == m_max
		{ 48,     1000,       41,  PPChZnPrcssr::eqarOK             }, // 1×960 + 40
		{ 48,     1000,       60,  PPChZnPrcssr::eqarOK             }, // 20×48 + 40, m_min == m_max
		// ----- P=48, неразложимо
		{ 48,       48,        2,  PPChZnPrcssr::eqarUndecomposable },
		{ 48,       50,        1,  PPChZnPrcssr::eqarUndecomposable },
		{ 48,       50,        2,  PPChZnPrcssr::eqarUndecomposable },
		{ 48,       95,        1,  PPChZnPrcssr::eqarUndecomposable },
		{ 48,       95,        2,  PPChZnPrcssr::eqarUndecomposable },
		{ 48,       95,       47,  PPChZnPrcssr::eqarUndecomposable },
		{ 48,       96,        3,  PPChZnPrcssr::eqarUndecomposable }, // лишняя марка к 2×48
		{ 48,      100,        1,  PPChZnPrcssr::eqarUndecomposable },
		{ 48,      100,        2,  PPChZnPrcssr::eqarUndecomposable },
		{ 48,      100,       52,  PPChZnPrcssr::eqarUndecomposable },
		{ 48,      192,        5,  PPChZnPrcssr::eqarUndecomposable },
		{ 48,      480,       11,  PPChZnPrcssr::eqarUndecomposable }, // лишняя марка к 10×48
		{ 48,      480,       20,  PPChZnPrcssr::eqarUndecomposable },
		{ 48,     1000,       16,  PPChZnPrcssr::eqarUndecomposable },
		{ 48,     1000,       20,  PPChZnPrcssr::eqarUndecomposable },
		{ 48,     1000,       40,  PPChZnPrcssr::eqarUndecomposable },
		// ----- большие Q
		{  6,  1000000,        5,  PPChZnPrcssr::eqarOK             },
		{  6,  1000000,        1,  PPChZnPrcssr::eqarUndecomposable },
		{  6,  1000000,        4,  PPChZnPrcssr::eqarUndecomposable },
		{  6,  1000000,  1000000,  PPChZnPrcssr::eqarOK             },
		{  8,  1000000,        1,  PPChZnPrcssr::eqarOK             }, // 1×1000000
		{  8,  1000000,        2,  PPChZnPrcssr::eqarOK             },
		{  8,  1000000,        3,  PPChZnPrcssr::eqarOK             },
		{ 10,  1000000,      100,  PPChZnPrcssr::eqarOK             },
		{ 12,  1000000,       10,  PPChZnPrcssr::eqarOK             },
		{ 48,  1000000,        1,  PPChZnPrcssr::eqarUndecomposable },
		{ 48,  1000000,      100,  PPChZnPrcssr::eqarOK             },
		{ 48,  1000000,  1000000,  PPChZnPrcssr::eqarOK             },
	};
	static const TestEntry test_entry_list3[] = {
		// MinPackage, ItemQtty, MarkCount, ExpectedResult
		// 1 = eqarOK; -30 = eqarUndecomposable; -50 = eqarUndefPackage;
		// -75 = eqarMcZero; -100 = eqarMcGtQtty.

		// minPackage = 1: проверяем приоритеты новых веток.
		{  1,          0,          0,    PPChZnPrcssr::eqarOK },
		{  1,          0,          1, PPChZnPrcssr::eqarMcGtQtty },
		{  1,          1,          0,  PPChZnPrcssr::eqarMcZero },
		{  1,          1,          1,    PPChZnPrcssr::eqarOK },
		{  1,          1,          2, PPChZnPrcssr::eqarMcGtQtty },
		{  1,          2,          0,  PPChZnPrcssr::eqarMcZero },
		{  1,          2,          1,  PPChZnPrcssr::eqarUndefPackage },
		{  1,          2,          2,    PPChZnPrcssr::eqarOK },
		{  1,          2,          3, PPChZnPrcssr::eqarMcGtQtty },
		{  1,          6,          5,  PPChZnPrcssr::eqarUndefPackage },
		{  1,          6,          6,    PPChZnPrcssr::eqarOK },
		{  1,          6,          7, PPChZnPrcssr::eqarMcGtQtty },
		{  1,        100,          0,  PPChZnPrcssr::eqarMcZero },
		{  1,        100,          1,  PPChZnPrcssr::eqarUndefPackage },
		{  1,        100,         99,  PPChZnPrcssr::eqarUndefPackage },
		{  1,        100,        100,    PPChZnPrcssr::eqarOK },
		{  1,        100,        101, PPChZnPrcssr::eqarMcGtQtty },

		// minPackage = 6
		{  6,          0,          0,    PPChZnPrcssr::eqarOK },
		{  6,          0,          1, PPChZnPrcssr::eqarMcGtQtty },
		{  6,          1,          0,  PPChZnPrcssr::eqarMcZero },
		{  6,          1,          1,    PPChZnPrcssr::eqarOK },
		{  6,          2,          1,  PPChZnPrcssr::eqarUndecomposable },
		{  6,          5,          1,  PPChZnPrcssr::eqarUndecomposable },
		{  6,          6,          1,    PPChZnPrcssr::eqarOK },
		{  6,          7,          1,  PPChZnPrcssr::eqarUndecomposable },
		{  6,         11,          1,  PPChZnPrcssr::eqarUndecomposable },
		{  6,         12,          1,    PPChZnPrcssr::eqarOK },
		{  6,         12,          2,    PPChZnPrcssr::eqarOK },
		{  6,         13,          1,  PPChZnPrcssr::eqarUndecomposable },
		{  6,         13,          2,    PPChZnPrcssr::eqarOK },
		{  6,         13,          3,    PPChZnPrcssr::eqarOK },
		{  6,         24,         20,  PPChZnPrcssr::eqarUndecomposable },
		{  6,         25,         20,    PPChZnPrcssr::eqarOK },
		{  6,         26,         20,  PPChZnPrcssr::eqarUndecomposable },
		{  6,         30,          6,  PPChZnPrcssr::eqarUndecomposable },
		{  6,         35,          5,  PPChZnPrcssr::eqarUndecomposable },
		{  6,         36,          6,    PPChZnPrcssr::eqarOK },
		{  6,         37,          7,    PPChZnPrcssr::eqarOK },
		{  6,         35,          4,  PPChZnPrcssr::eqarUndecomposable },
		{  6,         36,          5,    PPChZnPrcssr::eqarOK },
		{  6,        100,          0,  PPChZnPrcssr::eqarMcZero },
		{  6,        100,          1,  PPChZnPrcssr::eqarUndecomposable },
		{  6,        100,        100,    PPChZnPrcssr::eqarOK },
		{  6,        100,        101, PPChZnPrcssr::eqarMcGtQtty },
		{  6, 1000000000U,          1,  PPChZnPrcssr::eqarUndecomposable },
		{  6, 1000000002U,          1,    PPChZnPrcssr::eqarOK },

		// minPackage = 8
		{  8,          0,          0,    PPChZnPrcssr::eqarOK },
		{  8,          0,          1, PPChZnPrcssr::eqarMcGtQtty },
		{  8,          1,          0,  PPChZnPrcssr::eqarMcZero },
		{  8,          1,          1,    PPChZnPrcssr::eqarOK },
		{  8,          7,          1,  PPChZnPrcssr::eqarUndecomposable },
		{  8,          7,          7,    PPChZnPrcssr::eqarOK },
		{  8,          8,          1,    PPChZnPrcssr::eqarOK },
		{  8,          9,          1,  PPChZnPrcssr::eqarUndecomposable },
		{  8,         15,          1,  PPChZnPrcssr::eqarUndecomposable },
		{  8,         16,          1,    PPChZnPrcssr::eqarOK },
		{  8,         16,          2,    PPChZnPrcssr::eqarOK },
		{  8,         17,          1,  PPChZnPrcssr::eqarUndecomposable },
		{  8,         17,          2,    PPChZnPrcssr::eqarOK },
		{  8,         17,          3,    PPChZnPrcssr::eqarOK },
		{  8,        100,         94,  PPChZnPrcssr::eqarUndecomposable },
		{  8,        100,         93,    PPChZnPrcssr::eqarOK },
		{  8,        100,         92,  PPChZnPrcssr::eqarUndecomposable },
		{  8,         56,          8,  PPChZnPrcssr::eqarUndecomposable },
		{  8,         63,          7,  PPChZnPrcssr::eqarUndecomposable },
		{  8,         64,          8,    PPChZnPrcssr::eqarOK },
		{  8,         65,          9,    PPChZnPrcssr::eqarOK },
		{  8,         63,          6,  PPChZnPrcssr::eqarUndecomposable },
		{  8,         64,          7,    PPChZnPrcssr::eqarOK },
		{  8,         96,          1,    PPChZnPrcssr::eqarOK },
		{  8,         97,          1,  PPChZnPrcssr::eqarUndecomposable },
		{  8,         97,          2,    PPChZnPrcssr::eqarOK },
		{  8,        506,          2,  PPChZnPrcssr::eqarUndecomposable },
		{  8,        506,          3,    PPChZnPrcssr::eqarOK },
		{  8, 1000000000U,          1,    PPChZnPrcssr::eqarOK },
		{  8, 1000000000U, 999999999U,  PPChZnPrcssr::eqarUndecomposable },

		// minPackage = 10
		{ 10,          0,          0,    PPChZnPrcssr::eqarOK },
		{ 10,          0,          1, PPChZnPrcssr::eqarMcGtQtty },
		{ 10,          1,          0,  PPChZnPrcssr::eqarMcZero },
		{ 10,          1,          1,    PPChZnPrcssr::eqarOK },
		{ 10,          9,          1,  PPChZnPrcssr::eqarUndecomposable },
		{ 10,          9,          9,    PPChZnPrcssr::eqarOK },
		{ 10,         10,          1,    PPChZnPrcssr::eqarOK },
		{ 10,         11,          1,  PPChZnPrcssr::eqarUndecomposable },
		{ 10,         19,          1,  PPChZnPrcssr::eqarUndecomposable },
		{ 10,         20,          1,    PPChZnPrcssr::eqarOK },
		{ 10,         20,          2,    PPChZnPrcssr::eqarOK },
		{ 10,         21,          1,  PPChZnPrcssr::eqarUndecomposable },
		{ 10,         21,          2,    PPChZnPrcssr::eqarOK },
		{ 10,         21,          3,    PPChZnPrcssr::eqarOK },
		{ 10,        100,         92,  PPChZnPrcssr::eqarUndecomposable },
		{ 10,        100,         91,    PPChZnPrcssr::eqarOK },
		{ 10,        100,         90,  PPChZnPrcssr::eqarUndecomposable },
		{ 10,         90,         10,  PPChZnPrcssr::eqarUndecomposable },
		{ 10,         99,          9,  PPChZnPrcssr::eqarUndecomposable },
		{ 10,        100,         10,    PPChZnPrcssr::eqarOK },
		{ 10,        101,         11,    PPChZnPrcssr::eqarOK },
		{ 10,         99,          8,  PPChZnPrcssr::eqarUndecomposable },
		{ 10,        100,          9,    PPChZnPrcssr::eqarOK },
		{ 10,        100,          1,    PPChZnPrcssr::eqarOK },
		{ 10,        101,          1,  PPChZnPrcssr::eqarUndecomposable },
		{ 10,        101,          2,    PPChZnPrcssr::eqarOK },
		{ 10,       1000,          0,  PPChZnPrcssr::eqarMcZero },
		{ 10,       1000,         95,    PPChZnPrcssr::eqarOK },
		{ 10,       1000,          1,    PPChZnPrcssr::eqarOK },
		{ 10,       1000,       1000,    PPChZnPrcssr::eqarOK },
		{ 10,       1000,       1001, PPChZnPrcssr::eqarMcGtQtty },
		{ 10,        500,         48,    PPChZnPrcssr::eqarOK },
		{ 10, 1000000000U,          1,    PPChZnPrcssr::eqarOK },
		{ 10, 1000000000U, 999999999U,  PPChZnPrcssr::eqarUndecomposable },

		// minPackage = 12
		{ 12,          0,          0,    PPChZnPrcssr::eqarOK },
		{ 12,          0,          1, PPChZnPrcssr::eqarMcGtQtty },
		{ 12,          1,          0,  PPChZnPrcssr::eqarMcZero },
		{ 12,          1,          1,    PPChZnPrcssr::eqarOK },
		{ 12,         11,          1,  PPChZnPrcssr::eqarUndecomposable },
		{ 12,         11,         11,    PPChZnPrcssr::eqarOK },
		{ 12,         12,          1,    PPChZnPrcssr::eqarOK },
		{ 12,         13,          1,  PPChZnPrcssr::eqarUndecomposable },
		{ 12,         23,          1,  PPChZnPrcssr::eqarUndecomposable },
		{ 12,         24,          1,    PPChZnPrcssr::eqarOK },
		{ 12,         24,          2,    PPChZnPrcssr::eqarOK },
		{ 12,         25,          1,  PPChZnPrcssr::eqarUndecomposable },
		{ 12,         25,          2,    PPChZnPrcssr::eqarOK },
		{ 12,         25,          3,    PPChZnPrcssr::eqarOK },
		{ 12,        100,         90,  PPChZnPrcssr::eqarUndecomposable },
		{ 12,        100,         89,    PPChZnPrcssr::eqarOK },
		{ 12,        100,         88,  PPChZnPrcssr::eqarUndecomposable },
		{ 12,        132,         12,  PPChZnPrcssr::eqarUndecomposable },
		{ 12,        143,         11,  PPChZnPrcssr::eqarUndecomposable },
		{ 12,        144,         12,    PPChZnPrcssr::eqarOK },
		{ 12,        145,         13,    PPChZnPrcssr::eqarOK },
		{ 12,        143,         10,  PPChZnPrcssr::eqarUndecomposable },
		{ 12,        144,         11,    PPChZnPrcssr::eqarOK },
		{ 12,         96,          1,    PPChZnPrcssr::eqarOK },
		{ 12,         97,          1,  PPChZnPrcssr::eqarUndecomposable },
		{ 12,         97,          2,    PPChZnPrcssr::eqarOK },
		{ 12,       1000,          4,  PPChZnPrcssr::eqarUndecomposable },
		{ 12,       1000,          5,    PPChZnPrcssr::eqarOK },
		{ 12, 1000000000U,          1,  PPChZnPrcssr::eqarUndecomposable },
		{ 12, 1000000000U,          4,  PPChZnPrcssr::eqarUndecomposable },
		{ 12, 1000000000U,          5,    PPChZnPrcssr::eqarOK },
		{ 12, 1000000008U,          1,    PPChZnPrcssr::eqarOK },

		// minPackage = 48
		{ 48,          0,          0,    PPChZnPrcssr::eqarOK },
		{ 48,          0,          1, PPChZnPrcssr::eqarMcGtQtty },
		{ 48,          1,          0,  PPChZnPrcssr::eqarMcZero },
		{ 48,          1,          1,    PPChZnPrcssr::eqarOK },
		{ 48,         47,          1,  PPChZnPrcssr::eqarUndecomposable },
		{ 48,         47,         47,    PPChZnPrcssr::eqarOK },
		{ 48,         48,          1,    PPChZnPrcssr::eqarOK },
		{ 48,         49,          1,  PPChZnPrcssr::eqarUndecomposable },
		{ 48,         95,          1,  PPChZnPrcssr::eqarUndecomposable },
		{ 48,         96,          1,    PPChZnPrcssr::eqarOK },
		{ 48,         96,          2,    PPChZnPrcssr::eqarOK },
		{ 48,         97,          1,  PPChZnPrcssr::eqarUndecomposable },
		{ 48,         97,          2,    PPChZnPrcssr::eqarOK },
		{ 48,         97,          3,    PPChZnPrcssr::eqarOK },
		{ 48,       1000,        954,  PPChZnPrcssr::eqarUndecomposable },
		{ 48,       1000,        953,    PPChZnPrcssr::eqarOK },
		{ 48,       1000,        952,  PPChZnPrcssr::eqarUndecomposable },
		{ 48,       2256,         48,  PPChZnPrcssr::eqarUndecomposable },
		{ 48,       2303,         47,  PPChZnPrcssr::eqarUndecomposable },
		{ 48,       2304,         48,    PPChZnPrcssr::eqarOK },
		{ 48,       2305,         49,    PPChZnPrcssr::eqarOK },
		{ 48,       2303,         46,  PPChZnPrcssr::eqarUndecomposable },
		{ 48,       2304,         47,    PPChZnPrcssr::eqarOK },
		{ 48,       1008,          1,    PPChZnPrcssr::eqarOK },
		{ 48,       1000,          1,  PPChZnPrcssr::eqarUndecomposable },
		{ 48,       1009,          2,    PPChZnPrcssr::eqarOK },
		{ 48,       1016,         12,    PPChZnPrcssr::eqarOK },
		{ 48, 1000000000U,          1,  PPChZnPrcssr::eqarUndecomposable },
		{ 48, 1000000000U,         16,  PPChZnPrcssr::eqarUndecomposable },
		{ 48, 1000000000U,         17,    PPChZnPrcssr::eqarOK },
		{ 48, 1000000032U,          1,    PPChZnPrcssr::eqarOK },
	};
	static const TestEntry test_entry_list[] = {
		//
		// ГРАНИЧНЫЕ И СПЕЦИАЛЬНЫЕ СЛУЧАИ
		//
		{10, 0,    0,    PPChZnPrcssr::eqarOK},
		{10, 0,    1,    PPChZnPrcssr::eqarMcGtQtty},
		{10, 1,    1,    PPChZnPrcssr::eqarOK},
		{10, 1,    0,    PPChZnPrcssr::eqarMcZero},
		{10, 1,    2,    PPChZnPrcssr::eqarMcGtQtty},
		{6,  100,  100,  PPChZnPrcssr::eqarOK},
		{8,  1000, 1000, PPChZnPrcssr::eqarOK},
		{10, 500,  500,  PPChZnPrcssr::eqarOK},
		{12, 100,  100,  PPChZnPrcssr::eqarOK},
		{48, 100,  100,  PPChZnPrcssr::eqarOK},
		{10, 100,  101,  PPChZnPrcssr::eqarMcGtQtty},
		{10, 100,  150,  PPChZnPrcssr::eqarMcGtQtty},
		{10, 100,  0,    PPChZnPrcssr::eqarMcZero},
		{10, 1000, 0,    PPChZnPrcssr::eqarMcZero},
    
		{1,  100,  100,  PPChZnPrcssr::eqarOK},
		{1,  100,  50,   PPChZnPrcssr::eqarUndefPackage},
		{1,  100,  110,  PPChZnPrcssr::eqarMcGtQtty},
		{1,  100,  0,    PPChZnPrcssr::eqarMcZero},
		{1,  1,    1,    PPChZnPrcssr::eqarOK},
		{1,  1000, 500,  PPChZnPrcssr::eqarUndefPackage},
    
		{6,  6,    1,    PPChZnPrcssr::eqarOK},
		{6,  12,   2,    PPChZnPrcssr::eqarOK},
		{6,  18,   3,    PPChZnPrcssr::eqarOK},
		{6,  60,   10,   PPChZnPrcssr::eqarOK},
		{6,  7,    2,    PPChZnPrcssr::eqarOK},
		{6,  13,   3,    PPChZnPrcssr::eqarOK},
		{6,  100,  85,   PPChZnPrcssr::eqarOK},              // d=15
		{6,  100,  99,   PPChZnPrcssr::eqarUndecomposable},  // d=1
		{6,  100,  98,   PPChZnPrcssr::eqarUndecomposable},  // d=2
		{6,  100,  97,   PPChZnPrcssr::eqarUndecomposable},  // d=3
		{6,  100,  96,   PPChZnPrcssr::eqarUndecomposable},  // d=4
		{6,  100,  95,   PPChZnPrcssr::eqarOK},              // d=5, 1×6
		{6,  100,  94,   PPChZnPrcssr::eqarUndecomposable},  // d=6
		{6,  100,  93,   PPChZnPrcssr::eqarUndecomposable},  // d=7
		{6,  100,  92,   PPChZnPrcssr::eqarUndecomposable},  // d=8
		{6,  100,  91,   PPChZnPrcssr::eqarUndecomposable},  // d=9
		{6,  100,  90,   PPChZnPrcssr::eqarOK},              // d=10, 2×6
		{6,  100,  80,   PPChZnPrcssr::eqarOK},              // d=20
		{6,  100,  75,   PPChZnPrcssr::eqarOK},              // d=25
		{6,  100,  70,   PPChZnPrcssr::eqarOK},              // d=30, 6×6
		{6,  100,  65,   PPChZnPrcssr::eqarOK},              // d=35
		{6,  100,  20,   PPChZnPrcssr::eqarOK},
		{6,  100,  10,   PPChZnPrcssr::eqarOK},
		{6,  100,  5,    PPChZnPrcssr::eqarOK},
    
		{8,  8,    1,    PPChZnPrcssr::eqarOK},
		{8,  16,   2,    PPChZnPrcssr::eqarOK},
		{8,  24,   3,    PPChZnPrcssr::eqarOK},
		{8,  80,   10,   PPChZnPrcssr::eqarOK},
		{8,  9,    2,    PPChZnPrcssr::eqarOK},
		{8,  17,   3,    PPChZnPrcssr::eqarOK},
		{8,  100,  93,   PPChZnPrcssr::eqarOK},              // d=7
		{8,  100,  99,   PPChZnPrcssr::eqarUndecomposable},  // d=1
		{8,  100,  98,   PPChZnPrcssr::eqarUndecomposable},
		{8,  100,  97,   PPChZnPrcssr::eqarUndecomposable},
		{8,  100,  96,   PPChZnPrcssr::eqarUndecomposable},
		{8,  100,  95,   PPChZnPrcssr::eqarUndecomposable},
		{8,  100,  94,   PPChZnPrcssr::eqarUndecomposable},
		{8,  100,  92,   PPChZnPrcssr::eqarUndecomposable},  // d=8
		{8,  100,  86,   PPChZnPrcssr::eqarOK},              // d=14
		{8,  100,  85,   PPChZnPrcssr::eqarOK},              // d=15, 1×16
		{8,  100,  79,   PPChZnPrcssr::eqarOK},              // d=21
		{8,  100,  72,   PPChZnPrcssr::eqarOK},              // d=28
		{8,  100,  65,   PPChZnPrcssr::eqarOK},              // d=35
		{8,  100,  58,   PPChZnPrcssr::eqarOK},              // d=42
		{8,  100,  51,   PPChZnPrcssr::eqarOK},              // d=49
		{8,  100,  44,   PPChZnPrcssr::eqarOK},              // d=56, 8×8
		{8,  100,  2,    PPChZnPrcssr::eqarUndecomposable},  // 100 не кратно 8
		{8,  100,  1,    PPChZnPrcssr::eqarUndecomposable},  // 100 не кратно 8
		{8,  96,   2,    PPChZnPrcssr::eqarOK},              // 96 кратно 8
		{8,  96,   1,    PPChZnPrcssr::eqarOK},
    
		{10, 10,   1,    PPChZnPrcssr::eqarOK},
		{10, 20,   2,    PPChZnPrcssr::eqarOK},
		{10, 100,  10,   PPChZnPrcssr::eqarOK},              // d=90, 10×10
		{10, 1000, 100,  PPChZnPrcssr::eqarOK},
		{10, 11,   2,    PPChZnPrcssr::eqarOK},
		{10, 21,   3,    PPChZnPrcssr::eqarOK},
		{10, 100,  91,   PPChZnPrcssr::eqarOK},              // d=9
		{10, 100,  99,   PPChZnPrcssr::eqarUndecomposable},  // d=1
		{10, 100,  98,   PPChZnPrcssr::eqarUndecomposable},
		{10, 100,  97,   PPChZnPrcssr::eqarUndecomposable},
		{10, 100,  96,   PPChZnPrcssr::eqarUndecomposable},
		{10, 100,  95,   PPChZnPrcssr::eqarUndecomposable},
		{10, 100,  94,   PPChZnPrcssr::eqarUndecomposable},
		{10, 100,  93,   PPChZnPrcssr::eqarUndecomposable},
		{10, 100,  92,   PPChZnPrcssr::eqarUndecomposable},
		{10, 100,  90,   PPChZnPrcssr::eqarUndecomposable},  // d=10
		{10, 100,  89,   PPChZnPrcssr::eqarUndecomposable},  // d=11
		{10, 100,  82,   PPChZnPrcssr::eqarOK},              // d=18
		{10, 100,  81,   PPChZnPrcssr::eqarOK},              // d=19, 1×20
		{10, 100,  80,   PPChZnPrcssr::eqarUndecomposable},  // d=20
		{10, 100,  73,   PPChZnPrcssr::eqarOK},              // d=27
		{10, 100,  64,   PPChZnPrcssr::eqarOK},              // d=36
		{10, 100,  55,   PPChZnPrcssr::eqarOK},              // d=45
		{10, 100,  46,   PPChZnPrcssr::eqarOK},              // d=54
		{10, 100,  37,   PPChZnPrcssr::eqarOK},              // d=63
		{10, 100,  28,   PPChZnPrcssr::eqarOK},              // d=72
		{10, 100,  19,   PPChZnPrcssr::eqarOK},              // d=81
		{10, 100,  2,    PPChZnPrcssr::eqarOK},              // 2×50
		{10, 100,  1,    PPChZnPrcssr::eqarOK},              // 1×100
		{10, 1000, 991,  PPChZnPrcssr::eqarOK},
		{10, 1000, 990,  PPChZnPrcssr::eqarUndecomposable},
		{10, 1000, 982,  PPChZnPrcssr::eqarOK},
		{10, 1000, 500,  PPChZnPrcssr::eqarOK},
		{10, 1000, 100,  PPChZnPrcssr::eqarOK},
		{10, 1000, 10,   PPChZnPrcssr::eqarOK},
		{10, 1000, 2,    PPChZnPrcssr::eqarOK},

		{12, 12,   1,    PPChZnPrcssr::eqarOK},
		{12, 24,   2,    PPChZnPrcssr::eqarOK},
		{12, 120,  10,   PPChZnPrcssr::eqarOK},
		{12, 13,   2,    PPChZnPrcssr::eqarOK},
		{12, 100,  89,   PPChZnPrcssr::eqarOK},              // d=11
		{12, 100,  99,   PPChZnPrcssr::eqarUndecomposable},  // d=1
		{12, 100,  98,   PPChZnPrcssr::eqarUndecomposable},
		{12, 100,  97,   PPChZnPrcssr::eqarUndecomposable},
		{12, 100,  96,   PPChZnPrcssr::eqarUndecomposable},
		{12, 100,  95,   PPChZnPrcssr::eqarUndecomposable},
		{12, 100,  94,   PPChZnPrcssr::eqarUndecomposable},
		{12, 100,  93,   PPChZnPrcssr::eqarUndecomposable},
		{12, 100,  92,   PPChZnPrcssr::eqarUndecomposable},
		{12, 100,  91,   PPChZnPrcssr::eqarUndecomposable},
		{12, 100,  90,   PPChZnPrcssr::eqarUndecomposable},
		{12, 100,  88,   PPChZnPrcssr::eqarUndecomposable},  // d=12
		{12, 100,  78,   PPChZnPrcssr::eqarOK},              // d=22
		{12, 100,  67,   PPChZnPrcssr::eqarOK},              // d=33
		{12, 100,  56,   PPChZnPrcssr::eqarOK},              // d=44
		{12, 100,  45,   PPChZnPrcssr::eqarOK},              // d=55
		{12, 100,  34,   PPChZnPrcssr::eqarOK},              // d=66
		{12, 100,  23,   PPChZnPrcssr::eqarOK},              // d=77
		{12, 100,  12,   PPChZnPrcssr::eqarOK},              // d=88
		{12, 100,  2,    PPChZnPrcssr::eqarUndecomposable},  // 100 не кратно 12
		{12, 100,  1,    PPChZnPrcssr::eqarUndecomposable},
		{12, 96,   2,    PPChZnPrcssr::eqarOK},
		{12, 96,   1,    PPChZnPrcssr::eqarOK},

		{48, 48,   1,    PPChZnPrcssr::eqarOK},
		{48, 96,   2,    PPChZnPrcssr::eqarOK},
		{48, 480,  10,   PPChZnPrcssr::eqarOK},
		{48, 49,   2,    PPChZnPrcssr::eqarOK},
		{48, 100,  53,   PPChZnPrcssr::eqarOK},              // d=47
		{48, 100,  99,   PPChZnPrcssr::eqarUndecomposable},  // d=1
		{48, 100,  90,   PPChZnPrcssr::eqarUndecomposable},
		{48, 100,  80,   PPChZnPrcssr::eqarUndecomposable},
		{48, 100,  70,   PPChZnPrcssr::eqarUndecomposable},
		{48, 100,  60,   PPChZnPrcssr::eqarUndecomposable},
		{48, 100,  54,   PPChZnPrcssr::eqarUndecomposable},
		{48, 100,  52,   PPChZnPrcssr::eqarUndecomposable},  // d=48
		{48, 100,  6,    PPChZnPrcssr::eqarOK},              // d=94, 2×48
		{48, 100,  5,    PPChZnPrcssr::eqarOK},  // d=95, 1 упаковка по 96 (2×48) + 4 шт = 5 марок
		{48, 100,  2,    PPChZnPrcssr::eqarUndecomposable},  // 100 не кратно 48
		{48, 100,  1,    PPChZnPrcssr::eqarUndecomposable},
		{48, 96,   2,    PPChZnPrcssr::eqarOK},
		{48, 96,   1,    PPChZnPrcssr::eqarOK},
		{48, 1000, 953,  PPChZnPrcssr::eqarOK},
		{48, 1000, 952,  PPChZnPrcssr::eqarUndecomposable},
		{48, 1000, 906,  PPChZnPrcssr::eqarOK},
		{48, 1000, 500,  PPChZnPrcssr::eqarUndecomposable},
		{48, 1000, 100,  PPChZnPrcssr::eqarOK},
		{48, 1000, 10,  PPChZnPrcssr::eqarUndecomposable},
		//
		// БОЛЬШИЕ ЗНАЧЕНИЯ
		//
		{10, 10000, 9991, PPChZnPrcssr::eqarOK},
		{10, 10000, 9990, PPChZnPrcssr::eqarUndecomposable},
		{10, 10000, 5000, PPChZnPrcssr::eqarOK},
		{10, 10000, 1000, PPChZnPrcssr::eqarOK},
	};
	{
		for(uint i = 0; i < SIZEOFARRAY(test_entry_list2); i++) {
			const  TestEntry & r_entry = test_entry_list2[i];
			const  int r = PPChZnPrcssr::EstimateQuantityAdequacy(r_entry.ItemQtty, r_entry.MinPackage, r_entry.MarkCount);
			SLCHECK_EQ(r, r_entry.ExpectedResult);
		}
	}
	{
		for(uint i = 0; i < SIZEOFARRAY(test_entry_list3); i++) {
			const  TestEntry & r_entry = test_entry_list3[i];
			const  int r = PPChZnPrcssr::EstimateQuantityAdequacy(r_entry.ItemQtty, r_entry.MinPackage, r_entry.MarkCount);
			SLCHECK_EQ(r, r_entry.ExpectedResult);
		}
	}
	{
		for(uint i = 0; i < SIZEOFARRAY(test_entry_list); i++) {
			const  TestEntry & r_entry = test_entry_list[i];
			const  int r = PPChZnPrcssr::EstimateQuantityAdequacy(r_entry.ItemQtty, r_entry.MinPackage, r_entry.MarkCount);
			SLCHECK_EQ(r, r_entry.ExpectedResult);
		}
	}
	return CurrentStatus;
}

SLTEST_R(CCheck_DiscountDistribution) // @v12.8.1 @construction
{
	bool   debug_mark = false;
	SJson * p_js_in = 0;
	const  char * p_in_file_name_list[] = {
		"ccheck_list-01.json", "ccheck_list-02.json"
	};
	SString out_file_name_csv_log(MakeOutputFilePath("discount_distribution.csv"));
	uint  cc_idx = 0;
	uint  final_rounding_try_count = 0;
	uint  final_rounding_success_count = 0;
	StatBase diff_dis_stat_01;
	StatBase diff_dis_stat_02;
	TSCollection <CCheckPacket> cc_list;
	{
		for(uint fni = 0; fni < SIZEOFARRAY(p_in_file_name_list); fni++) {
			const char * p_file_name = p_in_file_name_list[fni];
			if(!isempty(p_file_name)) {
				SString in_file_name(MakeInputFilePath(p_file_name));
				if(fileExists(in_file_name)) {
					p_js_in = SJson::ParseFile(in_file_name);
					if(PPViewCCheck::ParseCCheckJsonInput(p_js_in, cc_list, true) > 0) {
						;
					}
					ZDELETE(p_js_in);
				}
			}
		}
	}
	if(cc_list.getCount()) {
		SString line_buf;
		{
			SFile f_log(out_file_name_csv_log, SFile::mWrite);
			{
				line_buf.Z().Cat("id").Semicol().Cat("dtm").Semicol().Cat("lncount").Semicol().
					Cat("orgamt").Semicol().Cat("reqdis").Semicol().Cat("amt1").Semicol().Cat("dis1").Semicol().Cat("amt2").Semicol().Cat("dis2");
				f_log.WriteLine(line_buf.CR());
			}
			const double pct_dis_list[] = { 3.0, 7.0, 13.0 };
			uint  _count = 0;
			for(uint pdi = 0; pdi < SIZEOFARRAY(pct_dis_list); pdi++) {
				const  double _pct_dis = pct_dis_list[pdi];
				for(cc_idx = 0; cc_idx < cc_list.getCount(); cc_idx++) {
					CCheckPacket * p_cc = cc_list.at(cc_idx);
					if(p_cc) {
						CcTotal cct;
						CCheckPacket::SetupTotalDiscountResult dr1;
						CCheckPacket::SetupTotalDiscountResult dr2;
						CCheckPacket::SetupTotalDiscountResult dr3;
						CCheckPacket::SetupTotalDiscountResult round_dr1;
						CCheckPacket::SetupTotalDiscountResult round_dr2;
						p_cc->SetTotalDiscount__(0.0, 0); // Сбрасываем существующую скидку
						p_cc->CalcAmount(&cct);
						THROW(cct.Discount == 0.0);
						{
							CCheckPacket cc01(*p_cc);
							THROW(cc01.SetTotalDiscount_Debug(1, _pct_dis, CCheckPacket::stdfPctDis, &dr1));
						}
						{
							CCheckPacket cc02(*p_cc);
							THROW(cc02.SetTotalDiscount_Debug(2, _pct_dis, CCheckPacket::stdfPctDis, &dr2));
						}
						{
							if(!feqeps(dr1.ReqDiscount, dr1.Discount, 1E-7)) {
								diff_dis_stat_01.Step(fabs(dr1.ReqDiscount - dr1.Discount));
							}
							if(!feqeps(dr2.ReqDiscount, dr2.Discount, 1E-7)) {
								diff_dis_stat_02.Step(fabs(dr2.ReqDiscount - dr2.Discount));
							}
						}
						{ // Финальное округление суммы
							CCheckPacket cc03(*p_cc);
							const  int r = cc03.SetTotalDiscount_Debug(2, _pct_dis, CCheckPacket::stdfPctDis|CCheckPacket::stdfDebugFinalRounding, &dr3);
							THROW(r);
							final_rounding_try_count++;
							if(r != 100) {
								final_rounding_success_count++;
								debug_mark = true;
							}
						}
						_count++;
						{
							LDATETIME dtm;
							dtm.Set(p_cc->Rec.Dt, p_cc->Rec.Tm);
							line_buf.Z().Cat(p_cc->Rec.ID).Semicol().Cat(dtm, DATF_ISO8601CENT).Semicol().
								Cat(p_cc->GetCount()).Semicol().
								Cat(dr1.OrgAmount, MKSFMTD_050).Semicol().Cat(dr1.ReqDiscount, MKSFMTD_050).Semicol().
								Cat(dr1.Amount, MKSFMTD_050).Semicol().Cat(dr1.Discount, MKSFMTD_050).Semicol().
								Cat(dr2.Amount, MKSFMTD_050).Semicol().Cat(dr2.Discount, MKSFMTD_050);
							f_log.WriteLine(line_buf.CR());
						}
					}
				}
			}
			{
				for(cc_idx = 0; cc_idx < cc_list.getCount(); cc_idx++) {
					CCheckPacket * p_cc = cc_list.at(cc_idx);
					if(p_cc) {
						CcTotal cct;
						CCheckPacket::SetupTotalDiscountResult round_dr1;
						CCheckPacket::SetupTotalDiscountResult round_dr2;
						p_cc->SetTotalDiscount__(0.0, 0); // Сбрасываем существующую скидку
						p_cc->CalcAmount(&cct);
						const  double round_amt = R0(cct.Amount);
						const  double round_dis = -(round_amt - cct.Amount);
						THROW(cct.Discount == 0.0);
						{
							{
								CCheckPacket cc01(*p_cc);
								THROW(cc01.SetTotalDiscount_Debug(1, round_dis, 0, &round_dr1));
							}
							{
								CCheckPacket cc02(*p_cc);
								THROW(cc02.SetTotalDiscount_Debug(2, round_dis, 0, &round_dr2));
							}
						}
						{
							if(!feqeps(round_dr1.ReqDiscount, round_dr1.Discount, 1E-7)) {
								diff_dis_stat_01.Step(fabs(round_dr1.ReqDiscount - round_dr1.Discount));
							}
							if(!feqeps(round_dr2.ReqDiscount, round_dr2.Discount, 1E-7)) {
								diff_dis_stat_02.Step(fabs(round_dr2.ReqDiscount - round_dr2.Discount));
							}
						}
						_count++;
						{
							LDATETIME dtm;
							dtm.Set(p_cc->Rec.Dt, p_cc->Rec.Tm);
							line_buf.Z().Cat(p_cc->Rec.ID).Semicol().Cat(dtm, DATF_ISO8601CENT).Semicol().
								Cat(p_cc->GetCount()).Semicol().
								Cat(round_dr1.OrgAmount, MKSFMTD_050).Semicol().Cat(round_dr1.ReqDiscount, MKSFMTD_050).Semicol().
								Cat(round_dr1.Amount, MKSFMTD_050).Semicol().Cat(round_dr1.Discount, MKSFMTD_050).Semicol().
								Cat(round_dr2.Amount, MKSFMTD_050).Semicol().Cat(round_dr2.Discount, MKSFMTD_050);
							f_log.WriteLine(line_buf.CR());
						}
					}
				}
			}
			diff_dis_stat_01.Finish();
			diff_dis_stat_02.Finish();
			line_buf.Z();
			line_buf.CatCharN('-', 20).CR();
			line_buf.CatEq("cc_count", cc_list.getCount()).CR();
			line_buf.CatEq("_count", _count).CR();
			line_buf.CatEq("diff_dis_stat_01.Count", diff_dis_stat_01.GetCount()).Semicol().
				CatEq("diff_dis_stat_01.Pct", fdivui(diff_dis_stat_01.GetCount(), _count), MKSFMTD_050).Semicol().
				CatEq("diff_dis_stat_01.Exp", diff_dis_stat_01.GetExp(), MKSFMTD_050).CR().
				CatEq("diff_dis_stat_01.StdDev", diff_dis_stat_01.GetStdDev(), MKSFMTD_050).CR().
				CatEq("diff_dis_stat_01.Max", diff_dis_stat_01.GetMax(), MKSFMTD_050).CR();
			line_buf.CatEq("diff_dis_stat_02.Count", diff_dis_stat_02.GetCount()).Semicol().
				CatEq("diff_dis_stat_02.Pct", fdivui(diff_dis_stat_02.GetCount(), _count), MKSFMTD_050).Semicol().
				CatEq("diff_dis_stat_02.Exp", diff_dis_stat_02.GetExp(), MKSFMTD_050).CR().
				CatEq("diff_dis_stat_02.StdDev", diff_dis_stat_02.GetStdDev(), MKSFMTD_050).CR().
				CatEq("diff_dis_stat_02.Max", diff_dis_stat_02.GetMax(), MKSFMTD_050).CR();
			line_buf.Cat("final_rounding").CatDiv(':', 2).Cat(final_rounding_success_count).CatChar('/').Cat(final_rounding_try_count).CR(); // @v12.8.9
			f_log.WriteLine(line_buf);
		}
	}
	CATCH
		CurrentStatus = 0;
	ENDCATCH
	delete p_js_in;
	//delete p_js_out00;
	//delete p_js_out01;
	//delete p_js_out02;
	return CurrentStatus;
}

SLTEST_R(CuttingStock2D_EstimateUpperBound)
{
	bool   debug_mark = false;
	SString temp_buf;

	typedef PPOptiModule::CuttingStock2D CS2D;

	auto setup_eb = [](CS2D::ExecutionBlock & rEb, uint kerfWidth) -> void
	{
		rEb.SheetList.clear();
		rEb.BomList.clear();
		CS2D::Config cfg;
		cfg.KerfWidth = kerfWidth;
		rEb.SetConfig(cfg);
	};
	auto add_item = [](CS2D::ExecutionBlock & rEb, ued_t id, int w, int h, uint qtty, uint flags) -> bool
	{
		CS2D::BomItem item;
		item.UedID = id;
		item.Size = SPoint2I(w, h);
		item.Qtty = qtty;
		item.Flags = flags;
		item.Cost = 1.0;
		return rEb.AddBomItem(item);
	};

	//
	// ===== Блок 1. Граничные и вырожденные ситуации =====
	//
	{
		CS2D::ExecutionBlock eb;
		setup_eb(eb, 0);

		// 1.1 Пустой список деталей (BOM)
		SLCHECK_EQ(eb.EstimateUpperBoundSheetCount(SPoint2I(1000, 1000)), 0u);

		// 1.2 Некорректные габариты листа (нулевые или отрицательные) на непустом BOM
		SLCHECK_NZ(add_item(eb, UED::SetRaw_Oid(SObjID(PPOBJ_GOODS, 1)), 100, 100, 5, 0));
		SLCHECK_EQ(eb.EstimateUpperBoundSheetCount(SPoint2I(0, 1000)), 0u);
		SLCHECK_EQ(eb.EstimateUpperBoundSheetCount(SPoint2I(1000, 0)), 0u);
		SLCHECK_EQ(eb.EstimateUpperBoundSheetCount(SPoint2I(0, 0)), 0u);
		SLCHECK_EQ(eb.EstimateUpperBoundSheetCount(SPoint2I(-500, 1000)), 0u);
		SLCHECK_EQ(eb.EstimateUpperBoundSheetCount(SPoint2I(1000, -500)), 0u);

		// 1.3 Элементы BOM с нулевым количеством (Qtty == 0)
		setup_eb(eb, 0);
		{
			CS2D::BomItem zero_item;
			zero_item.UedID = UED::SetRaw_Oid(SObjID(PPOBJ_GOODS, 1));
			zero_item.Size = SPoint2I(200, 200);
			zero_item.Qtty = 0;
			eb.BomList.insert(&zero_item);
		}
		SLCHECK_EQ(eb.EstimateUpperBoundSheetCount(SPoint2I(1000, 1000)), 0u);

		// 1.4 Негабаритные детали (превышают размер листа в любой допустимой ориентации)
		setup_eb(eb, 0);
		SLCHECK_NZ(add_item(eb, UED::SetRaw_Oid(SObjID(PPOBJ_GOODS, 1)), 1001, 500,  2, 0)); // Не проходит по X, вращение запрещено
		SLCHECK_NZ(add_item(eb, UED::SetRaw_Oid(SObjID(PPOBJ_GOODS, 2)), 500,  1001, 2, 0)); // Не проходит по Y, вращение запрещено
		SLCHECK_NZ(add_item(eb, UED::SetRaw_Oid(SObjID(PPOBJ_GOODS, 3)), 1200, 1100, 1, CS2D::BomItem::fCanRotate90)); // Больше листа по обеим осям
		SLCHECK_EQ(eb.EstimateUpperBoundSheetCount(SPoint2I(1000, 1000)), 0u);

		// 1.5 Смесь негабаритных деталей с валидной: негабарит игнорируется, валидная деталь упаковывается
		SLCHECK_NZ(add_item(eb, UED::SetRaw_Oid(SObjID(PPOBJ_GOODS, 4)), 500, 500, 1, 0));
		SLCHECK_EQ(eb.EstimateUpperBoundSheetCount(SPoint2I(1000, 1000)), 1u);
	}

	//
	// ===== Блок 2. Базовая укладка без пропила (KerfWidth == 0) =====
	//
	{
		CS2D::ExecutionBlock eb;

		// 2.1 Деталь в точности равна размеру листа
		setup_eb(eb, 0);
		SLCHECK_NZ(add_item(eb, UED::SetRaw_Oid(SObjID(PPOBJ_GOODS, 1)), 1000, 1000, 1, 0));
		SLCHECK_EQ(eb.EstimateUpperBoundSheetCount(SPoint2I(1000, 1000)), 1u);

		// 2.2 Точная сетка 2x2: 4 детали 500x500 укладываются в 1 лист 1000x1000
		setup_eb(eb, 0);
		SLCHECK_NZ(add_item(eb, UED::SetRaw_Oid(SObjID(PPOBJ_GOODS, 1)), 500, 500, 4, 0));
		SLCHECK_EQ(eb.EstimateUpperBoundSheetCount(SPoint2I(1000, 1000)), 1u);

		// 2.3 Вытеснение на 2-й лист при превышении на 1 деталь (5 деталей 500x500)
		setup_eb(eb, 0);
		SLCHECK_NZ(add_item(eb, UED::SetRaw_Oid(SObjID(PPOBJ_GOODS, 1)), 500, 500, 5, 0));
		SLCHECK_EQ(eb.EstimateUpperBoundSheetCount(SPoint2I(1000, 1000)), 2u);

		// 2.4 Укладка узких полос в одну полку (10 шт 100x1000 в лист 1000x1000)
		setup_eb(eb, 0);
		SLCHECK_NZ(add_item(eb, UED::SetRaw_Oid(SObjID(PPOBJ_GOODS, 1)), 100, 1000, 10, 0));
		SLCHECK_EQ(eb.EstimateUpperBoundSheetCount(SPoint2I(1000, 1000)), 1u);
	}

	//
	// ===== Блок 3. Логика вращения деталей (fCanRotate90) =====
	//
	{
		CS2D::ExecutionBlock eb;

		// 3.1 Деталь 400x800 на листе 1000x500: без поворота не входит, с поворотом входит (как 800x400)
		setup_eb(eb, 0);
		SLCHECK_NZ(add_item(eb, UED::SetRaw_Oid(SObjID(PPOBJ_GOODS, 1)), 400, 800, 1, 0));
		SLCHECK_EQ(eb.EstimateUpperBoundSheetCount(SPoint2I(1000, 500)), 0u);

		setup_eb(eb, 0);
		SLCHECK_NZ(add_item(eb, UED::SetRaw_Oid(SObjID(PPOBJ_GOODS, 1)), 400, 800, 1, CS2D::BomItem::fCanRotate90));
		SLCHECK_EQ(eb.EstimateUpperBoundSheetCount(SPoint2I(1000, 500)), 1u);

		// 3.2 Эвристика минимизации высоты полки при допустимости обеих ориентаций (fit_normal && fit_rotated):
		// Лист 1000x1000. Деталь 200x800 (fCanRotate90) разворачивается в 800x200 (y <= x),
		// благодаря чему 5 таких деталей образуют 5 полок высотой 200 на одном листе.
		setup_eb(eb, 0);
		SLCHECK_NZ(add_item(eb, UED::SetRaw_Oid(SObjID(PPOBJ_GOODS, 1)), 200, 800, 5, CS2D::BomItem::fCanRotate90));
		SLCHECK_EQ(eb.EstimateUpperBoundSheetCount(SPoint2I(1000, 1000)), 1u);

		// 3.3 Обратный случай: деталь входит ТОЛЬКО в повернутом виде (!fit_normal && fit_rotated),
		// при этом после поворота её высота больше ширины (например, деталь 900x400 на листе 500x1000 -> станет 400x900)
		setup_eb(eb, 0);
		SLCHECK_NZ(add_item(eb, UED::SetRaw_Oid(SObjID(PPOBJ_GOODS, 1)), 900, 400, 1, CS2D::BomItem::fCanRotate90));
		SLCHECK_EQ(eb.EstimateUpperBoundSheetCount(SPoint2I(500, 1000)), 1u);
	}

	//
	// ===== Блок 4. Учет ширины реза (KerfWidth) =====
	//
	{
		CS2D::ExecutionBlock eb;

		// 4.1 Вытеснение со текущей полки по горизонтали из-за пропила:
		// Лист 1000x1000, Kerf = 4. Две детали 500x200.
		// Первая деталь берет 500 по X (остаток 500). Вторая требует 500 + 4 = 504 > 500 -> уходит на 2-ю полку.
		// По высоте обе полки (200 + 4 + 200 = 404 <= 1000) помещаются на 1 лист.
		setup_eb(eb, 4);
		SLCHECK_NZ(add_item(eb, UED::SetRaw_Oid(SObjID(PPOBJ_GOODS, 1)), 500, 200, 2, 0));
		SLCHECK_EQ(eb.EstimateUpperBoundSheetCount(SPoint2I(1000, 1000)), 1u);

		// 4.2 Вытеснение на новый лист по вертикали из-за пропила между полками:
		// Лист 1000x1000, Kerf = 4. Две детали 1000x500.
		// Полка 1 берет 500 по Y (остаток 500). Полка 2 требует 500 + 4 = 504 > 500 -> открывается 2-й лист.
		setup_eb(eb, 4);
		SLCHECK_NZ(add_item(eb, UED::SetRaw_Oid(SObjID(PPOBJ_GOODS, 1)), 1000, 500, 2, 0));
		SLCHECK_EQ(eb.EstimateUpperBoundSheetCount(SPoint2I(1000, 1000)), 2u);

		// 4.3 Точный расчет с учетом пропила вплотную к границам листа:
		// Лист 1000x1000, Kerf = 10. Деталь 320x320.
		// По X: 320 + (10 + 320) + (10 + 320) = 980 <= 1000 (3 шт на полку).
		// По Y: 320 + (10 + 320) + (10 + 320) = 980 <= 1000 (3 полки на лист).
		// 9 деталей обязаны войти в 1 лист, 10-я деталь требует 2-й лист.
		setup_eb(eb, 10);
		SLCHECK_NZ(add_item(eb, UED::SetRaw_Oid(SObjID(PPOBJ_GOODS, 1)), 320, 320, 9, 0));
		SLCHECK_EQ(eb.EstimateUpperBoundSheetCount(SPoint2I(1000, 1000)), 1u);

		setup_eb(eb, 10);
		SLCHECK_NZ(add_item(eb, UED::SetRaw_Oid(SObjID(PPOBJ_GOODS, 1)), 320, 320, 10, 0));
		SLCHECK_EQ(eb.EstimateUpperBoundSheetCount(SPoint2I(1000, 1000)), 2u);
	}

	//
	// ===== Блок 5. Специфика эвристики FFDH (сортировка, дозагрузка полок и листов) =====
	//
	{
		CS2D::ExecutionBlock eb;

		// 5.1 Дозагрузка существующей полки более низкими деталями и независимость от порядка ввода:
		// Лист 1000x1000, Kerf = 0.
		// Подаем в порядке возрастания высоты:
		//  - 500x300 (подселится на полку высотой 600 справа от 500x600)
		//  - 1000x400 (встанет на 2-ю полку высотой 400)
		//  - 500x600 (откроет 1-ю полку высотой 600)
		setup_eb(eb, 0);
		SLCHECK_NZ(add_item(eb, UED::SetRaw_Oid(SObjID(PPOBJ_GOODS, 1)), 500,  300, 1, 0));
		SLCHECK_NZ(add_item(eb, UED::SetRaw_Oid(SObjID(PPOBJ_GOODS, 2)), 1000, 400, 1, 0));
		SLCHECK_NZ(add_item(eb, UED::SetRaw_Oid(SObjID(PPOBJ_GOODS, 3)), 500,  600, 1, 0));
		SLCHECK_EQ(eb.EstimateUpperBoundSheetCount(SPoint2I(1000, 1000)), 1u);

		// 5.2 Принцип First-Fit между несколькими открытыми листами:
		// Две детали 1000x800 открывают 2 листа, оставляя на каждом по 200 мм остатка высоты.
		// Две детали 1000x200 должны разместиться в остатках 1-го и 2-го листов без открытия 3-го листа.
		setup_eb(eb, 0);
		SLCHECK_NZ(add_item(eb, UED::SetRaw_Oid(SObjID(PPOBJ_GOODS, 1)), 1000, 800, 2, 0));
		SLCHECK_NZ(add_item(eb, UED::SetRaw_Oid(SObjID(PPOBJ_GOODS, 2)), 1000, 200, 2, 0));
		SLCHECK_EQ(eb.EstimateUpperBoundSheetCount(SPoint2I(1000, 1000)), 2u);
	}

	//
	// ===== Блок 6. Реалистичный производственный сценарий (раскрой ЛДСП 2800x2070, Kerf = 4 мм) =====
	//
	{
		CS2D::ExecutionBlock eb;
		setup_eb(eb, 4);

		// Спецификация корпусного изделия:
		// 1) Боковины: 2000 x 600 (2 шт, вращение разрешено)
		// 2) Крышка/Дно: 1200 x 600 (2 шт, вращение разрешено)
		// 3) Полки: 1160 x 580 (4 шт, вращение разрешено)
		SLCHECK_NZ(add_item(eb, UED::SetRaw_Oid(SObjID(PPOBJ_GOODS, 1)), 2000, 600, 2, CS2D::BomItem::fCanRotate90));
		SLCHECK_NZ(add_item(eb, UED::SetRaw_Oid(SObjID(PPOBJ_GOODS, 2)), 1200, 600, 2, CS2D::BomItem::fCanRotate90));
		SLCHECK_NZ(add_item(eb, UED::SetRaw_Oid(SObjID(PPOBJ_GOODS, 3)), 1160, 580, 4, CS2D::BomItem::fCanRotate90));

		// Трассировка FFDH на листе 2800x2070:
		// Лист 1:
		//   Полка 1 (H=600): [2000x600], остаток ширины 800 (1200+4 не входит). Остаток высоты листа = 1470.
		//   Полка 2 (H=600, с резом 604): [2000x600], остаток ширины 800. Остаток высоты листа = 866.
		//   Полка 3 (H=600, с резом 604): [1200x600] + [1200x600] (ширина 1200+4+1200 = 2404 <= 2800). Остаток высоты = 262.
		// Лист 2:
		//   Полка 1 (H=580): [1160x580] + [1160x580] (ширина 2324 <= 2800). Остаток высоты = 1490.
		//   Полка 2 (H=580, с резом 584): [1160x580] + [1160x580]. Остаток высоты = 906.
		// Итого: строго 2 листа.
		SLCHECK_EQ(eb.EstimateUpperBoundSheetCount(SPoint2I(2800, 2070)), 2u);
	}

	//
	// ===== Блок 7. Интенсивный стресс-тест / Монте-Карло (проверка инвариантов) =====
	//
	{
		uint64 rng_state = 0x853C49E6748FEA9BULL;
		auto next_rand = [&rng_state]() -> uint64
		{
			rng_state = rng_state * 6364136223846793005ULL + 1442695040888963407ULL;
			return (rng_state >> 16);
		};
		auto rand_range = [&next_rand](uint64 lo, uint64 hi) -> uint64
		{
			return (hi > lo) ? (lo + (next_rand() % (hi - lo + 1))) : lo;
		};

		const uint stress_iter_count = 500;
		uint   invariant_fails = 0;
		double sum_utilization = 0.0;
		double min_utilization = SMathConst::Max;
		double max_over_area_bound_ratio = 0.0;
		uint   valid_cases_count = 0;

		for(uint iter = 0; iter < stress_iter_count; iter++) {
			const int  sheet_w = static_cast<int>(rand_range(800, 3200));
			const int  sheet_h = static_cast<int>(rand_range(600, 2200));
			const uint kerf    = static_cast<uint>(rand_range(0, 15));
			const SPoint2I sheet_sz(sheet_w, sheet_h);
			const uint64 sheet_area = static_cast<uint64>(sheet_w) * static_cast<uint64>(sheet_h);

			CS2D::ExecutionBlock eb_main;
			CS2D::ExecutionBlock eb_reversed;  // Те же позиции в обратном порядке
			CS2D::ExecutionBlock eb_unit_qtty; // Те же позиции, разбитые по Qtty = 1
			setup_eb(eb_main, kerf);
			setup_eb(eb_reversed, kerf);
			setup_eb(eb_unit_qtty, kerf);

			const uint item_types_count = static_cast<uint>(rand_range(1, 25));
			TSVector <CS2D::BomItem> raw_items;

			uint   total_valid_pieces = 0;
			uint64 total_valid_area   = 0;
			uint   last_sheet_id = 0;

			for(uint i = 0; i < item_types_count; i++) {
				CS2D::BomItem item;
				item.UedID = UED::SetRaw_Oid(SObjID(PPOBJ_GOODS, i + 1));
				// 10% шанс сгенерировать заведомо негабаритную деталь
				if(rand_range(0, 99) < 10) {
					item.Size = SPoint2I(sheet_w + static_cast<int>(rand_range(1, 500)), sheet_h + static_cast<int>(rand_range(1, 500)));
				}
				else {
					item.Size = SPoint2I(static_cast<int>(rand_range(50, sheet_w)), static_cast<int>(rand_range(50, sheet_h)));
				}
				item.Qtty  = static_cast<uint>(rand_range(1, 12)); // @fix rand_range(0, 12)-->rand_range(1, 12)
				item.Flags = (rand_range(0, 1) != 0) ? CS2D::BomItem::fCanRotate90 : 0;
				item.Cost  = 1.0;

				raw_items.insert(&item);
				SLCHECK_NZ(eb_main.AddBomItem(item));
				for(uint q = 0; q < item.Qtty; q++) {
					CS2D::BomItem u_item = item;
					u_item.UedID = UED::SetRaw_Oid(SObjID(PPOBJ_GOODS, ++last_sheet_id));
					u_item.Qtty  = 1;
					SLCHECK_NZ(eb_unit_qtty.AddBomItem(u_item));
				}
				if(item.Qtty > 0) {
					const bool can_rot = LOGIC(item.Flags & CS2D::BomItem::fCanRotate90);
					const bool fit_n = (item.Size.x <= sheet_w && item.Size.y <= sheet_h);
					const bool fit_r = (can_rot && item.Size.x <= sheet_h && item.Size.y <= sheet_w);
					if(fit_n || fit_r) {
						total_valid_pieces += item.Qtty;
						total_valid_area += static_cast<uint64>(item.Size.x) * static_cast<uint64>(item.Size.y) * item.Qtty;
					}
				}
			}

			// Заполняем eb_reversed в обратном порядке
			for(int i = static_cast<int>(raw_items.getCount()) - 1; i >= 0; i--) {
				SLCHECK_NZ(eb_reversed.AddBomItem(raw_items.at(static_cast<uint>(i))));
			}

			const uint sheets_main = eb_main.EstimateUpperBoundSheetCount(sheet_sz);
			const uint sheets_rev  = eb_reversed.EstimateUpperBoundSheetCount(sheet_sz);
			const uint sheets_unit = eb_unit_qtty.EstimateUpperBoundSheetCount(sheet_sz);

			// Инвариант 1: Независимость результата от порядка следования позиций в BOM
			if(sheets_main != sheets_rev)
				invariant_fails++;
			SLCHECK_EQ(sheets_main, sheets_rev);

			// Инвариант 2: Эквивалентность групповой записи (Qtty = N) и N единичных записей (Qtty = 1)
			if(sheets_main != sheets_unit)
				invariant_fails++;
			SLCHECK_EQ(sheets_main, sheets_unit);

			if(total_valid_pieces == 0) {
				if(sheets_main != 0)
					invariant_fails++;
				SLCHECK_EQ(sheets_main, 0u);
			}
			else {
				// Инвариант 3: Нижняя граница по суммарной площади деталей (детали не могут перекрываться)
				const uint min_area_sheets = static_cast<uint>((total_valid_area + sheet_area - 1) / sheet_area);
				if(sheets_main < min_area_sheets)
					invariant_fails++;
				SLCHECK_NZ(sheets_main >= min_area_sheets);

				// Инвариант 4: Верхняя тривиальная граница (не более 1 листа на каждую валидную деталь)
				if(sheets_main > total_valid_pieces)
					invariant_fails++;
				SLCHECK_LE(sheets_main, total_valid_pieces);
				if(sheets_main > 0) {
					valid_cases_count++;
					const double util = static_cast<double>(total_valid_area) / (static_cast<double>(sheets_main) * static_cast<double>(sheet_area));
					const double ratio = static_cast<double>(sheets_main) / static_cast<double>(min_area_sheets);
					sum_utilization += util;
					SETMIN(min_utilization, util);
					SETMAX(max_over_area_bound_ratio, ratio);
				}
			}
			if(!CurrentStatus) {
				debug_mark = true;
			}
		}
		SLCHECK_EQ(invariant_fails, 0u);
		if(valid_cases_count) {
			const double avg_util = (sum_utilization / static_cast<double>(valid_cases_count)) * 100.0;
			temp_buf.Z().Cat("EstimateUpperBoundSheetCount stress").CatDiv(':', 2).
				CatEq("cases", valid_cases_count).Space().
				CatEq("avg_util_pct", avg_util, MKSFMTD(0, 2, 0)).Space().
				CatEq("min_util_pct", min_utilization * 100.0, MKSFMTD(0, 2, 0)).Space().
				CatEq("max_ratio_vs_area_lb", max_over_area_bound_ratio, MKSFMTD(0, 3, 0));
			SetInfo(temp_buf);
		}
	}
	return CurrentStatus;
}

SLTEST_R(PPExtStringStorage) // @v12.8.8
{
	PPExtStringStorage storage;
	SString line_buf;
	SString val_buf;
	SString temp_buf;
	{ // Проверка контракта, кодов возврата и граничных ID
		line_buf.Z();
		val_buf = "dirty_data";
		// Пустая строка должна возвращать -2, а буфер очищаться
		THROW(SLCHECK_EQ(storage.Get(line_buf, 10, val_buf), -2));
		THROW(SLCHECK_NZ(val_buf.IsEmpty()));

		// Плоская строка без тегов должна возвращать -2, а буфер очищаться
		line_buf = "Flat string without any tag formatting at all";
		val_buf = "dirty_data";
		THROW(SLCHECK_EQ(storage.Get(line_buf, 10, val_buf), -2));
		THROW(SLCHECK_NZ(val_buf.IsEmpty()));

		// Валидное хранилище, но несуществующий ключ -> 0
		THROW(SLCHECK_NZ(storage.Put(line_buf, 1, "FieldVal_1")));
		val_buf = "dirty_data";
		THROW(SLCHECK_EQ(storage.Get(line_buf, 999, val_buf), 0));
		THROW(SLCHECK_NZ(val_buf.IsEmpty()));

		// Граничные значения ID: нулевые, максимальные
		const int boundary_ids[] = { 0, 1, 99999999, INT_MAX };
		for(uint i = 0; i < SIZEOFARRAY(boundary_ids); i++) {
			int fld_id = boundary_ids[i];
			temp_buf.Z().Cat("ValueFor_").Cat(fld_id);
			THROW(SLCHECK_NZ(storage.Put(line_buf, fld_id, temp_buf)));

			val_buf.Z();
			THROW(SLCHECK_GT(storage.Get(line_buf, fld_id, val_buf), 0));
			THROW(SLCHECK_EQ(val_buf, temp_buf));
		}

		// Согласно описанию, GetFieldIdList обязан игнорировать нулевой ID
		LongArray id_list;
		THROW(SLCHECK_NZ(storage.GetFieldIdList(line_buf, id_list)));
		for(uint i = 0; i < id_list.getCount(); i++) {
			THROW(SLCHECK_NZ(id_list.at(i) != 0));
		}
	}
	{ // Тест регулярных выражений на устойчивость к инъекциям (Tag Injection & Regex bombs)
		line_buf.Z();
		const char * p_attack_vectors[] = {
			"<x10>InjectedTag</x10>",
			"</10><x20>BrokenTail",
			"#10#Value#",
			"Regex Bomb: (a+)+$ and [0-9]*.*?^",
			"Line with \r\n\t and \\0 emulation",
			"Backslashes \\\\\\\\ and quotes '\"'\"",
			"===;;;:::&&&",
			// (пустые строки не сохраняются) "" // Пустая полезная нагрузка
		};

		for(uint i = 0; i < SIZEOFARRAY(p_attack_vectors); i++) {
			int fld_id = (int)(100 + i);
			THROW(SLCHECK_NZ(storage.Put(line_buf, fld_id, p_attack_vectors[i])));
		}
		for(uint i = 0; i < SIZEOFARRAY(p_attack_vectors); i++) {
			int fld_id = (int)(100 + i);
			THROW(SLCHECK_GT(storage.Get(line_buf, fld_id, val_buf), 0));
			THROW(SLCHECK_EQ(val_buf, p_attack_vectors[i]));
		}
	}
	{ // Стресс-тест алгоритма Excise (вырезание, перезапись и смещение буфера)
		line_buf.Z();
		// Инициализируем 10 полей
		for(int id = 1; id <= 10; id++) {
			temp_buf.Z().Cat("InitVal_").Cat(id);
			THROW(SLCHECK_NZ(storage.Put(line_buf, id, temp_buf)));
		}

		// Заменяем поле в середине (5) на очень большое (128 Кб), проверяем соседей
		SString huge_str;
		for(uint i = 0; i < SKILOBYTE(128) - 1; i++) {
			huge_str.CatChar((char)('A' + (i % 26)));
		}
		THROW(SLCHECK_NZ(storage.Put(line_buf, 5, huge_str)));

		// Проверяем, что соседи 4 и 6 не пострадали
		THROW(SLCHECK_GT(storage.Get(line_buf, 4, val_buf), 0));
		THROW(SLCHECK_EQ(val_buf, "InitVal_4"));
		THROW(SLCHECK_GT(storage.Get(line_buf, 6, val_buf), 0));
		THROW(SLCHECK_EQ(val_buf, "InitVal_6"));

		// Проверяем само огромное значение
		THROW(SLCHECK_GT(storage.Get(line_buf, 5, val_buf), 0));
		THROW(SLCHECK_EQ(val_buf, huge_str));

		// Заменяем огромное значение на короткую строку и снова проверяем соседей
		THROW(SLCHECK_NZ(storage.Put(line_buf, 5, ">")));
		THROW(SLCHECK_GT(storage.Get(line_buf, 5, val_buf), 0));
		THROW(SLCHECK_NZ(val_buf.IsEq(">")));
		THROW(SLCHECK_GT(storage.Get(line_buf, 4, val_buf), 0));
		THROW(SLCHECK_EQ(val_buf, "InitVal_4"));
		THROW(SLCHECK_GT(storage.Get(line_buf, 6, val_buf), 0));
		THROW(SLCHECK_EQ(val_buf, "InitVal_6"));
	}
	{ // Тяжелый рандомизированный тест (Random Operations & Invariant Check)
		line_buf.Z();
		const uint num_fields = 1000; //250;
		const uint iter_count = 100000; //10000;
		SStrCollection ref_values;
		// Заполняем эталонный список и само хранилище начальными данными
		for(uint i = 0; i < num_fields; i++) {
			temp_buf.Z().Cat("InitialPayload_").Cat(i + 1);
			THROW(SLCHECK_NZ(ref_values.insert(newStr(temp_buf))));
			THROW(SLCHECK_NZ(storage.Put(line_buf, (int)(i + 1), temp_buf)));
		}
		for(uint iter = 0; iter < iter_count; iter++) {
			uint action = SLS.GetTLA().Rg.GetUniformInt(100);
			uint field_idx = SLS.GetTLA().Rg.GetUniformInt(num_fields); // 0 .. num_fields - 1
			int  fld_id = (int)(field_idx + 1);
			if(action < 40) {
				// 40% - Случайная перезапись (Update)
				temp_buf.Z().Cat("Upd_").Cat(iter).Cat("_Rnd_").Cat(SLS.GetTLA().Rg.GetUniformInt(1000000));
				ref_values.atPut(field_idx, newStr(temp_buf));
				THROW(SLCHECK_NZ(storage.Put(line_buf, fld_id, temp_buf)));
			}
			else if(action < 85) {
				// 45% - Проверка существующего значения (Get)
				THROW(SLCHECK_GT(storage.Get(line_buf, fld_id, val_buf), 0));
				THROW(SLCHECK_EQ(val_buf, ref_values.at(field_idx)));
			}
			else {
				// 15% - Попытка чтения заведомо отсутствующего ключа
				int missing_id = (int)(num_fields + 100 + SLS.GetTLA().Rg.GetUniformInt(5000));
				THROW(SLCHECK_EQ(storage.Get(line_buf, missing_id, val_buf), 0));
				THROW(SLCHECK_NZ(val_buf.IsEmpty()));
			}
		}
		{ // Валидация синхронности Enum() и GetFieldIdList() после рандомной нагрузки
			LongArray id_list;
			THROW(SLCHECK_NZ(storage.GetFieldIdList(line_buf, id_list)));
			THROW(SLCHECK_EQ(id_list.getCount(), num_fields));
			uint   enum_pos = 0;
			int    enum_fld_id = 0;
			uint   enum_items_count = 0;
			while(storage.Enum(line_buf, &enum_pos, &enum_fld_id, val_buf) > 0) {
				THROW(SLCHECK_GT(enum_fld_id, 0));
				THROW(SLCHECK_LE((uint)enum_fld_id, num_fields));
				// Сверяем полученное через Enum значение с прямым вызовом Get
				THROW(SLCHECK_GT(storage.Get(line_buf, enum_fld_id, temp_buf), 0));
				THROW(SLCHECK_EQ(val_buf, temp_buf));
				// Сверяем с эталонным массивом
				THROW(SLCHECK_EQ(val_buf, ref_values.at(enum_fld_id - 1)));
				enum_items_count++;
			}
			THROW(SLCHECK_EQ(enum_items_count, num_fields));
		}
	}
	{ // Устойчивость к поврежденным данным (Fuzzing / Robustness)
		const char * p_corrupted_samples[] = {
			"<", ">", "<<<>>>", "</>",
			"<1>NoCloseTag",
			"<-999999999999999999999999>",
			"<0>ZeroTagMustBeSkipped</0>",
			"BadChars\x01\x02\xFF\xFE<1>Val</1>\xAA\xBB",
			"<NaN>StringInsteadOfNumber</NaN>",
			"<2>Val1</2><2>DuplicateID</2>"
		};
		LongArray id_list;
		for(uint i = 0; i < SIZEOFARRAY(p_corrupted_samples); i++) {
			line_buf = p_corrupted_samples[i];
			uint enum_pos = 0;
			int  enum_fld_id = 0;
			// Проверяем, что методы не крашатся и не зависают на битых данных
			storage.Get(line_buf, 1, val_buf);
			storage.GetFieldIdList(line_buf, id_list);
			uint safe_guard = 0;
			while(storage.Enum(line_buf, &enum_pos, &enum_fld_id, val_buf) > 0) {
				// Защита от потенциального бесконечного цикла в регулярке
				THROW(SLCHECK_LT(safe_guard++, (uint)line_buf.Len() + 10U));
			}
		}
	}
	CATCH
		CurrentStatus = 0;
	ENDCATCH
	return CurrentStatus;
}