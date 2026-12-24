// ppexcelapp.cpp
// Copyright (c) A.Sobolev 2025, 2026
// @codepage UTF-8
// Функционал, использующий работу с Excel-таблицами (посредством OpenXLSX)
//
#include <pp.h>
#pragma hdrstop
#include <..\osf\OpenXLSX\SRC\headers\OpenXLSX.hpp>
//
// Эксперименты с библиотекой OpenXLSX
//
void Test_OpenXLSX()
{
	SString path;
	SString err_msg;
	PPGetFilePath(PPPATH_OUT, "Test_OpenXLSX.xlsx", path);
	try {
		{
			OpenXLSX::XLDocument doc;
			doc.create(path.cptr(), OpenXLSX::XLForceOverwrite);
			OpenXLSX::XLWorksheet wks = doc.workbook().worksheet("Sheet1");
			//
			wks.cell("A1").value() = 3.14159265358979323846;
			wks.cell("B1").value() = 42;
			wks.cell("C1").value() = "  Hello OpenXLSX!  ";
			wks.cell("D1").value() = true;
			wks.cell("E1").value() = std::sqrt(-2); // Result is NAN, resulting in an error value in the Excel spreadsheet.

			// As mentioned, the .value() method can also be used for getting tha value of a cell.
			// The .value() method returns a proxy object that cannot be copied or assigned, but
			// it can be implicitly converted to an XLCellValue object, as shown below.
			// Unfortunately, it is not possible to use the 'auto' keyword, so the XLCellValue
			// type has to be explicitly stated.
			OpenXLSX::XLCellValue A1 = wks.cell("A1").value();
			OpenXLSX::XLCellValue B1 = wks.cell("B1").value();
			OpenXLSX::XLCellValue C1 = wks.cell("C1").value();
			OpenXLSX::XLCellValue D1 = wks.cell("D1").value();
			OpenXLSX::XLCellValue E1 = wks.cell("E1").value();

			// The cell value can be implicitly converted to a basic c++ type. However, if the type does not
			// match the type contained in the XLCellValue object (if, for example, floating point value is
			// assigned to a std::string), then an XLValueTypeError exception will be thrown.
			// To check which type is contained, use the .type() method, which will return a XLValueType enum
			// representing the type. As a convenience, the .typeAsString() method returns the type as a string,
			// which can be useful when printing to console.
			double vA1 = wks.cell("A1").value();
			int vB1 = wks.cell("B1").value();
			std::string vC1 = wks.cell("C1").value();
			bool vD1 = wks.cell("D1").value();
			double vE1 = wks.cell("E1").value();

			doc.save();
			doc.close();
		}
		{
			OpenXLSX::XLDocument doc;
			doc.open(path.cptr());
			auto wks = doc.workbook().worksheet("Sheet1");
			OpenXLSX::XLCellValue A1 = wks.cell("A1").value();
			OpenXLSX::XLCellValue B1 = wks.cell("B1").value();
			OpenXLSX::XLCellValue C1 = wks.cell("C1").value();
			OpenXLSX::XLCellValue D1 = wks.cell("D1").value();
			OpenXLSX::XLCellValue E1 = wks.cell("E1").value();
			double vA1 = wks.cell("A1").value();
			int vB1 = wks.cell("B1").value();
			std::string vC1 = wks.cell("C1").value();
			bool vD1 = wks.cell("D1").value();
			double vE1 = wks.cell("E1").value();
			doc.close();
		}
	} catch(OpenXLSX::XLException exn) {
		err_msg = exn.what();
	}
}
//
//
//
SString & PPViewBrowser::Helper_Export_MakeResultName(bool toUtf8, SString & rBuf)
{
	rBuf.Z();
	rBuf = getTitle();
	if(rBuf.IsEmpty()) {
		if(P_View)
			rBuf = P_View->GetSymb();
	}
	rBuf.Transf(toUtf8 ? CTRANSF_INNER_TO_UTF8 : CTRANSF_INNER_TO_OUTER);
	rBuf.ReplaceChar('*', '#'); // Замена запрещенного символа в названии, если таковой имеется
	return rBuf;
}

SString & PPViewBrowser::Helper_Export_MakeResultFilePath(bool toUtf8, const char * pName, SString & rBuf)
{
	rBuf.Z();
	if(!isempty(pName)) {
		SString name_buf(pName);
		PPGetPath(PPPATH_LOCAL, rBuf);
		if(toUtf8)
			rBuf.Transf(CTRANSF_OUTER_TO_UTF8);
		rBuf.SetLastSlash();
		SFile::CreateDir(rBuf);
		rBuf.Cat(name_buf.ReplaceChar('/', ' ')).Dot().Cat("xlsx");
	}
	return rBuf;
}

int PPViewBrowser::Helper_Export_Excel_OXLSX(SString & rResultFileName)
{
	rResultFileName.Z();
	int    ok = 1;
#if (_MSC_VER >= 1920)
	PPWait(1);
	using namespace OpenXLSX;
	SString temp_buf;
	SString err_msg;
	SString name;
	SString path;
	BrowserDef * p_def = getDef();
	if(p_def) {
		const  uint cn_count = p_def->getCount();
		long   beg_row = 1;
		PPIDArray width_ary;
		Helper_Export_MakeResultName(true/*toUtf8*/, name);
		Helper_Export_MakeResultFilePath(true/*toUtf8*/, name, path);
		uint32 nfmtid_date = 101;

		try {
			XLDocument doc;
			doc.create(path.cptr(), OpenXLSX::XLForceOverwrite);			
			XLWorksheet wks = doc.workbook().worksheet("Sheet1");
			//
			XLCellFormats & r_cell_formats = doc.styles().cellFormats();
			XLNumberFormats & r_num_formats = doc.styles().numberFormats();
			/* (sample) {
				XLStyleIndex nfmt_idx = r_num_formats.create();
				r_num_formats[nfmt_idx].setNumberFormatId(15);
				r_num_formats[nfmt_idx].setFormatCode("fifteen");
			}*/
			//
			XLStyleIndex a1_fmt_idx = wks.cell(1, 1).cellFormat(); // get index of cell format
			XLStyleIndex a1_font_idx = r_cell_formats[a1_fmt_idx].fontIndex(); // get index of used font
			//
			XLFonts & r_fonts = doc.styles().fonts();
			XLFills & r_fills = doc.styles().fills();
			//
			const XLStyleIndex reg_font_idx = r_fonts.create(r_fonts[a1_font_idx]);
			r_fonts[reg_font_idx].setFontSize(9);
			//
			//XLStyleIndex reg_font_idx = r_fonts.create(r_fonts[a1_font_idx]);
			//r_fonts[reg_font_idx].setFontSize(8);
			{
				//
				// Область заголовка
				//
				IntRange hdr_row_range;
				IntRange hdr_col_range;
				hdr_row_range.low = beg_row;
				hdr_col_range.low = 1;
				{
					//
					// Выводим название групп столбцов
					//
					for(uint i = 0; i < p_def->GetGroupCount(); i++) {
						const BroGroup * p_grp = p_def->GetGroup(i);
						(temp_buf = p_grp->P_Text).Transf(CTRANSF_INNER_TO_UTF8);
						const uint16 column_idx = p_grp->First+1;
						SETMAX(hdr_col_range.upp, column_idx);
						wks.cell(beg_row, column_idx).value() = temp_buf.cptr();
						/*{
							XLStyleIndex cell_fmt_idx = wks.cell(beg_row, column_idx).cellFormat(); // get index of cell format
							XLStyleIndex font_idx = r_cell_formats[cell_fmt_idx].fontIndex(); // get index of used font
							r_fonts[font_idx].setFontSize(14);
							r_fonts[font_idx].setBold();
						}*/
						//THROW(p_sheet->SetBold(beg_row, p_grp->First + 1, 1) > 0);
					}
					if(p_def->GetGroupCount())
						beg_row++;
				}
				{
					//
					// Выводим название столбцов
					//
					for(uint i = 0; i < cn_count; i++) {
						const BroColumn & r_column = p_def->at(i);
						const long type = GETSTYPE(r_column.T);
						const uint16 column_idx = i+1;
						SETMAX(hdr_col_range.upp, column_idx);
						(temp_buf = r_column.P_Text).Transf(CTRANSF_INNER_TO_UTF8);
						width_ary.add((PPID)temp_buf.Len());
						/*
						fmt.Z();
						fmt_rus.Z();
						if(type == S_DATE) {
							PPLoadString("fmt_excel_date", fmt);
							PPLoadString("fmt_excel_date_ru", fmt_rus);
							fmt_rus.Transf(CTRANSF_INNER_TO_UTF8);
						}
						else if(oneof3(type, S_INT, S_UINT, S_AUTOINC))
							fmt.CatChar('0');
						else if(type == S_FLOAT) {
							size_t prec = SFMTPRC(r_c.format);
							fmt_rus = fmt.CatChar('0').CatChar(dec.C(0)).CatCharN('0', prec);
						}
						else
							fmt_rus = fmt.CatChar('@');
						if(p_sheet->SetColumnFormat(i + 1, fmt) <= 0)
							p_sheet->SetColumnFormat(i + 1, fmt_rus);
						THROW(p_sheet->SetCellFormat(beg_row, i + 1, "@") > 0);
						*/
						wks.cell(beg_row, column_idx).value() = temp_buf.cptr();
						/*{
							XLStyleIndex cell_fmt_idx = wks.cell(beg_row, column_idx).cellFormat(); // get index of cell format
							XLStyleIndex font_idx = r_cell_formats[cell_fmt_idx].fontIndex(); // get index of used font
							r_fonts[font_idx].setFontSize(14);
							r_fonts[font_idx].setBold();
						}*/
						//THROW(p_sheet->SetBold(beg_row, i + 1, 1) > 0);
					}
					beg_row++;
				}
				hdr_row_range.upp = beg_row-1;
				//
				XLCellRange hdr_cell_range = wks.range(XLCellReference(hdr_row_range.low, static_cast<uint16>(hdr_col_range.low)), 
					XLCellReference(hdr_row_range.upp, static_cast<uint16>(hdr_col_range.upp)));
				{
					/*
					XLStyleIndex fontBold = fonts.create();
					fonts[ fontBold ].setBold();
					XLStyleIndex boldDefault = cellFormats.create();
					cellFormats[ boldDefault ].setFontIndex( fontBold );

					cellRange = wks.range("A5:Z5");
					cellRange = "this is a bold range"; // NEW functionality: XLCellRange now has a direct value assignment overload
					cellRange.setFormat( boldDefault ); // NEW functionality: XLCellRange supports setting format for all cells in the range
					*/
					XLStyleIndex header_style_idx = r_cell_formats.create();
					XLStyleIndex header_font_idx = r_fonts.create(r_fonts[a1_font_idx]);
					r_fonts[header_font_idx].setBold();
					r_fonts[header_font_idx].setFontSize(11);
					r_cell_formats[header_style_idx].setFontIndex(header_font_idx);
					hdr_cell_range.setFormat(header_style_idx);
				}
			}
			{
				if(p_def->top() > 0) {
					long   row = 0;
					SString val_buf;
					uint8  cell_data[2048];
					do {
						PROFILE_START
						for(long cn = 0; cn < static_cast<long>(cn_count); cn++) {
							const BroColumn & r_column = p_def->at(cn);
							TYPEID typ = 0;
							if(p_def->GetCellData(p_def->GetCurItem(), cn, &typ, cell_data, sizeof(cell_data))) {
								const int  _st = GETSTYPE(typ);
								const uint _ss = GETSSIZE(typ);
								if(_st == S_FLOAT) {
									double v = 0.0;
									if(_ss == 8) {
										v = *reinterpret_cast<const double *>(cell_data);
									}
									else if(_ss == 4) {
										v = *reinterpret_cast<const float *>(cell_data);
									}
									wks.cell(row + beg_row, static_cast<uint16>(cn+1)).value() = v;
								}
								else if(_st == S_INT) {
									int64 v = 0;
									if(_ss == 8) {
										v = *reinterpret_cast<const int64 *>(cell_data);
									}
									else if(_ss == 4) {
										v = *reinterpret_cast<const int32 *>(cell_data);
									}
									else if(_ss == 2) {
										v = *reinterpret_cast<const int16 *>(cell_data);
									}
									else if(_ss == 1) {
										v = *reinterpret_cast<const int8 *>(cell_data);
									}
									wks.cell(row + beg_row, static_cast<uint16>(cn+1)).value() = v;
								}
								else if(_st == S_INT64) {
									int64 v = 0;
									v = *reinterpret_cast<const int64 *>(cell_data);
									wks.cell(row + beg_row, static_cast<uint16>(cn+1)).value() = v;
								}
								else if(_st == S_DATE) {
									LDATE v = ZERODATE;
									v = *reinterpret_cast<const LDATE *>(cell_data);
									if(checkdate(v)) {
										wks.cell(row + beg_row, static_cast<uint16>(cn+1)).value() = XLDateTime(v.GetOleDate());
									}
								}
								else if(_st == S_TIME) {
									LTIME v = ZEROTIME;
									v = *reinterpret_cast<const LTIME *>(cell_data);
									if(checkltime(v)) {
										wks.cell(row + beg_row, static_cast<uint16>(cn+1)).value() = XLDateTime(v.GetOleDate());
									}
								}
								else if(_st == S_DATETIME) {
									LDATETIME v;
									v = *reinterpret_cast<const LDATETIME *>(cell_data);
									if(checkdate(v.d)) {
										wks.cell(row + beg_row, static_cast<uint16>(cn+1)).value() = XLDateTime(v.GetOleDate());
									}
								}
								else {
									//p_def->getFullText(p_def->_curItem(), cn, val_buf);
									long   fmt = r_column.format;
									SETSFMTLEN(fmt, 0);
									/* @v12.5.10 char   dest_text[1024]; dest_text[0] = 0; sttostr(r_column.T, cell_data, fmt, dest_text); val_buf = dest_text; */
									sttosstr(r_column.T, cell_data, fmt, val_buf);
									//
									val_buf.Strip().Transf(CTRANSF_INNER_TO_UTF8);
									wks.cell(row + beg_row, static_cast<uint16>(cn+1)).value() = val_buf.cptr();
								}
								/*if(GETSTYPE(p_def->at(cn).T) == S_FLOAT) {
									val_buf.ReplaceChar('.', dec.C(0));
								}*/
								//THROW(p_sheet->SetValue(row + beg_row + 1, cn + 1, val_buf) > 0);
								/*
								{
									COLORREF color;
									if(GetCellColor(p_def->_curItem(), cn, &color) > 0)
										THROW(p_sheet->SetColor(row + beg_row + 1, cn + 1, color) > 0);
								}
								*/
								if(width_ary.at(cn) < val_buf.LenI())
									width_ary.at(cn) = val_buf.LenI();
							}
						}
						row++;
						PROFILE_END
						PPWaitLong(row);
					} while(p_def->step(1) > 0 && row < 1000000);
					{
						for(uint i = 0; i < width_ary.getCount(); i++) {
							//THROW(p_sheet->SetColumnWidth(i + 1, width_ary.at(i) + 2) > 0);
						}
					}
					{
						XLCellRange _cell_range = wks.range(XLCellReference(beg_row, static_cast<uint16>(1)), XLCellReference(beg_row+row-1, static_cast<uint16>(cn_count)));
						XLStyleIndex _style_idx = r_cell_formats.create();
						r_cell_formats[_style_idx].setFontIndex(reg_font_idx);
						_cell_range.setFormat(_style_idx);
					}
					{
						uint    seq_fmt_id = nfmtid_date;
						for(long cn = 0; cn < static_cast<long>(cn_count); cn++) {
							const BroColumn & r_column = p_def->at(cn);
							const long type = GETSTYPE(r_column.T);
							if(type == S_FLOAT) {
								const int prec = SFMTPRC(r_column.format);
								temp_buf.Z();
								if(prec > 0) {
									temp_buf.Z().Cat("0").Dot().CatCharN('0', prec);
								}
								else if(prec == 0) {
									temp_buf.Z().Cat("0");
								}
								if(temp_buf.NotEmpty()) {
									++seq_fmt_id;
									XLStyleIndex nfmt_c_idx = r_num_formats.create();
									r_num_formats[nfmt_c_idx].setNumberFormatId(seq_fmt_id);
									r_num_formats[nfmt_c_idx].setFormatCode(temp_buf.cptr());
									//
									XLCellRange _cell_range = wks.range(XLCellReference(beg_row, static_cast<uint16>(cn+1)), XLCellReference(beg_row+row-1, static_cast<uint16>(cn+1)));
									XLStyleIndex _style_idx = r_cell_formats.create();
									r_cell_formats[_style_idx].setNumberFormatId(seq_fmt_id);
									r_cell_formats[_style_idx].setFontIndex(reg_font_idx);
									_cell_range.setFormat(_style_idx);
								}
							}
							else if(type == S_DATE) {
								XLStyleIndex nfmt_date_idx = r_num_formats.create();
								r_num_formats[nfmt_date_idx].setNumberFormatId(nfmtid_date);
								r_num_formats[nfmt_date_idx].setFormatCode("dd/mm/yyyy");
								//
								XLCellRange _cell_range = wks.range(XLCellReference(beg_row, static_cast<uint16>(cn+1)), XLCellReference(beg_row+row-1, static_cast<uint16>(cn+1)));
								XLStyleIndex _style_idx = r_cell_formats.create();
								r_cell_formats[_style_idx].setNumberFormatId(nfmtid_date);
								r_cell_formats[_style_idx].setFontIndex(reg_font_idx);
								_cell_range.setFormat(_style_idx);
							}
							else if(type == S_TIME) {
							}
							else if(type == S_DATETIME) {
							}
						}
					}
				}
				WMHScroll(SB_VERT, SB_BOTTOM, 0);
			}
			doc.save();
			doc.close();
			rResultFileName = path;
		} catch(OpenXLSX::XLException exn) {
			err_msg = exn.what();
			ok = 0;
		} catch(std::runtime_error exn) {
			err_msg = exn.what();
			ok = 0;
		}
	}
	PPWait(0);
	//CATCHZOK
#else
	ok = 0;
#endif
	return ok;
}

int PPViewBrowser::Helper_Export_Excel(SString & rResultFileName)
{
	rResultFileName.Z();
	int    ok = 1;
	SString name;
	SString path;
	BrowserDef * p_def = getDef();
	ComExcelApp * p_app = 0;
	ComExcelWorksheet  * p_sheet  = 0;
	ComExcelWorksheets * p_sheets = 0;
	ComExcelWorkbook   * p_wkbook = 0;
	PPWaitStart();
	if(p_def) {
		const  long cn_count = p_def->getCount();
		long   beg_row = 1;
		long   sheets_count = 0;
		long   i = 0;
		SString dec;
		SString fmt;
		SString fmt_rus;
		SString temp_buf;
		PPIDArray width_ary;
		Helper_Export_MakeResultName(false/*toUtf8*/, name);
		{
			wchar_t li_buf[64];
			::GetLocaleInfoW(LOCALE_USER_DEFAULT, LOCALE_SDECIMAL, li_buf, SIZEOFARRAY(li_buf));
			dec.Cat(SUcSwitchW(li_buf));
		}
		THROW_MEM(p_app = new ComExcelApp);
		THROW(p_app->Init() > 0);
		THROW(p_wkbook = p_app->AddWkbook());
		THROW(p_sheets = p_wkbook->Get());
		sheets_count = p_sheets->GetCount();
		for(i = sheets_count; i > 1; i--) {
			THROW(p_sheets->Delete(i) > 0);
		}
		THROW(p_sheet = p_sheets->Get(1L));
		THROW(p_sheet->SetName(name));
		// Выводим название групп столбцов
		for(i = 0; i < (long)p_def->GetGroupCount(); i++) {
			const BroGroup * p_grp = p_def->GetGroup(i);
			(temp_buf = p_grp->P_Text).Transf(CTRANSF_INNER_TO_OUTER);
			THROW(p_sheet->SetValue(beg_row, p_grp->First + 1, temp_buf) > 0);
			THROW(p_sheet->SetBold(beg_row, p_grp->First + 1, 1) > 0);
			/*
			if(beg_row == 1)
				beg_row++;
			*/
		}
		if(p_def->GetGroupCount())
			beg_row++;
		// Выводим название столбцов
		for(i = 0; i < cn_count; i++) {
			const BroColumn & r_column = p_def->at(i);
			const long type = GETSTYPE(r_column.T);
			(temp_buf = r_column.P_Text).Transf(CTRANSF_INNER_TO_OUTER);
			width_ary.add((PPID)temp_buf.Len());
			fmt.Z();
			fmt_rus.Z();
			if(type == S_DATE) {
				PPLoadString("fmt_excel_date", fmt);
				PPLoadString("fmt_excel_date_ru", fmt_rus);
				fmt_rus.Transf(CTRANSF_INNER_TO_OUTER);
			}
			else if(oneof3(type, S_INT, S_UINT, S_AUTOINC))
				fmt.CatChar('0');
			else if(type == S_FLOAT) {
				const size_t prec = SFMTPRC(r_column.format);
				fmt_rus = fmt.CatChar('0').CatChar(dec.C(0)).CatCharN('0', prec);
			}
			else
				fmt_rus = fmt.CatChar('@');
			if(p_sheet->SetColumnFormat(i + 1, fmt) <= 0)
				p_sheet->SetColumnFormat(i + 1, fmt_rus);
			THROW(p_sheet->SetCellFormat(beg_row, i + 1, "@") > 0);
			THROW(p_sheet->SetValue(beg_row, i + 1, temp_buf) > 0);
			THROW(p_sheet->SetBold(beg_row, i + 1, 1) > 0);
		}
		beg_row++;
		if(p_def->top() > 0) {
			long row = 0;
			SString val_buf;
			do {
				PROFILE_START
				const  long cur_row_idx = p_def->GetCurItem();
				for(long cn = 0; cn < cn_count; cn++) {
					COLORREF color;
					p_def->getFullText(cur_row_idx, cn, val_buf);
					val_buf.Strip().Transf(CTRANSF_INNER_TO_OUTER);
					if(GETSTYPE(p_def->at(cn).T) == S_FLOAT) {
						val_buf.ReplaceChar('.', dec.C(0));
					}
					THROW(p_sheet->SetValue(row + beg_row + 1, cn + 1, val_buf) > 0);
					if(GetCellColor(cur_row_idx, cn, &color) > 0) {
						THROW(p_sheet->SetColor(row + beg_row + 1, cn + 1, color) > 0);
					}
					if(width_ary.at(cn) < (long)val_buf.Len())
						width_ary.at(cn) = (PPID)val_buf.Len();
				}
				row++;
				PROFILE_END
			} while(p_def->step(1) > 0 && row < (USHRT_MAX-beg_row));
			for(i = 0; i < width_ary.getCountI(); i++) {
				THROW(p_sheet->SetColumnWidth(i + 1, width_ary.at(i) + 2) > 0);
			}
		}
		WMHScroll(SB_VERT, SB_BOTTOM, 0);
	}
	CATCHZOK
	if(p_wkbook) {
		Helper_Export_MakeResultFilePath(false/*toUtf8*/, name, path);
		SFile::Remove(path);
		p_wkbook->_SaveAs(path);
		p_wkbook->_Close();
		ZDELETE(p_wkbook);
		rResultFileName = path;
	}
	PPWaitStop();
	ZDELETE(p_sheets);
	ZDELETE(p_sheet);
	ZDELETE(p_app);
	return ok;
}
//
//
//
int PPViewAccAnlz::Export_pefSber1C(SString & rResultFileName) // @v12.8.9
{
	rResultFileName.Z();
	int    ok = 1;
#if (_MSC_VER >= 1920)
	PPWait(1);
	using namespace OpenXLSX;

	SString temp_buf;
	SString err_msg;
	SString name;
	SString path;
	SString memo_buf;
	AccAnlzTotal total;
	AcctRel & r_acr_tbl = P_ATC->AccRel;
	AcctRelTbl::Rec acr_rec;
	PPMakeTempFileName("AccAnlz_Card", "xlsx", path);
	GetTotal(&total);
	try {
		XLDocument doc;
		doc.create(path.cptr(), OpenXLSX::XLForceOverwrite);
		XLWorksheet wks = doc.workbook().worksheet("Sheet1");
		//
		// Инициализация палитры стилей, шрифтов и форматов чисел
		//
		XLCellFormats   & r_cell_formats = doc.styles().cellFormats();
		XLNumberFormats & r_num_formats  = doc.styles().numberFormats();
		XLFonts         & r_fonts        = doc.styles().fonts();

		XLStyleIndex a1_fmt_idx  = wks.cell(1, 1).cellFormat();
		XLStyleIndex a1_font_idx = r_cell_formats[a1_fmt_idx].fontIndex();

		// Формат даты
		const uint32 nfmtid_date = 101;
		XLStyleIndex nfmt_date_idx = r_num_formats.create();
		r_num_formats[nfmt_date_idx].setNumberFormatId(nfmtid_date);
		r_num_formats[nfmt_date_idx].setFormatCode("dd.mm.yyyy");

		// Формат денежных сумм (2 знака)
		const uint32 nfmtid_money = 102;
		XLStyleIndex nfmt_money_idx = r_num_formats.create();
		r_num_formats[nfmt_money_idx].setNumberFormatId(nfmtid_money);
		r_num_formats[nfmt_money_idx].setFormatCode("#,##0.00");

		// Шрифты
		const XLStyleIndex reg_font_idx = r_fonts.create(r_fonts[a1_font_idx]);
		r_fonts[reg_font_idx].setFontSize(9);

		const XLStyleIndex bold_font_idx = r_fonts.create(r_fonts[a1_font_idx]);
		r_fonts[bold_font_idx].setFontSize(9);
		r_fonts[bold_font_idx].setBold();

		const XLStyleIndex title_font_idx = r_fonts.create(r_fonts[a1_font_idx]);
		r_fonts[title_font_idx].setFontSize(12);
		r_fonts[title_font_idx].setBold();
		//{
			XLFills   & r_fills   = doc.styles().fills();
			XLBorders & r_borders = doc.styles().borders();

			// Зелёный фон шапки/итогов "как в 1С" (оттенок подберите под эталон)
			XLStyleIndex fill_hdr_idx = r_fills.create();
			r_fills[fill_hdr_idx].setFillType(XLPatternFill);
			r_fills[fill_hdr_idx].setPatternType(XLPatternSolid);
			r_fills[fill_hdr_idx].setColor(XLColor("ffddebd7")); // RGB(221,235,215)

			// Тонкая рамка со всех сторон — сетка таблицы
			XLStyleIndex bdr_thin_idx = r_borders.create();
			r_borders[bdr_thin_idx].setLeft  (XLLineStyleThin, XLColor("ff000000"));
			r_borders[bdr_thin_idx].setRight (XLLineStyleThin, XLColor("ff000000"));
			r_borders[bdr_thin_idx].setTop   (XLLineStyleThin, XLColor("ff000000"));
			r_borders[bdr_thin_idx].setBottom(XLLineStyleThin, XLColor("ff000000"));

			// Хелпер: шрифт + рамка + (опц.)заливка + (опц.)числовой формат + выравнивание
			auto make_fmt = [&](XLStyleIndex font_idx, bool green, uint32 nfmtid, XLAlignmentStyle ha, XLAlignmentStyle va, bool wrap) -> XLStyleIndex {
				XLStyleIndex idx = r_cell_formats.create();
				r_cell_formats[idx].setFontIndex(font_idx);
				r_cell_formats[idx].setBorderIndex(bdr_thin_idx);
				r_cell_formats[idx].setApplyBorder(true);
				if(green) {
					r_cell_formats[idx].setFillIndex(fill_hdr_idx);
					r_cell_formats[idx].setApplyFill(true);
				}
				if(nfmtid != 0) {
					r_cell_formats[idx].setNumberFormatId(nfmtid);
					r_cell_formats[idx].setApplyNumberFormat(true);
				}
				r_cell_formats[idx].alignment(XLCreateIfMissing).setHorizontal(ha);
				r_cell_formats[idx].alignment(XLCreateIfMissing).setVertical(va);
				if(wrap)
					r_cell_formats[idx].alignment(XLCreateIfMissing).setWrapText(true);
				r_cell_formats[idx].setApplyAlignment(true);
				return idx;
			};
			// Табличные стили (все — с рамкой):
			XLStyleIndex sty_text             = make_fmt(reg_font_idx,  false, 0,            XLAlignLeft,   XLAlignTop,    true);
			XLStyleIndex sty_date             = make_fmt(reg_font_idx,  false, nfmtid_date,  XLAlignLeft,   XLAlignTop,    false);
			XLStyleIndex sty_money            = make_fmt(reg_font_idx,  false, nfmtid_money, XLAlignRight,  XLAlignTop,    false);
			XLStyleIndex sty_hdr              = make_fmt(bold_font_idx, true,  0,            XLAlignLeft,   XLAlignCenter, true);
			XLStyleIndex sty_hdr_ctr          = make_fmt(bold_font_idx, true,  0,            XLAlignCenter, XLAlignCenter, true);
			XLStyleIndex sty_bold_brd         = make_fmt(bold_font_idx, false, 0,            XLAlignLeft,   XLAlignCenter, false); // Д/К
			XLStyleIndex sty_bold_money_brd   = make_fmt(bold_font_idx, false, nfmtid_money, XLAlignRight,  XLAlignCenter, false); // сальдо нач.
			XLStyleIndex sty_green_bold       = make_fmt(bold_font_idx, true,  0,            XLAlignLeft,   XLAlignCenter, true);  // плашки
			XLStyleIndex sty_green_bold_money = make_fmt(bold_font_idx, true,  nfmtid_money, XLAlignRight,  XLAlignCenter, false); // итоги

			// Без рамки — для заголовка отчета (строка 2), как у вас было:
			XLStyleIndex sty_bold = r_cell_formats.create();
			r_cell_formats[sty_bold].setFontIndex(bold_font_idx);
		//}
		/*
		// Стили ячеек: Обычный текст
		XLStyleIndex sty_text = r_cell_formats.create();
		r_cell_formats[sty_text].setFontIndex(reg_font_idx);

		// Стили ячеек: Числа и Дата
		XLStyleIndex sty_date = r_cell_formats.create();
		r_cell_formats[sty_date].setFontIndex(reg_font_idx);
		r_cell_formats[sty_date].setNumberFormatId(nfmtid_date);

		XLStyleIndex sty_money = r_cell_formats.create();
		r_cell_formats[sty_money].setFontIndex(reg_font_idx);
		r_cell_formats[sty_money].setNumberFormatId(nfmtid_money);

		// Стили ячеек: Жирный текст и Итоги
		XLStyleIndex sty_bold = r_cell_formats.create();
		r_cell_formats[sty_bold].setFontIndex(bold_font_idx);

		// Стиль для шапки таблицы
		XLStyleIndex sty_hdr = r_cell_formats.create();
		r_cell_formats[sty_hdr].setFontIndex(bold_font_idx);
		*/
		XLStyleIndex sty_bold_money = r_cell_formats.create();
		r_cell_formats[sty_bold_money].setFontIndex(bold_font_idx);
		r_cell_formats[sty_bold_money].setNumberFormatId(nfmtid_money);

		long row = 1;
		//
		// Шапка отчета (Организация, Название, Фильтры)
		//
		// Строка 1: Организация
		GetMainOrgName(temp_buf);
		if(temp_buf.NotEmpty()) {
			temp_buf.Transf(CTRANSF_INNER_TO_UTF8);
		}
		else
			PPLoadStringUtf8("org", temp_buf);
		wks.cell(row, 1).value() = temp_buf.cptr();
		row++;
		// Строка 2: Заголовок ("Карточка счета ... за Период")
		{
			SString acc_code;
			PPAccount acc_rec;
			if(AccObj.Fetch(Filt.AcctId.AcID, &acc_rec) > 0) {
				acc_code = acc_rec.Code;
			}
			else {
				acc_code.CatChar('#').Cat(Filt.AcctId.AcID);
			}
			PPLoadStringS("accanlzcard", temp_buf).Space().Cat(acc_code);
			if(!Filt.Period.IsZero()) {
				//temp_buf.Cat(" за ").Cat(Filt.Period, 1);
				temp_buf.Space().Cat(Filt.Period, 1);
			}
			temp_buf.Transf(CTRANSF_INNER_TO_UTF8);
			wks.cell(row, 1).value() = temp_buf.cptr();
			wks.cell(row, 1).setCellFormat(sty_bold);
		}
		row += 2; // Пропускаем строку

		// Строка 4: Выводимые данные
		PPLoadTextUtf8S(PPTXT_ACCANLZEXPSUBTITLE01, temp_buf); // temp_buf = "Выводимые данные: БУ (данные бухгалтерского учета)";
		wks.cell(row, 1).value() = temp_buf.cptr();
		row += 2;
		//
		// Табличная шапка (Строки 6-7 как на скриншоте)
		//
		/*{
			const long hdr_beg_row = row;
			// Колонки:
			// 1: Период | 2: Документ | 3: Аналитика Дт | 4: Аналитика Кт 
			// 5: Дебет (Счет) | 6: Дебет (Сумма) | 7: Кредит (Счет) | 8: Кредит (Сумма) 
			// 9: Сальдо (Д/К) | 10: Сальдо (Сумма)
			wks.cell(row, 1).value() = PPLoadStringUtf8S("daterange", temp_buf).cptr();
			wks.cell(row, 2).value() = PPLoadStringUtf8S("document", temp_buf).cptr();
			wks.cell(row, 3).value() = PPLoadTextUtf8S(PPTXT_ACCANLZEXP_ARDBT, temp_buf).cptr(); //"Аналитика Дт";
			wks.cell(row, 4).value() = PPLoadTextUtf8S(PPTXT_ACCANLZEXP_ARCRT, temp_buf).cptr(); //"Аналитика Кт";
			wks.cell(row, 5).value() = PPLoadStringUtf8S("debit", temp_buf).cptr();
			wks.cell(row, 7).value() = PPLoadStringUtf8S("credit", temp_buf).cptr();
			wks.cell(row, 9).value() = PPLoadStringUtf8S("saldo_current", temp_buf).cptr();
			row++;
			wks.cell(row, 5).value() = PPLoadStringUtf8S("account", temp_buf).cptr();
			wks.cell(row, 7).value() = PPLoadStringUtf8S("account", temp_buf).cptr();

			// Применяем стиль шапки ко всем ячейкам диапазона шапки
			XLCellRange hdr_range = wks.range(XLCellReference(hdr_beg_row, 1), XLCellReference(row, 10));
			hdr_range.setFormat(sty_hdr);
			row++;
		}*/
		//{
			const long hdr_beg_row = row;     // 6
			const long hdr_end_row = row + 1; // 7

			auto merge_range = [&](long r1, uint16 c1, long r2, uint16 c2) {
				wks.mergeCells(wks.range(XLCellReference(r1, c1), XLCellReference(r2, c2)), XLEmptyHiddenCells);
			};

			// Значения — только в левых верхних ячейках будущих объединений
			wks.cell(hdr_beg_row, 1).value() = PPLoadStringUtf8S("daterange", temp_buf).cptr();
			wks.cell(hdr_beg_row, 2).value() = PPLoadStringUtf8S("document", temp_buf).cptr();
			wks.cell(hdr_beg_row, 3).value() = PPLoadTextUtf8S(PPTXT_ACCANLZEXP_ARDBT, temp_buf).cptr();
			wks.cell(hdr_beg_row, 4).value() = PPLoadTextUtf8S(PPTXT_ACCANLZEXP_ARCRT, temp_buf).cptr();
			wks.cell(hdr_beg_row, 5).value() = PPLoadStringUtf8S("debit", temp_buf).cptr();
			wks.cell(hdr_beg_row, 7).value() = PPLoadStringUtf8S("credit", temp_buf).cptr();
			wks.cell(hdr_beg_row, 9).value() = PPLoadStringUtf8S("saldo_current", temp_buf).cptr();
			wks.cell(hdr_end_row, 5).value() = PPLoadStringUtf8S("account", temp_buf).cptr();
			wks.cell(hdr_end_row, 7).value() = PPLoadStringUtf8S("account", temp_buf).cptr();

			// Фон/рамка — на КАЖДУЮ ячейку A6:J7, иначе объединённая ячейка будет залита частично
			wks.range(XLCellReference(hdr_beg_row, 1), XLCellReference(hdr_end_row, 10)).setFormat(sty_hdr);
			wks.cell(hdr_beg_row, 5).setCellFormat(sty_hdr_ctr); // "Дебет" по центру
			wks.cell(hdr_beg_row, 7).setCellFormat(sty_hdr_ctr); // "Кредит" по центру

			// Объединения как на образце:
			merge_range(hdr_beg_row, 1, hdr_end_row, 1); // Период       A6:A7
			merge_range(hdr_beg_row, 2, hdr_end_row, 2); // Документ     B6:B7
			merge_range(hdr_beg_row, 3, hdr_end_row, 3); // Аналитика Дт C6:C7
			merge_range(hdr_beg_row, 4, hdr_end_row, 4); // Аналитика Кт D6:D7
			merge_range(hdr_beg_row, 5, hdr_beg_row, 6); // Дебет        E6:F6
			merge_range(hdr_beg_row, 7, hdr_beg_row, 8); // Кредит       G6:H6
			merge_range(hdr_beg_row, 9, hdr_end_row, 10); // Текущее сальдо I6:J7
			row = hdr_end_row + 1;
		//}
		//
		// Начальное сальдо (Строка 8)
		//
		/*{
			double cur_saldo = total.InRest.Get(0, 0); // Получение входящего остатка из анализа счета
			wks.cell(row, 1).value() = PPLoadStringUtf8S("saldoin2", temp_buf).cptr(); // Сальдо на начало
			wks.cell(row, 1).setCellFormat(sty_bold);
			if(cur_saldo > 0.0001) {
				wks.cell(row, 9).value() = PPLoadStringUtf8S("debit_ss", temp_buf).cptr(); //"Д"
				wks.cell(row, 10).value() = cur_saldo;
			}
			else if(cur_saldo < -0.0001) {
				wks.cell(row, 9).value() = PPLoadStringUtf8S("credit_ss", temp_buf).cptr(); //"К"
				wks.cell(row, 10).value() = -cur_saldo;
			}
			wks.cell(row, 9).setCellFormat(sty_bold);
			wks.cell(row, 10).setCellFormat(sty_bold_money);
			row++;
		}*/
		//{
			double cur_saldo = total.InRest.Get(0, 0);
			const long saldo_row = row;
			wks.cell(saldo_row, 1).value() = PPLoadStringUtf8S("saldoin2", temp_buf).cptr();
			// Зелёная плашка на всю ширину до колонок сальдо (A8:H8), затем объединение
			wks.range(XLCellReference(saldo_row, 1), XLCellReference(saldo_row, 8)).setFormat(sty_green_bold);
			merge_range(saldo_row, 1, saldo_row, 8);
			if(cur_saldo > 0.0001) {
				wks.cell(saldo_row, 9).value() = PPLoadStringUtf8S("debit_ss", temp_buf).cptr();
				wks.cell(saldo_row, 10).value() = cur_saldo;
			}
			else if(cur_saldo < -0.0001) {
				wks.cell(saldo_row, 9).value() = PPLoadStringUtf8S("credit_ss", temp_buf).cptr();
				wks.cell(saldo_row, 10).value() = -cur_saldo;
			}
			// Д/К и сумма начального сальдо — на белом фоне, как на образце
			wks.cell(saldo_row, 9).setCellFormat(sty_bold_brd);
			wks.cell(saldo_row, 10).setCellFormat(sty_bold_money_brd);
			row++;
		//}
		//OpenXLSX::XLStyleIndex title_fmt_idx = 0;
		//wks.range(XLCellReference(6, 1), XLCellReference(8, 10)).setFormat(title_fmt_idx);
		//
		// Вывод движений (Итерация по записям карточки)
		//
		double total_debit = 0.0;
		double total_credit = 0.0;
		ArticleTbl::Rec ar_rec;
		AccAnlzViewItem item;
		long counter = 0;
		for(InitIteration(); NextIteration(&item) > 0; counter++) {
			Acct dbt_ac;
			Acct crd_ac;
			AccIdent dbt_aci;
			AccIdent crd_aci;

			PPWaitLong(counter);
			// 1. Дата
			if(checkdate(item.Dt)) {
				wks.cell(row, 1).value() = XLDateTime(item.Dt.GetOleDate());
				wks.cell(row, 1).setCellFormat(sty_date);
			}
			// 2. Документ
			{
				//(temp_buf = item.DocText).Strip().Transf(CTRANSF_INNER_TO_UTF8);
				BillTbl::Rec bill_rec;
				temp_buf.Z();
				if(P_BObj->Fetch(item.BillID, &bill_rec) > 0) {
					PPOprKind2 op_rec;
					GetOpData(bill_rec.OpID, &op_rec);
					temp_buf.Cat(bill_rec.Code).CatDiv(';', 2).Cat(op_rec.Name);
					P_BObj->P_Tbl->GetItemMemo(bill_rec.ID, memo_buf);
					if(memo_buf.NotEmptyS()) {
						temp_buf.CatDiv(';', 2).Cat(memo_buf);
					}
					temp_buf.Transf(CTRANSF_INNER_TO_UTF8);
				}
				wks.cell(row, 2).value() = temp_buf.cptr();
				wks.cell(row, 2).setCellFormat(sty_text);
			}
			{
				Acct this_ac;
				Acct other_ac;
				AccIdent this_aci;
				AccIdent other_aci;
				{
					if(r_acr_tbl.Fetch_(item.ThisAccRelID, &acr_rec) > 0) {
						this_ac = acr_rec;
						this_aci.Set(acr_rec.AccID, acr_rec.ArticleID);
					}
					else {
						this_ac.Z();
					}
				}
				{
					if(r_acr_tbl.Fetch_(item.AccRelID, &acr_rec) > 0) {
						other_ac = acr_rec;
						other_aci.Set(acr_rec.AccID, acr_rec.ArticleID);
					}
					else {
						other_ac.Z();
					}
				}
				if(item.DbtAmt != 0.0) {
					dbt_ac = this_ac;
					dbt_aci = this_aci;
					crd_ac = other_ac;
					crd_aci = other_aci;
				}
				else if(item.CrdAmt != 0.0) {
					dbt_ac = other_ac;
					dbt_aci = other_aci;
					crd_ac = this_ac;
					crd_aci = this_aci;
				}
			}
			{
				{ // 3. Аналитика Дт
					if(ArObj.Fetch(dbt_aci.ArID, &ar_rec) > 0) {
						(temp_buf = ar_rec.Name).Transf(CTRANSF_INNER_TO_UTF8);
					}
					else
						temp_buf.Z();
					//(temp_buf = item.ArticleDtText).Strip().Transf(CTRANSF_INNER_TO_UTF8);
					wks.cell(row, 3).value() = temp_buf.cptr();
					wks.cell(row, 3).setCellFormat(sty_text);
				}
				{ // 4. Аналитика Кт
					if(ArObj.Fetch(crd_aci.ArID, &ar_rec) > 0) {
						(temp_buf = ar_rec.Name).Transf(CTRANSF_INNER_TO_UTF8);
					}
					else
						temp_buf.Z();
					//(temp_buf = item.ArticleKtText).Strip().Transf(CTRANSF_INNER_TO_UTF8);
					wks.cell(row, 4).value() = temp_buf.cptr();
					wks.cell(row, 4).setCellFormat(sty_text);
				}
				// 5-6. Дебет (Счет + Сумма)
				/*if(item.DbtAmt != 0.0)*/{
					{
						dbt_ac.ToStr(ACCF_DELDOT|ACCF_BAL, temp_buf);
						temp_buf.Transf(CTRANSF_INNER_TO_UTF8);
						wks.cell(row, 5).value() = temp_buf.cptr();
						wks.cell(row, 5).setCellFormat(sty_text);
					}
					if(item.DbtAmt != 0.0)
						wks.cell(row, 6).value() = (double)item.DbtAmt;
					wks.cell(row, 6).setCellFormat(sty_money);
					total_debit += item.DbtAmt;
					cur_saldo   += item.DbtAmt;
				}
				// 7-8. Кредит (Счет + Сумма)
				/*if(item.CrdAmt != 0.0)*/{
					{
						crd_ac.ToStr(ACCF_DELDOT|ACCF_BAL, temp_buf);
						temp_buf.Transf(CTRANSF_INNER_TO_UTF8);
						wks.cell(row, 7).value() = temp_buf.cptr();
						wks.cell(row, 7).setCellFormat(sty_text);
					}
					if(item.CrdAmt != 0.0)
						wks.cell(row, 8).value() = (double)item.CrdAmt;
					wks.cell(row, 8).setCellFormat(sty_money);
					total_credit += item.CrdAmt;
					cur_saldo    -= item.CrdAmt;
				}
			}
			// 9-10. Текущее сальдо
			if(cur_saldo >= 0.0) {
				wks.cell(row, 9).value() = PPLoadStringUtf8S("debit_ss", temp_buf).cptr(); //"Д"
				wks.cell(row, 10).value() = cur_saldo;
			}
			else {
				wks.cell(row, 9).value() = PPLoadStringUtf8S("credit_ss", temp_buf).cptr(); //"К";
				wks.cell(row, 10).value() = -cur_saldo;
			}
			wks.cell(row, 9).setCellFormat(sty_text);
			wks.cell(row, 10).setCellFormat(sty_money);
			row++;
		}
		//
		// Итоговая строка (Обороты за период и сальдо на конец)
		//
		/*{
			wks.cell(row, 1).value() = PPLoadTextUtf8S(PPTXT_ACCANLZEXPTOTAL01, temp_buf).cptr(); // "Обороты за период и сальдо на конец";
			wks.cell(row, 1).setCellFormat(sty_bold);
			// Итого Дебет
			wks.cell(row, 6).value() = total_debit;
			wks.cell(row, 6).setCellFormat(sty_bold_money);
			// Итого Кредит
			wks.cell(row, 8).value() = total_credit;
			wks.cell(row, 8).setCellFormat(sty_bold_money);
			// Конечное сальдо
			if(cur_saldo >= 0.0) {
				wks.cell(row, 9).value() = PPLoadStringUtf8S("debit_ss", temp_buf).cptr(); //"Д"
				wks.cell(row, 10).value() = cur_saldo;
			}
			else {
				wks.cell(row, 9).value() = PPLoadStringUtf8S("credit_ss", temp_buf).cptr(); //"К"
				wks.cell(row, 10).value() = -cur_saldo;
			}
			wks.cell(row, 9).setCellFormat(sty_bold);
			wks.cell(row, 10).setCellFormat(sty_bold_money);
		}*/
		//{
			const long total_row = row;
			wks.cell(total_row, 1).value() = PPLoadTextUtf8S(PPTXT_ACCANLZEXPTOTAL01, temp_buf).cptr();
			// Зелёным — всё, кроме колонки Д/К (колонка 9):
			wks.range(XLCellReference(total_row, 1), XLCellReference(total_row, 8)).setFormat(sty_green_bold);
			wks.cell(total_row, 10).setCellFormat(sty_green_bold_money);
			// Подпись итогов объединяем до колонки 5, т.к. в колонке 6 — оборот Дт:
			merge_range(total_row, 1, total_row, 5);
			wks.cell(total_row, 6).value() = total_debit;
			wks.cell(total_row, 6).setCellFormat(sty_green_bold_money);
			wks.cell(total_row, 8).value() = total_credit;
			wks.cell(total_row, 8).setCellFormat(sty_green_bold_money);
			if(cur_saldo >= 0.0) {
				wks.cell(total_row, 9).value() = PPLoadStringUtf8S("debit_ss", temp_buf).cptr();
				wks.cell(total_row, 10).value() = cur_saldo;
			}
			else {
				wks.cell(total_row, 9).value() = PPLoadStringUtf8S("credit_ss", temp_buf).cptr();
				wks.cell(total_row, 10).value() = -cur_saldo;
			}
			wks.cell(total_row, 9).setCellFormat(sty_bold_brd);
			wks.cell(total_row, 10).setCellFormat(sty_green_bold_money);
		//}
		{
			wks.column(1).setWidth(11);   // Период
			wks.column(2).setWidth(24);   // Документ
			wks.column(3).setWidth(22);   // Аналитика Дт
			wks.column(4).setWidth(22);   // Аналитика Кт
			wks.column(5).setWidth(7);    // Счет Дт
			wks.column(6).setWidth(13);   // Сумма Дт
			wks.column(7).setWidth(7);    // Счет Кт
			wks.column(8).setWidth(13);   // Сумма Кт
			wks.column(9).setWidth(3.5);  // Д/К
			wks.column(10).setWidth(14);  // Сальдо
		}
		//
		// Сохранение файла
		//
		doc.save();
		doc.close();
		rResultFileName = path;
	} catch(OpenXLSX::XLException exn) {
		err_msg = exn.what();
		//PPSetError(PPERR_OPENXLSX, err_msg);
		ok = 0;
	} catch(std::runtime_error exn) {
		err_msg = exn.what();
		//PPSetError(PPERR_OPENXLSX, err_msg);
		ok = 0;
	}
	PPWait(0);
#else
	ok = 0;
#endif
	return ok;
}