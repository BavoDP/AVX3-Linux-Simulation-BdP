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

const char __RAL_syr_SY_locale_day_names[] = 
{
  "1\0"
  "2\0"
  "3\0"
  "4\0"
  "5\0"
  "6\0"
  "7\0"
};

const char __RAL_syr_SY_locale_abbrev_day_names[] = 
{
  "1\0"
  "2\0"
  "3\0"
  "4\0"
  "5\0"
  "6\0"
  "7\0"
};

const char __RAL_syr_SY_locale_month_names[] = 
{
  "\334\217\334\237\334\242 \334\217\334\222\0"
  "\334\253\334\222\334\233\0"
  "\334\220\334\225\334\252\0"
  "\334\242\334\235\334\243\334\242\0"
  "\334\220\334\235\334\252\0"
  "\334\232\334\231\334\235\334\252\334\242\0"
  "\334\254\334\241\334\230\334\231\0"
  "\334\220\334\222\0"
  "\334\220\334\235\334\240\334\230\334\240\0"
  "\334\217\334\254\334\253 \334\217\334\220\0"
  "\334\217\334\254\334\253 \334\217\334\222\0"
  "\334\217\334\237\334\242 \334\217\334\220\0"
};

const char __RAL_syr_SY_locale_abbrev_month_names[] = 
{
  "\334\217\334\237\334\242 \334\217\334\222\0"
  "\334\253\334\222\334\233\0"
  "\334\220\334\225\334\252\0"
  "\334\242\334\235\334\243\334\242\0"
  "\334\220\334\235\334\252\0"
  "\334\232\334\231\334\235\334\252\334\242\0"
  "\334\254\334\241\334\230\334\231\0"
  "\334\220\334\222\0"
  "\334\220\334\235\334\240\334\230\334\240\0"
  "\334\217\334\254\334\253 \334\217\334\220\0"
  "\334\217\334\254\334\253 \334\217\334\222\0"
  "\334\217\334\237\334\242 \334\217\334\220\0"
};

const char __RAL_syr_SY_locale_grouping[] = "3";
const char __RAL_syr_SY_locale_int_currency_symbol[] = "SYP";
const char __RAL_syr_SY_locale_currency_symbol[] = "\331\204.\330\263.\342\200\217";
const char __RAL_syr_SY_locale_mon_grouping[] = "3";
const char __RAL_syr_SY_locale_time_fmt[] = "%I:%M:%S %p";
const char __RAL_syr_SY_locale_date_fmt[] = "%d/%m/%Y";
const char __RAL_syr_SY_locale_date_time_fmt[] = "%d %B, %Y %I:%M:%S %p %Z";
const char __RAL_syr_SY_locale_am_pm_indicator[] = "AM\0PM\0";

const __CODE __RAL_locale_data_t __RAL_syr_SY_locale = 
{
  __RAL_data_utf8_period,   // decimal_point
  __RAL_data_utf8_comma,   // thousands_sep
  __RAL_syr_SY_locale_grouping,   // grouping
  __RAL_syr_SY_locale_int_currency_symbol,   // int_currency_symbol
  __RAL_syr_SY_locale_currency_symbol,   // currency_symbol
  __RAL_data_utf8_period,   // mon_decimal_point
  __RAL_data_utf8_comma,   // mon_thousands_sep
  __RAL_syr_SY_locale_mon_grouping,   // mon_grouping
  __RAL_data_empty_string,   // positive_sign
  __RAL_data_utf8_minus,   // negative_sign
  0,	// int_frac_digits
  0,	// frac_digits
  1,	// p_cs_precedes
  1,	// p_sep_by_space
  1,	// n_cs_precedes
  1,	// n_sep_by_space
  1,	// p_sign_posn
  2,	// n_sign_posn
  1,	// int_p_cs_precedes
  1,	// int_n_cs_precedes
  1,	// int_p_sep_by_space
  1,	// int_n_sep_by_space
  1,	// int_p_sign_posn
  2,	// int_n_sign_posn
  __RAL_syr_SY_locale_day_names,
  __RAL_syr_SY_locale_abbrev_day_names,
  __RAL_syr_SY_locale_month_names,
  __RAL_syr_SY_locale_abbrev_month_names,
  __RAL_syr_SY_locale_am_pm_indicator,
  __RAL_syr_SY_locale_time_fmt,
  __RAL_syr_SY_locale_date_fmt,
  __RAL_syr_SY_locale_date_time_fmt,
};

