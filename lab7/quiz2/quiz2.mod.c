#include <linux/module.h>
#define INCLUDE_VERMAGIC
#include <linux/build-salt.h>
#include <linux/elfnote-lto.h>
#include <linux/vermagic.h>
#include <linux/compiler.h>

BUILD_SALT;
BUILD_LTO_INFO;

MODULE_INFO(vermagic, VERMAGIC_STRING);
MODULE_INFO(name, KBUILD_MODNAME);

__visible struct module __this_module
__section(".gnu.linkonce.this_module") = {
	.name = KBUILD_MODNAME,
	.init = init_module,
#ifdef CONFIG_MODULE_UNLOAD
	.exit = cleanup_module,
#endif
	.arch = MODULE_ARCH_INIT,
};

#ifdef CONFIG_RETPOLINE
MODULE_INFO(retpoline, "Y");
#endif

static const struct modversion_info ____versions[]
__used __section("__versions") = {
	{ 0xca1af959, "module_layout" },
	{ 0xdc3c46c1, "__asan_register_globals" },
	{ 0xe894f8f4, "__asan_unregister_globals" },
	{ 0x67fbe122, "kthread_stop" },
	{ 0xdda217f9, "sbuf_deinit" },
	{ 0x7255959c, "wake_up_process" },
	{ 0xe3db1cdf, "kthread_create_on_node" },
	{ 0xce69a21f, "sbuf_init" },
	{ 0xb6d4c796, "kmem_cache_alloc_trace" },
	{ 0x8d16e664, "__asan_load8_noabort" },
	{ 0xb0457f45, "kmalloc_caches" },
	{ 0xfe7853ff, "sbuf_remove" },
	{ 0x92997ed8, "_printk" },
	{ 0xa5d2d885, "sbuf_insert" },
	{ 0xb3f7646e, "kthread_should_stop" },
	{ 0xbdfb6dbb, "__fentry__" },
};

MODULE_INFO(depends, "sbuf");


MODULE_INFO(srcversion, "8B8A266E15901FB99FA750B");
