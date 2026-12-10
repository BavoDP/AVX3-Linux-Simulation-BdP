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

const char __RAL_hu_HU_locale_day_names[] = 
{
  "vas\303\241rnap\0"
  "h\303\251tf\305\221\0"
  "kedd\0"
  "szerda\0"
  "cs\303\274t\303\266rt\303\266k\0"
  "p\303\251ntek\0"
  "szombat\0"
};

const char __RAL_hu_HU_locale_abbrev_day_names[] = 
{
  "V\0"
  "H\0"
  "K\0"
  "Sze\0"
  "Cs\0"
  "P\0"
  "Szo\0"
};

const char __RAL_hu_HU_locale_month_names[] = 
{
  "janu\303\241r\0"
  "febru\303\241r\0"
  "m\303\241rcius\0"
  "\303\241prilis\0"
  "m\303\241jus\0"
  "j\303\272nius\0"
  "j\303\272lius\0"
  "augusztus\0"
  "szeptember\0"
  "okt\303\263ber\0"
  "november\0"
  "december\0"
};

const char __RAL_hu_HU_locale_abbrev_month_names[] = 
{
  "jan.\0"
  "febr.\0"
  "m\303\241rc.\0"
  "\303\241pr.\0"
  "m\303\241j.\0"
  "j\303\272n.\0"
  "j\303\272l.\0"
  "aug.\0"
  "szept.\0"
  "okt.\0"
  "nov.\0"
  "dec.\0"
};

const char __RAL_hu_HU_locale_thousands_sep[] = "\302\240";
const char __RAL_hu_HU_locale_grouping[] = "3";
const char __RAL_hu_HU_locale_int_currency_symbol[] = "HUF";
const char __RAL_hu_HU_locale_currency_symbol[] = "Ft";
const char __RAL_hu_HU_locale_mon_thousands_sep[] = "\302\240";
const char __RAL_hu_HU_locale_mon_grouping[] = "3";
const char __RAL_hu_HU_locale_time_fmt[] = "%H:%M:%S";
const char __RAL_hu_HU_locale_date_fmt[] = "%Y.%m.%d.";
const char __RAL_hu_HU_locale_date_time_fmt[] = "%Y. %B %e. %H:%M:%S %Z";
const char __RAL_hu_HU_locale_am_pm_indicator[] = "de.\0du.\0";

const __CODE __RAL_locale_data_t __RAL_hu_HU_locale = 
{
  __RAL_data_utf8_comma,   // decimal_point
  __RAL_hu_HU_locale_thousands_sep,   // thousands_sep
  __RAL_hu_HU_locale_grouping,   // grouping
  __RAL_hu_HU_locale_int_currency_symbol,   // int_currency_symbol
  __RAL_hu_HU_locale_currency_symbol,   // currency_symbol
  __RAL_data_utf8_comma,   // mon_decimal_point
  __RAL_hu_HU_locale_mon_thousands_sep,   // mon_thousands_sep
  __RAL_hu_HU_locale_mon_grouping,   // mon_grouping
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
  __RAL_hu_HU_locale_day_names,
  __RAL_hu_HU_locale_abbrev_day_names,
  __RAL_hu_HU_locale_month_names,
  __RAL_hu_HU_locale_abbrev_month_names,
  __RAL_hu_HU_locale_am_pm_indicator,
  __RAL_hu_HU_locale_time_fmt,
  __RAL_hu_HU_locale_date_fmt,
  __RAL_hu_HU_locale_date_time_fmt,
};

