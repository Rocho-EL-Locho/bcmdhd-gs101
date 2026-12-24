# Changelog

## 1.4 (2026-12-24)

- No `aware_nmi0` interface any more. Only Android's WiFi HAL uses it; NetworkManager showed it as a free WiFi device, and the
  hotspot button of Plasma picked it instead of `wlan1`.
- The hotspot next to a WiFi connection was tried with a second phone.

## 1.3 (2026-12-24)

- Display off: a station query for `wlan0` no longer returns the devices of a hotspot on another interface, or nothing.
  The list it was answered from is shared by all interfaces. Runs in the kernel, the hotspot itself is not tried yet.
- `wlan0` changes its address also while `wlan1` is open. The firmware stays up then and kept the address of the previous network;
  joining a WPA3 network failed with `ASSOC-REJECT` until `wlan1` was closed. Runs in the kernel, the hotspot itself is not tried yet.

## 1.2 (2026-12-22)

- WPA3 (SAE) works: pure WPA3, WPA2/WPA3 transition mode and hash-to-element. wpa_supplicant computes
  SAE like on Android (external authentication). Four things were in the way:
  - wpa_supplicant reports SAE networks as WPA version 3, which the driver did not know; it then
    switched WPA off in the firmware, and the association request after SAE was never sent. Android's
    wpa_supplicant for Broadcom chips reports version 2 instead.
  - Access points in WPA2/WPA3 transition mode: NetworkManager asks for open authentication there,
    and the firmware then authenticated openly with the SAE AKM. The driver now uses SAE unless the
    request carries a PMKID.
  - The request to wpa_supplicant contained stack garbage as MLD address.
  - The request was sent with the wiphy lock held, in the reverse order of an interface change.

## 1.1 (2026-12-20)

- The wiphy and the network interfaces hang below the PCI device in sysfs (`wlan0` in
  `…/0000:01:00.0/net/`), like mainline drivers; only the SDIO path set the parent device before.
  User space can then tell a wake-up by the Wi-Fi chip from others: PowerDevil keeps the display
  off after such a wake-up instead of turning it on (like Android). Needs a `.link` file that keeps
  the name `wlan0` (oriole-system 1.5.0).

## 1.0 (2026-12-18)

- First release as a separate repository.
- Based on Google's commit `3c27c64da28d46fdf0298e0956381cf6fac5d83d` of
  `kernel/google-modules/wlan/bcmdhd/bcm4389`; the first commit of this
  repository is that tree, unchanged.
- State used by kernel package r323 of the main project.
- Comments in the lines we added are translated to English.
