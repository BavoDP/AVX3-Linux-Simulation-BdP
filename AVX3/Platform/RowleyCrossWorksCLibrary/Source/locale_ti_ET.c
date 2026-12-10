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

const char __RAL_ti_ET_locale_day_names[] = 
{
  "\341\210\260\341\212\225\341\211\240\341\211\265\0"
  "\341\210\260\341\212\221\341\213\255\0"
  "\341\210\240\341\210\211\341\210\265\0"
  "\341\210\250\341\211\241\341\213\225\0"
  "\341\212\203\341\210\231\341\210\265\0"
  "\341\213\223\341\210\255\341\211\242\0"
  "\341\211\200\341\213\263\341\210\235\0"
};

const char __RAL_ti_ET_locale_abbrev_day_names[] = 
{
  "\341\210\260\341\212\225\341\211\240\341\211\265\0"
  "\341\210\260\341\212\221\341\213\255\0"
  "\341\210\240\341\210\211\341\210\265\0"
  "\341\210\250\341\211\241\341\213\225\0"
  "\341\212\203\341\210\231\341\210\265\0"
  "\341\213\223\341\210\255\341\211\242\0"
  "\341\211\200\341\213\263\341\210\235\0"
};

const char __RAL_ti_ET_locale_month_names[] = 
{
  "\341\214\203\341\212\225\341\213\251\341\213\210\341\210\252\0"
  "\341\215\214\341\211\245\341\210\251\341\213\210\341\210\252\0"
  "\341\210\233\341\210\255\341\211\275\0"
  "\341\212\244\341\215\225\341\210\250\341\210\215\0"
  "\341\210\234\341\213\255\0"
  "\341\214\201\341\212\225\0"
  "\341\214\201\341\210\213\341\213\255\0"
  "\341\212\246\341\214\210\341\210\265\341\211\265\0"
  "\341\210\264\341\215\225\341\211\264\341\210\235\341\211\240\341\210\255\0"
  "\341\212\246\341\212\255\341\211\260\341\213\215\341\211\240\341\210\255\0"
  "\341\212\226\341\211\254\341\210\235\341\211\240\341\210\255\0"
  "\341\213\262\341\210\264\341\210\235\341\211\240\341\210\255\0"
};

const char __RAL_ti_ET_locale_abbrev_month_names[] = 
{
  "\341\214\203\341\212\225\341\213\251\0"
  "\341\215\214\341\211\245\341\210\251\0"
  "\341\210\233\341\210\255\341\211\275\0"
  "\341\212\244\341\215\225\341\210\250\0"
  "\341\210\234\341\213\255\0"
  "\341\214\201\341\212\225\0"
  "\341\214\201\341\210\213\341\213\255\0"
  "\341\212\246\341\214\210\341\210\265\0"
  "\341\210\264\341\215\225\341\211\264\0"
  "\341\212\246\341\212\255\341\211\260\0"
  "\341\212\226\341\211\254\341\210\235\0"
  "\341\213\262\341\210\264\341\210\235\0"
};

const char __RAL_ti_ET_locale_grouping[] = "3";
const char __RAL_ti_ET_locale_int_currency_symbol[] = "ETB";
const char __RAL_ti_ET_locale_currency_symbol[] = "Br";
const char __RAL_ti_ET_locale_mon_grouping[] = "3";
const char __RAL_ti_ET_locale_time_fmt[] = "%I:%M:%S %p";
const char __RAL_ti_ET_locale_date_fmt[] = "%d/%m/%y";
const char __RAL_ti_ET_locale_date_time_fmt[] = "%d %B %Y %I:%M:%S %p %Z";
const char __RAL_ti_ET_locale_am_pm_indicator[] = "\341\212\225\341\214\211\341\210\206 \341\210\260\341\213\223\341\211\260\0\341\213\265\341\210\225\341\210\255 \341\210\260\341\213\223\341\211\265\0";

const __CODE __RAL_locale_data_t __RAL_ti_ET_locale = 
{
  __RAL_data_utf8_period,   // decimal_point
  __RAL_data_utf8_comma,   // thousands_sep
  __RAL_ti_ET_locale_grouping,   // grouping
  __RAL_ti_ET_locale_int_currency_symbol,   // int_currency_symbol
  __RAL_ti_ET_locale_currency_symbol,   // currency_symbol
  __RAL_data_utf8_period,   // mon_decimal_point
  __RAL_data_utf8_comma,   // mon_thousands_sep
  __RAL_ti_ET_locale_mon_grouping,   // mon_grouping
  __RAL_data_empty_string,   // positive_sign
  __RAL_data_utf8_minus,   // negative_sign
  2,	// int_frac_digits
  2,	// frac_digits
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
  __RAL_ti_ET_locale_day_names,
  __RAL_ti_ET_locale_abbrev_day_names,
  __RAL_ti_ET_locale_month_names,
  __RAL_ti_ET_locale_abbrev_month_names,
  __RAL_ti_ET_locale_am_pm_indicator,
  __RAL_ti_ET_locale_time_fmt,
  __RAL_ti_ET_locale_date_fmt,
  __RAL_ti_ET_locale_date_time_fmt,
};

