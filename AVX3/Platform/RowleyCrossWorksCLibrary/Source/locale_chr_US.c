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

const char __RAL_chr_US_locale_day_names[] = 
{
  "\341\216\244\341\216\276\341\217\231\341\217\223\341\217\206\341\217\215\341\216\254\0"
  "\341\216\244\341\216\276\341\217\231\341\217\223\341\217\211\341\217\205\341\216\257\0"
  "\341\217\224\341\216\265\341\217\201\341\216\242\341\216\246\0"
  "\341\217\246\341\216\242\341\217\201\341\216\242\341\216\246\0"
  "\341\217\205\341\216\251\341\217\201\341\216\242\341\216\246\0"
  "\341\217\247\341\216\276\341\216\251\341\216\266\341\217\215\341\217\227\0"
  "\341\216\244\341\216\276\341\217\231\341\217\223\341\217\210\341\217\225\341\216\276\0"
};

const char __RAL_chr_US_locale_abbrev_day_names[] = 
{
  "\341\217\206\341\217\215\341\216\254\0"
  "\341\217\211\341\217\205\341\216\257\0"
  "\341\217\224\341\216\265\341\217\201\0"
  "\341\217\246\341\216\242\341\217\201\0"
  "\341\217\205\341\216\251\341\217\201\0"
  "\341\217\247\341\216\276\341\216\251\0"
  "\341\217\210\341\217\225\341\216\276\0"
};

const char __RAL_chr_US_locale_month_names[] = 
{
  "\341\216\244\341\217\203\341\216\270\341\217\224\341\217\205\0"
  "\341\216\247\341\216\246\341\216\265\0"
  "\341\216\240\341\217\205\341\217\261\0"
  "\341\216\247\341\217\254\341\217\202\0"
  "\341\216\240\341\217\202\341\217\215\341\216\254\341\217\230\0"
  "\341\217\225\341\216\255\341\216\267\341\217\261\0"
  "\341\216\253\341\217\260\341\217\211\341\217\202\0"
  "\341\216\246\341\216\266\341\217\202\0"
  "\341\217\232\341\216\265\341\217\215\341\217\227\0"
  "\341\217\232\341\217\202\341\217\205\341\217\227\0"
  "\341\217\205\341\217\223\341\217\225\341\217\206\0"
  "\341\216\244\341\217\215\341\216\251\341\217\261\0"
};

const char __RAL_chr_US_locale_abbrev_month_names[] = 
{
  "\341\216\244\341\217\203\0"
  "\341\216\247\341\216\246\0"
  "\341\216\240\341\217\205\0"
  "\341\216\247\341\217\254\0"
  "\341\216\240\341\217\202\0"
  "\341\217\225\341\216\255\0"
  "\341\216\253\341\217\260\0"
  "\341\216\246\341\216\266\0"
  "\341\217\232\341\216\265\0"
  "\341\217\232\341\217\202\0"
  "\341\217\205\341\217\223\0"
  "\341\216\244\341\217\215\0"
};

const char __RAL_chr_US_locale_grouping[] = "3";
const char __RAL_chr_US_locale_int_currency_symbol[] = "USD";
const char __RAL_chr_US_locale_currency_symbol[] = "$";
const char __RAL_chr_US_locale_mon_grouping[] = "3";
const char __RAL_chr_US_locale_time_fmt[] = "%I:%M:%S %p";
const char __RAL_chr_US_locale_date_fmt[] = "%m/%e/%y";
const char __RAL_chr_US_locale_date_time_fmt[] = "%B %e, %Y %I:%M:%S %p %Z";
const char __RAL_chr_US_locale_am_pm_indicator[] = "\341\217\214\341\216\276\341\216\264\0\341\217\222\341\216\257\341\217\261\341\216\242\341\217\227\341\217\242\0";

const __CODE __RAL_locale_data_t __RAL_chr_US_locale = 
{
  __RAL_data_utf8_period,   // decimal_point
  __RAL_data_utf8_comma,   // thousands_sep
  __RAL_chr_US_locale_grouping,   // grouping
  __RAL_chr_US_locale_int_currency_symbol,   // int_currency_symbol
  __RAL_chr_US_locale_currency_symbol,   // currency_symbol
  __RAL_data_utf8_period,   // mon_decimal_point
  __RAL_data_utf8_comma,   // mon_thousands_sep
  __RAL_chr_US_locale_mon_grouping,   // mon_grouping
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
  __RAL_chr_US_locale_day_names,
  __RAL_chr_US_locale_abbrev_day_names,
  __RAL_chr_US_locale_month_names,
  __RAL_chr_US_locale_abbrev_month_names,
  __RAL_chr_US_locale_am_pm_indicator,
  __RAL_chr_US_locale_time_fmt,
  __RAL_chr_US_locale_date_fmt,
  __RAL_chr_US_locale_date_time_fmt,
};

