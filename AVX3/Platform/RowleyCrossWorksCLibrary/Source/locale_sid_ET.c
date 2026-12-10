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

const char __RAL_sid_ET_locale_day_names[] = 
{
  "Sambata\0"
  "Sanyo\0"
  "Maakisanyo\0"
  "Roowe\0"
  "Hamuse\0"
  "Arbe\0"
  "Qidaame\0"
};

const char __RAL_sid_ET_locale_abbrev_day_names[] = 
{
  "Sam\0"
  "San\0"
  "Mak\0"
  "Row\0"
  "Ham\0"
  "Arb\0"
  "Qid\0"
};

const char __RAL_sid_ET_locale_month_names[] = 
{
  "1\0"
  "2\0"
  "3\0"
  "4\0"
  "5\0"
  "6\0"
  "7\0"
  "8\0"
  "9\0"
  "10\0"
  "11\0"
  "12\0"
};

const char __RAL_sid_ET_locale_abbrev_month_names[] = 
{
  "1\0"
  "2\0"
  "3\0"
  "4\0"
  "5\0"
  "6\0"
  "7\0"
  "8\0"
  "9\0"
  "10\0"
  "11\0"
  "12\0"
};

const char __RAL_sid_ET_locale_grouping[] = "3";
const char __RAL_sid_ET_locale_int_currency_symbol[] = "ETB";
const char __RAL_sid_ET_locale_currency_symbol[] = "Br";
const char __RAL_sid_ET_locale_mon_grouping[] = "3";
const char __RAL_sid_ET_locale_time_fmt[] = "%I:%M:%S %p";
const char __RAL_sid_ET_locale_date_fmt[] = "%d/%m/%y";
const char __RAL_sid_ET_locale_date_time_fmt[] = "%d %B %Y %I:%M:%S %p %Z";
const char __RAL_sid_ET_locale_am_pm_indicator[] = "soodo\0hawwaro\0";

const __CODE __RAL_locale_data_t __RAL_sid_ET_locale = 
{
  __RAL_data_utf8_period,   // decimal_point
  __RAL_data_utf8_comma,   // thousands_sep
  __RAL_sid_ET_locale_grouping,   // grouping
  __RAL_sid_ET_locale_int_currency_symbol,   // int_currency_symbol
  __RAL_sid_ET_locale_currency_symbol,   // currency_symbol
  __RAL_data_utf8_period,   // mon_decimal_point
  __RAL_data_utf8_comma,   // mon_thousands_sep
  __RAL_sid_ET_locale_mon_grouping,   // mon_grouping
  __RAL_data_empty_string,   // positive_sign
  __RAL_data_utf8_minus,   // negative_sign
  2,	// int_frac_digits
  2,	// frac_digits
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
  __RAL_sid_ET_locale_day_names,
  __RAL_sid_ET_locale_abbrev_day_names,
  __RAL_sid_ET_locale_month_names,
  __RAL_sid_ET_locale_abbrev_month_names,
  __RAL_sid_ET_locale_am_pm_indicator,
  __RAL_sid_ET_locale_time_fmt,
  __RAL_sid_ET_locale_date_fmt,
  __RAL_sid_ET_locale_date_time_fmt,
};

