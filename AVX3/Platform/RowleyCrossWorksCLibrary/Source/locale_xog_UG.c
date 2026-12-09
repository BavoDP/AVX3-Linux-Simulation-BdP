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

const char __RAL_xog_UG_locale_day_names[] = 
{
  "Sabiiti\0"
  "Balaza\0"
  "Owokubili\0"
  "Owokusatu\0"
  "Olokuna\0"
  "Olokutaanu\0"
  "Olomukaaga\0"
};

const char __RAL_xog_UG_locale_abbrev_day_names[] = 
{
  "Sabi\0"
  "Bala\0"
  "Kubi\0"
  "Kusa\0"
  "Kuna\0"
  "Kuta\0"
  "Muka\0"
};

const char __RAL_xog_UG_locale_month_names[] = 
{
  "Janwaliyo\0"
  "Febwaliyo\0"
  "Marisi\0"
  "Apuli\0"
  "Maayi\0"
  "Juuni\0"
  "Julaayi\0"
  "Agusito\0"
  "Sebuttemba\0"
  "Okitobba\0"
  "Novemba\0"
  "Desemba\0"
};

const char __RAL_xog_UG_locale_abbrev_month_names[] = 
{
  "Jan\0"
  "Feb\0"
  "Mar\0"
  "Apu\0"
  "Maa\0"
  "Juu\0"
  "Jul\0"
  "Agu\0"
  "Seb\0"
  "Oki\0"
  "Nov\0"
  "Des\0"
};

const char __RAL_xog_UG_locale_grouping[] = "3";
const char __RAL_xog_UG_locale_int_currency_symbol[] = "UGX";
const char __RAL_xog_UG_locale_currency_symbol[] = "USh";
const char __RAL_xog_UG_locale_mon_grouping[] = "3";
const char __RAL_xog_UG_locale_time_fmt[] = "%I:%M:%S %p";
const char __RAL_xog_UG_locale_date_fmt[] = "%d/%m/%Y";
const char __RAL_xog_UG_locale_date_time_fmt[] = "%e %B %Y %I:%M:%S %p %Z";
const char __RAL_xog_UG_locale_am_pm_indicator[] = "Munkyo\0Eigulo\0";

const __CODE __RAL_locale_data_t __RAL_xog_UG_locale = 
{
  __RAL_data_utf8_period,   // decimal_point
  __RAL_data_utf8_comma,   // thousands_sep
  __RAL_xog_UG_locale_grouping,   // grouping
  __RAL_xog_UG_locale_int_currency_symbol,   // int_currency_symbol
  __RAL_xog_UG_locale_currency_symbol,   // currency_symbol
  __RAL_data_utf8_period,   // mon_decimal_point
  __RAL_data_utf8_comma,   // mon_thousands_sep
  __RAL_xog_UG_locale_mon_grouping,   // mon_grouping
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
  __RAL_xog_UG_locale_day_names,
  __RAL_xog_UG_locale_abbrev_day_names,
  __RAL_xog_UG_locale_month_names,
  __RAL_xog_UG_locale_abbrev_month_names,
  __RAL_xog_UG_locale_am_pm_indicator,
  __RAL_xog_UG_locale_time_fmt,
  __RAL_xog_UG_locale_date_fmt,
  __RAL_xog_UG_locale_date_time_fmt,
};

