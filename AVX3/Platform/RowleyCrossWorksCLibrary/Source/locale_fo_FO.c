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

const char __RAL_fo_FO_locale_day_names[] = 
{
  "sunnudagur\0"
  "m\303\241nadagur\0"
  "t\303\275sdagur\0"
  "mikudagur\0"
  "h\303\263sdagur\0"
  "fr\303\255ggjadagur\0"
  "leygardagur\0"
};

const char __RAL_fo_FO_locale_abbrev_day_names[] = 
{
  "sun\0"
  "m\303\241n\0"
  "t\303\275s\0"
  "mik\0"
  "h\303\263s\0"
  "fr\303\255\0"
  "ley\0"
};

const char __RAL_fo_FO_locale_month_names[] = 
{
  "januar\0"
  "februar\0"
  "mars\0"
  "apr\303\255l\0"
  "mai\0"
  "juni\0"
  "juli\0"
  "august\0"
  "september\0"
  "oktober\0"
  "november\0"
  "desember\0"
};

const char __RAL_fo_FO_locale_abbrev_month_names[] = 
{
  "jan\0"
  "feb\0"
  "mar\0"
  "apr\0"
  "mai\0"
  "jun\0"
  "jul\0"
  "aug\0"
  "sep\0"
  "okt\0"
  "nov\0"
  "des\0"
};

const char __RAL_fo_FO_locale_grouping[] = "3";
const char __RAL_fo_FO_locale_int_currency_symbol[] = "DKK";
const char __RAL_fo_FO_locale_currency_symbol[] = "kr";
const char __RAL_fo_FO_locale_mon_grouping[] = "3";
const char __RAL_fo_FO_locale_negative_sign[] = "\342\210\222";
const char __RAL_fo_FO_locale_time_fmt[] = "%H:%M:%S";
const char __RAL_fo_FO_locale_date_fmt[] = "%d-%m-%y";
const char __RAL_fo_FO_locale_date_time_fmt[] = "%e. %b %Y %H:%M:%S %Z";
const char __RAL_fo_FO_locale_am_pm_indicator[] = "um fyrrapartur\0um seinnapartur\0";

const __CODE __RAL_locale_data_t __RAL_fo_FO_locale = 
{
  __RAL_data_utf8_comma,   // decimal_point
  __RAL_data_utf8_period,   // thousands_sep
  __RAL_fo_FO_locale_grouping,   // grouping
  __RAL_fo_FO_locale_int_currency_symbol,   // int_currency_symbol
  __RAL_fo_FO_locale_currency_symbol,   // currency_symbol
  __RAL_data_utf8_comma,   // mon_decimal_point
  __RAL_data_utf8_period,   // mon_thousands_sep
  __RAL_fo_FO_locale_mon_grouping,   // mon_grouping
  __RAL_data_empty_string,   // positive_sign
  __RAL_fo_FO_locale_negative_sign,   // negative_sign
  2,	// int_frac_digits
  2,	// frac_digits
  1,	// p_cs_precedes
  0,	// p_sep_by_space
  1,	// n_cs_precedes
  0,	// n_sep_by_space
  1,	// p_sign_posn
  4,	// n_sign_posn
  1,	// int_p_cs_precedes
  1,	// int_n_cs_precedes
  0,	// int_p_sep_by_space
  0,	// int_n_sep_by_space
  1,	// int_p_sign_posn
  4,	// int_n_sign_posn
  __RAL_fo_FO_locale_day_names,
  __RAL_fo_FO_locale_abbrev_day_names,
  __RAL_fo_FO_locale_month_names,
  __RAL_fo_FO_locale_abbrev_month_names,
  __RAL_fo_FO_locale_am_pm_indicator,
  __RAL_fo_FO_locale_time_fmt,
  __RAL_fo_FO_locale_date_fmt,
  __RAL_fo_FO_locale_date_time_fmt,
};

