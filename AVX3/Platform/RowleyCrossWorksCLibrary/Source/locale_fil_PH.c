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

const char __RAL_fil_PH_locale_day_names[] = 
{
  "Linggo\0"
  "Lunes\0"
  "Martes\0"
  "Miyerkules\0"
  "Huwebes\0"
  "Biyernes\0"
  "Sabado\0"
};

const char __RAL_fil_PH_locale_abbrev_day_names[] = 
{
  "Lin\0"
  "Lun\0"
  "Mar\0"
  "Mye\0"
  "Huw\0"
  "Bye\0"
  "Sab\0"
};

const char __RAL_fil_PH_locale_month_names[] = 
{
  "Enero\0"
  "Pebrero\0"
  "Marso\0"
  "Abril\0"
  "Mayo\0"
  "Hunyo\0"
  "Hulyo\0"
  "Agosto\0"
  "Setyembre\0"
  "Oktubre\0"
  "Nobyembre\0"
  "Disyembre\0"
};

const char __RAL_fil_PH_locale_abbrev_month_names[] = 
{
  "Ene\0"
  "Peb\0"
  "Mar\0"
  "Abr\0"
  "May\0"
  "Hun\0"
  "Hul\0"
  "Ago\0"
  "Set\0"
  "Okt\0"
  "Nob\0"
  "Dis\0"
};

const char __RAL_fil_PH_locale_grouping[] = "3";
const char __RAL_fil_PH_locale_int_currency_symbol[] = "PHP";
const char __RAL_fil_PH_locale_currency_symbol[] = "\342\202\261";
const char __RAL_fil_PH_locale_mon_grouping[] = "3";
const char __RAL_fil_PH_locale_time_fmt[] = "%H:%M:%S";
const char __RAL_fil_PH_locale_date_fmt[] = "%m/%e/%y";
const char __RAL_fil_PH_locale_date_time_fmt[] = "%B %e, %Y %H:%M:%S %Z";
const char __RAL_fil_PH_locale_am_pm_indicator[] = "AM\0PM\0";

const __CODE __RAL_locale_data_t __RAL_fil_PH_locale = 
{
  __RAL_data_utf8_period,   // decimal_point
  __RAL_data_utf8_comma,   // thousands_sep
  __RAL_fil_PH_locale_grouping,   // grouping
  __RAL_fil_PH_locale_int_currency_symbol,   // int_currency_symbol
  __RAL_fil_PH_locale_currency_symbol,   // currency_symbol
  __RAL_data_utf8_period,   // mon_decimal_point
  __RAL_data_utf8_comma,   // mon_thousands_sep
  __RAL_fil_PH_locale_mon_grouping,   // mon_grouping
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
  __RAL_fil_PH_locale_day_names,
  __RAL_fil_PH_locale_abbrev_day_names,
  __RAL_fil_PH_locale_month_names,
  __RAL_fil_PH_locale_abbrev_month_names,
  __RAL_fil_PH_locale_am_pm_indicator,
  __RAL_fil_PH_locale_time_fmt,
  __RAL_fil_PH_locale_date_fmt,
  __RAL_fil_PH_locale_date_time_fmt,
};

