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

const char __RAL_sq_AL_locale_day_names[] = 
{
  "e diel\0"
  "e h\303\253n\303\253\0"
  "e mart\303\253\0"
  "e m\303\253rkur\303\253\0"
  "e enjte\0"
  "e premte\0"
  "e shtun\303\253\0"
};

const char __RAL_sq_AL_locale_abbrev_day_names[] = 
{
  "Die\0"
  "H\303\253n\0"
  "Mar\0"
  "M\303\253r\0"
  "Enj\0"
  "Pre\0"
  "Sht\0"
};

const char __RAL_sq_AL_locale_month_names[] = 
{
  "janar\0"
  "shkurt\0"
  "mars\0"
  "prill\0"
  "maj\0"
  "qershor\0"
  "korrik\0"
  "gusht\0"
  "shtator\0"
  "tetor\0"
  "n\303\253ntor\0"
  "dhjetor\0"
};

const char __RAL_sq_AL_locale_abbrev_month_names[] = 
{
  "Jan\0"
  "Shk\0"
  "Mar\0"
  "Pri\0"
  "Maj\0"
  "Qer\0"
  "Kor\0"
  "Gsh\0"
  "Sht\0"
  "Tet\0"
  "N\303\253n\0"
  "Dhj\0"
};

const char __RAL_sq_AL_locale_grouping[] = "3";
const char __RAL_sq_AL_locale_int_currency_symbol[] = "ALL";
const char __RAL_sq_AL_locale_currency_symbol[] = "Lek";
const char __RAL_sq_AL_locale_mon_grouping[] = "3";
const char __RAL_sq_AL_locale_time_fmt[] = "%I.%M.%S.%p";
const char __RAL_sq_AL_locale_date_fmt[] = "%y-%m-%d";
const char __RAL_sq_AL_locale_date_time_fmt[] = "%d %B %Y %I.%M.%S.%p %Z";
const char __RAL_sq_AL_locale_am_pm_indicator[] = "PD\0MD\0";

const __CODE __RAL_locale_data_t __RAL_sq_AL_locale = 
{
  __RAL_data_utf8_comma,   // decimal_point
  __RAL_data_utf8_period,   // thousands_sep
  __RAL_sq_AL_locale_grouping,   // grouping
  __RAL_sq_AL_locale_int_currency_symbol,   // int_currency_symbol
  __RAL_sq_AL_locale_currency_symbol,   // currency_symbol
  __RAL_data_utf8_comma,   // mon_decimal_point
  __RAL_data_utf8_period,   // mon_thousands_sep
  __RAL_sq_AL_locale_mon_grouping,   // mon_grouping
  __RAL_data_empty_string,   // positive_sign
  __RAL_data_utf8_minus,   // negative_sign
  0,	// int_frac_digits
  0,	// frac_digits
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
  __RAL_sq_AL_locale_day_names,
  __RAL_sq_AL_locale_abbrev_day_names,
  __RAL_sq_AL_locale_month_names,
  __RAL_sq_AL_locale_abbrev_month_names,
  __RAL_sq_AL_locale_am_pm_indicator,
  __RAL_sq_AL_locale_time_fmt,
  __RAL_sq_AL_locale_date_fmt,
  __RAL_sq_AL_locale_date_time_fmt,
};

