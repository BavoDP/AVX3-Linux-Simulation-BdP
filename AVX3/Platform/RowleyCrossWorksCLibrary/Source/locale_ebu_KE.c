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

const char __RAL_ebu_KE_locale_day_names[] = 
{
  "Kiumia\0"
  "Njumatatu\0"
  "Njumaine\0"
  "Njumatano\0"
  "Aramithi\0"
  "Njumaa\0"
  "NJumamothii\0"
};

const char __RAL_ebu_KE_locale_abbrev_day_names[] = 
{
  "Kma\0"
  "Tat\0"
  "Ine\0"
  "Tan\0"
  "Arm\0"
  "Maa\0"
  "NMM\0"
};

const char __RAL_ebu_KE_locale_month_names[] = 
{
  "Mweri wa mbere\0"
  "Mweri wa ka\304\251ri\0"
  "Mweri wa kathat\305\251\0"
  "Mweri wa kana\0"
  "Mweri wa gatano\0"
  "Mweri wa gatantat\305\251\0"
  "Mweri wa m\305\251gwanja\0"
  "Mweri wa kanana\0"
  "Mweri wa kenda\0"
  "Mweri wa ik\305\251mi\0"
  "Mweri wa ik\305\251mi na \305\251mwe\0"
  "Mweri wa ik\305\251mi na Ka\304\251r\304\251\0"
};

const char __RAL_ebu_KE_locale_abbrev_month_names[] = 
{
  "Mbe\0"
  "Kai\0"
  "Kat\0"
  "Kan\0"
  "Gat\0"
  "Gan\0"
  "Mug\0"
  "Knn\0"
  "Ken\0"
  "Iku\0"
  "Imw\0"
  "Igi\0"
};

const char __RAL_ebu_KE_locale_grouping[] = "3";
const char __RAL_ebu_KE_locale_int_currency_symbol[] = "KES";
const char __RAL_ebu_KE_locale_currency_symbol[] = "Ksh";
const char __RAL_ebu_KE_locale_mon_grouping[] = "3";
const char __RAL_ebu_KE_locale_time_fmt[] = "%I:%M:%S %p";
const char __RAL_ebu_KE_locale_date_fmt[] = "%d/%m/%Y";
const char __RAL_ebu_KE_locale_date_time_fmt[] = "%e %B %Y %I:%M:%S %p %Z";
const char __RAL_ebu_KE_locale_am_pm_indicator[] = "KI\0UT\0";

const __CODE __RAL_locale_data_t __RAL_ebu_KE_locale = 
{
  __RAL_data_utf8_period,   // decimal_point
  __RAL_data_utf8_comma,   // thousands_sep
  __RAL_ebu_KE_locale_grouping,   // grouping
  __RAL_ebu_KE_locale_int_currency_symbol,   // int_currency_symbol
  __RAL_ebu_KE_locale_currency_symbol,   // currency_symbol
  __RAL_data_utf8_period,   // mon_decimal_point
  __RAL_data_utf8_comma,   // mon_thousands_sep
  __RAL_ebu_KE_locale_mon_grouping,   // mon_grouping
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
  __RAL_ebu_KE_locale_day_names,
  __RAL_ebu_KE_locale_abbrev_day_names,
  __RAL_ebu_KE_locale_month_names,
  __RAL_ebu_KE_locale_abbrev_month_names,
  __RAL_ebu_KE_locale_am_pm_indicator,
  __RAL_ebu_KE_locale_time_fmt,
  __RAL_ebu_KE_locale_date_fmt,
  __RAL_ebu_KE_locale_date_time_fmt,
};

