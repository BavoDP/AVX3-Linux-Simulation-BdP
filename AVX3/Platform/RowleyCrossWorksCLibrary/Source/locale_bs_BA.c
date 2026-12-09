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

const char __RAL_bs_BA_locale_day_names[] = 
{
  "nedjelja\0"
  "ponedjeljak\0"
  "utorak\0"
  "srijeda\0"
  "\304\215etvrtak\0"
  "petak\0"
  "subota\0"
};

const char __RAL_bs_BA_locale_abbrev_day_names[] = 
{
  "ned\0"
  "pon\0"
  "uto\0"
  "sri\0"
  "\304\215et\0"
  "pet\0"
  "sub\0"
};

const char __RAL_bs_BA_locale_month_names[] = 
{
  "januar\0"
  "februar\0"
  "mart\0"
  "april\0"
  "maj\0"
  "juni\0"
  "juli\0"
  "avgust\0"
  "septembar\0"
  "oktobar\0"
  "novembar\0"
  "decembar\0"
};

const char __RAL_bs_BA_locale_abbrev_month_names[] = 
{
  "jan\0"
  "feb\0"
  "mar\0"
  "apr\0"
  "maj\0"
  "jun\0"
  "jul\0"
  "avg\0"
  "sep\0"
  "okt\0"
  "nov\0"
  "dec\0"
};

const char __RAL_bs_BA_locale_grouping[] = "3";
const char __RAL_bs_BA_locale_int_currency_symbol[] = "BAM";
const char __RAL_bs_BA_locale_currency_symbol[] = "KM";
const char __RAL_bs_BA_locale_mon_grouping[] = "3";
const char __RAL_bs_BA_locale_time_fmt[] = "%H:%M:%S";
const char __RAL_bs_BA_locale_date_fmt[] = "%d.%m.%y.";
const char __RAL_bs_BA_locale_date_time_fmt[] = "%d. %B %Y. %H:%M:%S %Z";
const char __RAL_bs_BA_locale_am_pm_indicator[] = "AM\0PM\0";

const __CODE __RAL_locale_data_t __RAL_bs_BA_locale = 
{
  __RAL_data_utf8_comma,   // decimal_point
  __RAL_data_utf8_period,   // thousands_sep
  __RAL_bs_BA_locale_grouping,   // grouping
  __RAL_bs_BA_locale_int_currency_symbol,   // int_currency_symbol
  __RAL_bs_BA_locale_currency_symbol,   // currency_symbol
  __RAL_data_utf8_comma,   // mon_decimal_point
  __RAL_data_utf8_period,   // mon_thousands_sep
  __RAL_bs_BA_locale_mon_grouping,   // mon_grouping
  __RAL_data_empty_string,   // positive_sign
  __RAL_data_utf8_minus,   // negative_sign
  2,	// int_frac_digits
  2,	// frac_digits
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
  __RAL_bs_BA_locale_day_names,
  __RAL_bs_BA_locale_abbrev_day_names,
  __RAL_bs_BA_locale_month_names,
  __RAL_bs_BA_locale_abbrev_month_names,
  __RAL_bs_BA_locale_am_pm_indicator,
  __RAL_bs_BA_locale_time_fmt,
  __RAL_bs_BA_locale_date_fmt,
  __RAL_bs_BA_locale_date_time_fmt,
};

