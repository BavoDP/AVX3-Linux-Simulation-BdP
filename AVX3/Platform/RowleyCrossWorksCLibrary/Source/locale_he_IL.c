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

const char __RAL_he_IL_locale_day_names[] = 
{
  "\327\231\327\225\327\235 \327\250\327\220\327\251\327\225\327\237\0"
  "\327\231\327\225\327\235 \327\251\327\240\327\231\0"
  "\327\231\327\225\327\235 \327\251\327\234\327\231\327\251\327\231\0"
  "\327\231\327\225\327\235 \327\250\327\221\327\231\327\242\327\231\0"
  "\327\231\327\225\327\235 \327\227\327\236\327\231\327\251\327\231\0"
  "\327\231\327\225\327\235 \327\251\327\231\327\251\327\231\0"
  "\327\231\327\225\327\235 \327\251\327\221\327\252\0"
};

const char __RAL_he_IL_locale_abbrev_day_names[] = 
{
  "\327\231\327\225\327\235 \327\220\327\263\0"
  "\327\231\327\225\327\235 \327\221\327\263\0"
  "\327\231\327\225\327\235 \327\222\327\263\0"
  "\327\231\327\225\327\235 \327\223\327\263\0"
  "\327\231\327\225\327\235 \327\224\327\263\0"
  "\327\231\327\225\327\235 \327\225\327\263\0"
  "\327\251\327\221\327\252\0"
};

const char __RAL_he_IL_locale_month_names[] = 
{
  "\327\231\327\240\327\225\327\220\327\250\0"
  "\327\244\327\221\327\250\327\225\327\220\327\250\0"
  "\327\236\327\250\327\241\0"
  "\327\220\327\244\327\250\327\231\327\234\0"
  "\327\236\327\220\327\231\0"
  "\327\231\327\225\327\240\327\231\0"
  "\327\231\327\225\327\234\327\231\0"
  "\327\220\327\225\327\222\327\225\327\241\327\230\0"
  "\327\241\327\244\327\230\327\236\327\221\327\250\0"
  "\327\220\327\225\327\247\327\230\327\225\327\221\327\250\0"
  "\327\240\327\225\327\221\327\236\327\221\327\250\0"
  "\327\223\327\246\327\236\327\221\327\250\0"
};

const char __RAL_he_IL_locale_abbrev_month_names[] = 
{
  "\327\231\327\240\327\225\0"
  "\327\244\327\221\327\250\0"
  "\327\236\327\250\327\241\0"
  "\327\220\327\244\327\250\0"
  "\327\236\327\220\327\231\0"
  "\327\231\327\225\327\240\0"
  "\327\231\327\225\327\234\0"
  "\327\220\327\225\327\222\0"
  "\327\241\327\244\327\230\0"
  "\327\220\327\225\327\247\0"
  "\327\240\327\225\327\221\0"
  "\327\223\327\246\327\236\0"
};

const char __RAL_he_IL_locale_grouping[] = "3";
const char __RAL_he_IL_locale_int_currency_symbol[] = "ILS";
const char __RAL_he_IL_locale_currency_symbol[] = "\342\202\252";
const char __RAL_he_IL_locale_mon_grouping[] = "3";
const char __RAL_he_IL_locale_time_fmt[] = "%H:%M:%S";
const char __RAL_he_IL_locale_date_fmt[] = "%d/%m/%y";
const char __RAL_he_IL_locale_date_time_fmt[] = "%e \327\221%B %Y %H:%M:%S %Z";
const char __RAL_he_IL_locale_am_pm_indicator[] = "\327\234\327\244\327\240\327\224\327\264\327\246\0\327\220\327\227\327\224\327\264\327\246\0";

const __CODE __RAL_locale_data_t __RAL_he_IL_locale = 
{
  __RAL_data_utf8_period,   // decimal_point
  __RAL_data_utf8_comma,   // thousands_sep
  __RAL_he_IL_locale_grouping,   // grouping
  __RAL_he_IL_locale_int_currency_symbol,   // int_currency_symbol
  __RAL_he_IL_locale_currency_symbol,   // currency_symbol
  __RAL_data_utf8_period,   // mon_decimal_point
  __RAL_data_utf8_comma,   // mon_thousands_sep
  __RAL_he_IL_locale_mon_grouping,   // mon_grouping
  __RAL_data_empty_string,   // positive_sign
  __RAL_data_utf8_minus,   // negative_sign
  2,	// int_frac_digits
  2,	// frac_digits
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
  __RAL_he_IL_locale_day_names,
  __RAL_he_IL_locale_abbrev_day_names,
  __RAL_he_IL_locale_month_names,
  __RAL_he_IL_locale_abbrev_month_names,
  __RAL_he_IL_locale_am_pm_indicator,
  __RAL_he_IL_locale_time_fmt,
  __RAL_he_IL_locale_date_fmt,
  __RAL_he_IL_locale_date_time_fmt,
};

