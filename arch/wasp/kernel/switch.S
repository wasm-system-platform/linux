/* SPDX-License-Identifier: GPL-2.0-or-later */
#include <generated/asm-offsets.h>

wasp_ctxt_kickoff:
        .globl wasp_ctxt_kickoff
        .functype wasp_ctxt_kickoff (i32) -> ()

        .globaltype __stack_pointer, i32
        .functype ret_from_fork (i32) -> ()

        /* Load thread->sp. */
	local.get 0
	i32.load THREAD_SP

        /* Set global stack pointer. */
	global.set __stack_pointer

        local.get 0
        call ret_from_fork

        /* TODO: do_exit(ret) */
        unreachable
        end_function