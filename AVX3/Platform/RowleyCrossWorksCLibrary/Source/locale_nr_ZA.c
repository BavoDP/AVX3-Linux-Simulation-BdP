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

const char __RAL_nr_ZA_locale_day_names[] = 
{
  "uSonto\0"
  "uMvulo\0"
  "uLesibili\0"
  "Lesithathu\0"
  "uLesine\0"
  "ngoLesihlanu\0"
  "umGqibelo\0"
};

const char __RAL_nr_ZA_locale_abbrev_day_names[] = 
{
  "Son\0"
  "Mvu\0"
  "Bil\0"
  "Tha\0"
  "Ne\0"
  "Hla\0"
  "Gqi\0"
};

const char __RAL_nr_ZA_locale_month_names[] = 
{
  "Janabari\0"
  "uFeberbari\0"
  "uMatjhi\0"
  "u-Apreli\0"
  "Meyi\0"
  "Juni\0"
  "Julayi\0"
  "Arhostosi\0"
  "Septemba\0"
  "Oktoba\0"
  "Usinyikhaba\0"
  "Disemba\0"
};

const char __RAL_nr_ZA_locale_abbrev_month_names[] = 
{
  "Jan\0"
  "Feb\0"
  "Mat\0"
  "Apr\0"
  "Mey\0"
  "Jun\0"
  "Jul\0"
  "Arh\0"
  "Sep\0"
  "Okt\0"
  "Usi\0"
  "Dis\0"
};

const char __RAL_nr_ZA_locale_thousands_sep[] = "\302\240";
const char __RAL_nr_ZA_locale_grouping[] = "3";
const char __RAL_nr_ZA_locale_int_currency_symbol[] = "ZAR";
const char __RAL_nr_ZA_locale_currency_symbol[] = "R";
const char __RAL_nr_ZA_locale_mon_thousands_sep[] = "\302\240";
const char __RAL_nr_ZA_locale_mon_grouping[] = "3";
const char __RAL_nr_ZA_locale_time_fmt[] = "%H:%M:%S";
const char __RAL_nr_ZA_locale_date_fmt[] = "%Y-%m-%d";
const char __RAL_nr_ZA_locale_date_time_fmt[] = "%Y %B %e %H:%M:%S %Z";
const char __RAL_nr_ZA_locale_am_pm_indicator[] = "AM\0PM\0";

const __CODE __RAL_locale_data_t __RAL_nr_ZA_locale = 
{
  __RAL_data_utf8_comma,   // decimal_point
  __RAL_nr_ZA_locale_thousands_sep,   // thousands_sep
  __RAL_nr_ZA_locale_grouping,   // grouping
  __RAL_nr_ZA_locale_int_currency_symbol,   // int_currency_symbol
  __RAL_nr_ZA_locale_currency_symbol,   // currency_symbol
  __RAL_data_utf8_comma,   // mon_decimal_point
  __RAL_nr_ZA_locale_mon_thousands_sep,   // mon_thousands_sep
  __RAL_nr_ZA_locale_mon_grouping,   // mon_grouping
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
  __RAL_nr_ZA_locale_day_names,
  __RAL_nr_ZA_locale_abbrev_day_names,
  __RAL_nr_ZA_locale_month_names,
  __RAL_nr_ZA_locale_abbrev_month_names,
  __RAL_nr_ZA_locale_am_pm_indicator,
  __RAL_nr_ZA_locale_time_fmt,
  __RAL_nr_ZA_locale_date_fmt,
  __RAL_nr_ZA_locale_date_time_fmt,
};

