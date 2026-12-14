/*
 * Configuration for Actions S500 (Roseapple Pi).
 *
 * SPDX-License-Identifier:	GPL-2.0+
 */

#ifndef __CONFIG_S500_H
#define __CONFIG_S500_H

#define CONFIG_SYS_NO_FLASH

/* DRAM */
#define CONFIG_NR_DRAM_BANKS		1
#define CONFIG_SYS_SDRAM_BASE		0x0
/* reserve the last 16MB for secure environment */
#define CONFIG_SYS_SDRAM_SIZE		((512 - 16) * 1024 * 1024)
#define CONFIG_SYS_MALLOC_LEN		(32 * 1024 * 1024 + CONFIG_ENV_SIZE)

/* Link Definitions */
#define CONFIG_SYS_TEXT_BASE		0x08000040
#define CONFIG_SYS_LOAD_ADDR		0x08000000
#define CONFIG_SYS_INIT_SP_ADDR		(CONFIG_SYS_LOAD_ADDR + 0x7fff0)
#define CONFIG_SYS_BOOTM_LEN		(128 * 1024 * 1024)

#define CONFIG_IDENT_STRING		"Actions-Semi"
#define CONFIG_SYS_GENERIC_BOARD

/* Flat Device Tree Definitions */
#define CONFIG_FIT

/* SoC */
#define CONFIG_OWL
#define CONFIG_ATM7059A
#define CONFIG_OWL_SERIAL
#define CONFIG_OWL_PINCTRL
#define CONFIG_OWL_GPIO_GENERIC
#define CONFIG_OWL_GPIO
#define CONFIG_SYS_I2C_OWL
#define CONFIG_OWL_SPI
#define CONFIG_BAUDRATE			115200
#define CPU_RELEASE_ADDR		0xe0228050

/* Generic Timer Definitions */
#define COUNTER_FREQUENCY		(0x1800000)	/* 24MHz */

/* Generic Interrupt Controller Definitions */
#define GICD_BASE			(0xe00f1000)
#define GICC_BASE			(0xe00f2000)

/* MMC */
#define CONFIG_CMD_MMC
#define CONFIG_MMC
#define CONFIG_GENERIC_MMC
#define CONFIG_OWL_MMC
#define CONFIG_BOUNCE_BUFFER

/* Environment in MMC */
#define CONFIG_ENV_IS_IN_MMC
#define CONFIG_SYS_MMC_ENV_DEV		1	/* SLOT2: eMMC(1) */
#define CONFIG_ENV_SIZE			(128 << 10)
#define CONFIG_ENV_OFFSET		0x5000
#define CONFIG_ENV_OFFSET_REDUND	(CONFIG_ENV_OFFSET + CONFIG_ENV_SIZE)
#define CONFIG_SYS_REDUNDAND_ENVIRONMENT

/* Monitor Command Prompt */
#define CONFIG_SYS_CBSIZE		512	/* Console I/O Buffer Size */
#define CONFIG_SYS_PROMPT		"owl> "
#define CONFIG_SYS_PBSIZE		(CONFIG_SYS_CBSIZE + \
					sizeof(CONFIG_SYS_PROMPT) + 16)
#define CONFIG_SYS_PROMPT_HUSH_PS2	"> "
#define CONFIG_SYS_BARGSIZE		CONFIG_SYS_CBSIZE
#define CONFIG_SYS_MAXARGS		16	/* max command args */
#define CONFIG_SYS_CONSOLE_IS_IN_ENV
#define CONFIG_SYS_VSNPRINTF

#define CONFIG_USE_IRQ
#define CONFIG_STACKSIZE_IRQ		(4 * 1024)
#define CONFIG_STACKSIZE_FIQ		(1 * 1024)

/* Filesystems */
#define CONFIG_FAT_WRITE

/* Commands */
#include <config_cmd_default.h>
#undef CONFIG_CMD_FPGA
#define CONFIG_CMD_SETEXPR

/* USB gadget */
#define CONFIG_SYS_CACHELINE_SIZE	64
#define CONFIG_USB_GADGET
#define CONFIG_USB_GADGET_ACTIONS
#define CONFIG_USB_GADGET_DUALSPEED
#define CONFIG_USB_GADGET_VBUS_DRAW	400
#define CONFIG_USBD_HS
#define CONFIG_USBDOWNLOAD_GADGET
#define CONFIG_G_DNL_VENDOR_NUM		0x18d1
#define CONFIG_G_DNL_PRODUCT_NUM	0x0c02
#define CONFIG_G_DNL_UMS_VENDOR_NUM	0x10d6
#define CONFIG_G_DNL_UMS_PRODUCT_NUM	0x0c02
#define CONFIG_G_DNL_MANUFACTURER	"Actions-Semi"
#define CONFIG_USB_GADGET_MASS_STORAGE
#define CONFIG_CMD_USB_MASS_STORAGE

/* USB Host */
#define CONFIG_USB_XHCI
#define CONFIG_USB_XHCI_OWL
#define CONFIG_CMD_USB
#define CONFIG_USB_STORAGE
#define CONFIG_SYS_USB_XHCI_MAX_ROOT_PORTS	2
#define CONFIG_USB_KEYBOARD
#define CONFIG_PREBOOT
#define CONFIG_SYS_STDIO_DEREGISTER
#define CONFIG_SYS_USB_EVENT_POLL_VIA_INT_QUEUE

/* Ethernet */
#define CONFIG_ACTS_OWL_MAC
#define CONFIG_LIB_RAND

/* Display */
#define CONFIG_OWL_PWM
#define CONFIG_OWL_PWM_BACKLIGHT
#define CONFIG_VIDEO
#define CONFIG_VIDEO_OWL
#define CONFIG_CFB_CONSOLE
#define CONFIG_VGA_AS_SINGLE_DEVICE
#define CONFIG_VIDEO_LOGO
#define CONFIG_SPLASH_SCREEN
#define CONFIG_SPLASH_SCREEN_ALIGN
#define CONFIG_VIDEO_BMP_LOGO
#define CONFIG_VIDEO_BMP_GZIP
#define CONFIG_SYS_VIDEO_LOGO_MAX_SIZE	(10 * 1024 * 1024)
#define CONFIG_SYS_VIDEO_LOGO_NAME	"boot_logo.bmp.gz"
#define CONFIG_CONSOLE_MUX
#define CONFIG_OWL_DISPLAY_LCD
#define CONFIG_OWL_DISPLAY_DSI
#define CONFIG_OWL_DISPLAY_HDMI
#define CONFIG_OWL_DISPLAY_CVBS
#define CONFIG_LCD_FRAMEBUF_SIZE	(1024 * 1024 * 10)

/* Gamma support */
#define CONFIG_SYS_GAMMA_NAME		"new_gamma_data"
#define CONFIG_SYS_GAMMA_SIZE		(256 * 3)

/* Distro boot */
#include <config_distro_defaults.h>

#define BOOT_TARGET_DEVICES_MMC(func)	func(MMC, mmc, 0)

#ifdef CONFIG_CMD_USB
#define BOOT_TARGET_DEVICES_USB(func)	func(USB, usb, 0)
#else
#define BOOT_TARGET_DEVICES_USB(func)
#endif

#define BOOT_TARGET_DEVICES(func) \
	BOOT_TARGET_DEVICES_MMC(func) \
	BOOT_TARGET_DEVICES_USB(func) \
	func(PXE, pxe, na) \
	func(DHCP, dhcp, na)

#include <config_distro_bootcmd.h>

#ifdef CONFIG_VIDEO
#define CONSOLE_STDOUT_SETTINGS \
	"stdout=serial,vga\0" \
	"stderr=serial,vga\0"
#else
#define CONSOLE_STDOUT_SETTINGS \
	"stdout=serial\0" \
	"stderr=serial\0"
#endif

#ifdef CONFIG_USB_KEYBOARD
#define CONSOLE_STDIN_SETTINGS \
	"preboot=usb start\0" \
	"stdin=serial,usbkbd\0"
#else
#define CONSOLE_STDIN_SETTINGS \
	"stdin=serial\0"
#endif

#define CONSOLE_ENV_SETTINGS \
	CONSOLE_STDIN_SETTINGS \
	CONSOLE_STDOUT_SETTINGS

/*
 * Keep the kernel below the first 128M so zImage can self-decompress at
 * 0x8000, with 64M of decompression headroom before the load address. The
 * kernel load area runs up to the FDT at 256M, and the ramdisk starts at
 * 384M, above the script/FDT areas and well clear of relocated U-Boot.
 */
#define MEM_LAYOUT_ENV_SETTINGS \
	"kernel_addr_r=0x04000000\0" \
	"fdt_addr_r=0x10000000\0" \
	"scriptaddr=0x10400000\0" \
	"pxefile_addr_r=0x10800000\0" \
	"ramdisk_addr_r=0x18000000\0"

#define CONFIG_EXTRA_ENV_SETTINGS \
	CONSOLE_ENV_SETTINGS \
	MEM_LAYOUT_ENV_SETTINGS \
	"splashpos=-1,0\0" \
	"fdt_high=0xffffffff\0" \
	"initrd_high=0xffffffff\0" \
	"console=ttyS2,115200\0" \
	"fdtfile=" CONFIG_DEFAULT_DEVICE_TREE ".dtb\0" \
	BOOTENV

#endif /* __CONFIG_S500_H */
