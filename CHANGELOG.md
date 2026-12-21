# Changelog

## 1.2 (unreleased)

- Fixes for WPA3 (SAE), which wpa_supplicant computes like on Android (external authentication). Not
  tested on the device yet. Three things were in the way:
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
