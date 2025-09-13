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
	{ 0xeb233a45, "__kmalloc" },
	{ 0xe894f8f4, "__asan_unregister_globals" },
	{ 0x6626afca, "down" },
	{ 0x8c140f86, "__asan_store8_noabort" },
	{ 0xdc3c46c1, "__asan_register_globals" },
	{ 0x92997ed8, "_printk" },
	{ 0xbdfb6dbb, "__fentry__" },
	{ 0x37a0cba, "kfree" },
	{ 0xcf2a6966, "up" },
	{ 0x8d16e664, "__asan_load8_noabort" },
	{ 0x866efaf8, "__asan_load4_noabort" },
	{ 0x876c131a, "__asan_store4_noabort" },
};

MODULE_INFO(depends, "");


MODULE_INFO(srcversion, "91D3C3B0AC88DEFDCB961E6");
