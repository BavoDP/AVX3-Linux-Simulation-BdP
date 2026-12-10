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

const char __RAL_mas_TZ_locale_day_names[] = 
{
  "Jumap\303\255l\303\255\0"
  "Jumat\303\241tu\0"
  "Jumane\0"
  "Jumat\303\241n\311\224\0"
  "Ala\303\241misi\0"
  "Jum\303\241a\0"
  "Jumam\303\263si\0"
};

const char __RAL_mas_TZ_locale_abbrev_day_names[] = 
{
  "Jpi\0"
  "Jtt\0"
  "Jnn\0"
  "Jtn\0"
  "Alh\0"
  "Iju\0"
  "Jmo\0"
};

const char __RAL_mas_TZ_locale_month_names[] = 
{
  "Oladal\312\211\314\201\0"
  "Ar\303\241t\0"
  "\306\206\311\233n\311\250\314\201\311\224\311\250\305\213\311\224k\0"
  "Olodoy\303\255\303\263r\303\255\303\252 ink\303\263k\303\272\303\242\0"
  "Oloil\303\251p\305\253ny\304\253\304\223 ink\303\263k\303\272\303\242\0"
  "K\303\272j\303\272\311\224r\311\224k\0"
  "M\303\263rus\303\241sin\0"
  "\306\206l\311\224\314\201\311\250\314\201b\311\224\314\201r\303\241r\311\233\0"
  "K\303\272sh\303\256n\0"
  "Olg\303\255san\0"
  "P\312\211sh\312\211\314\201ka\0"
  "Nt\312\211\314\201\305\213\312\211\314\201s\0"
};

const char __RAL_mas_TZ_locale_abbrev_month_names[] = 
{
  "Dal\0"
  "Ar\303\241\0"
  "\306\206\311\233n\0"
  "Doy\0"
  "L\303\251p\0"
  "Rok\0"
  "S\303\241s\0"
  "B\311\224\314\201r\0"
  "K\303\272s\0"
  "G\303\255s\0"
  "Sh\312\211\314\201\0"
  "Nt\312\211\314\201\0"
};

const char __RAL_mas_TZ_locale_grouping[] = "3";
const char __RAL_mas_TZ_locale_int_currency_symbol[] = "TZS";
const char __RAL_mas_TZ_locale_currency_symbol[] = "TSh";
const char __RAL_mas_TZ_locale_mon_grouping[] = "3";
const char __RAL_mas_TZ_locale_time_fmt[] = "%I:%M:%S %p";
const char __RAL_mas_TZ_locale_date_fmt[] = "%d/%m/%Y";
const char __RAL_mas_TZ_locale_date_time_fmt[] = "%e %B %Y %I:%M:%S %p %Z";
const char __RAL_mas_TZ_locale_am_pm_indicator[] = "\306\220nkak\311\233ny\303\241\0\306\220nd\303\241m\303\242\0";

const __CODE __RAL_locale_data_t __RAL_mas_TZ_locale = 
{
  __RAL_data_utf8_period,   // decimal_point
  __RAL_data_utf8_comma,   // thousands_sep
  __RAL_mas_TZ_locale_grouping,   // grouping
  __RAL_mas_TZ_locale_int_currency_symbol,   // int_currency_symbol
  __RAL_mas_TZ_locale_currency_symbol,   // currency_symbol
  __RAL_data_utf8_period,   // mon_decimal_point
  __RAL_data_utf8_comma,   // mon_thousands_sep
  __RAL_mas_TZ_locale_mon_grouping,   // mon_grouping
  __RAL_data_empty_string,   // positive_sign
  __RAL_data_empty_string,   // negative_sign
  0,	// int_frac_digits
  0,	// frac_digits
  1,	// p_cs_precedes
  0,	// p_sep_by_space
  1,	// n_cs_precedes
  0,	// n_sep_by_space
  1,	// p_sign_posn
  0,	// n_sign_posn
  1,	// int_p_cs_precedes
  1,	// int_n_cs_precedes
  0,	// int_p_sep_by_space
  0,	// int_n_sep_by_space
  1,	// int_p_sign_posn
  0,	// int_n_sign_posn
  __RAL_mas_TZ_locale_day_names,
  __RAL_mas_TZ_locale_abbrev_day_names,
  __RAL_mas_TZ_locale_month_names,
  __RAL_mas_TZ_locale_abbrev_month_names,
  __RAL_mas_TZ_locale_am_pm_indicator,
  __RAL_mas_TZ_locale_time_fmt,
  __RAL_mas_TZ_locale_date_fmt,
  __RAL_mas_TZ_locale_date_time_fmt,
};

