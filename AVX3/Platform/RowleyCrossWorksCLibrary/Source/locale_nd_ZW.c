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

const char __RAL_nd_ZW_locale_day_names[] = 
{
  "Sonto\0"
  "Mvulo\0"
  "Sibili\0"
  "Sithathu\0"
  "Sine\0"
  "Sihlanu\0"
  "Mgqibelo\0"
};

const char __RAL_nd_ZW_locale_abbrev_day_names[] = 
{
  "Son\0"
  "Mvu\0"
  "Sib\0"
  "Sit\0"
  "Sin\0"
  "Sih\0"
  "Mgq\0"
};

const char __RAL_nd_ZW_locale_month_names[] = 
{
  "Zibandlela\0"
  "Nhlolanja\0"
  "Mbimbitho\0"
  "Mabasa\0"
  "Nkwenkwezi\0"
  "Nhlangula\0"
  "Ntulikazi\0"
  "Ncwabakazi\0"
  "Mpandula\0"
  "Mfumfu\0"
  "Lwezi\0"
  "Mpalakazi\0"
};

const char __RAL_nd_ZW_locale_abbrev_month_names[] = 
{
  "Zib\0"
  "Nhl\0"
  "Mbi\0"
  "Mab\0"
  "Nkw\0"
  "Nhl\0"
  "Ntu\0"
  "Ncw\0"
  "Mpa\0"
  "Mfu\0"
  "Lwe\0"
  "Mpa\0"
};

const char __RAL_nd_ZW_locale_grouping[] = "3";
const char __RAL_nd_ZW_locale_int_currency_symbol[] = "USD";
const char __RAL_nd_ZW_locale_currency_symbol[] = "US$";
const char __RAL_nd_ZW_locale_mon_grouping[] = "3";
const char __RAL_nd_ZW_locale_time_fmt[] = "%I:%M:%S %p";
const char __RAL_nd_ZW_locale_date_fmt[] = "%d/%m/%Y";
const char __RAL_nd_ZW_locale_date_time_fmt[] = "%e %B %Y %I:%M:%S %p %Z";
const char __RAL_nd_ZW_locale_am_pm_indicator[] = "AM\0PM\0";

const __CODE __RAL_locale_data_t __RAL_nd_ZW_locale = 
{
  __RAL_data_utf8_period,   // decimal_point
  __RAL_data_utf8_comma,   // thousands_sep
  __RAL_nd_ZW_locale_grouping,   // grouping
  __RAL_nd_ZW_locale_int_currency_symbol,   // int_currency_symbol
  __RAL_nd_ZW_locale_currency_symbol,   // currency_symbol
  __RAL_data_utf8_period,   // mon_decimal_point
  __RAL_data_utf8_comma,   // mon_thousands_sep
  __RAL_nd_ZW_locale_mon_grouping,   // mon_grouping
  __RAL_data_empty_string,   // positive_sign
  __RAL_data_empty_string,   // negative_sign
  2,	// int_frac_digits
  2,	// frac_digits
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
  __RAL_nd_ZW_locale_day_names,
  __RAL_nd_ZW_locale_abbrev_day_names,
  __RAL_nd_ZW_locale_month_names,
  __RAL_nd_ZW_locale_abbrev_month_names,
  __RAL_nd_ZW_locale_am_pm_indicator,
  __RAL_nd_ZW_locale_time_fmt,
  __RAL_nd_ZW_locale_date_fmt,
  __RAL_nd_ZW_locale_date_time_fmt,
};

