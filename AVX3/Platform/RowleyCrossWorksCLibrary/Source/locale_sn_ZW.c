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

const char __RAL_sn_ZW_locale_day_names[] = 
{
  "Svondo\0"
  "Muvhuro\0"
  "Chipiri\0"
  "Chitatu\0"
  "China\0"
  "Chishanu\0"
  "Mugovera\0"
};

const char __RAL_sn_ZW_locale_abbrev_day_names[] = 
{
  "Svo\0"
  "Muv\0"
  "Chip\0"
  "Chit\0"
  "Chin\0"
  "Chis\0"
  "Mug\0"
};

const char __RAL_sn_ZW_locale_month_names[] = 
{
  "Ndira\0"
  "Kukadzi\0"
  "Kurume\0"
  "Kubvumbi\0"
  "Chivabvu\0"
  "Chikumi\0"
  "Chikunguru\0"
  "Nyamavhuvhu\0"
  "Gunyana\0"
  "Gumiguru\0"
  "Mbudzi\0"
  "Zvita\0"
};

const char __RAL_sn_ZW_locale_abbrev_month_names[] = 
{
  "Ndi\0"
  "Kuk\0"
  "Kur\0"
  "Kub\0"
  "Chi\0"
  "Chi\0"
  "Chi\0"
  "Nya\0"
  "Gun\0"
  "Gum\0"
  "Mb\0"
  "Zvi\0"
};

const char __RAL_sn_ZW_locale_grouping[] = "3";
const char __RAL_sn_ZW_locale_int_currency_symbol[] = "USD";
const char __RAL_sn_ZW_locale_currency_symbol[] = "US$";
const char __RAL_sn_ZW_locale_mon_grouping[] = "3";
const char __RAL_sn_ZW_locale_time_fmt[] = "%I:%M:%S %p";
const char __RAL_sn_ZW_locale_date_fmt[] = "%d/%m/%Y";
const char __RAL_sn_ZW_locale_date_time_fmt[] = "%e %B %Y %I:%M:%S %p %Z";
const char __RAL_sn_ZW_locale_am_pm_indicator[] = "AM\0PM\0";

const __CODE __RAL_locale_data_t __RAL_sn_ZW_locale = 
{
  __RAL_data_utf8_period,   // decimal_point
  __RAL_data_utf8_comma,   // thousands_sep
  __RAL_sn_ZW_locale_grouping,   // grouping
  __RAL_sn_ZW_locale_int_currency_symbol,   // int_currency_symbol
  __RAL_sn_ZW_locale_currency_symbol,   // currency_symbol
  __RAL_data_utf8_period,   // mon_decimal_point
  __RAL_data_utf8_comma,   // mon_thousands_sep
  __RAL_sn_ZW_locale_mon_grouping,   // mon_grouping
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
  __RAL_sn_ZW_locale_day_names,
  __RAL_sn_ZW_locale_abbrev_day_names,
  __RAL_sn_ZW_locale_month_names,
  __RAL_sn_ZW_locale_abbrev_month_names,
  __RAL_sn_ZW_locale_am_pm_indicator,
  __RAL_sn_ZW_locale_time_fmt,
  __RAL_sn_ZW_locale_date_fmt,
  __RAL_sn_ZW_locale_date_time_fmt,
};

