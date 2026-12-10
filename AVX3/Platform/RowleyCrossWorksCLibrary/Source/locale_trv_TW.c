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

const char __RAL_trv_TW_locale_day_names[] = 
{
  "Jiyax sngayan\0"
  "tgKingal jiyax iyax sngayan\0"
  "tgDha jiyax iyax sngayan\0"
  "tgTru jiyax iyax sngayan\0"
  "tgSpac jiyax iyax sngayan\0"
  "tgRima jiyax iyax sngayan\0"
  "tgMataru jiyax iyax sngayan\0"
};

const char __RAL_trv_TW_locale_abbrev_day_names[] = 
{
  "Emp\0"
  "Kin\0"
  "Dha\0"
  "Tru\0"
  "Spa\0"
  "Rim\0"
  "Mat\0"
};

const char __RAL_trv_TW_locale_month_names[] = 
{
  "Kingal idas\0"
  "Dha idas\0"
  "Tru idas\0"
  "Spat idas\0"
  "Rima idas\0"
  "Mataru idas\0"
  "Empitu idas\0"
  "Maspat idas\0"
  "Mngari idas\0"
  "Maxal idas\0"
  "Maxal kingal idas\0"
  "Maxal dha idas\0"
};

const char __RAL_trv_TW_locale_abbrev_month_names[] = 
{
  "Kii\0"
  "Dhi\0"
  "Tri\0"
  "Spi\0"
  "Rii\0"
  "Mti\0"
  "Emi\0"
  "Mai\0"
  "Mni\0"
  "Mxi\0"
  "Mxk\0"
  "Mxd\0"
};

const char __RAL_trv_TW_locale_grouping[] = "3";
const char __RAL_trv_TW_locale_int_currency_symbol[] = "TWD";
const char __RAL_trv_TW_locale_currency_symbol[] = "NT$";
const char __RAL_trv_TW_locale_mon_grouping[] = "3";
const char __RAL_trv_TW_locale_time_fmt[] = "%H:%M:%S";
const char __RAL_trv_TW_locale_date_fmt[] = "%Y-%m-%d";
const char __RAL_trv_TW_locale_date_time_fmt[] = "%Y %B %e %H:%M:%S %Z";
const char __RAL_trv_TW_locale_am_pm_indicator[] = "Brax kndaax\0Baubau kndaax\0";

const __CODE __RAL_locale_data_t __RAL_trv_TW_locale = 
{
  __RAL_data_utf8_period,   // decimal_point
  __RAL_data_utf8_comma,   // thousands_sep
  __RAL_trv_TW_locale_grouping,   // grouping
  __RAL_trv_TW_locale_int_currency_symbol,   // int_currency_symbol
  __RAL_trv_TW_locale_currency_symbol,   // currency_symbol
  __RAL_data_utf8_period,   // mon_decimal_point
  __RAL_data_utf8_comma,   // mon_thousands_sep
  __RAL_trv_TW_locale_mon_grouping,   // mon_grouping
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
  __RAL_trv_TW_locale_day_names,
  __RAL_trv_TW_locale_abbrev_day_names,
  __RAL_trv_TW_locale_month_names,
  __RAL_trv_TW_locale_abbrev_month_names,
  __RAL_trv_TW_locale_am_pm_indicator,
  __RAL_trv_TW_locale_time_fmt,
  __RAL_trv_TW_locale_date_fmt,
  __RAL_trv_TW_locale_date_time_fmt,
};

