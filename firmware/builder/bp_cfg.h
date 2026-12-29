#pragma once
#include <string>
// Reserved block, filled in by web/builder.html (keep offsets in sync)
// 0: marker(16) | 16: ssid(33) | 49: wifi password(65) | 114: web password(65) | 179: BLE key(65)
__attribute__((used)) inline const volatile char BP_CFG[244] = "BRAINPLUGCFG:v1";

inline std::string bp_get(size_t off, size_t len, const char *fallback) {
  std::string v;
  for (size_t i = 0; i < len && BP_CFG[off + i] != 0; i++) v += BP_CFG[off + i];
  return v.empty() ? std::string(fallback) : v;
}
inline std::string bp_ssid() { return bp_get(16, 33, ""); }
inline std::string bp_wifi_password() { return bp_get(49, 65, ""); }
inline std::string bp_web_password() { return bp_get(114, 65, "brainplug123"); }
inline std::string bp_ble_key() { return bp_get(179, 65, "brainplug"); }
