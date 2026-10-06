// SPDX-License-Identifier: GPL-2.0-only

#include <linux/init.h>
#include <linux/kernel.h>

/*
pure_initcall(fn)      -> level 0
core_initcall(fn)      -> level 1
postcore_initcall(fn)  -> level 2
arch_initcall(fn)      -> level 3
subsys_initcall(fn)    -> level 4
fs_initcall(fn)        -> level 5
device_initcall(fn)    -> level 6
late_initcall(fn)      -> level 7
*/

#define WASP_DECL_INITCALL(fn, id) \
	extern int __wasp_initcall_##fn##id(void) __attribute__((weak))

#define WASP_DO_INITCALL(fn, id)                          \
	do {                                              \
		if (__wasp_initcall_##fn##id)             \
			ret = __wasp_initcall_##fn##id(); \
	} while (0)

/* --- Console --- */

WASP_DECL_INITCALL(con_init, con);

static int wasp_do_initcallcon(void)
{
	int ret = 0;

	WASP_DO_INITCALL(con_init, con);

	return ret;
}

initcall_entry_t __con_initcall_start[1] = { wasp_do_initcallcon };
__asm__(".global __con_initcall_end\n"
	".set __con_initcall_end, __con_initcall_start + 4\n");

/* --- Level 0 --- */

WASP_DECL_INITCALL(bpf_jit_charge_init, 0);
WASP_DECL_INITCALL(inet_frag_wq_init, 0);
WASP_DECL_INITCALL(ipc_ns_init, 0);
WASP_DECL_INITCALL(mmap_min_addr_init, 0);
WASP_DECL_INITCALL(security_initcall_pure, 0);

static int wasp_do_initcall0(void)
{
	int ret = 0;

	WASP_DO_INITCALL(bpf_jit_charge_init, 0);
	WASP_DO_INITCALL(inet_frag_wq_init, 0);
	WASP_DO_INITCALL(ipc_ns_init, 0);
	WASP_DO_INITCALL(mmap_min_addr_init, 0);
	WASP_DO_INITCALL(security_initcall_pure, 0);

	return ret;
}

/* --- Level 1 --- */

WASP_DECL_INITCALL(alloc_frozen_cpus, 1);
WASP_DECL_INITCALL(balloon_init, 1);
WASP_DECL_INITCALL(bpf_offload_init, 1);
WASP_DECL_INITCALL(cgroup_bpf_wq_init, 1);
WASP_DECL_INITCALL(cgroup_wq_init, 1);
WASP_DECL_INITCALL(cgroup1_wq_init, 1);
WASP_DECL_INITCALL(cma_init_reserved_areas, 1);
WASP_DECL_INITCALL(configfs_init, 1);
WASP_DECL_INITCALL(cpu_hotplug_pm_sync_init, 1);
WASP_DECL_INITCALL(cpu_pm_init, 1);
WASP_DECL_INITCALL(debugfs_init, 1);
WASP_DECL_INITCALL(dma_debug_init, 1);
WASP_DECL_INITCALL(dma_init_reserved_memory, 1);
WASP_DECL_INITCALL(execmem_late_init, 1);
WASP_DECL_INITCALL(filelock_init, 1);
WASP_DECL_INITCALL(fprobe_initcall, 1);
WASP_DECL_INITCALL(fsnotify_init, 1);
WASP_DECL_INITCALL(ftrace_mod_cmd_init, 1);
WASP_DECL_INITCALL(ftrace_nodyn_init, 1);
WASP_DECL_INITCALL(futex_init, 1);
WASP_DECL_INITCALL(genl_init, 1);
WASP_DECL_INITCALL(init_branch_tracer, 1);
WASP_DECL_INITCALL(init_callchain_sysctls, 1);
WASP_DECL_INITCALL(init_default_flow_dissectors, 1);
WASP_DECL_INITCALL(init_elf_binfmt, 1);
WASP_DECL_INITCALL(init_elf_fdpic_binfmt, 1);
WASP_DECL_INITCALL(init_events_core_sysctls, 1);
WASP_DECL_INITCALL(init_flat_binfmt, 1);
WASP_DECL_INITCALL(init_fprobe_trace_early, 1);
WASP_DECL_INITCALL(init_graph_trace, 1);
WASP_DECL_INITCALL(init_irqsoff_tracer, 1);
WASP_DECL_INITCALL(init_jiffies_clocksource, 1);
WASP_DECL_INITCALL(init_kprobe_trace_early, 1);
WASP_DECL_INITCALL(init_misc_binfmt, 1);
WASP_DECL_INITCALL(init_script_binfmt, 1);
WASP_DECL_INITCALL(init_trace_selftests, 1);
WASP_DECL_INITCALL(init_wakeup_tracer, 1);
WASP_DECL_INITCALL(init_wasm_binfmt, 1);
WASP_DECL_INITCALL(kasan_memhotplug_init, 1);
WASP_DECL_INITCALL(ksysfs_init, 1);
WASP_DECL_INITCALL(memory_failure_init, 1);
WASP_DECL_INITCALL(net_inuse_init, 1);
WASP_DECL_INITCALL(netlink_proto_init, 1);
WASP_DECL_INITCALL(pm_disk_init, 1);
WASP_DECL_INITCALL(pm_init, 1);
WASP_DECL_INITCALL(posixtimer_init, 1);
WASP_DECL_INITCALL(prandom_state_selftest, 1);
WASP_DECL_INITCALL(rcu_init_tasks_generic, 1);
WASP_DECL_INITCALL(rcu_set_runtime_mode, 1);
WASP_DECL_INITCALL(register_xor_blocks, 1);
WASP_DECL_INITCALL(schedutil_gov_init, 1);
WASP_DECL_INITCALL(security_initcall_core, 1);
WASP_DECL_INITCALL(sock_init, 1);
WASP_DECL_INITCALL(sock_struct_check, 1);
WASP_DECL_INITCALL(swsusp_header_init, 1);
WASP_DECL_INITCALL(trace_events_eprobe_init_early, 1);
WASP_DECL_INITCALL(trace_events_synth_init_early, 1);
WASP_DECL_INITCALL(tracefs_init, 1);
WASP_DECL_INITCALL(wq_sysfs_init, 1);

static int wasp_do_core_initcalls(void)
{
	int ret = 0;

	WASP_DO_INITCALL(sock_init, 1);
	WASP_DO_INITCALL(netlink_proto_init, 1);

	WASP_DO_INITCALL(alloc_frozen_cpus, 1);
	WASP_DO_INITCALL(balloon_init, 1);
	WASP_DO_INITCALL(bpf_offload_init, 1);
	WASP_DO_INITCALL(cgroup_bpf_wq_init, 1);
	WASP_DO_INITCALL(cgroup_wq_init, 1);
	WASP_DO_INITCALL(cgroup1_wq_init, 1);
	WASP_DO_INITCALL(cma_init_reserved_areas, 1);
	WASP_DO_INITCALL(configfs_init, 1);
	WASP_DO_INITCALL(cpu_hotplug_pm_sync_init, 1);
	WASP_DO_INITCALL(cpu_pm_init, 1);
	WASP_DO_INITCALL(debugfs_init, 1);
	WASP_DO_INITCALL(dma_debug_init, 1);
	WASP_DO_INITCALL(dma_init_reserved_memory, 1);
	WASP_DO_INITCALL(execmem_late_init, 1);
	WASP_DO_INITCALL(filelock_init, 1);
	WASP_DO_INITCALL(fprobe_initcall, 1);
	WASP_DO_INITCALL(fsnotify_init, 1);
	WASP_DO_INITCALL(ftrace_mod_cmd_init, 1);
	WASP_DO_INITCALL(ftrace_nodyn_init, 1);
	WASP_DO_INITCALL(futex_init, 1);
	WASP_DO_INITCALL(genl_init, 1);
	WASP_DO_INITCALL(init_branch_tracer, 1);
	WASP_DO_INITCALL(init_callchain_sysctls, 1);
	WASP_DO_INITCALL(init_default_flow_dissectors, 1);
	WASP_DO_INITCALL(init_elf_binfmt, 1);
	WASP_DO_INITCALL(init_elf_fdpic_binfmt, 1);
	WASP_DO_INITCALL(init_events_core_sysctls, 1);
	WASP_DO_INITCALL(init_flat_binfmt, 1);
	WASP_DO_INITCALL(init_fprobe_trace_early, 1);
	WASP_DO_INITCALL(init_graph_trace, 1);
	WASP_DO_INITCALL(init_irqsoff_tracer, 1);
	WASP_DO_INITCALL(init_jiffies_clocksource, 1);
	WASP_DO_INITCALL(init_kprobe_trace_early, 1);
	WASP_DO_INITCALL(init_misc_binfmt, 1);
	WASP_DO_INITCALL(init_script_binfmt, 1);
	WASP_DO_INITCALL(init_trace_selftests, 1);
	WASP_DO_INITCALL(init_wakeup_tracer, 1);
	WASP_DO_INITCALL(init_wasm_binfmt, 1);
	WASP_DO_INITCALL(kasan_memhotplug_init, 1);
	WASP_DO_INITCALL(ksysfs_init, 1);
	WASP_DO_INITCALL(memory_failure_init, 1);
	WASP_DO_INITCALL(net_inuse_init, 1);
	WASP_DO_INITCALL(pm_disk_init, 1);
	WASP_DO_INITCALL(pm_init, 1);
	WASP_DO_INITCALL(posixtimer_init, 1);
	WASP_DO_INITCALL(prandom_state_selftest, 1);
	WASP_DO_INITCALL(rcu_init_tasks_generic, 1);
	WASP_DO_INITCALL(rcu_set_runtime_mode, 1);
	WASP_DO_INITCALL(register_xor_blocks, 1);
	WASP_DO_INITCALL(schedutil_gov_init, 1);
	WASP_DO_INITCALL(security_initcall_core, 1);
	WASP_DO_INITCALL(sock_struct_check, 1);
	WASP_DO_INITCALL(swsusp_header_init, 1);
	WASP_DO_INITCALL(trace_events_eprobe_init_early, 1);
	WASP_DO_INITCALL(trace_events_synth_init_early, 1);
	WASP_DO_INITCALL(tracefs_init, 1);
	WASP_DO_INITCALL(wq_sysfs_init, 1);

	return ret;
}

/* --- Level 2 --- */

WASP_DECL_INITCALL(audit_init, 2);
WASP_DECL_INITCALL(bdi_class_init, 2);
WASP_DECL_INITCALL(dma_atomic_pool_init, 2);
WASP_DECL_INITCALL(em_netlink_init, 2);
WASP_DECL_INITCALL(init_overflow_sysctl, 2);
WASP_DECL_INITCALL(init_per_zone_wmark_min, 2);
WASP_DECL_INITCALL(init_uevent_helper_sysctl, 2);
WASP_DECL_INITCALL(irq_sysfs_init, 2);
WASP_DECL_INITCALL(kcsan_selftest, 2);
WASP_DECL_INITCALL(kobject_uevent_init, 2);
WASP_DECL_INITCALL(mm_sysfs_init, 2);
WASP_DECL_INITCALL(pi_init, 2);
WASP_DECL_INITCALL(qrtr_proto_init, 2);
WASP_DECL_INITCALL(ramoops_init, 2);
WASP_DECL_INITCALL(ref_tracker_debugfs_postcore_init, 2);
WASP_DECL_INITCALL(tty_class_init, 2);

static int wasp_do_postcore_initcalls(void)
{
	int ret = 0;

	WASP_DO_INITCALL(audit_init, 2);
	WASP_DO_INITCALL(bdi_class_init, 2);
	WASP_DO_INITCALL(dma_atomic_pool_init, 2);
	WASP_DO_INITCALL(em_netlink_init, 2);
	WASP_DO_INITCALL(init_overflow_sysctl, 2);
	WASP_DO_INITCALL(init_per_zone_wmark_min, 2);
	WASP_DO_INITCALL(init_uevent_helper_sysctl, 2);
	WASP_DO_INITCALL(irq_sysfs_init, 2);
	WASP_DO_INITCALL(kcsan_selftest, 2);
	WASP_DO_INITCALL(kobject_uevent_init, 2);
	WASP_DO_INITCALL(mm_sysfs_init, 2);
	WASP_DO_INITCALL(pi_init, 2);
	WASP_DO_INITCALL(qrtr_proto_init, 2);
	WASP_DO_INITCALL(ramoops_init, 2);
	WASP_DO_INITCALL(ref_tracker_debugfs_postcore_init, 2);
	WASP_DO_INITCALL(tty_class_init, 2);

	return ret;
}

/* --- Level 3 --- */

WASP_DECL_INITCALL(kcmp_cookies_init, 3);

static int wasp_do_initcall3(void)
{
	int ret = 0;

	WASP_DO_INITCALL(kcmp_cookies_init, 3);

	return ret;
}

/* --- Level 4 --- */

WASP_DECL_INITCALL(ac97_bus_init, 4);
WASP_DECL_INITCALL(alsa_seq_device_init, 4);
WASP_DECL_INITCALL(alsa_sound_init, 4);
WASP_DECL_INITCALL(atm_init, 4);
WASP_DECL_INITCALL(bio_crypt_ctx_init, 4);
WASP_DECL_INITCALL(bio_integrity_initfn, 4);
WASP_DECL_INITCALL(blake2b_mod_init, 4);
WASP_DECL_INITCALL(blake2s_mod_init, 4);
WASP_DECL_INITCALL(blk_crypto_sysfs_init, 4);
WASP_DECL_INITCALL(blk_integrity_auto_init, 4);
WASP_DECL_INITCALL(blk_ioc_init, 4);
WASP_DECL_INITCALL(blk_mq_init, 4);
WASP_DECL_INITCALL(blkcg_punt_bio_init, 4);
WASP_DECL_INITCALL(bpf_lwt_init, 4);
WASP_DECL_INITCALL(bt_init, 4);
WASP_DECL_INITCALL(btf_vmlinux_init, 4);
WASP_DECL_INITCALL(cgroup_sysfs_init, 4);
WASP_DECL_INITCALL(cgwb_init, 4);
WASP_DECL_INITCALL(chacha_mod_init, 4);
WASP_DECL_INITCALL(cipso_v4_init, 4);
WASP_DECL_INITCALL(cma_sysfs_init, 4);
WASP_DECL_INITCALL(cpu_rt_group_init, 4);
WASP_DECL_INITCALL(crash_hotplug_init, 4);
WASP_DECL_INITCALL(crash_notes_memory_init, 4);
WASP_DECL_INITCALL(crash_save_vmcoreinfo_init, 4);
WASP_DECL_INITCALL(crc_t10dif_mod_init, 4);
WASP_DECL_INITCALL(crc32_mod_init, 4);
WASP_DECL_INITCALL(crc64_mod_exit, 4);
WASP_DECL_INITCALL(create_proc_profile, 4);
WASP_DECL_INITCALL(curve25519_mod_init, 4);
WASP_DECL_INITCALL(damon_init, 4);
WASP_DECL_INITCALL(damon_pa_initcall, 4);
WASP_DECL_INITCALL(damon_sysfs_init, 4);
WASP_DECL_INITCALL(damon_va_initcall, 4);
WASP_DECL_INITCALL(default_bdi_init, 4);
WASP_DECL_INITCALL(dev_map_init, 4);
WASP_DECL_INITCALL(devlink_init, 4);
WASP_DECL_INITCALL(ethnl_init, 4);
WASP_DECL_INITCALL(fib_notifier_init, 4);
WASP_DECL_INITCALL(fib_rules_init, 4);
WASP_DECL_INITCALL(ftrace_check_for_weak_functions, 4);
WASP_DECL_INITCALL(genhd_device_init, 4);
WASP_DECL_INITCALL(hda_bus_init, 4);
WASP_DECL_INITCALL(hugepage_init, 4);
WASP_DECL_INITCALL(hugetlb_init, 4);
WASP_DECL_INITCALL(hung_task_init, 4);
WASP_DECL_INITCALL(ieee80211_init, 4);
WASP_DECL_INITCALL(ieee802154_init, 4);
WASP_DECL_INITCALL(imx_audmux_init, 4);
WASP_DECL_INITCALL(init_admin_reserve, 4);
WASP_DECL_INITCALL(init_bio, 4);
WASP_DECL_INITCALL(init_cgroup_netprio, 4);
WASP_DECL_INITCALL(init_fork_sysctl, 4);
WASP_DECL_INITCALL(init_kexec_sysctl, 4);
WASP_DECL_INITCALL(init_mm_sysctl, 4);
WASP_DECL_INITCALL(init_module_sysctl, 4);
WASP_DECL_INITCALL(init_msg_buckets, 4);
WASP_DECL_INITCALL(init_optprobes, 4);
WASP_DECL_INITCALL(init_rcu_stall_sysctl, 4);
WASP_DECL_INITCALL(init_reserve_notifier, 4);
WASP_DECL_INITCALL(init_rtmutex_sysctl, 4);
WASP_DECL_INITCALL(init_soundcore, 4);
WASP_DECL_INITCALL(init_trace_stack_sysctls, 4);
WASP_DECL_INITCALL(init_trace_sysctls, 4);
WASP_DECL_INITCALL(init_user_buckets, 4);
WASP_DECL_INITCALL(init_user_reserve, 4);
WASP_DECL_INITCALL(init_vm_util_sysctls, 4);
WASP_DECL_INITCALL(io_wq_init, 4);
WASP_DECL_INITCALL(irq_poll_setup, 4);
WASP_DECL_INITCALL(iucv_init, 4);
WASP_DECL_INITCALL(kcompactd_init, 4);
WASP_DECL_INITCALL(ksm_init, 4);
WASP_DECL_INITCALL(mctp_init, 4);
WASP_DECL_INITCALL(md5_mod_init, 4);
WASP_DECL_INITCALL(mem_cgroup_swap_init, 4);
WASP_DECL_INITCALL(memcg1_init, 4);
WASP_DECL_INITCALL(memory_tier_init, 4);
WASP_DECL_INITCALL(ncsi_init_netlink, 4);
WASP_DECL_INITCALL(neigh_init, 4);
WASP_DECL_INITCALL(net_dev_init, 4);
WASP_DECL_INITCALL(netdev_genl_init, 4);
WASP_DECL_INITCALL(netlbl_init, 4);
WASP_DECL_INITCALL(netns_bpf_init, 4);
WASP_DECL_INITCALL(nexthop_init, 4);
WASP_DECL_INITCALL(nfc_hci_init, 4);
WASP_DECL_INITCALL(nfc_init, 4);
WASP_DECL_INITCALL(numa_init_sysfs, 4);
WASP_DECL_INITCALL(oom_init, 4);
WASP_DECL_INITCALL(page_idle_init, 4);
WASP_DECL_INITCALL(page_pool_user_init, 4);
WASP_DECL_INITCALL(param_sysfs_init, 4);
WASP_DECL_INITCALL(percpu_enable_async, 4);
WASP_DECL_INITCALL(pid_namespace_sysctl_init, 4);
WASP_DECL_INITCALL(pktsched_init, 4);
WASP_DECL_INITCALL(pm_sysrq_init, 4);
WASP_DECL_INITCALL(poly1305_mod_init, 4);
WASP_DECL_INITCALL(proto_init, 4);
WASP_DECL_INITCALL(psp_init, 4);
WASP_DECL_INITCALL(raid6_select_algo, 4);
WASP_DECL_INITCALL(rfkill_init, 4);
WASP_DECL_INITCALL(rtnl_net_debug_init, 4);
WASP_DECL_INITCALL(security_initcall_subsys, 4);
WASP_DECL_INITCALL(send_signal_irq_work_init, 4);
WASP_DECL_INITCALL(sg_pool_init, 4);
WASP_DECL_INITCALL(sha1_mod_init, 4);
WASP_DECL_INITCALL(sha3_mod_init, 4);
WASP_DECL_INITCALL(sha256_mod_init, 4);
WASP_DECL_INITCALL(sha512_mod_init, 4);
WASP_DECL_INITCALL(shaper_init, 4);
WASP_DECL_INITCALL(soundbus_init, 4);
WASP_DECL_INITCALL(subsys_initcall, 4);
WASP_DECL_INITCALL(swap_init, 4);
WASP_DECL_INITCALL(swapfile_init, 4);
WASP_DECL_INITCALL(sys_info_sysctl_init, 4);
WASP_DECL_INITCALL(tc_action_init, 4);
WASP_DECL_INITCALL(tc_filter_init, 4);
WASP_DECL_INITCALL(trace_eval_init, 4);
WASP_DECL_INITCALL(uid_cache_init, 4);
WASP_DECL_INITCALL(user_namespace_sysctl_init, 4);
WASP_DECL_INITCALL(user_namespaces_init, 4);
WASP_DECL_INITCALL(vsprintf_init_hashval, 4);
WASP_DECL_INITCALL(wasp_bus_init, 4);
WASP_DECL_INITCALL(wireless_nlevent_init, 4);
WASP_DECL_INITCALL(wpan_phy_class_init, 4);

static int wasp_do_initcall4(void)
{
	int ret = 0;

	WASP_DO_INITCALL(ac97_bus_init, 4);
	WASP_DO_INITCALL(alsa_seq_device_init, 4);
	WASP_DO_INITCALL(alsa_sound_init, 4);
	WASP_DO_INITCALL(atm_init, 4);
	WASP_DO_INITCALL(bio_crypt_ctx_init, 4);
	WASP_DO_INITCALL(bio_integrity_initfn, 4);
	WASP_DO_INITCALL(blake2b_mod_init, 4);
	WASP_DO_INITCALL(blake2s_mod_init, 4);
	WASP_DO_INITCALL(blk_crypto_sysfs_init, 4);
	WASP_DO_INITCALL(blk_integrity_auto_init, 4);
	WASP_DO_INITCALL(blk_ioc_init, 4);
	WASP_DO_INITCALL(blk_mq_init, 4);
	WASP_DO_INITCALL(blkcg_punt_bio_init, 4);
	WASP_DO_INITCALL(bpf_lwt_init, 4);
	WASP_DO_INITCALL(bt_init, 4);
	WASP_DO_INITCALL(btf_vmlinux_init, 4);
	WASP_DO_INITCALL(cgroup_sysfs_init, 4);
	WASP_DO_INITCALL(cgwb_init, 4);
	WASP_DO_INITCALL(chacha_mod_init, 4);
	WASP_DO_INITCALL(cipso_v4_init, 4);
	WASP_DO_INITCALL(cma_sysfs_init, 4);
	WASP_DO_INITCALL(cpu_rt_group_init, 4);
	WASP_DO_INITCALL(crash_hotplug_init, 4);
	WASP_DO_INITCALL(crash_notes_memory_init, 4);
	WASP_DO_INITCALL(crash_save_vmcoreinfo_init, 4);
	WASP_DO_INITCALL(crc_t10dif_mod_init, 4);
	WASP_DO_INITCALL(crc32_mod_init, 4);
	WASP_DO_INITCALL(crc64_mod_exit, 4);
	WASP_DO_INITCALL(create_proc_profile, 4);
	WASP_DO_INITCALL(curve25519_mod_init, 4);
	WASP_DO_INITCALL(damon_init, 4);
	WASP_DO_INITCALL(damon_pa_initcall, 4);
	WASP_DO_INITCALL(damon_sysfs_init, 4);
	WASP_DO_INITCALL(damon_va_initcall, 4);
	WASP_DO_INITCALL(default_bdi_init, 4);
	WASP_DO_INITCALL(dev_map_init, 4);
	WASP_DO_INITCALL(devlink_init, 4);
	WASP_DO_INITCALL(ethnl_init, 4);
	WASP_DO_INITCALL(fib_notifier_init, 4);
	WASP_DO_INITCALL(fib_rules_init, 4);
	WASP_DO_INITCALL(ftrace_check_for_weak_functions, 4);
	WASP_DO_INITCALL(genhd_device_init, 4);
	WASP_DO_INITCALL(hda_bus_init, 4);
	WASP_DO_INITCALL(hugepage_init, 4);
	WASP_DO_INITCALL(hugetlb_init, 4);
	WASP_DO_INITCALL(hung_task_init, 4);
	WASP_DO_INITCALL(ieee80211_init, 4);
	WASP_DO_INITCALL(ieee802154_init, 4);
	WASP_DO_INITCALL(imx_audmux_init, 4);
	WASP_DO_INITCALL(init_admin_reserve, 4);
	WASP_DO_INITCALL(init_bio, 4);
	WASP_DO_INITCALL(init_cgroup_netprio, 4);
	WASP_DO_INITCALL(init_fork_sysctl, 4);
	WASP_DO_INITCALL(init_kexec_sysctl, 4);
	WASP_DO_INITCALL(init_mm_sysctl, 4);
	WASP_DO_INITCALL(init_module_sysctl, 4);
	WASP_DO_INITCALL(init_msg_buckets, 4);
	WASP_DO_INITCALL(init_optprobes, 4);
	WASP_DO_INITCALL(init_rcu_stall_sysctl, 4);
	WASP_DO_INITCALL(init_reserve_notifier, 4);
	WASP_DO_INITCALL(init_rtmutex_sysctl, 4);
	WASP_DO_INITCALL(init_soundcore, 4);
	WASP_DO_INITCALL(init_trace_stack_sysctls, 4);
	WASP_DO_INITCALL(init_trace_sysctls, 4);
	WASP_DO_INITCALL(init_user_buckets, 4);
	WASP_DO_INITCALL(init_user_reserve, 4);
	WASP_DO_INITCALL(init_vm_util_sysctls, 4);
	WASP_DO_INITCALL(io_wq_init, 4);
	WASP_DO_INITCALL(irq_poll_setup, 4);
	WASP_DO_INITCALL(iucv_init, 4);
	WASP_DO_INITCALL(kcompactd_init, 4);
	WASP_DO_INITCALL(ksm_init, 4);
	WASP_DO_INITCALL(mctp_init, 4);
	WASP_DO_INITCALL(md5_mod_init, 4);
	WASP_DO_INITCALL(mem_cgroup_swap_init, 4);
	WASP_DO_INITCALL(memcg1_init, 4);
	WASP_DO_INITCALL(memory_tier_init, 4);
	WASP_DO_INITCALL(ncsi_init_netlink, 4);
	WASP_DO_INITCALL(neigh_init, 4);
	WASP_DO_INITCALL(net_dev_init, 4);
	WASP_DO_INITCALL(netdev_genl_init, 4);
	WASP_DO_INITCALL(netlbl_init, 4);
	WASP_DO_INITCALL(netns_bpf_init, 4);
	WASP_DO_INITCALL(nexthop_init, 4);
	WASP_DO_INITCALL(nfc_hci_init, 4);
	WASP_DO_INITCALL(nfc_init, 4);
	WASP_DO_INITCALL(numa_init_sysfs, 4);
	WASP_DO_INITCALL(oom_init, 4);
	WASP_DO_INITCALL(page_idle_init, 4);
	WASP_DO_INITCALL(page_pool_user_init, 4);
	WASP_DO_INITCALL(param_sysfs_init, 4);
	WASP_DO_INITCALL(percpu_enable_async, 4);
	WASP_DO_INITCALL(pid_namespace_sysctl_init, 4);
	WASP_DO_INITCALL(pktsched_init, 4);
	WASP_DO_INITCALL(pm_sysrq_init, 4);
	WASP_DO_INITCALL(poly1305_mod_init, 4);
	WASP_DO_INITCALL(proto_init, 4);
	WASP_DO_INITCALL(psp_init, 4);
	WASP_DO_INITCALL(raid6_select_algo, 4);
	WASP_DO_INITCALL(rfkill_init, 4);
	WASP_DO_INITCALL(rtnl_net_debug_init, 4);
	WASP_DO_INITCALL(security_initcall_subsys, 4);
	WASP_DO_INITCALL(send_signal_irq_work_init, 4);
	WASP_DO_INITCALL(sg_pool_init, 4);
	WASP_DO_INITCALL(sha1_mod_init, 4);
	WASP_DO_INITCALL(sha3_mod_init, 4);
	WASP_DO_INITCALL(sha256_mod_init, 4);
	WASP_DO_INITCALL(sha512_mod_init, 4);
	WASP_DO_INITCALL(shaper_init, 4);
	WASP_DO_INITCALL(soundbus_init, 4);
	WASP_DO_INITCALL(subsys_initcall, 4);
	WASP_DO_INITCALL(swap_init, 4);
	WASP_DO_INITCALL(swapfile_init, 4);
	WASP_DO_INITCALL(sys_info_sysctl_init, 4);
	WASP_DO_INITCALL(tc_action_init, 4);
	WASP_DO_INITCALL(tc_filter_init, 4);
	WASP_DO_INITCALL(trace_eval_init, 4);
	WASP_DO_INITCALL(uid_cache_init, 4);
	WASP_DO_INITCALL(user_namespace_sysctl_init, 4);
	WASP_DO_INITCALL(user_namespaces_init, 4);
	WASP_DO_INITCALL(vsprintf_init_hashval, 4);
	WASP_DO_INITCALL(wasp_bus_init, 4);
	WASP_DO_INITCALL(wireless_nlevent_init, 4);
	WASP_DO_INITCALL(wpan_phy_class_init, 4);

	return ret;
}

/* --- Level 5 --- */

WASP_DECL_INITCALL(af_unix_init, 5);
WASP_DECL_INITCALL(all_annotated_branch_stats, 5);
WASP_DECL_INITCALL(anon_inode_init, 5);
WASP_DECL_INITCALL(backing_aio_init, 5);
WASP_DECL_INITCALL(bpf_event_init, 5);
WASP_DECL_INITCALL(bpf_init, 5);
WASP_DECL_INITCALL(btf_module_init, 5);
WASP_DECL_INITCALL(cachefiles_init, 5);
WASP_DECL_INITCALL(cfg80211_init, 5);
WASP_DECL_INITCALL(cgroup_writeback_init, 5);
WASP_DECL_INITCALL(chr_dev_init, 5);
WASP_DECL_INITCALL(clocksource_done_booting, 5);
WASP_DECL_INITCALL(create_recursed_functions, 5);
WASP_DECL_INITCALL(dquot_init, 5);
WASP_DECL_INITCALL(dynamic_debug_init_control, 5);
WASP_DECL_INITCALL(em_debug_init, 5);
WASP_DECL_INITCALL(eth_offload_init, 5);
WASP_DECL_INITCALL(eventpoll_init, 5);
WASP_DECL_INITCALL(inet_init, 5);
WASP_DECL_INITCALL(init_annotated_branch_stats, 5);
WASP_DECL_INITCALL(init_dax_wait_table, 5);
WASP_DECL_INITCALL(init_dynamic_event, 5);
WASP_DECL_INITCALL(init_fs_coredump_sysctls, 5);
WASP_DECL_INITCALL(init_fs_dcache_sysctls, 5);
WASP_DECL_INITCALL(init_fs_exec_sysctls, 5);
WASP_DECL_INITCALL(init_fs_namei_sysctls, 5);
WASP_DECL_INITCALL(init_fs_namespace_sysctls, 5);
WASP_DECL_INITCALL(init_fs_stat_sysctls, 5);
WASP_DECL_INITCALL(init_graph_tracefs, 5);
WASP_DECL_INITCALL(init_hugetlbfs_fs, 5);
WASP_DECL_INITCALL(init_kprobe_trace, 5);
WASP_DECL_INITCALL(init_lockevent_counts, 5);
WASP_DECL_INITCALL(init_pipe_fs, 5);
WASP_DECL_INITCALL(init_ramfs_fs, 5);
WASP_DECL_INITCALL(init_sunrpc, 5);
WASP_DECL_INITCALL(init_trace_printk_function_export, 5);
WASP_DECL_INITCALL(init_uprobe_trace, 5);
WASP_DECL_INITCALL(init_vm_drop_caches_sysctls, 5);
WASP_DECL_INITCALL(inotify_user_setup, 5);
WASP_DECL_INITCALL(iomap_ioend_init, 5);
WASP_DECL_INITCALL(iomem_init_inode, 5);
WASP_DECL_INITCALL(ipv4_offload_init, 5);
WASP_DECL_INITCALL(ipv6_offload_init, 5);
WASP_DECL_INITCALL(kho_init, 5);
WASP_DECL_INITCALL(netfs_init, 5);
WASP_DECL_INITCALL(proc_boot_config_init, 5);
WASP_DECL_INITCALL(proc_cmdline_init, 5);
WASP_DECL_INITCALL(proc_consoles_init, 5);
WASP_DECL_INITCALL(proc_cpuinfo_init, 5);
WASP_DECL_INITCALL(proc_devices_init, 5);
WASP_DECL_INITCALL(proc_interrupts_init, 5);
WASP_DECL_INITCALL(proc_kcore_init, 5);
WASP_DECL_INITCALL(proc_kmsg_init, 5);
WASP_DECL_INITCALL(proc_loadavg_init, 5);
WASP_DECL_INITCALL(proc_locks_init, 5);
WASP_DECL_INITCALL(proc_meminfo_init, 5);
WASP_DECL_INITCALL(proc_nommu_init, 5);
WASP_DECL_INITCALL(proc_page_init, 5);
WASP_DECL_INITCALL(proc_softirqs_init, 5);
WASP_DECL_INITCALL(proc_stat_init, 5);
WASP_DECL_INITCALL(proc_uptime_init, 5);
WASP_DECL_INITCALL(proc_version_init, 5);
WASP_DECL_INITCALL(quota_init, 5);
WASP_DECL_INITCALL(secretmem_init, 5);
WASP_DECL_INITCALL(security_initcall_fs, 5);
WASP_DECL_INITCALL(sysctl_core_init, 5);
WASP_DECL_INITCALL(trace_events_synth_init, 5);
WASP_DECL_INITCALL(trace_events_user_init, 5);
WASP_DECL_INITCALL(tracer_init_tracefs, 5);
WASP_DECL_INITCALL(vlan_offload_init, 5);
WASP_DECL_INITCALL(vmcore_init, 5);
WASP_DECL_INITCALL(xsk_init, 5);

static int wasp_do_initcall5(void)
{
	int ret = 0;

	WASP_DO_INITCALL(af_unix_init, 5);
	WASP_DO_INITCALL(all_annotated_branch_stats, 5);
	WASP_DO_INITCALL(anon_inode_init, 5);
	WASP_DO_INITCALL(backing_aio_init, 5);
	WASP_DO_INITCALL(bpf_event_init, 5);
	WASP_DO_INITCALL(bpf_init, 5);
	WASP_DO_INITCALL(btf_module_init, 5);
	WASP_DO_INITCALL(cachefiles_init, 5);
	WASP_DO_INITCALL(cfg80211_init, 5);
	WASP_DO_INITCALL(cgroup_writeback_init, 5);
	WASP_DO_INITCALL(chr_dev_init, 5);
	WASP_DO_INITCALL(clocksource_done_booting, 5);
	WASP_DO_INITCALL(create_recursed_functions, 5);
	WASP_DO_INITCALL(dquot_init, 5);
	WASP_DO_INITCALL(dynamic_debug_init_control, 5);
	WASP_DO_INITCALL(em_debug_init, 5);
	WASP_DO_INITCALL(eth_offload_init, 5);
	WASP_DO_INITCALL(eventpoll_init, 5);
	WASP_DO_INITCALL(inet_init, 5);
	WASP_DO_INITCALL(init_annotated_branch_stats, 5);
	WASP_DO_INITCALL(init_dax_wait_table, 5);
	WASP_DO_INITCALL(init_dynamic_event, 5);
	WASP_DO_INITCALL(init_fs_coredump_sysctls, 5);
	WASP_DO_INITCALL(init_fs_dcache_sysctls, 5);
	WASP_DO_INITCALL(init_fs_exec_sysctls, 5);
	WASP_DO_INITCALL(init_fs_namei_sysctls, 5);
	WASP_DO_INITCALL(init_fs_namespace_sysctls, 5);
	WASP_DO_INITCALL(init_fs_stat_sysctls, 5);
	WASP_DO_INITCALL(init_graph_tracefs, 5);
	WASP_DO_INITCALL(init_hugetlbfs_fs, 5);
	WASP_DO_INITCALL(init_kprobe_trace, 5);
	WASP_DO_INITCALL(init_lockevent_counts, 5);
	WASP_DO_INITCALL(init_pipe_fs, 5);
	WASP_DO_INITCALL(init_ramfs_fs, 5);
	WASP_DO_INITCALL(init_sunrpc, 5);
	WASP_DO_INITCALL(init_trace_printk_function_export, 5);
	WASP_DO_INITCALL(init_uprobe_trace, 5);
	WASP_DO_INITCALL(init_vm_drop_caches_sysctls, 5);
	WASP_DO_INITCALL(inotify_user_setup, 5);
	WASP_DO_INITCALL(iomap_ioend_init, 5);
	WASP_DO_INITCALL(iomem_init_inode, 5);
	WASP_DO_INITCALL(ipv4_offload_init, 5);
	WASP_DO_INITCALL(ipv6_offload_init, 5);
	WASP_DO_INITCALL(kho_init, 5);
	WASP_DO_INITCALL(netfs_init, 5);
	WASP_DO_INITCALL(proc_boot_config_init, 5);
	WASP_DO_INITCALL(proc_cmdline_init, 5);
	WASP_DO_INITCALL(proc_consoles_init, 5);
	WASP_DO_INITCALL(proc_cpuinfo_init, 5);
	WASP_DO_INITCALL(proc_devices_init, 5);
	WASP_DO_INITCALL(proc_interrupts_init, 5);
	WASP_DO_INITCALL(proc_kcore_init, 5);
	WASP_DO_INITCALL(proc_kmsg_init, 5);
	WASP_DO_INITCALL(proc_loadavg_init, 5);
	WASP_DO_INITCALL(proc_locks_init, 5);
	WASP_DO_INITCALL(proc_meminfo_init, 5);
	WASP_DO_INITCALL(proc_nommu_init, 5);
	WASP_DO_INITCALL(proc_page_init, 5);
	WASP_DO_INITCALL(proc_softirqs_init, 5);
	WASP_DO_INITCALL(proc_stat_init, 5);
	WASP_DO_INITCALL(proc_uptime_init, 5);
	WASP_DO_INITCALL(proc_version_init, 5);
	WASP_DO_INITCALL(quota_init, 5);
	WASP_DO_INITCALL(secretmem_init, 5);
	WASP_DO_INITCALL(security_initcall_fs, 5);
	WASP_DO_INITCALL(sysctl_core_init, 5);
	WASP_DO_INITCALL(trace_events_synth_init, 5);
	WASP_DO_INITCALL(trace_events_user_init, 5);
	WASP_DO_INITCALL(tracer_init_tracefs, 5);
	WASP_DO_INITCALL(vlan_offload_init, 5);
	WASP_DO_INITCALL(vmcore_init, 5);
	WASP_DO_INITCALL(xsk_init, 5);

	return ret;
}

/* --- Level rootfs --- */

WASP_DECL_INITCALL(default_rootfs, rootfs);
WASP_DECL_INITCALL(populate_rootfs, rootfs);

static int wasp_do_rootfs_initcalls(void)
{
	int ret = 0;

	WASP_DO_INITCALL(default_rootfs, rootfs);
	WASP_DO_INITCALL(populate_rootfs, rootfs);

	return ret;
}

/* --- Level 6 --- */

WASP_DECL_INITCALL(alarmtimer_init, 6);
WASP_DECL_INITCALL(audit_fsnotify_init, 6);
WASP_DECL_INITCALL(audit_watch_init, 6);
WASP_DECL_INITCALL(blackhole_init, 6);
WASP_DECL_INITCALL(blacklist_init, 6);
WASP_DECL_INITCALL(bsg_init, 6);
WASP_DECL_INITCALL(clockevents_init_sysfs, 6);
WASP_DECL_INITCALL(cpuhp_sysfs_init, 6);
WASP_DECL_INITCALL(dcbnl_init, 6);
WASP_DECL_INITCALL(fanotify_user_setup, 6);
WASP_DECL_INITCALL(gcov_fs_init, 6);
WASP_DECL_INITCALL(gcov_init, 6);
WASP_DECL_INITCALL(gre_offload_init, 6);
WASP_DECL_INITCALL(ima_mok_init, 6);
WASP_DECL_INITCALL(init_blk_tracer, 6);
WASP_DECL_INITCALL(init_clocksource_sysfs, 6);
WASP_DECL_INITCALL(init_lstats_procfs, 6);
WASP_DECL_INITCALL(init_mmio_trace, 6);
WASP_DECL_INITCALL(init_mqueue_fs, 6);
WASP_DECL_INITCALL(ipc_init, 6);
WASP_DECL_INITCALL(ipc_sysctl_init, 6);
WASP_DECL_INITCALL(irq_gc_init_ops, 6);
WASP_DECL_INITCALL(irq_pm_init_ops, 6);
WASP_DECL_INITCALL(kallsyms_init, 6);
WASP_DECL_INITCALL(kcov_init, 6);
WASP_DECL_INITCALL(machine_keyring_init, 6);
WASP_DECL_INITCALL(perf_event_sysfs_init, 6);
WASP_DECL_INITCALL(platform_keyring_init, 6);
WASP_DECL_INITCALL(ptdump_debugfs_init, 6);
WASP_DECL_INITCALL(register_warn_debugfs, 6);
WASP_DECL_INITCALL(sched_clock_syscore_init, 6);
WASP_DECL_INITCALL(seccomp_sysctl_init, 6);
WASP_DECL_INITCALL(security_initcall_device, 6);
WASP_DECL_INITCALL(snapshot_device_init, 6);
WASP_DECL_INITCALL(sock_diag_init, 6);
WASP_DECL_INITCALL(stack_trace_init, 6);
WASP_DECL_INITCALL(strp_dev_init, 6);
WASP_DECL_INITCALL(system_trusted_keyring_init, 6);
WASP_DECL_INITCALL(timekeeping_init_ops, 6);
WASP_DECL_INITCALL(timer_sysctl_init, 6);
WASP_DECL_INITCALL(utsname_sysctl_init, 6);
WASP_DECL_INITCALL(wasp_disk_init, 6);
WASP_DECL_INITCALL(wasp_terminal_tty_init, 6);
WASP_DECL_INITCALL(wasp_timer_init, 6);

WASP_DECL_INITCALL(ext4_init_fs, 6);
WASP_DECL_INITCALL(journal_init, 6);
WASP_DECL_INITCALL(init_devpts_fs, 6);

static int wasp_do_device_initcalls(void)
{
	int ret = 0;

	WASP_DO_INITCALL(alarmtimer_init, 6);
	WASP_DO_INITCALL(audit_fsnotify_init, 6);
	WASP_DO_INITCALL(audit_watch_init, 6);
	WASP_DO_INITCALL(blackhole_init, 6);
	WASP_DO_INITCALL(blacklist_init, 6);
	WASP_DO_INITCALL(bsg_init, 6);
	WASP_DO_INITCALL(clockevents_init_sysfs, 6);
	WASP_DO_INITCALL(cpuhp_sysfs_init, 6);
	WASP_DO_INITCALL(dcbnl_init, 6);
	WASP_DO_INITCALL(fanotify_user_setup, 6);
	WASP_DO_INITCALL(gcov_fs_init, 6);
	WASP_DO_INITCALL(gcov_init, 6);
	WASP_DO_INITCALL(gre_offload_init, 6);
	WASP_DO_INITCALL(ima_mok_init, 6);
	WASP_DO_INITCALL(init_blk_tracer, 6);
	WASP_DO_INITCALL(init_clocksource_sysfs, 6);
	WASP_DO_INITCALL(init_lstats_procfs, 6);
	WASP_DO_INITCALL(init_mmio_trace, 6);
	WASP_DO_INITCALL(init_mqueue_fs, 6);
	WASP_DO_INITCALL(ipc_init, 6);
	WASP_DO_INITCALL(ipc_sysctl_init, 6);
	WASP_DO_INITCALL(irq_gc_init_ops, 6);
	WASP_DO_INITCALL(irq_pm_init_ops, 6);
	WASP_DO_INITCALL(kallsyms_init, 6);
	WASP_DO_INITCALL(kcov_init, 6);
	WASP_DO_INITCALL(machine_keyring_init, 6);
	WASP_DO_INITCALL(perf_event_sysfs_init, 6);
	WASP_DO_INITCALL(platform_keyring_init, 6);
	WASP_DO_INITCALL(ptdump_debugfs_init, 6);
	WASP_DO_INITCALL(register_warn_debugfs, 6);
	WASP_DO_INITCALL(sched_clock_syscore_init, 6);
	WASP_DO_INITCALL(seccomp_sysctl_init, 6);
	WASP_DO_INITCALL(security_initcall_device, 6);
	WASP_DO_INITCALL(snapshot_device_init, 6);
	WASP_DO_INITCALL(sock_diag_init, 6);
	WASP_DO_INITCALL(stack_trace_init, 6);
	WASP_DO_INITCALL(strp_dev_init, 6);
	WASP_DO_INITCALL(system_trusted_keyring_init, 6);
	WASP_DO_INITCALL(timekeeping_init_ops, 6);
	WASP_DO_INITCALL(timer_sysctl_init, 6);
	WASP_DO_INITCALL(utsname_sysctl_init, 6);
	WASP_DO_INITCALL(wasp_disk_init, 6);
	WASP_DO_INITCALL(wasp_terminal_tty_init, 6);
	WASP_DO_INITCALL(wasp_timer_init, 6);

	WASP_DO_INITCALL(ext4_init_fs, 6);
	WASP_DO_INITCALL(journal_init, 6);
	WASP_DO_INITCALL(init_devpts_fs, 6);

	return ret;
}

WASP_DECL_INITCALL(afs_init, 7);
WASP_DECL_INITCALL(big_key_init, 7);
WASP_DECL_INITCALL(blk_timeout_init, 7);
WASP_DECL_INITCALL(bpf_cgroup_iter_init, 7);
WASP_DECL_INITCALL(bpf_dummy_struct_ops_init, 7);
WASP_DECL_INITCALL(bpf_fs_kfuncs_init, 7);
WASP_DECL_INITCALL(bpf_global_ma_init, 7);
WASP_DECL_INITCALL(bpf_kfunc_init, 7);
WASP_DECL_INITCALL(bpf_kmem_cache_iter_init, 7);
WASP_DECL_INITCALL(bpf_kprobe_multi_kfuncs_init, 7);
WASP_DECL_INITCALL(bpf_ksym_iter_register, 7);
WASP_DECL_INITCALL(bpf_link_iter_init, 7);
WASP_DECL_INITCALL(bpf_map_iter_init, 7);
WASP_DECL_INITCALL(bpf_mptcp_kfunc_init, 7);
WASP_DECL_INITCALL(bpf_prog_iter_init, 7);
WASP_DECL_INITCALL(bpf_prog_test_run_init, 7);
WASP_DECL_INITCALL(bpf_qdisc_kfunc_init, 7);
WASP_DECL_INITCALL(bpf_rstat_kfunc_init, 7);
WASP_DECL_INITCALL(bpf_sk_storage_map_iter_init, 7);
WASP_DECL_INITCALL(bpf_sockmap_iter_init, 7);
WASP_DECL_INITCALL(bpf_syscall_sysctl_init, 7);
WASP_DECL_INITCALL(bpf_tcp_ca_kfunc_init, 7);
WASP_DECL_INITCALL(bt_selftest_init, 7);
WASP_DECL_INITCALL(check_early_ioremap_leak, 7);
WASP_DECL_INITCALL(closure_debug_init, 7);
WASP_DECL_INITCALL(cma_debugfs_init, 7);
WASP_DECL_INITCALL(cpu_latency_qos_init, 7);
WASP_DECL_INITCALL(cpumask_kfunc_init, 7);
WASP_DECL_INITCALL(crypto_algapi_init, 7);
WASP_DECL_INITCALL(crypto_hkdf_module_init, 7);
WASP_DECL_INITCALL(crypto_kfunc_init, 7);
WASP_DECL_INITCALL(debug_vm_pgtable, 7);
WASP_DECL_INITCALL(debugfs_kprobe_init, 7);
WASP_DECL_INITCALL(depot_debugfs_init, 7);
WASP_DECL_INITCALL(dmabuf_iter_init, 7);
WASP_DECL_INITCALL(event_trace_self_tests_init, 7);
WASP_DECL_INITCALL(fail_futex_debugfs, 7);
WASP_DECL_INITCALL(fail_io_timeout_debugfs, 7);
WASP_DECL_INITCALL(fail_make_request_debugfs, 7);
WASP_DECL_INITCALL(fail_page_alloc_debugfs, 7);
WASP_DECL_INITCALL(fail_skb_realloc_debugfs, 7);
WASP_DECL_INITCALL(fail_usercopy_debugfs, 7);
WASP_DECL_INITCALL(failslab_debugfs_init, 7);
WASP_DECL_INITCALL(fault_around_debugfs, 7);
WASP_DECL_INITCALL(fei_debugfs_init, 7);
WASP_DECL_INITCALL(fips_signature_selftest_init, 7);
WASP_DECL_INITCALL(fscrypt_init, 7);
WASP_DECL_INITCALL(fsverity_init, 7);
WASP_DECL_INITCALL(ftrace_sysctl_init, 7);
WASP_DECL_INITCALL(ftrace_test_event_filter, 7);
WASP_DECL_INITCALL(gup_test_init, 7);
WASP_DECL_INITCALL(hugetlb_vmemmap_init, 7);
WASP_DECL_INITCALL(inet_blackhole_dev_init, 7);
WASP_DECL_INITCALL(init_btrfs_fs, 7);
WASP_DECL_INITCALL(init_encrypted, 7);
WASP_DECL_INITCALL(init_error_injection, 7);
WASP_DECL_INITCALL(init_hwlat_tracer, 7);
WASP_DECL_INITCALL(init_lru_gen, 7);
WASP_DECL_INITCALL(init_net_debugfs, 7);
WASP_DECL_INITCALL(init_osnoise_tracer, 7);
WASP_DECL_INITCALL(init_percpu_stats_debugfs, 7);
WASP_DECL_INITCALL(init_root_keyring, 7);
WASP_DECL_INITCALL(init_srcu_module_notifier, 7);
WASP_DECL_INITCALL(init_subsystem, 7);
WASP_DECL_INITCALL(init_subsystem, 7);
WASP_DECL_INITCALL(init_trampolines, 7);
WASP_DECL_INITCALL(init_trusted, 7);
WASP_DECL_INITCALL(ip_auto_config, 7);
WASP_DECL_INITCALL(kallsyms_test_init, 7);
WASP_DECL_INITCALL(kasan_cpu_quarantine_init, 7);
WASP_DECL_INITCALL(kcsan_debugfs_init, 7);
WASP_DECL_INITCALL(kdb_ftrace_register, 7);
WASP_DECL_INITCALL(kernel_acct_sysctls_init, 7);
WASP_DECL_INITCALL(kernel_delayacct_sysctls_init, 7);
WASP_DECL_INITCALL(kernel_do_mounts_initrd_sysctls_init, 7);
WASP_DECL_INITCALL(kernel_exit_sysctls_init, 7);
WASP_DECL_INITCALL(kernel_exit_sysfs_init, 7);
WASP_DECL_INITCALL(kernel_hardlockup_sysfs_init, 7);
WASP_DECL_INITCALL(kernel_lockdep_sysctls_init, 7);
WASP_DECL_INITCALL(kernel_panic_sysctls_init, 7);
WASP_DECL_INITCALL(kernel_panic_sysfs_init, 7);
WASP_DECL_INITCALL(kernel_rcu_stall_sysfs_init, 7);
WASP_DECL_INITCALL(kernel_softlockup_sysfs_init, 7);
WASP_DECL_INITCALL(kexec_core_sysctl_init, 7);
WASP_DECL_INITCALL(kfence_debugfs_init, 7);
WASP_DECL_INITCALL(kfunc_init, 7);
WASP_DECL_INITCALL(kfunc_init, 7);
WASP_DECL_INITCALL(kmemleak_late_init, 7);
WASP_DECL_INITCALL(kprobe_trace_self_tests_init, 7);
WASP_DECL_INITCALL(kunit_init, 7);
WASP_DECL_INITCALL(liveupdate_ioctl_init, 7);
WASP_DECL_INITCALL(load, 7);
WASP_DECL_INITCALL(load_ipl_certs, 7);
WASP_DECL_INITCALL(load_powerpc_certs, 7);
WASP_DECL_INITCALL(load_revocation_certificate_list, 7);
WASP_DECL_INITCALL(load_system_certificate_list, 7);
WASP_DECL_INITCALL(load_uefi_certs, 7);
WASP_DECL_INITCALL(lockup_detector_check, 7);
WASP_DECL_INITCALL(luo_late_startup, 7);
WASP_DECL_INITCALL(max_swapfiles_check, 7);
WASP_DECL_INITCALL(memfd_luo_init, 7);
WASP_DECL_INITCALL(memory_tier_late_init, 7);
WASP_DECL_INITCALL(mempolicy_sysfs_init, 7);
WASP_DECL_INITCALL(mempool_faul_inject_init, 7);
WASP_DECL_INITCALL(mg_debugfs_init, 7);
WASP_DECL_INITCALL(module_decompress_sysfs_init, 7);
WASP_DECL_INITCALL(p1022_rdk_init, 7);
WASP_DECL_INITCALL(pageowner_init, 7);
WASP_DECL_INITCALL(param_sysfs_builtin_init, 7);
WASP_DECL_INITCALL(pm_debugfs_init, 7);
WASP_DECL_INITCALL(printk_late_init, 7);
WASP_DECL_INITCALL(pstore_blk_init, 7);
WASP_DECL_INITCALL(pstore_init, 7);
WASP_DECL_INITCALL(raid6_test, 7);
WASP_DECL_INITCALL(rcu_tasks_verify_schedule_work, 7);
WASP_DECL_INITCALL(rcu_verify_early_boot_tests, 7);
WASP_DECL_INITCALL(reboot_ksysfs_init, 7);
WASP_DECL_INITCALL(ref_tracker_debugfs_late_init, 7);
WASP_DECL_INITCALL(regulatory_init_db, 7);
WASP_DECL_INITCALL(reserve_mem_init, 7);
WASP_DECL_INITCALL(rqspinlock_register_kfuncs, 7);
WASP_DECL_INITCALL(rxperf_init, 7);
WASP_DECL_INITCALL(sch_default_qdisc, 7);
WASP_DECL_INITCALL(sched_clock_init_late, 7);
WASP_DECL_INITCALL(sched_core_sysctl_init, 7);
WASP_DECL_INITCALL(sched_dl_sysctl_init, 7);
WASP_DECL_INITCALL(sched_energy_aware_sysctl_init, 7);
WASP_DECL_INITCALL(sched_fair_sysctl_init, 7);
WASP_DECL_INITCALL(sched_init_debug, 7);
WASP_DECL_INITCALL(sched_rt_sysctl_init, 7);
WASP_DECL_INITCALL(security_initcall_late, 7);
WASP_DECL_INITCALL(sed_opal_init, 7);
WASP_DECL_INITCALL(set_hardened_usercopy, 7);
WASP_DECL_INITCALL(shrinker_debugfs_init, 7);
WASP_DECL_INITCALL(slab_sysfs_init, 7);
WASP_DECL_INITCALL(software_resume_initcall, 7);
WASP_DECL_INITCALL(split_huge_pages_debugfs, 7);
WASP_DECL_INITCALL(stackleak_sysctls_init, 7);
WASP_DECL_INITCALL(swiotlb_create_default_debugfs, 7);
WASP_DECL_INITCALL(task_iter_init, 7);
WASP_DECL_INITCALL(taskstats_init, 7);
WASP_DECL_INITCALL(tcp_bpf_v4_build_proto, 7);
WASP_DECL_INITCALL(tcp_congestion_default, 7);
WASP_DECL_INITCALL(tcrypt_mod_init, 7);
WASP_DECL_INITCALL(test_kmod_init, 7);
WASP_DECL_INITCALL(test_ringbuffer, 7);
WASP_DECL_INITCALL(test_suspend, 7);
WASP_DECL_INITCALL(tk_aux_sysfs_init, 7);
WASP_DECL_INITCALL(tk_debug_sleep_time_init, 7);
WASP_DECL_INITCALL(tmigr_init_isolation, 7);
WASP_DECL_INITCALL(ubifs_init, 7);
WASP_DECL_INITCALL(udp_bpf_v4_build_proto, 7);
WASP_DECL_INITCALL(udp_tunnel_nic_init_module, 7);
WASP_DECL_INITCALL(unbound_reg_init, 7);
WASP_DECL_INITCALL(vmalloc_test_init, 7);
WASP_DECL_INITCALL(vmstat_late_init, 7);
WASP_DECL_INITCALL(xdp_metadata_init, 7);
WASP_DECL_INITCALL(zswap_init, 7);

static int wasp_do_late_initcalls(void)
{
	int ret = 0;

	WASP_DO_INITCALL(afs_init, 7);
	WASP_DO_INITCALL(big_key_init, 7);
	WASP_DO_INITCALL(blk_timeout_init, 7);
	WASP_DO_INITCALL(bpf_cgroup_iter_init, 7);
	WASP_DO_INITCALL(bpf_dummy_struct_ops_init, 7);
	WASP_DO_INITCALL(bpf_fs_kfuncs_init, 7);
	WASP_DO_INITCALL(bpf_global_ma_init, 7);
	WASP_DO_INITCALL(bpf_kfunc_init, 7);
	WASP_DO_INITCALL(bpf_kmem_cache_iter_init, 7);
	WASP_DO_INITCALL(bpf_kprobe_multi_kfuncs_init, 7);
	WASP_DO_INITCALL(bpf_ksym_iter_register, 7);
	WASP_DO_INITCALL(bpf_link_iter_init, 7);
	WASP_DO_INITCALL(bpf_map_iter_init, 7);
	WASP_DO_INITCALL(bpf_mptcp_kfunc_init, 7);
	WASP_DO_INITCALL(bpf_prog_iter_init, 7);
	WASP_DO_INITCALL(bpf_prog_test_run_init, 7);
	WASP_DO_INITCALL(bpf_qdisc_kfunc_init, 7);
	WASP_DO_INITCALL(bpf_rstat_kfunc_init, 7);
	WASP_DO_INITCALL(bpf_sk_storage_map_iter_init, 7);
	WASP_DO_INITCALL(bpf_sockmap_iter_init, 7);
	WASP_DO_INITCALL(bpf_syscall_sysctl_init, 7);
	WASP_DO_INITCALL(bpf_tcp_ca_kfunc_init, 7);
	WASP_DO_INITCALL(bt_selftest_init, 7);
	WASP_DO_INITCALL(check_early_ioremap_leak, 7);
	WASP_DO_INITCALL(closure_debug_init, 7);
	WASP_DO_INITCALL(cma_debugfs_init, 7);
	WASP_DO_INITCALL(cpu_latency_qos_init, 7);
	WASP_DO_INITCALL(cpumask_kfunc_init, 7);
	WASP_DO_INITCALL(crypto_algapi_init, 7);
	WASP_DO_INITCALL(crypto_hkdf_module_init, 7);
	WASP_DO_INITCALL(crypto_kfunc_init, 7);
	WASP_DO_INITCALL(debug_vm_pgtable, 7);
	WASP_DO_INITCALL(debugfs_kprobe_init, 7);
	WASP_DO_INITCALL(depot_debugfs_init, 7);
	WASP_DO_INITCALL(dmabuf_iter_init, 7);
	WASP_DO_INITCALL(event_trace_self_tests_init, 7);
	WASP_DO_INITCALL(fail_futex_debugfs, 7);
	WASP_DO_INITCALL(fail_io_timeout_debugfs, 7);
	WASP_DO_INITCALL(fail_make_request_debugfs, 7);
	WASP_DO_INITCALL(fail_page_alloc_debugfs, 7);
	WASP_DO_INITCALL(fail_skb_realloc_debugfs, 7);
	WASP_DO_INITCALL(fail_usercopy_debugfs, 7);
	WASP_DO_INITCALL(failslab_debugfs_init, 7);
	WASP_DO_INITCALL(fault_around_debugfs, 7);
	WASP_DO_INITCALL(fei_debugfs_init, 7);
	WASP_DO_INITCALL(fips_signature_selftest_init, 7);
	WASP_DO_INITCALL(fscrypt_init, 7);
	WASP_DO_INITCALL(fsverity_init, 7);
	WASP_DO_INITCALL(ftrace_sysctl_init, 7);
	WASP_DO_INITCALL(ftrace_test_event_filter, 7);
	WASP_DO_INITCALL(gup_test_init, 7);
	WASP_DO_INITCALL(hugetlb_vmemmap_init, 7);
	WASP_DO_INITCALL(inet_blackhole_dev_init, 7);
	WASP_DO_INITCALL(init_btrfs_fs, 7);
	WASP_DO_INITCALL(init_encrypted, 7);
	WASP_DO_INITCALL(init_error_injection, 7);
	WASP_DO_INITCALL(init_hwlat_tracer, 7);
	WASP_DO_INITCALL(init_lru_gen, 7);
	WASP_DO_INITCALL(init_net_debugfs, 7);
	WASP_DO_INITCALL(init_osnoise_tracer, 7);
	WASP_DO_INITCALL(init_percpu_stats_debugfs, 7);
	WASP_DO_INITCALL(init_root_keyring, 7);
	WASP_DO_INITCALL(init_srcu_module_notifier, 7);
	WASP_DO_INITCALL(init_subsystem, 7);
	WASP_DO_INITCALL(init_subsystem, 7);
	WASP_DO_INITCALL(init_trampolines, 7);
	WASP_DO_INITCALL(init_trusted, 7);
	WASP_DO_INITCALL(ip_auto_config, 7);
	WASP_DO_INITCALL(kallsyms_test_init, 7);
	WASP_DO_INITCALL(kasan_cpu_quarantine_init, 7);
	WASP_DO_INITCALL(kcsan_debugfs_init, 7);
	WASP_DO_INITCALL(kdb_ftrace_register, 7);
	WASP_DO_INITCALL(kernel_acct_sysctls_init, 7);
	WASP_DO_INITCALL(kernel_delayacct_sysctls_init, 7);
	WASP_DO_INITCALL(kernel_do_mounts_initrd_sysctls_init, 7);
	WASP_DO_INITCALL(kernel_exit_sysctls_init, 7);
	WASP_DO_INITCALL(kernel_exit_sysfs_init, 7);
	WASP_DO_INITCALL(kernel_hardlockup_sysfs_init, 7);
	WASP_DO_INITCALL(kernel_lockdep_sysctls_init, 7);
	WASP_DO_INITCALL(kernel_panic_sysctls_init, 7);
	WASP_DO_INITCALL(kernel_panic_sysfs_init, 7);
	WASP_DO_INITCALL(kernel_rcu_stall_sysfs_init, 7);
	WASP_DO_INITCALL(kernel_softlockup_sysfs_init, 7);
	WASP_DO_INITCALL(kexec_core_sysctl_init, 7);
	WASP_DO_INITCALL(kfence_debugfs_init, 7);
	WASP_DO_INITCALL(kfunc_init, 7);
	WASP_DO_INITCALL(kfunc_init, 7);
	WASP_DO_INITCALL(kmemleak_late_init, 7);
	WASP_DO_INITCALL(kprobe_trace_self_tests_init, 7);
	WASP_DO_INITCALL(kunit_init, 7);
	WASP_DO_INITCALL(liveupdate_ioctl_init, 7);
	WASP_DO_INITCALL(load, 7);
	WASP_DO_INITCALL(load_ipl_certs, 7);
	WASP_DO_INITCALL(load_powerpc_certs, 7);
	WASP_DO_INITCALL(load_revocation_certificate_list, 7);
	WASP_DO_INITCALL(load_system_certificate_list, 7);
	WASP_DO_INITCALL(load_uefi_certs, 7);
	WASP_DO_INITCALL(lockup_detector_check, 7);
	WASP_DO_INITCALL(luo_late_startup, 7);
	WASP_DO_INITCALL(max_swapfiles_check, 7);
	WASP_DO_INITCALL(memfd_luo_init, 7);
	WASP_DO_INITCALL(memory_tier_late_init, 7);
	WASP_DO_INITCALL(mempolicy_sysfs_init, 7);
	WASP_DO_INITCALL(mempool_faul_inject_init, 7);
	WASP_DO_INITCALL(mg_debugfs_init, 7);
	WASP_DO_INITCALL(module_decompress_sysfs_init, 7);
	WASP_DO_INITCALL(p1022_rdk_init, 7);
	WASP_DO_INITCALL(pageowner_init, 7);
	WASP_DO_INITCALL(param_sysfs_builtin_init, 7);
	WASP_DO_INITCALL(pm_debugfs_init, 7);
	WASP_DO_INITCALL(printk_late_init, 7);
	WASP_DO_INITCALL(pstore_blk_init, 7);
	WASP_DO_INITCALL(pstore_init, 7);
	WASP_DO_INITCALL(raid6_test, 7);
	WASP_DO_INITCALL(rcu_tasks_verify_schedule_work, 7);
	WASP_DO_INITCALL(rcu_verify_early_boot_tests, 7);
	WASP_DO_INITCALL(reboot_ksysfs_init, 7);
	WASP_DO_INITCALL(ref_tracker_debugfs_late_init, 7);
	WASP_DO_INITCALL(regulatory_init_db, 7);
	WASP_DO_INITCALL(reserve_mem_init, 7);
	WASP_DO_INITCALL(rqspinlock_register_kfuncs, 7);
	WASP_DO_INITCALL(rxperf_init, 7);
	WASP_DO_INITCALL(sch_default_qdisc, 7);
	WASP_DO_INITCALL(sched_clock_init_late, 7);
	WASP_DO_INITCALL(sched_core_sysctl_init, 7);
	WASP_DO_INITCALL(sched_dl_sysctl_init, 7);
	WASP_DO_INITCALL(sched_energy_aware_sysctl_init, 7);
	WASP_DO_INITCALL(sched_fair_sysctl_init, 7);
	WASP_DO_INITCALL(sched_init_debug, 7);
	WASP_DO_INITCALL(sched_rt_sysctl_init, 7);
	WASP_DO_INITCALL(security_initcall_late, 7);
	WASP_DO_INITCALL(sed_opal_init, 7);
	WASP_DO_INITCALL(set_hardened_usercopy, 7);
	WASP_DO_INITCALL(shrinker_debugfs_init, 7);
	WASP_DO_INITCALL(slab_sysfs_init, 7);
	WASP_DO_INITCALL(software_resume_initcall, 7);
	WASP_DO_INITCALL(split_huge_pages_debugfs, 7);
	WASP_DO_INITCALL(stackleak_sysctls_init, 7);
	WASP_DO_INITCALL(swiotlb_create_default_debugfs, 7);
	WASP_DO_INITCALL(task_iter_init, 7);
	WASP_DO_INITCALL(taskstats_init, 7);
	WASP_DO_INITCALL(tcp_bpf_v4_build_proto, 7);
	WASP_DO_INITCALL(tcp_congestion_default, 7);
	WASP_DO_INITCALL(tcrypt_mod_init, 7);
	WASP_DO_INITCALL(test_kmod_init, 7);
	WASP_DO_INITCALL(test_ringbuffer, 7);
	WASP_DO_INITCALL(test_suspend, 7);
	WASP_DO_INITCALL(tk_aux_sysfs_init, 7);
	WASP_DO_INITCALL(tk_debug_sleep_time_init, 7);
	WASP_DO_INITCALL(tmigr_init_isolation, 7);
	WASP_DO_INITCALL(ubifs_init, 7);
	WASP_DO_INITCALL(udp_bpf_v4_build_proto, 7);
	WASP_DO_INITCALL(udp_tunnel_nic_init_module, 7);
	WASP_DO_INITCALL(unbound_reg_init, 7);
	WASP_DO_INITCALL(vmalloc_test_init, 7);
	WASP_DO_INITCALL(vmstat_late_init, 7);
	WASP_DO_INITCALL(xdp_metadata_init, 7);
	WASP_DO_INITCALL(zswap_init, 7);

	return ret;
}

initcall_entry_t __initcall_start[9] = {
	wasp_do_initcall0,	    wasp_do_core_initcalls,
	wasp_do_postcore_initcalls, wasp_do_initcall3,
	wasp_do_initcall4,	    wasp_do_initcall5,
	wasp_do_rootfs_initcalls,   wasp_do_device_initcalls,
	wasp_do_late_initcalls,
};

__asm__(".global __initcall0_start\n"
	".global __initcall1_start\n"
	".global __initcall2_start\n"
	".global __initcall3_start\n"
	".global __initcall4_start\n"
	".global __initcall5_start\n"
	".global __initcall_rootfs_start\n"
	".global __initcall6_start\n"
	".global __initcall7_start\n"
	".global __initcall_end\n"

	".set __initcall0_start, __initcall_start\n"
	".set __initcall1_start, __initcall_start + 4\n"
	".set __initcall2_start, __initcall1_start + 4\n"
	".set __initcall3_start, __initcall2_start + 4\n"
	".set __initcall4_start, __initcall3_start + 4\n"
	".set __initcall5_start, __initcall4_start + 4\n"
	".set __initcall_rootfs_start, __initcall5_start + 4\n"
	".set __initcall6_start, __initcall_rootfs_start + 4\n"
	".set __initcall7_start, __initcall6_start + 4\n"
	".set __initcall_end, __initcall7_start + 4\n");

static_assert(sizeof(initcall_entry_t) == 4);
