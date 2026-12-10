// Rowley CrossWorks, runtime support.
//
//  Copyright (c) 2001-2025 Rowley Associates Limited.
//
// This file may be distributed under the terms of the License Agreement
// provided with this software.
//
// THIS FILE IS PROVIDED AS IS WITH NO WARRANTY OF ANY KIND, INCLUDING THE
// WARRANTY OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.

// Generated automatically from the Unicode Character Database
// and Common Locale Data Repository.

#include <__crossworks.h>
#include <ctype.h>
#include <wchar.h>
#include <wctype.h>
#include <locale.h>
#include <limits.h>

const char __RAL_id_ID_locale_day_names[] = 
{
  "Minggu\0"
  "Senin\0"
  "Selasa\0"
  "Rabu\0"
  "Kamis\0"
  "Jumat\0"
  "Sabtu\0"
};

const char __RAL_id_ID_locale_abbrev_day_names[] = 
{
  "Min\0"
  "Sen\0"
  "Sel\0"
  "Rab\0"
  "Kam\0"
  "Jum\0"
  "Sab\0"
};

const char __RAL_id_ID_locale_month_names[] = 
{
  "Januari\0"
  "Februari\0"
  "Maret\0"
  "April\0"
  "Mei\0"
  "Juni\0"
  "Juli\0"
  "Agustus\0"
  "September\0"
  "Oktober\0"
  "November\0"
  "Desember\0"
};

const char __RAL_id_ID_locale_abbrev_month_names[] = 
{
  "Jan\0"
  "Feb\0"
  "Mar\0"
  "Apr\0"
  "Mei\0"
  "Jun\0"
  "Jul\0"
  "Agt\0"
  "Sep\0"
  "Okt\0"
  "Nov\0"
  "Des\0"
};

const char __RAL_id_ID_locale_grouping[] = "3";
const char __RAL_id_ID_locale_int_currency_symbol[] = "IDR";
const char __RAL_id_ID_locale_currency_symbol[] = "Rp";
const char __RAL_id_ID_locale_mon_grouping[] = "3";
const char __RAL_id_ID_locale_time_fmt[] = "%H:%M:%S";
const char __RAL_id_ID_locale_date_fmt[] = "%d/%m/%y";
const char __RAL_id_ID_locale_date_time_fmt[] = "%e %B %Y %H:%M:%S %Z";
const char __RAL_id_ID_locale_am_pm_indicator[] = "pagi\0malam\0";

const __CODE __RAL_locale_data_t __RAL_id_ID_locale = 
{
  __RAL_data_utf8_comma,   // decimal_point
  __RAL_data_utf8_period,   // thousands_sep
  __RAL_id_ID_locale_grouping,   // grouping
  __RAL_id_ID_locale_int_currency_symbol,   // int_currency_symbol
  __RAL_id_ID_locale_currency_symbol,   // currency_symbol
  __RAL_data_utf8_comma,   // mon_decimal_point
  __RAL_data_utf8_period,   // mon_thousands_sep
  __RAL_id_ID_locale_mon_grouping,   // mon_grouping
  __RAL_data_empty_string,   // positive_sign
  __RAL_data_utf8_minus,   // negative_sign
  0,	// int_frac_digits
  0,	// frac_digits
  1,	// p_cs_precedes
  0,	// p_sep_by_space
  1,	// n_cs_precedes
  0,	// n_sep_by_space
  1,	// p_sign_posn
  1,	// n_sign_posn
  1,	// int_p_cs_precedes
  1,	// int_n_cs_precedes
  0,	// int_p_sep_by_space
  0,	// int_n_sep_by_space
  1,	// int_p_sign_posn
  1,	// int_n_sign_posn
  __RAL_id_ID_locale_day_names,
  __RAL_id_ID_locale_abbrev_day_names,
  __RAL_id_ID_locale_month_names,
  __RAL_id_ID_locale_abbrev_month_names,
  __RAL_id_ID_locale_am_pm_indicator,
  __RAL_id_ID_locale_time_fmt,
  __RAL_id_ID_locale_date_fmt,
  __RAL_id_ID_locale_date_time_fmt,
};

