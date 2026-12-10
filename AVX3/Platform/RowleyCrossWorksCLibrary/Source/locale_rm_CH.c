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

const char __RAL_rm_CH_locale_day_names[] = 
{
  "dumengia\0"
  "glindesdi\0"
  "mardi\0"
  "mesemna\0"
  "gievgia\0"
  "venderdi\0"
  "sonda\0"
};

const char __RAL_rm_CH_locale_abbrev_day_names[] = 
{
  "du\0"
  "gli\0"
  "ma\0"
  "me\0"
  "gie\0"
  "ve\0"
  "so\0"
};

const char __RAL_rm_CH_locale_month_names[] = 
{
  "schaner\0"
  "favrer\0"
  "mars\0"
  "avrigl\0"
  "matg\0"
  "zercladur\0"
  "fanadur\0"
  "avust\0"
  "settember\0"
  "october\0"
  "november\0"
  "december\0"
};

const char __RAL_rm_CH_locale_abbrev_month_names[] = 
{
  "schan.\0"
  "favr.\0"
  "mars\0"
  "avr.\0"
  "matg\0"
  "zercl.\0"
  "fan.\0"
  "avust\0"
  "sett.\0"
  "oct.\0"
  "nov.\0"
  "dec.\0"
};

const char __RAL_rm_CH_locale_thousands_sep[] = "\342\200\231";
const char __RAL_rm_CH_locale_grouping[] = "3";
const char __RAL_rm_CH_locale_int_currency_symbol[] = "CHF";
const char __RAL_rm_CH_locale_currency_symbol[] = "CHF";
const char __RAL_rm_CH_locale_mon_thousands_sep[] = "\342\200\231";
const char __RAL_rm_CH_locale_mon_grouping[] = "3";
const char __RAL_rm_CH_locale_negative_sign[] = "\342\210\222";
const char __RAL_rm_CH_locale_time_fmt[] = "%H:%M:%S";
const char __RAL_rm_CH_locale_date_fmt[] = "%d.%m.%y";
const char __RAL_rm_CH_locale_date_time_fmt[] = "%e. %B %Y %H:%M:%S %Z";
const char __RAL_rm_CH_locale_am_pm_indicator[] = "am\0sm\0";

const __CODE __RAL_locale_data_t __RAL_rm_CH_locale = 
{
  __RAL_data_utf8_period,   // decimal_point
  __RAL_rm_CH_locale_thousands_sep,   // thousands_sep
  __RAL_rm_CH_locale_grouping,   // grouping
  __RAL_rm_CH_locale_int_currency_symbol,   // int_currency_symbol
  __RAL_rm_CH_locale_currency_symbol,   // currency_symbol
  __RAL_data_utf8_period,   // mon_decimal_point
  __RAL_rm_CH_locale_mon_thousands_sep,   // mon_thousands_sep
  __RAL_rm_CH_locale_mon_grouping,   // mon_grouping
  __RAL_data_empty_string,   // positive_sign
  __RAL_rm_CH_locale_negative_sign,   // negative_sign
  2,	// int_frac_digits
  2,	// frac_digits
  0,	// p_cs_precedes
  1,	// p_sep_by_space
  0,	// n_cs_precedes
  1,	// n_sep_by_space
  1,	// p_sign_posn
  1,	// n_sign_posn
  0,	// int_p_cs_precedes
  0,	// int_n_cs_precedes
  1,	// int_p_sep_by_space
  1,	// int_n_sep_by_space
  1,	// int_p_sign_posn
  1,	// int_n_sign_posn
  __RAL_rm_CH_locale_day_names,
  __RAL_rm_CH_locale_abbrev_day_names,
  __RAL_rm_CH_locale_month_names,
  __RAL_rm_CH_locale_abbrev_month_names,
  __RAL_rm_CH_locale_am_pm_indicator,
  __RAL_rm_CH_locale_time_fmt,
  __RAL_rm_CH_locale_date_fmt,
  __RAL_rm_CH_locale_date_time_fmt,
};

