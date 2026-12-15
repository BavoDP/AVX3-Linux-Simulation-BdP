/// Helper functions for debuggering code.
///
/// @file   RACSDebugger.cpp
/// @date   09/12/2015
///

// Includes

#include <cassert>
#include <cstdlib>

#define UNW_LOCAL_ONLY
#include <libunwind.h>

#include "HamRTime/Diagnostics/Debugger.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros



static void show_backtrace (void)
{
	unw_cursor_t cursor; unw_context_t uc;
	unw_word_t raw_ip, raw_sp;
	unw_word_t ip, sp;

	(void)unw_getcontext(&uc);
	unw_init_local(&cursor, &uc);
	while (unw_step(&cursor) > 0) {
		char ipbuffer[128];
		char spbuffer[128];

		unw_get_reg(&cursor, UNW_REG_IP, &ip);
		unw_get_reg(&cursor, UNW_REG_SP, &sp);
		raw_ip = ip;
		raw_sp = sp;
		unw_get_proc_name(&cursor, ipbuffer, sizeof(ipbuffer), &ip);
		unw_get_proc_name(&cursor, spbuffer, sizeof(spbuffer), &sp);
		HamJet::RTE::Diagnostics::Trace::WriteLine("ip %p = %s  + 0x%lx, sp %p =  %s + 0x%lx",
		    raw_ip, ipbuffer, (long)ip, raw_sp, spbuffer, (long)sp);
	}

}

namespace HamJet {
namespace RTE {
namespace Diagnostics 
{


    void Debugger::Break()
    {
    	show_backtrace();
        exit(1);
    }

    bool Debugger::IsAttached()
    {
        return false;
    }

} // namespace Diagnostics
} // namespace RTE
} // namespace HamJet
