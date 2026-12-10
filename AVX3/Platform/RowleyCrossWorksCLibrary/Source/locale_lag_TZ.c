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

const char __RAL_lag_TZ_locale_day_names[] = 
{
  "Jumap\303\255iri\0"
  "Jumat\303\241tu\0"
  "Juma\303\255ne\0"
  "Jumat\303\241ano\0"
  "Alam\303\255isi\0"
  "Ijum\303\241a\0"
  "Jumam\303\263osi\0"
};

const char __RAL_lag_TZ_locale_abbrev_day_names[] = 
{
  "P\303\255ili\0"
  "T\303\241atu\0"
  "\303\215ne\0"
  "T\303\241ano\0"
  "Alh\0"
  "Ijm\0"
  "M\303\263osi\0"
};

const char __RAL_lag_TZ_locale_month_names[] = 
{
  "K\312\211f\303\272ngat\311\250\0"
  "K\312\211naan\311\250\0"
  "K\312\211keenda\0"
  "Kwiikumi\0"
  "Kwiinyamb\303\241la\0"
  "Kwiidwaata\0"
  "K\312\211m\312\211\312\211nch\311\250\0"
  "K\312\211v\311\250\311\250r\311\250\0"
  "K\312\211saat\312\211\0"
  "Kwiinyi\0"
  "K\312\211saano\0"
  "K\312\211sasat\312\211\0"
};

const char __RAL_lag_TZ_locale_abbrev_month_names[] = 
{
  "F\303\272ngat\311\250\0"
  "Naan\311\250\0"
  "Keenda\0"
  "Ik\303\272mi\0"
  "Inyambala\0"
  "Idwaata\0"
  "M\312\211\312\211nch\311\250\0"
  "V\311\250\311\250r\311\250\0"
  "Saat\312\211\0"
  "Inyi\0"
  "Saano\0"
  "Sasat\312\211\0"
};

const char __RAL_lag_TZ_locale_grouping[] = "3";
const char __RAL_lag_TZ_locale_int_currency_symbol[] = "TZS";
const char __RAL_lag_TZ_locale_currency_symbol[] = "TSh";
const char __RAL_lag_TZ_locale_mon_grouping[] = "3";
const char __RAL_lag_TZ_locale_time_fmt[] = "%I:%M:%S %p";
const char __RAL_lag_TZ_locale_date_fmt[] = "%d/%m/%Y";
const char __RAL_lag_TZ_locale_date_time_fmt[] = "%e %B %Y %I:%M:%S %p %Z";
const char __RAL_lag_TZ_locale_am_pm_indicator[] = "TOO\0MUU\0";

const __CODE __RAL_locale_data_t __RAL_lag_TZ_locale = 
{
  __RAL_data_utf8_period,   // decimal_point
  __RAL_data_utf8_comma,   // thousands_sep
  __RAL_lag_TZ_locale_grouping,   // grouping
  __RAL_lag_TZ_locale_int_currency_symbol,   // int_currency_symbol
  __RAL_lag_TZ_locale_currency_symbol,   // currency_symbol
  __RAL_data_utf8_period,   // mon_decimal_point
  __RAL_data_utf8_comma,   // mon_thousands_sep
  __RAL_lag_TZ_locale_mon_grouping,   // mon_grouping
  __RAL_data_empty_string,   // positive_sign
  __RAL_data_utf8_minus,   // negative_sign
  0,	// int_frac_digits
  0,	// frac_digits
  1,	// p_cs_precedes
  1,	// p_sep_by_space
  1,	// n_cs_precedes
  1,	// n_sep_by_space
  1,	// p_sign_posn
  1,	// n_sign_posn
  1,	// int_p_cs_precedes
  1,	// int_n_cs_precedes
  1,	// int_p_sep_by_space
  1,	// int_n_sep_by_space
  1,	// int_p_sign_posn
  1,	// int_n_sign_posn
  __RAL_lag_TZ_locale_day_names,
  __RAL_lag_TZ_locale_abbrev_day_names,
  __RAL_lag_TZ_locale_month_names,
  __RAL_lag_TZ_locale_abbrev_month_names,
  __RAL_lag_TZ_locale_am_pm_indicator,
  __RAL_lag_TZ_locale_time_fmt,
  __RAL_lag_TZ_locale_date_fmt,
  __RAL_lag_TZ_locale_date_time_fmt,
};

