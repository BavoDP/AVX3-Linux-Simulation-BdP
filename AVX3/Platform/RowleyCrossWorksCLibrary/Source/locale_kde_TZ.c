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

const char __RAL_kde_TZ_locale_day_names[] = 
{
  "Liduva lyapili\0"
  "Liduva lyatatu\0"
  "Liduva lyanchechi\0"
  "Liduva lyannyano\0"
  "Liduva lyannyano na linji\0"
  "Liduva lyannyano na mavili\0"
  "Liduva litandi\0"
};

const char __RAL_kde_TZ_locale_abbrev_day_names[] = 
{
  "Ll2\0"
  "Ll3\0"
  "Ll4\0"
  "Ll5\0"
  "Ll6\0"
  "Ll7\0"
  "Ll1\0"
};

const char __RAL_kde_TZ_locale_month_names[] = 
{
  "Mwedi Ntandi\0"
  "Mwedi wa Pili\0"
  "Mwedi wa Tatu\0"
  "Mwedi wa Nchechi\0"
  "Mwedi wa Nnyano\0"
  "Mwedi wa Nnyano na Umo\0"
  "Mwedi wa Nnyano na Mivili\0"
  "Mwedi wa Nnyano na Mitatu\0"
  "Mwedi wa Nnyano na Nchechi\0"
  "Mwedi wa Nnyano na Nnyano\0"
  "Mwedi wa Nnyano na Nnyano na U\0"
  "Mwedi wa Nnyano na Nnyano na M\0"
};

const char __RAL_kde_TZ_locale_abbrev_month_names[] = 
{
  "Jan\0"
  "Feb\0"
  "Mac\0"
  "Apr\0"
  "Mei\0"
  "Jun\0"
  "Jul\0"
  "Ago\0"
  "Sep\0"
  "Okt\0"
  "Nov\0"
  "Des\0"
};

const char __RAL_kde_TZ_locale_grouping[] = "3";
const char __RAL_kde_TZ_locale_int_currency_symbol[] = "TZS";
const char __RAL_kde_TZ_locale_currency_symbol[] = "TSh";
const char __RAL_kde_TZ_locale_mon_grouping[] = "3";
const char __RAL_kde_TZ_locale_time_fmt[] = "%I:%M:%S %p";
const char __RAL_kde_TZ_locale_date_fmt[] = "%d/%m/%Y";
const char __RAL_kde_TZ_locale_date_time_fmt[] = "%e %B %Y %I:%M:%S %p %Z";
const char __RAL_kde_TZ_locale_am_pm_indicator[] = "Muhi\0Chilo\0";

const __CODE __RAL_locale_data_t __RAL_kde_TZ_locale = 
{
  __RAL_data_utf8_period,   // decimal_point
  __RAL_data_utf8_comma,   // thousands_sep
  __RAL_kde_TZ_locale_grouping,   // grouping
  __RAL_kde_TZ_locale_int_currency_symbol,   // int_currency_symbol
  __RAL_kde_TZ_locale_currency_symbol,   // currency_symbol
  __RAL_data_utf8_period,   // mon_decimal_point
  __RAL_data_utf8_comma,   // mon_thousands_sep
  __RAL_kde_TZ_locale_mon_grouping,   // mon_grouping
  __RAL_data_empty_string,   // positive_sign
  __RAL_data_empty_string,   // negative_sign
  0,	// int_frac_digits
  0,	// frac_digits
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
  __RAL_kde_TZ_locale_day_names,
  __RAL_kde_TZ_locale_abbrev_day_names,
  __RAL_kde_TZ_locale_month_names,
  __RAL_kde_TZ_locale_abbrev_month_names,
  __RAL_kde_TZ_locale_am_pm_indicator,
  __RAL_kde_TZ_locale_time_fmt,
  __RAL_kde_TZ_locale_date_fmt,
  __RAL_kde_TZ_locale_date_time_fmt,
};

