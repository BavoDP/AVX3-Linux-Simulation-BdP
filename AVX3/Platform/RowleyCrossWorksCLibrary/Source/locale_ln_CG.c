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

const char __RAL_ln_CG_locale_day_names[] = 
{
  "eyenga\0"
  "mok\311\224l\311\224 ya libos\303\263\0"
  "mok\311\224l\311\224 ya m\303\255bal\303\251\0"
  "mok\311\224l\311\224 ya m\303\255s\303\241to\0"
  "mok\311\224l\311\224 ya m\303\255n\303\251i\0"
  "mok\311\224l\311\224 ya m\303\255t\303\241no\0"
  "mp\311\224\314\201s\311\224\0"
};

const char __RAL_ln_CG_locale_abbrev_day_names[] = 
{
  "eye\0"
  "m1\0"
  "m2\0"
  "m3\0"
  "m4\0"
  "m5\0"
  "mps\0"
};

const char __RAL_ln_CG_locale_month_names[] = 
{
  "s\303\241nz\303\241 ya yambo\0"
  "s\303\241nz\303\241 ya m\303\255bal\303\251\0"
  "s\303\241nz\303\241 ya m\303\255s\303\241to\0"
  "s\303\241nz\303\241 ya m\303\255nei\0"
  "s\303\241nz\303\241 ya m\303\255t\303\241no\0"
  "s\303\241nz\303\241 ya mot\303\263b\303\241\0"
  "s\303\241nz\303\241 ya nsambo\0"
  "s\303\241nz\303\241 ya mwambe\0"
  "s\303\241nz\303\241 ya libwa\0"
  "s\303\241nz\303\241 ya z\303\263mi\0"
  "s\303\241nz\303\241 ya z\303\263mi na m\311\224\314\214k\311\224\314\201\0"
  "s\303\241nz\303\241 ya z\303\263mi na m\303\255bal\303\251\0"
};

const char __RAL_ln_CG_locale_abbrev_month_names[] = 
{
  "s1\0"
  "s2\0"
  "s3\0"
  "s4\0"
  "s5\0"
  "s6\0"
  "s7\0"
  "s8\0"
  "s9\0"
  "s10\0"
  "s11\0"
  "s12\0"
};

const char __RAL_ln_CG_locale_grouping[] = "3";
const char __RAL_ln_CG_locale_int_currency_symbol[] = "XAF";
const char __RAL_ln_CG_locale_currency_symbol[] = "FCFA";
const char __RAL_ln_CG_locale_mon_grouping[] = "3";
const char __RAL_ln_CG_locale_time_fmt[] = "%H:%M:%S";
const char __RAL_ln_CG_locale_date_fmt[] = "%y/%m/%d";
const char __RAL_ln_CG_locale_date_time_fmt[] = "%Y %B %e %H:%M:%S %Z";
const char __RAL_ln_CG_locale_am_pm_indicator[] = "AM\0PM\0";

const __CODE __RAL_locale_data_t __RAL_ln_CG_locale = 
{
  __RAL_data_utf8_period,   // decimal_point
  __RAL_data_utf8_comma,   // thousands_sep
  __RAL_ln_CG_locale_grouping,   // grouping
  __RAL_ln_CG_locale_int_currency_symbol,   // int_currency_symbol
  __RAL_ln_CG_locale_currency_symbol,   // currency_symbol
  __RAL_data_utf8_period,   // mon_decimal_point
  __RAL_data_utf8_comma,   // mon_thousands_sep
  __RAL_ln_CG_locale_mon_grouping,   // mon_grouping
  __RAL_data_empty_string,   // positive_sign
  __RAL_data_utf8_minus,   // negative_sign
  0,	// int_frac_digits
  0,	// frac_digits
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
  __RAL_ln_CG_locale_day_names,
  __RAL_ln_CG_locale_abbrev_day_names,
  __RAL_ln_CG_locale_month_names,
  __RAL_ln_CG_locale_abbrev_month_names,
  __RAL_ln_CG_locale_am_pm_indicator,
  __RAL_ln_CG_locale_time_fmt,
  __RAL_ln_CG_locale_date_fmt,
  __RAL_ln_CG_locale_date_time_fmt,
};

