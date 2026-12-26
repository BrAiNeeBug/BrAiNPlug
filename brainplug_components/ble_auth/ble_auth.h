#pragma once
// HMAC-SHA256 helper for the BrAiNPlug BLE auth challenge/response.
// Uses PSA Crypto (mbedTLS 4 / ESP-IDF 6). The old mbedtls_md_hmac_* API is gone.
// NOTE: this MUST be a separate header included via esphome->includes, not inlined
// into a lambda - mbedtls headers contain top-level `extern "C" { ... }` blocks,
// which are illegal in the middle of a function body.
#include "psa/crypto.h"
#include "esp_random.h"
#include <cstdint>
#include <string>
#include <vector>

// Returns the 32-byte HMAC, or an EMPTY vector on any error (e.g. empty key).
inline std::vector<uint8_t> ble_hmac_sha256(const std::string &key, const std::vector<uint8_t> &msg) {
  if (key.empty()) return {};
  if (psa_crypto_init() != PSA_SUCCESS) return {};  // safe to call repeatedly

  psa_key_attributes_t attr = PSA_KEY_ATTRIBUTES_INIT;
  psa_set_key_type(&attr, PSA_KEY_TYPE_HMAC);
  psa_set_key_bits(&attr, key.size() * 8);
  psa_set_key_usage_flags(&attr, PSA_KEY_USAGE_SIGN_MESSAGE);
  psa_set_key_algorithm(&attr, PSA_ALG_HMAC(PSA_ALG_SHA_256));

  psa_key_id_t kid = 0;
  if (psa_import_key(&attr, (const uint8_t *) key.data(), key.size(), &kid) != PSA_SUCCESS) return {};

  std::vector<uint8_t> out(32);
  size_t olen = 0;
  psa_status_t st = psa_mac_compute(kid, PSA_ALG_HMAC(PSA_ALG_SHA_256), msg.data(), msg.size(),
                                    out.data(), out.size(), &olen);
  psa_destroy_key(kid);

  if (st != PSA_SUCCESS || olen != 32) return {};
  return out;
}

// Constant-time-ish comparison so a failed match doesn't leak timing info via how
// many leading bytes matched.
inline bool ble_hmac_verify(const std::string &key, const std::vector<uint8_t> &nonce,
                            const std::vector<uint8_t> &response) {
  auto expected = ble_hmac_sha256(key, nonce);
  if (expected.empty()) return false;  // error / empty key -> never authenticate
  if (response.size() != expected.size()) return false;
  uint8_t diff = 0;
  for (size_t i = 0; i < expected.size(); i++) diff |= (uint8_t) (expected[i] ^ response[i]);
  return diff == 0;
}

inline std::vector<uint8_t> ble_random_nonce(size_t len) {
  std::vector<uint8_t> nonce;
  nonce.reserve(len);
  for (size_t i = 0; i < len; i++) nonce.push_back((uint8_t) (esp_random() & 0xFF));
  return nonce;
}
