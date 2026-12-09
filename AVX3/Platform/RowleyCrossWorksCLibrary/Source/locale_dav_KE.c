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

const char __RAL_dav_KE_locale_day_names[] = 
{
  "Ituku ja jumwa\0"
  "Kuramuka jimweri\0"
  "Kuramuka  kawi\0"
  "Kuramuka kadadu\0"
  "Kuramuka kana\0"
  "Kuramuka kasanu\0"
  "Kifula nguwo\0"
};

const char __RAL_dav_KE_locale_abbrev_day_names[] = 
{
  "Jum\0"
  "Jim\0"
  "Kaw\0"
  "Kad\0"
  "Kan\0"
  "Kas\0"
  "Ngu\0"
};

const char __RAL_dav_KE_locale_month_names[] = 
{
  "Mori ghwa imbiri\0"
  "Mori ghwa kawi\0"
  "Mori ghwa kadadu\0"
  "Mori ghwa kana\0"
  "Mori ghwa kasanu\0"
  "Mori ghwa karandadu\0"
  "Mori ghwa mfungade\0"
  "Mori ghwa wunyanya\0"
  "Mori ghwa ikenda\0"
  "Mori ghwa ikumi\0"
  "Mori ghwa ikumi na imweri\0"
  "Mori ghwa ikumi na iwi\0"
};

const char __RAL_dav_KE_locale_abbrev_month_names[] = 
{
  "Imb\0"
  "Kaw\0"
  "Kad\0"
  "Kan\0"
  "Kas\0"
  "Kar\0"
  "Mfu\0"
  "Wun\0"
  "Ike\0"
  "Iku\0"
  "Imw\0"
  "Iwi\0"
};

const char __RAL_dav_KE_locale_grouping[] = "3";
const char __RAL_dav_KE_locale_int_currency_symbol[] = "KES";
const char __RAL_dav_KE_locale_currency_symbol[] = "Ksh";
const char __RAL_dav_KE_locale_mon_grouping[] = "3";
const char __RAL_dav_KE_locale_time_fmt[] = "%I:%M:%S %p";
const char __RAL_dav_KE_locale_date_fmt[] = "%d/%m/%Y";
const char __RAL_dav_KE_locale_date_time_fmt[] = "%e %B %Y %I:%M:%S %p %Z";
const char __RAL_dav_KE_locale_am_pm_indicator[] = "Luma lwa K\0luma lwa p\0";

const __CODE __RAL_locale_data_t __RAL_dav_KE_locale = 
{
  __RAL_data_utf8_period,   // decimal_point
  __RAL_data_utf8_comma,   // thousands_sep
  __RAL_dav_KE_locale_grouping,   // grouping
  __RAL_dav_KE_locale_int_currency_symbol,   // int_currency_symbol
  __RAL_dav_KE_locale_currency_symbol,   // currency_symbol
  __RAL_data_utf8_period,   // mon_decimal_point
  __RAL_data_utf8_comma,   // mon_thousands_sep
  __RAL_dav_KE_locale_mon_grouping,   // mon_grouping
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
  __RAL_dav_KE_locale_day_names,
  __RAL_dav_KE_locale_abbrev_day_names,
  __RAL_dav_KE_locale_month_names,
  __RAL_dav_KE_locale_abbrev_month_names,
  __RAL_dav_KE_locale_am_pm_indicator,
  __RAL_dav_KE_locale_time_fmt,
  __RAL_dav_KE_locale_date_fmt,
  __RAL_dav_KE_locale_date_time_fmt,
};

