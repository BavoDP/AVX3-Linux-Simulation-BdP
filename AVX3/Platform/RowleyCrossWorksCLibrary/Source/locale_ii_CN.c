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

const char __RAL_ii_CN_locale_day_names[] = 
{
  "\352\221\255\352\206\217\352\221\215\0"
  "\352\206\217\352\212\202\352\213\215\0"
  "\352\206\217\352\212\202\352\221\215\0"
  "\352\206\217\352\212\202\352\214\225\0"
  "\352\206\217\352\212\202\352\207\226\0"
  "\352\206\217\352\212\202\352\211\254\0"
  "\352\206\217\352\212\202\352\203\230\0"
};

const char __RAL_ii_CN_locale_abbrev_day_names[] = 
{
  "\352\206\217\352\221\215\0"
  "\352\206\217\352\213\215\0"
  "\352\206\217\352\221\215\0"
  "\352\206\217\352\214\225\0"
  "\352\206\217\352\207\226\0"
  "\352\206\217\352\211\254\0"
  "\352\206\217\352\203\230\0"
};

const char __RAL_ii_CN_locale_month_names[] = 
{
  "\352\213\215\352\206\252\0"
  "\352\221\215\352\206\252\0"
  "\352\214\225\352\206\252\0"
  "\352\207\226\352\206\252\0"
  "\352\211\254\352\206\252\0"
  "\352\203\230\352\206\252\0"
  "\352\217\203\352\206\252\0"
  "\352\211\206\352\206\252\0"
  "\352\210\254\352\206\252\0"
  "\352\212\260\352\206\252\0"
  "\352\212\260\352\212\252\352\206\252\0"
  "\352\212\260\352\221\213\352\206\252\0"
};

const char __RAL_ii_CN_locale_abbrev_month_names[] = 
{
  "1\0"
  "2\0"
  "3\0"
  "4\0"
  "5\0"
  "6\0"
  "7\0"
  "8\0"
  "9\0"
  "10\0"
  "11\0"
  "12\0"
};

const char __RAL_ii_CN_locale_grouping[] = "3";
const char __RAL_ii_CN_locale_int_currency_symbol[] = "CNY";
const char __RAL_ii_CN_locale_currency_symbol[] = "CN\302\245";
const char __RAL_ii_CN_locale_mon_grouping[] = "3";
const char __RAL_ii_CN_locale_time_fmt[] = "%H:%M:%S";
const char __RAL_ii_CN_locale_date_fmt[] = "%Y-%m-%d";
const char __RAL_ii_CN_locale_date_time_fmt[] = "%Y %B %e %H:%M:%S %Z";
const char __RAL_ii_CN_locale_am_pm_indicator[] = "\352\216\270\352\204\221\0\352\201\257\352\213\222\0";

const __CODE __RAL_locale_data_t __RAL_ii_CN_locale = 
{
  __RAL_data_utf8_period,   // decimal_point
  __RAL_data_utf8_comma,   // thousands_sep
  __RAL_ii_CN_locale_grouping,   // grouping
  __RAL_ii_CN_locale_int_currency_symbol,   // int_currency_symbol
  __RAL_ii_CN_locale_currency_symbol,   // currency_symbol
  __RAL_data_utf8_period,   // mon_decimal_point
  __RAL_data_utf8_comma,   // mon_thousands_sep
  __RAL_ii_CN_locale_mon_grouping,   // mon_grouping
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
  __RAL_ii_CN_locale_day_names,
  __RAL_ii_CN_locale_abbrev_day_names,
  __RAL_ii_CN_locale_month_names,
  __RAL_ii_CN_locale_abbrev_month_names,
  __RAL_ii_CN_locale_am_pm_indicator,
  __RAL_ii_CN_locale_time_fmt,
  __RAL_ii_CN_locale_date_fmt,
  __RAL_ii_CN_locale_date_time_fmt,
};

