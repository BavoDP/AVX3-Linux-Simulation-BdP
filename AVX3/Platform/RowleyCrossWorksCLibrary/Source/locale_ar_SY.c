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

const char __RAL_ar_SY_locale_day_names[] = 
{
  "\330\247\331\204\330\243\330\255\330\257\0"
  "\330\247\331\204\330\245\330\253\331\206\331\212\331\206\0"
  "\330\247\331\204\330\253\331\204\330\247\330\253\330\247\330\241\0"
  "\330\247\331\204\330\243\330\261\330\250\330\271\330\247\330\241\0"
  "\330\247\331\204\330\256\331\205\331\212\330\263\0"
  "\330\247\331\204\330\254\331\205\330\271\330\251\0"
  "\330\247\331\204\330\263\330\250\330\252\0"
};

const char __RAL_ar_SY_locale_abbrev_day_names[] = 
{
  "\330\247\331\204\330\243\330\255\330\257\0"
  "\330\247\331\204\330\247\330\253\331\206\331\212\331\206\0"
  "\330\247\331\204\330\253\331\204\330\247\330\253\330\247\330\241\0"
  "\330\247\331\204\330\243\330\261\330\250\330\271\330\247\330\241\0"
  "\330\247\331\204\330\256\331\205\331\212\330\263\0"
  "\330\247\331\204\330\254\331\205\330\271\330\251\0"
  "\330\247\331\204\330\263\330\250\330\252\0"
};

const char __RAL_ar_SY_locale_month_names[] = 
{
  "\331\203\330\247\331\206\331\210\331\206 \330\247\331\204\330\253\330\247\331\206\331\212\0"
  "\330\264\330\250\330\247\330\267\0"
  "\330\242\330\260\330\247\330\261\0"
  "\331\206\331\212\330\263\330\247\331\206\0"
  "\330\243\331\212\330\247\330\261\0"
  "\330\255\330\262\331\212\330\261\330\247\331\206\0"
  "\330\252\331\205\331\210\330\262\0"
  "\330\242\330\250\0"
  "\330\243\331\212\331\204\331\210\331\204\0"
  "\330\252\330\264\330\261\331\212\331\206 \330\247\331\204\330\243\331\210\331\204\0"
  "\330\252\330\264\330\261\331\212\331\206 \330\247\331\204\330\253\330\247\331\206\331\212\0"
  "\331\203\330\247\331\206\331\210\331\206 \330\247\331\204\330\243\331\210\331\204\0"
};

const char __RAL_ar_SY_locale_abbrev_month_names[] = 
{
  "\331\203\330\247\331\206\331\210\331\206 \330\247\331\204\330\253\330\247\331\206\331\212\0"
  "\330\264\330\250\330\247\330\267\0"
  "\330\242\330\260\330\247\330\261\0"
  "\331\206\331\212\330\263\330\247\331\206\0"
  "\330\243\331\212\330\247\330\261\0"
  "\330\255\330\262\331\212\330\261\330\247\331\206\0"
  "\330\252\331\205\331\210\330\262\0"
  "\330\242\330\250\0"
  "\330\243\331\212\331\204\331\210\331\204\0"
  "\330\252\330\264\330\261\331\212\331\206 \330\247\331\204\330\243\331\210\331\204\0"
  "\330\252\330\264\330\261\331\212\331\206 \330\247\331\204\330\253\330\247\331\206\331\212\0"
  "\331\203\330\247\331\206\331\210\331\206 \330\247\331\204\330\243\331\210\331\204\0"
};

const char __RAL_ar_SY_locale_grouping[] = "-1";
const char __RAL_ar_SY_locale_int_currency_symbol[] = "SYP";
const char __RAL_ar_SY_locale_currency_symbol[] = "\331\204.\330\263.\342\200\217";
const char __RAL_ar_SY_locale_mon_grouping[] = "-1";
const char __RAL_ar_SY_locale_time_fmt[] = "%I:%M:%S %p";
const char __RAL_ar_SY_locale_date_fmt[] = "%e\342\200\217/%m\342\200\217/%Y";
const char __RAL_ar_SY_locale_date_time_fmt[] = "%e %B\330\214 %Y %Z %I:%M:%S %p";
const char __RAL_ar_SY_locale_am_pm_indicator[] = "\330\265\0\331\205\0";

const __CODE __RAL_locale_data_t __RAL_ar_SY_locale = 
{
  __RAL_data_utf8_comma,   // decimal_point
  __RAL_data_utf8_period,   // thousands_sep
  __RAL_ar_SY_locale_grouping,   // grouping
  __RAL_ar_SY_locale_int_currency_symbol,   // int_currency_symbol
  __RAL_ar_SY_locale_currency_symbol,   // currency_symbol
  __RAL_data_utf8_comma,   // mon_decimal_point
  __RAL_data_utf8_period,   // mon_thousands_sep
  __RAL_ar_SY_locale_mon_grouping,   // mon_grouping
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
  __RAL_ar_SY_locale_day_names,
  __RAL_ar_SY_locale_abbrev_day_names,
  __RAL_ar_SY_locale_month_names,
  __RAL_ar_SY_locale_abbrev_month_names,
  __RAL_ar_SY_locale_am_pm_indicator,
  __RAL_ar_SY_locale_time_fmt,
  __RAL_ar_SY_locale_date_fmt,
  __RAL_ar_SY_locale_date_time_fmt,
};

