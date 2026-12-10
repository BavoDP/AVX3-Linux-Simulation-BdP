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

const char __RAL_kln_KE_locale_day_names[] = 
{
  "Betutab tisap\0"
  "Betut netai\0"
  "Betutab aeng'\0"
  "Betutab somok\0"
  "Betutab ang'wan\0"
  "Betutab mut\0"
  "Betutab lo\0"
};

const char __RAL_kln_KE_locale_abbrev_day_names[] = 
{
  "Tis\0"
  "Tai\0"
  "Aen\0"
  "Som\0"
  "Ang\0"
  "Mut\0"
  "Loh\0"
};

const char __RAL_kln_KE_locale_month_names[] = 
{
  "Mulgul\0"
  "Ng'atyato\0"
  "Kiptamo\0"
  "Iwat kut\0"
  "Ng'eiyet\0"
  "Waki\0"
  "Roptui\0"
  "Kipkogaga\0"
  "Buret\0"
  "Epeso\0"
  "Kipsunde netai\0"
  "Kipsunde nebo aeng\0"
};

const char __RAL_kln_KE_locale_abbrev_month_names[] = 
{
  "Mul\0"
  "Nga\0"
  "Kip\0"
  "Iwa\0"
  "Nge\0"
  "Wak\0"
  "Rop\0"
  "Kog\0"
  "Bur\0"
  "Epe\0"
  "Tai\0"
  "Aen\0"
};

const char __RAL_kln_KE_locale_grouping[] = "3";
const char __RAL_kln_KE_locale_int_currency_symbol[] = "KES";
const char __RAL_kln_KE_locale_currency_symbol[] = "Ksh";
const char __RAL_kln_KE_locale_mon_grouping[] = "3";
const char __RAL_kln_KE_locale_time_fmt[] = "%I:%M:%S %p";
const char __RAL_kln_KE_locale_date_fmt[] = "%d/%m/%Y";
const char __RAL_kln_KE_locale_date_time_fmt[] = "%e %B %Y %I:%M:%S %p %Z";
const char __RAL_kln_KE_locale_am_pm_indicator[] = "Beet\0Kemo\0";

const __CODE __RAL_locale_data_t __RAL_kln_KE_locale = 
{
  __RAL_data_utf8_period,   // decimal_point
  __RAL_data_utf8_comma,   // thousands_sep
  __RAL_kln_KE_locale_grouping,   // grouping
  __RAL_kln_KE_locale_int_currency_symbol,   // int_currency_symbol
  __RAL_kln_KE_locale_currency_symbol,   // currency_symbol
  __RAL_data_utf8_period,   // mon_decimal_point
  __RAL_data_utf8_comma,   // mon_thousands_sep
  __RAL_kln_KE_locale_mon_grouping,   // mon_grouping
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
  __RAL_kln_KE_locale_day_names,
  __RAL_kln_KE_locale_abbrev_day_names,
  __RAL_kln_KE_locale_month_names,
  __RAL_kln_KE_locale_abbrev_month_names,
  __RAL_kln_KE_locale_am_pm_indicator,
  __RAL_kln_KE_locale_time_fmt,
  __RAL_kln_KE_locale_date_fmt,
  __RAL_kln_KE_locale_date_time_fmt,
};

