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

const char __RAL_mfe_MU_locale_day_names[] = 
{
  "dimans\0"
  "lindi\0"
  "mardi\0"
  "merkredi\0"
  "zedi\0"
  "vandredi\0"
  "samdi\0"
};

const char __RAL_mfe_MU_locale_abbrev_day_names[] = 
{
  "dim\0"
  "lin\0"
  "mar\0"
  "mer\0"
  "ze\0"
  "van\0"
  "sam\0"
};

const char __RAL_mfe_MU_locale_month_names[] = 
{
  "zanvie\0"
  "fevriye\0"
  "mars\0"
  "avril\0"
  "me\0"
  "zin\0"
  "zilye\0"
  "out\0"
  "septam\0"
  "oktob\0"
  "novam\0"
  "desam\0"
};

const char __RAL_mfe_MU_locale_abbrev_month_names[] = 
{
  "zan\0"
  "fev\0"
  "mar\0"
  "avr\0"
  "me\0"
  "zin\0"
  "zil\0"
  "out\0"
  "sep\0"
  "okt\0"
  "nov\0"
  "des\0"
};

const char __RAL_mfe_MU_locale_thousands_sep[] = "\302\240";
const char __RAL_mfe_MU_locale_grouping[] = "3";
const char __RAL_mfe_MU_locale_int_currency_symbol[] = "MUR";
const char __RAL_mfe_MU_locale_currency_symbol[] = "MURs";
const char __RAL_mfe_MU_locale_mon_thousands_sep[] = "\302\240";
const char __RAL_mfe_MU_locale_mon_grouping[] = "3";
const char __RAL_mfe_MU_locale_time_fmt[] = "%H:%M:%S";
const char __RAL_mfe_MU_locale_date_fmt[] = "%e/%m/%Y";
const char __RAL_mfe_MU_locale_date_time_fmt[] = "%e %B %Y %H:%M:%S %Z";
const char __RAL_mfe_MU_locale_am_pm_indicator[] = "AM\0PM\0";

const __CODE __RAL_locale_data_t __RAL_mfe_MU_locale = 
{
  __RAL_data_utf8_period,   // decimal_point
  __RAL_mfe_MU_locale_thousands_sep,   // thousands_sep
  __RAL_mfe_MU_locale_grouping,   // grouping
  __RAL_mfe_MU_locale_int_currency_symbol,   // int_currency_symbol
  __RAL_mfe_MU_locale_currency_symbol,   // currency_symbol
  __RAL_data_utf8_period,   // mon_decimal_point
  __RAL_mfe_MU_locale_mon_thousands_sep,   // mon_thousands_sep
  __RAL_mfe_MU_locale_mon_grouping,   // mon_grouping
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
  __RAL_mfe_MU_locale_day_names,
  __RAL_mfe_MU_locale_abbrev_day_names,
  __RAL_mfe_MU_locale_month_names,
  __RAL_mfe_MU_locale_abbrev_month_names,
  __RAL_mfe_MU_locale_am_pm_indicator,
  __RAL_mfe_MU_locale_time_fmt,
  __RAL_mfe_MU_locale_date_fmt,
  __RAL_mfe_MU_locale_date_time_fmt,
};

