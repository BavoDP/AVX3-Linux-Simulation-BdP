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

const char __RAL_vi_VN_locale_day_names[] = 
{
  "Ch\341\273\247 nh\341\272\255t\0"
  "Th\341\273\251 hai\0"
  "Th\341\273\251 ba\0"
  "Th\341\273\251 t\306\260\0"
  "Th\341\273\251 n\304\203m\0"
  "Th\341\273\251 s\303\241u\0"
  "Th\341\273\251 b\341\272\243y\0"
};

const char __RAL_vi_VN_locale_abbrev_day_names[] = 
{
  "CN\0"
  "Th 2\0"
  "Th 3\0"
  "Th 4\0"
  "Th 5\0"
  "Th 6\0"
  "Th 7\0"
};

const char __RAL_vi_VN_locale_month_names[] = 
{
  "th\303\241ng m\341\273\231t\0"
  "th\303\241ng hai\0"
  "th\303\241ng ba\0"
  "th\303\241ng t\306\260\0"
  "th\303\241ng n\304\203m\0"
  "th\303\241ng s\303\241u\0"
  "th\303\241ng b\341\272\243y\0"
  "th\303\241ng t\303\241m\0"
  "th\303\241ng ch\303\255n\0"
  "th\303\241ng m\306\260\341\273\235i\0"
  "th\303\241ng m\306\260\341\273\235i m\341\273\231t\0"
  "th\303\241ng m\306\260\341\273\235i hai\0"
};

const char __RAL_vi_VN_locale_abbrev_month_names[] = 
{
  "thg 1\0"
  "thg 2\0"
  "thg 3\0"
  "thg 4\0"
  "thg 5\0"
  "thg 6\0"
  "thg 7\0"
  "thg 8\0"
  "thg 9\0"
  "thg 10\0"
  "thg 11\0"
  "thg 12\0"
};

const char __RAL_vi_VN_locale_grouping[] = "3";
const char __RAL_vi_VN_locale_int_currency_symbol[] = "VND";
const char __RAL_vi_VN_locale_currency_symbol[] = "\342\202\253";
const char __RAL_vi_VN_locale_mon_grouping[] = "3";
const char __RAL_vi_VN_locale_time_fmt[] = "%H:%M:%S";
const char __RAL_vi_VN_locale_date_fmt[] = "%d/%m/%Y";
const char __RAL_vi_VN_locale_date_time_fmt[] = "%H:%M:%S %Z Ng\303\240y %d th\303\241ng %m n\304\203m %Y";
const char __RAL_vi_VN_locale_am_pm_indicator[] = "SA\0CH\0";

const __CODE __RAL_locale_data_t __RAL_vi_VN_locale = 
{
  __RAL_data_utf8_comma,   // decimal_point
  __RAL_data_utf8_period,   // thousands_sep
  __RAL_vi_VN_locale_grouping,   // grouping
  __RAL_vi_VN_locale_int_currency_symbol,   // int_currency_symbol
  __RAL_vi_VN_locale_currency_symbol,   // currency_symbol
  __RAL_data_utf8_comma,   // mon_decimal_point
  __RAL_data_utf8_period,   // mon_thousands_sep
  __RAL_vi_VN_locale_mon_grouping,   // mon_grouping
  __RAL_data_empty_string,   // positive_sign
  __RAL_data_utf8_minus,   // negative_sign
  0,	// int_frac_digits
  0,	// frac_digits
  0,	// p_cs_precedes
  1,	// p_sep_by_space
  0,	// n_cs_precedes
  1,	// n_sep_by_space
  1,	// p_sign_posn
  1,	// n_sign_posn
  0,	// int_p_cs_precedes
  0,	// int_n_cs_precedes
  1,	// int_p_sep_by_space
  1,	// int_n_sep_by_space
  1,	// int_p_sign_posn
  1,	// int_n_sign_posn
  __RAL_vi_VN_locale_day_names,
  __RAL_vi_VN_locale_abbrev_day_names,
  __RAL_vi_VN_locale_month_names,
  __RAL_vi_VN_locale_abbrev_month_names,
  __RAL_vi_VN_locale_am_pm_indicator,
  __RAL_vi_VN_locale_time_fmt,
  __RAL_vi_VN_locale_date_fmt,
  __RAL_vi_VN_locale_date_time_fmt,
};

