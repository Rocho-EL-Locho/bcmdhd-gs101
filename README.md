# bcmdhd-gs101

Broadcom `bcmdhd` Wi-Fi driver for the BCM4389 chip of the Google Pixel 6
(`oriole`, SoC Google Tensor gs101), based on Google's Android driver and
built out of tree against the kernel in
https://github.com/Rocho-EL-Locho/linux-gs101.

Part of the unofficial [Pixel 6 port of Nura (formerly postmarketOS)](https://github.com/Rocho-EL-Locho/pixel6-nura-postmarketos-unofficial). Issues go to the main project.

> [!IMPORTANT]
> Code and text in this repository were written largely with AI (Claude). Nura, postmarketOS and the Linux kernel
> community do not accept AI-generated contributions of this kind: do not submit anything from here upstream, not even
> in parts or rewritten, and do not ask them for help with it. This is not an official project of Nura, postmarketOS
> or Google.

## What changed compared to Google's driver

The first commit is Google's tree, unchanged
(`kernel/google-modules/wlan/bcmdhd/bcm4389`, commit `3c27c64d`). The
following commits add:

- out-of-tree build without Google's kernel tree (`Kbuild`, `include/pmos_compat.h`)
  against mainline Linux 7.3;
- Wi-Fi on gs101 PCIe channel 1 with chip power and link owned by the
  `pcie-gs101` root complex driver; no access to the chip while the link is down;
- a MAC address set while the interface is down is remembered and applied
  when it is opened;
- unloading the module removes the CPU hotplug state it actually allocated;
- Linux 7.x API changes in `wl_cfg80211` (cookie by value, duplicate cipher suites);
- while the screen is off (suspend mode), station queries are answered from
  the last reply instead of waking the PCIe bus;
- classic packet filters in suspend mode, out-of-band host wake, no firmware
  core dump options that need Google-only kernel parts.

`git log -p` shows every change.

## Building

Out of tree, against the kernel build directory of the kernel package:

```sh
make -C <kernel build dir> ARCH=arm64 LLVM=1 M=$PWD BCMDHD_ROOT=$PWD modules
```

The result is `bcmdhd4389.ko`. The Wi-Fi firmware is not included; it comes
from the official Pixel 6 factory image.

## Documentation

Documentation is in German, in the main project:

- [PCIe and Wi-Fi ledger](https://github.com/Rocho-EL-Locho/pixel6-nura-postmarketos-unofficial/blob/main/docs/wlan/2026-10-14-c2-ledger.md)
- [Wi-Fi recovery after a crash](https://github.com/Rocho-EL-Locho/pixel6-nura-postmarketos-unofficial/blob/main/docs/wlan/2026-12-17-wlan-heilung.md)

## License

GPL-2.0 (full text in `LICENSE`). The source headers state: GPL version 2,
with Broadcom's additional exception for linking with independent modules,
as in Google's driver. `MODULE_LICENSE` is "GPL v2".
